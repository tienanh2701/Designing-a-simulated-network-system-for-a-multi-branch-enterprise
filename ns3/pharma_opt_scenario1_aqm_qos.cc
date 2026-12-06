/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
/*
 * Chuoi Nha thuoc & Duoc pham v2 - Digital Twin WAN (ns-3.42+)
 * Kich ban Toi uu 1: Quan ly Hang doi Chu dong (AQM) & Phan lop QoS Tren Cong WAN
 *
 * Muc tieu mo phong:
 *   1. Dung nut co chai WAN BR-GW (BR1-R1) -> ISP-A (20 Mbps, 12 ms) chiu tai hon hop:
 *      - VoIP G.711 (VLAN 50, DSCP EF 0xb8, UDP ~91.2 kbps/cuoc goi, 12..38 cuoc goi)
 *      - Giao dich POS/ERP & Canh bao kho lanh GSP (VLAN 10/31 -> HQ-SRV1/2 10.10.20.10/11)
 *      - Camera IP (VLAN 70) + Guest Wi-Fi TCP tai nang (VLAN 60) bao hoa 70%..120% WAN
 *   2. So sanh 5 cau hinh & khao sat tham so toi uu:
 *      (1) DropTail / FifoQueueDisc (khong QoS, buffer sau 300p -> Bufferbloat)
 *      (2) Cisco PM-WAN-QOS hien tai dinh loi ACL 10.100.0.0/16 (Camera/Guest lot vao queue POS)
 *      (3) Cisco PM-WAN-QOS sau sua ACL + Shaper (TBF 20M -> Prio + TBF 20% + Tail-Drop 35%/45%)
 *      (4) Hierarchical Shaper + Policed VoIP + Prio + RED (RedQueueDisc theo ty le BDP)
 *      (5) De xuat moi: Hierarchical Shaper (TBF 20M) + Policed LLQ VoIP (TBF 20%)
 *          + FQ-CoDel (RFC 8290) / COBALT (CoDel + BLUE), khao sat Target (2, 5, 10 ms)
 *          va VoIP Rate (15%, 20%, 25%).
 *      + Ho tro tuy chon PfifoFastQueueDisc doi chung.
 *
 * Ghi chu moi truong:
 *   - Ma nguon C++17 nay bien dich va chay tren Linux / WSL2 voi ns-3.42+ (`./ns3 run`).
 *   - Tren Windows (chua cai binary ns-3), dung script `run_opt_scenario1_aqm_qos.py`
 *     de kiem chung mo phong su kien roi rac tung goi tin va ve bieu do.
 *
 * Vi du lenh chay tren Linux / WSL2:
 *   ./ns3 run "pharma_opt_scenario1_aqm_qos --scheme=All"
 *   ./ns3 run "pharma_opt_scenario1_aqm_qos --scheme=FqCoDel --targetMs=5 --voipPct=20 --loadPct=120"
 */

#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/internet-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/traffic-control-module.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("PharmaOptScenario1AqmQos");

namespace ns3
{

// -----------------------------------------------------------------------------
// Custom IPv4 Packet Filter mo phong chinh xac CM-VOIP & ACL-QOS-POS-COLD
// -----------------------------------------------------------------------------
class PharmaQosPacketFilter : public Ipv4PacketFilter
{
  public:
    static TypeId GetTypeId(void);
    PharmaQosPacketFilter() = default;
    ~PharmaQosPacketFilter() override = default;

  private:
    bool CheckProtocol(Ptr<QueueDiscItem> item) const override;
    int32_t DoClassify(Ptr<QueueDiscItem> item) const override;

    bool m_buggyAcl{false};
};

NS_OBJECT_ENSURE_REGISTERED(PharmaQosPacketFilter);

TypeId
PharmaQosPacketFilter::GetTypeId(void)
{
    static TypeId tid = TypeId("ns3::PharmaQosPacketFilter")
                            .SetParent<Ipv4PacketFilter>()
                            .SetGroupName("TrafficControl")
                            .AddConstructor<PharmaQosPacketFilter>()
                            .AddAttribute("BuggyAcl",
                                          "Simulate unpatched ACL-QOS-POS-COLD matching 10.100.0.0/16",
                                          BooleanValue(false),
                                          MakeBooleanAccessor(&PharmaQosPacketFilter::m_buggyAcl),
                                          MakeBooleanChecker());
    return tid;
}

bool
PharmaQosPacketFilter::CheckProtocol(Ptr<QueueDiscItem> item) const
{
    return static_cast<bool>(DynamicCast<Ipv4QueueDiscItem>(item));
}

int32_t
PharmaQosPacketFilter::DoClassify(Ptr<QueueDiscItem> item) const
{
    Ptr<Ipv4QueueDiscItem> ipItem = DynamicCast<Ipv4QueueDiscItem>(item);
    if (!ipItem)
    {
        return PacketFilter::PF_NO_MATCH;
    }

    const Ipv4Header& hdr = ipItem->GetHeader();
    uint8_t dscp = static_cast<uint8_t>(hdr.GetTos() >> 2);

    // Band 0: CM-VOIP (match ip dscp ef = 46, ToS 0xb8)
    if (dscp == 46)
    {
        return 0;
    }

    uint32_t srcIp = hdr.GetSource().Get();
    uint32_t dstIp = hdr.GetDestination().Get();

    // HQ-SRV1 (10.10.20.10), HQ-SRV2 (10.10.20.11), DR-SRV (10.11.20.10)
    constexpr uint32_t kHqSrv1 = 0x0a0a140a; // 10.10.20.10
    constexpr uint32_t kHqSrv2 = 0x0a0a140b; // 10.10.20.11
    constexpr uint32_t kDrSrv  = 0x0a0b140a; // 10.11.20.10

    bool matchCleanPosCold = (dstIp == kHqSrv1 || dstIp == kHqSrv2 || dstIp == kDrSrv ||
                              srcIp == kHqSrv1 || srcIp == kHqSrv2 || srcIp == kDrSrv);

    if (matchCleanPosCold)
    {
        return 1; // Band 1: CM-POS-COLD
    }

    if (m_buggyAcl)
    {
        // Loi ACL cu trong EDGE1.txt / BR1-R1.txt: permit ip 10.100.0.0 0.0.255.255 any
        // Lam Camera (10.100.2.x) va Guest (10.100.1.x) lot nham vao Band 1!
        constexpr uint32_t kBranchSupernet = 0x0a640000; // 10.100.0.0/16
        if ((srcIp & 0xffff0000U) == kBranchSupernet)
        {
            return 1;
        }
    }

    // Band 2: class-default (Camera VLAN 70, Guest VLAN 60, Office VLAN 40)
    return 2;
}

} // namespace ns3

namespace
{

// -----------------------------------------------------------------------------
// Cau hinh tham so & Bo thu thap thong ke SojournTime / FlowMonitor
// -----------------------------------------------------------------------------
struct SimConfig
{
    std::string scheme = "All";       // All | DropTail | PfifoFast | CiscoBuggy | CiscoFixed | PrioRed | FqCoDel | Cobalt
    std::string wanRate = "20Mbps";
    double wanRateMbps = 20.0;
    std::string wanDelay = "12ms";
    uint32_t loadPct = 120;           // 70, 90, 100, 120
    uint32_t targetMs = 5;            // 2, 5, 10
    uint32_t intervalMs = 100;        // 50, 100
    uint32_t voipPct = 20;            // 15, 20, 25
    uint32_t voipCalls = 12;          // 12 (standard) or 38 (peak VoIP stress)
    double simTime = 15.0;            // Simulation seconds
    double warmupTime = 2.0;          // Statistics start after warmup
    uint32_t runSeed = 1;
    std::string outDir = "results";
};

struct SojournCollector
{
    std::vector<double> samplesMs;
    double warmupSec = 2.0;

    void OnSojourn(Time sojourn)
    {
        if (Simulator::Now().GetSeconds() >= warmupSec)
        {
            samplesMs.push_back(sojourn.GetSeconds() * 1000.0);
        }
    }
};

double
Quantile(std::vector<double> values, double q)
{
    if (values.empty())
    {
        return 0.0;
    }
    std::sort(values.begin(), values.end());
    double idx = q * static_cast<double>(values.size() - 1);
    size_t lo = static_cast<size_t>(std::floor(idx));
    size_t hi = static_cast<size_t>(std::ceil(idx));
    double frac = idx - static_cast<double>(lo);
    return values[lo] * (1.0 - frac) + values[hi] * frac;
}

double
HistogramQuantileMs(const Histogram& hist, double q)
{
    uint64_t total = 0;
    for (uint32_t i = 0; i < hist.GetNBins(); ++i)
    {
        total += hist.GetBinCount(i);
    }
    if (total == 0)
    {
        return 0.0;
    }
    uint64_t target = static_cast<uint64_t>(std::ceil(q * static_cast<double>(total)));
    uint64_t cum = 0;
    for (uint32_t i = 0; i < hist.GetNBins(); ++i)
    {
        cum += hist.GetBinCount(i);
        if (cum >= target)
        {
            return 0.5 * (hist.GetBinStart(i) + hist.GetBinEnd(i)) * 1000.0;
        }
    }
    return hist.GetBinEnd(hist.GetNBins() - 1) * 1000.0;
}

struct ScenarioMetrics
{
    std::string experiment;
    std::string scheme;
    uint32_t loadPct = 120;
    uint32_t targetMs = 5;
    uint32_t voipPct = 20;
    uint32_t voipCalls = 12;

    double voipDelayMeanMs = 0.0;
    double voipDelayP99Ms = 0.0;
    double voipJitterMs = 0.0;
    double voipLossPct = 0.0;
    bool voipG114Pass = false;

    double posDelayMeanMs = 0.0;
    double posDelayP95Ms = 0.0;
    double posDelayP99Ms = 0.0;
    double posLossPct = 0.0;
    double posGoodputMbps = 0.0;

    double band1SojournP50Ms = 0.0;
    double band1SojournP95Ms = 0.0;
    double band1SojournP99Ms = 0.0;
    double band2SojournP95Ms = 0.0;
    double band2SojournP99Ms = 0.0;

    double bgGoodputMbps = 0.0;
    double totalGoodputMbps = 0.0;
    uint64_t qdiscTotalDrops = 0;
};

void
AssignP2pAddress(Ptr<NetDevice> devA,
                 Ipv4Address addrA,
                 Ptr<NetDevice> devB,
                 Ipv4Address addrB,
                 Ipv4Mask mask)
{
    auto addAddr = [&](Ptr<NetDevice> dev, Ipv4Address addr) {
        Ptr<Ipv4> ip = dev->GetNode()->GetObject<Ipv4>();
        int32_t idx = ip->GetInterfaceForDevice(dev);
        if (idx < 0)
        {
            idx = ip->AddInterface(dev);
        }
        ip->AddAddress(idx, Ipv4InterfaceAddress(addr, mask));
        ip->SetMetric(idx, 1);
        ip->SetUp(idx);
    };
    addAddr(devA, addrA);
    addAddr(devB, addrB);
}

Ptr<QueueDisc>
GetChildBandQueueDisc(Ptr<QueueDisc> root, bool hasOuterShaper, uint32_t bandIdx)
{
    if (!root)
    {
        return nullptr;
    }
    Ptr<QueueDisc> prio = root;
    if (hasOuterShaper)
    {
        if (root->GetNQueueDiscClasses() == 0)
        {
            return nullptr;
        }
        prio = root->GetQueueDiscClass(0)->GetQueueDisc();
    }
    if (!prio || bandIdx >= prio->GetNQueueDiscClasses())
    {
        return nullptr;
    }
    return prio->GetQueueDiscClass(bandIdx)->GetQueueDisc();
}

ScenarioMetrics
RunSingleExperiment(const SimConfig& cfg, const std::string& expName)
{
    RngSeedManager::SetSeed(2026);
    RngSeedManager::SetRun(cfg.runSeed);

    Config::SetDefault("ns3::TcpL4Protocol::SocketType", TypeIdValue(TcpCubic::GetTypeId()));
    Config::SetDefault("ns3::TcpSocket::SegmentSize", UintegerValue(1360));
    Config::SetDefault("ns3::TcpSocket::SndBufSize", UintegerValue(1024 * 1024));
    Config::SetDefault("ns3::TcpSocket::RcvBufSize", UintegerValue(1024 * 1024));
    Config::SetDefault("ns3::TcpSocket::DelAckCount", UintegerValue(2));

    // Cac nut tuong ung voi quy hoach IP du an v2
    Ptr<Node> brVoip = CreateObject<Node>();
    Ptr<Node> brPos = CreateObject<Node>();
    Ptr<Node> brCold = CreateObject<Node>();
    Ptr<Node> brErp = CreateObject<Node>();
    Ptr<Node> brCam = CreateObject<Node>();
    Ptr<Node> brGuest = CreateObject<Node>();

    Ptr<Node> brGw = CreateObject<Node>();
    Ptr<Node> ispA = CreateObject<Node>();
    Ptr<Node> edge1 = CreateObject<Node>();
    Ptr<Node> core1 = CreateObject<Node>();

    Ptr<Node> hqSrv = CreateObject<Node>();     // 10.10.20.10 (HQ-SRV1) & 10.10.20.11 (HQ-SRV2)
    Ptr<Node> hqPbx = CreateObject<Node>();     // 10.10.50.10 (VoIP Sink)
    Ptr<Node> hqNvr = CreateObject<Node>();     // 10.10.70.10 (Camera NVR Sink)
    Ptr<Node> inetSrv = CreateObject<Node>();   // 8.8.8.8 (Guest DIA Sink)

    NodeContainer allNodes;
    allNodes.Add(brVoip);
    allNodes.Add(brPos);
    allNodes.Add(brCold);
    allNodes.Add(brErp);
    allNodes.Add(brCam);
    allNodes.Add(brGuest);
    allNodes.Add(brGw);
    allNodes.Add(ispA);
    allNodes.Add(edge1);
    allNodes.Add(core1);
    allNodes.Add(hqSrv);
    allNodes.Add(hqPbx);
    allNodes.Add(hqNvr);
    allNodes.Add(inetSrv);

    InternetStackHelper internet;
    internet.Install(allNodes);

    PointToPointHelper lanLink;
    lanLink.SetDeviceAttribute("DataRate", StringValue("1Gbps"));
    lanLink.SetDeviceAttribute("Mtu", UintegerValue(1500));
    lanLink.SetChannelAttribute("Delay", StringValue("1ms"));

    uint64_t wanBps = static_cast<uint64_t>(cfg.wanRateMbps * 1e6);
    uint64_t shaperBps = static_cast<uint64_t>(cfg.wanRateMbps * 0.99 * 1e6); // 19.8 Mbps giu backpressure trong Router
    uint64_t voipPolicerBps = (wanBps * cfg.voipPct) / 100ULL;

    std::ostringstream shaperRateStr, voipRateStr, targetStr, intervalStr;
    shaperRateStr << shaperBps << "bps";
    voipRateStr << voipPolicerBps << "bps";
    targetStr << cfg.targetMs << "ms";
    intervalStr << cfg.intervalMs << "ms";

    bool isShapedScheme = (cfg.scheme == "CiscoFixed" || cfg.scheme == "PrioRed" ||
                           cfg.scheme == "FqCoDel" || cfg.scheme == "Cobalt");

    PointToPointHelper wanLink;
    wanLink.SetDeviceAttribute("DataRate", StringValue(isShapedScheme ? shaperRateStr.str() : cfg.wanRate));
    wanLink.SetDeviceAttribute("Mtu", UintegerValue(1400));
    wanLink.SetChannelAttribute("Delay", StringValue(cfg.wanDelay));
    if (cfg.scheme != "CiscoBuggy")
    {
        // Giu TxQueue = 1p de 100% backpressure nam trong QueueDisc (tuong duong Linux BQL + Router Shaper)
        wanLink.SetQueue("ns3::DropTailQueue", "MaxSize", StringValue("1p"));
    }

    PointToPointHelper coreLink;
    coreLink.SetDeviceAttribute("DataRate", StringValue("1Gbps"));
    coreLink.SetDeviceAttribute("Mtu", UintegerValue(1500));
    coreLink.SetChannelAttribute("Delay", StringValue("1ms"));

    NetDeviceContainer dVoip = lanLink.Install(brVoip, brGw);
    NetDeviceContainer dPos = lanLink.Install(brPos, brGw);
    NetDeviceContainer dCold = lanLink.Install(brCold, brGw);
    NetDeviceContainer dErp = lanLink.Install(brErp, brGw);
    NetDeviceContainer dCam = lanLink.Install(brCam, brGw);
    NetDeviceContainer dGuest = lanLink.Install(brGuest, brGw);

    NetDeviceContainer dWan = wanLink.Install(brGw, ispA); // Nut co chai 20 Mbps (19.8 Mbps shaped), 12 ms
    NetDeviceContainer dIspEdge = coreLink.Install(ispA, edge1);
    NetDeviceContainer dIspInet = coreLink.Install(ispA, inetSrv);
    NetDeviceContainer dEdgeCore = coreLink.Install(edge1, core1);
    NetDeviceContainer dCoreSrv = coreLink.Install(core1, hqSrv);
    NetDeviceContainer dCorePbx = coreLink.Install(core1, hqPbx);
    NetDeviceContainer dCoreNvr = coreLink.Install(core1, hqNvr);

    // Cai dat TrafficControlHelper tren cong WAN BR-GW -> ISP-A truoc khi gan IP
    NetDeviceContainer wanTxDev;
    wanTxDev.Add(dWan.Get(0));

    TrafficControlHelper tch;
    bool hasOuterShaper = false;
    bool isClassfulPrio = false;

    auto attachPrioChildren = [&](uint16_t prioHandle, const std::string& bandApmType, bool buggyAcl) {
        tch.AddPacketFilter(prioHandle,
                            "ns3::PharmaQosPacketFilter",
                            "BuggyAcl",
                            BooleanValue(buggyAcl));
        auto bands = tch.AddQueueDiscClasses(prioHandle, 3, "ns3::QueueDiscClass");

        // Band 0: Policed LLQ VoIP (TBF % WAN) + bat buoc 1 QueueDiscClass con cho TbfQueueDisc::CheckConfig()
        uint16_t voipTbfHandle = tch.AddChildQueueDisc(prioHandle,
                                                       bands[0],
                                                       "ns3::TbfQueueDisc",
                                                       "Rate",
                                                       DataRateValue(DataRate(voipRateStr.str())),
                                                       "Burst",
                                                       UintegerValue(16000),
                                                       "Mtu",
                                                       UintegerValue(1500),
                                                       "MaxSize",
                                                       QueueSizeValue(QueueSize("40p")));
        auto voipTbfCls = tch.AddQueueDiscClasses(voipTbfHandle, 1, "ns3::QueueDiscClass");
        tch.AddChildQueueDisc(voipTbfHandle,
                              voipTbfCls[0],
                              "ns3::FifoQueueDisc",
                              "MaxSize",
                              QueueSizeValue(QueueSize("40p")));

        // Band 1 (CM-POS-COLD) & Band 2 (class-default)
        for (uint32_t b : {1U, 2U})
        {
            if (bandApmType == "Fifo")
            {
                tch.AddChildQueueDisc(prioHandle,
                                      bands[b],
                                      "ns3::FifoQueueDisc",
                                      "MaxSize",
                                      QueueSizeValue(QueueSize("150p")));
            }
            else if (bandApmType == "Red")
            {
                // BDP ~ 20 Mbps * 28 ms = 70 KB ~ 50 packets; MinTh=15p, MaxTh=45p
                Config::SetDefaultFailSafe("ns3::RedQueueDisc::QW", DoubleValue(0.002));
                Config::SetDefaultFailSafe("ns3::RedQueueDisc::MeanPktSize", UintegerValue(1200));
                Config::SetDefaultFailSafe("ns3::RedQueueDisc::Gentle", BooleanValue(true));
                Config::SetDefaultFailSafe("ns3::RedQueueDisc::LinkBandwidth", StringValue(cfg.wanRate));
                Config::SetDefaultFailSafe("ns3::RedQueueDisc::LinkDelay", StringValue(cfg.wanDelay));
                tch.AddChildQueueDisc(prioHandle,
                                      bands[b],
                                      "ns3::RedQueueDisc",
                                      "MaxSize",
                                      QueueSizeValue(QueueSize("150p")),
                                      "MinTh",
                                      DoubleValue(15.0),
                                      "MaxTh",
                                      DoubleValue(45.0),
                                      "LInterm",
                                      DoubleValue(10.0));
            }
            else if (bandApmType == "FqCoDel")
            {
                // Bat buoc truyen Quantum tuong minh (1514 B) khi FqCoDelQueueDisc la con cua PrioQueueDisc
                // de tranh loi CheckConfig() m_quantum == 0 tren ns-3.42+ / ns-3.49
                tch.AddChildQueueDisc(prioHandle,
                                      bands[b],
                                      "ns3::FqCoDelQueueDisc",
                                      "Target",
                                      StringValue(targetStr.str()),
                                      "Interval",
                                      StringValue(intervalStr.str()),
                                      "Flows",
                                      UintegerValue(1024),
                                      "Quantum",
                                      UintegerValue(1514),
                                      "MaxSize",
                                      QueueSizeValue(QueueSize("1024p")),
                                      "UseEcn",
                                      BooleanValue(false));
            }
            else if (bandApmType == "Cobalt")
            {
                Config::SetDefaultFailSafe("ns3::CobaltQueueDisc::Increment", DoubleValue(1.0 / 256.0));
                Config::SetDefaultFailSafe("ns3::CobaltQueueDisc::Decrement", DoubleValue(1.0 / 4096.0));
                tch.AddChildQueueDisc(prioHandle,
                                      bands[b],
                                      "ns3::CobaltQueueDisc",
                                      "Target",
                                      StringValue(targetStr.str()),
                                      "Interval",
                                      StringValue(intervalStr.str()),
                                      "MaxSize",
                                      QueueSizeValue(QueueSize("200p")),
                                      "UseEcn",
                                      BooleanValue(false));
            }
        }
    };

    if (cfg.scheme == "DropTail")
    {
        tch.SetRootQueueDisc("ns3::FifoQueueDisc",
                             "MaxSize",
                             QueueSizeValue(QueueSize("400p")));
    }
    else if (cfg.scheme == "PfifoFast")
    {
        tch.SetRootQueueDisc("ns3::PfifoFastQueueDisc",
                             "MaxSize",
                             QueueSizeValue(QueueSize("400p")));
    }
    else if (cfg.scheme == "CiscoBuggy")
    {
        isClassfulPrio = true;
        uint16_t prioHandle = tch.SetRootQueueDisc(
            "ns3::PrioQueueDisc",
            "Priomap",
            StringValue("2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2"));
        attachPrioChildren(prioHandle, "Fifo", true);
    }
    else
    {
        // Cac phuong an co Shaper 99% WAN (19.8 Mbps + TxQueue=1p tren wanLink) -> Root PrioQueueDisc
        // Khong long TbfQueueDisc ngoai PrioQueueDisc + TbfQueueDisc Band 0 de tranh starvation/mat goi VoIP tren ns-3
        hasOuterShaper = false;
        isClassfulPrio = true;
        uint16_t prioHandle = tch.SetRootQueueDisc(
            "ns3::PrioQueueDisc",
            "Priomap",
            StringValue("2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2"));

        std::string bandType = "FqCoDel";
        if (cfg.scheme == "CiscoFixed")
        {
            bandType = "Fifo";
        }
        else if (cfg.scheme == "PrioRed")
        {
            bandType = "Red";
        }
        else if (cfg.scheme == "Cobalt")
        {
            bandType = "Cobalt";
        }
        attachPrioChildren(prioHandle, bandType, false);
    }

    QueueDiscContainer wanQueues = tch.Install(wanTxDev);
    Ptr<QueueDisc> rootQd = wanQueues.Get(0);

    // Gan dia chi IPv4 theo dung ke hoach IP v2 (khong kich hoat TrafficControlHelper::Default tren BR-GW)
    AssignP2pAddress(dVoip.Get(0), Ipv4Address("10.100.1.75"), dVoip.Get(1), Ipv4Address("10.100.1.65"), Ipv4Mask("255.255.255.192"));
    AssignP2pAddress(dPos.Get(0), Ipv4Address("10.100.0.10"), dPos.Get(1), Ipv4Address("10.100.0.1"), Ipv4Mask("255.255.255.240"));
    AssignP2pAddress(dCold.Get(0), Ipv4Address("10.100.0.140"), dCold.Get(1), Ipv4Address("10.100.0.129"), Ipv4Mask("255.255.255.224"));
    AssignP2pAddress(dErp.Get(0), Ipv4Address("10.100.0.20"), dErp.Get(1), Ipv4Address("10.100.0.17"), Ipv4Mask("255.255.255.240"));
    AssignP2pAddress(dCam.Get(0), Ipv4Address("10.100.2.15"), dCam.Get(1), Ipv4Address("10.100.2.1"), Ipv4Mask("255.255.255.192"));
    AssignP2pAddress(dGuest.Get(0), Ipv4Address("10.100.1.140"), dGuest.Get(1), Ipv4Address("10.100.1.129"), Ipv4Mask("255.255.255.128"));

    AssignP2pAddress(dWan.Get(0), Ipv4Address("203.0.113.6"), dWan.Get(1), Ipv4Address("203.0.113.5"), Ipv4Mask("255.255.255.252"));
    AssignP2pAddress(dIspEdge.Get(0), Ipv4Address("203.0.113.1"), dIspEdge.Get(1), Ipv4Address("203.0.113.2"), Ipv4Mask("255.255.255.252"));
    AssignP2pAddress(dIspInet.Get(0), Ipv4Address("8.8.8.1"), dIspInet.Get(1), Ipv4Address("8.8.8.8"), Ipv4Mask("255.255.255.0"));
    AssignP2pAddress(dEdgeCore.Get(0), Ipv4Address("10.254.0.1"), dEdgeCore.Get(1), Ipv4Address("10.254.0.2"), Ipv4Mask("255.255.255.252"));
    AssignP2pAddress(dCoreSrv.Get(0), Ipv4Address("10.10.20.9"), dCoreSrv.Get(1), Ipv4Address("10.10.20.10"), Ipv4Mask("255.255.255.248"));
    AssignP2pAddress(dCorePbx.Get(0), Ipv4Address("10.10.50.9"), dCorePbx.Get(1), Ipv4Address("10.10.50.10"), Ipv4Mask("255.255.255.252"));
    AssignP2pAddress(dCoreNvr.Get(0), Ipv4Address("10.10.70.9"), dCoreNvr.Get(1), Ipv4Address("10.10.70.10"), Ipv4Mask("255.255.255.252"));

    // Them IP phu 10.10.20.11 (HQ-SRV2 - Cold Monitoring) tren nut hqSrv trong /29
    {
        Ptr<Ipv4> srvIp = hqSrv->GetObject<Ipv4>();
        int32_t srvIf = srvIp->GetInterfaceForDevice(dCoreSrv.Get(1));
        srvIp->AddAddress(srvIf, Ipv4InterfaceAddress(Ipv4Address("10.10.20.11"), Ipv4Mask("255.255.255.248")));
    }

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();

    // Ket noi trace SojournTime cho Root (DropTail/PfifoFast) va tung Band (PrioQueueDisc)
    SojournCollector rootSojourn{ {}, cfg.warmupTime };
    SojournCollector band1Sojourn{ {}, cfg.warmupTime };
    SojournCollector band2Sojourn{ {}, cfg.warmupTime };

    if (!isClassfulPrio)
    {
        rootQd->TraceConnectWithoutContext("SojournTime",
                                           MakeCallback(&SojournCollector::OnSojourn, &rootSojourn));
    }
    else
    {
        Ptr<QueueDisc> b1 = GetChildBandQueueDisc(rootQd, hasOuterShaper, 1);
        Ptr<QueueDisc> b2 = GetChildBandQueueDisc(rootQd, hasOuterShaper, 2);
        if (b1)
        {
            b1->TraceConnectWithoutContext("SojournTime",
                                           MakeCallback(&SojournCollector::OnSojourn, &band1Sojourn));
        }
        if (b2)
        {
            b2->TraceConnectWithoutContext("SojournTime",
                                           MakeCallback(&SojournCollector::OnSojourn, &band2Sojourn));
        }
    }

    // -------------------------------------------------------------------------
    // Ung dung Sinh luu luong Hon hop (VoIP + POS/COLD + ERP Sync + Camera + Guest)
    // -------------------------------------------------------------------------
    const uint16_t kVoipBasePort = 5060;
    const uint16_t kPosPort = 8080;
    const uint16_t kColdPort = 8443;
    const uint16_t kErpPort = 9000;
    const uint16_t kCamBasePort = 5540;
    const uint16_t kGuestBasePort = 4430;

    // 1. VoIP G.711 (VLAN 50, DSCP EF 0xb8): 200B payload moi 20ms (~80 kbps UDP payload, ~91.2 kbps IP)
    for (uint32_t c = 0; c < cfg.voipCalls; ++c)
    {
        uint16_t port = static_cast<uint16_t>(kVoipBasePort + c);
        PacketSinkHelper sink("ns3::UdpSocketFactory", InetSocketAddress(Ipv4Address::GetAny(), port));
        ApplicationContainer sinkApp = sink.Install(hqPbx);
        sinkApp.Start(Seconds(0.0));
        sinkApp.Stop(Seconds(cfg.simTime));

        InetSocketAddress dst(Ipv4Address("10.10.50.10"), port);
        dst.SetTos(0xb8); // DSCP EF
        OnOffHelper voip("ns3::UdpSocketFactory", dst);
        voip.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=10.0]"));
        voip.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0.0]"));
        voip.SetAttribute("PacketSize", UintegerValue(200));
        voip.SetAttribute("DataRate", DataRateValue(DataRate("80kbps")));
        ApplicationContainer srcApp = voip.Install(brVoip);
        srcApp.Start(Seconds(0.2 + 0.01 * static_cast<double>(c)));
        srcApp.Stop(Seconds(cfg.simTime));
    }

    // 2. POS Checkout (VLAN 10 -> HQ-SRV1 10.10.20.10, DSCP AF21 0x48): giao dich nho nhay cam tre
    {
        PacketSinkHelper sink("ns3::TcpSocketFactory", InetSocketAddress(Ipv4Address::GetAny(), kPosPort));
        ApplicationContainer sinkApp = sink.Install(hqSrv);
        sinkApp.Start(Seconds(0.0));
        sinkApp.Stop(Seconds(cfg.simTime));

        InetSocketAddress dst(Ipv4Address("10.10.20.10"), kPosPort);
        dst.SetTos(0x48);
        OnOffHelper pos("ns3::TcpSocketFactory", dst);
        pos.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=0.05]"));
        pos.SetAttribute("OffTime", StringValue("ns3::ExponentialRandomVariable[Mean=0.05]"));
        pos.SetAttribute("PacketSize", UintegerValue(450));
        pos.SetAttribute("DataRate", DataRateValue(DataRate("800kbps")));
        ApplicationContainer srcApp = pos.Install(brPos);
        srcApp.Start(Seconds(0.3));
        srcApp.Stop(Seconds(cfg.simTime));
    }

    // 3. GSP Cold-Storage Monitoring (VLAN 31 -> HQ-SRV2 10.10.20.11, DSCP AF21 0x48)
    {
        PacketSinkHelper sink("ns3::TcpSocketFactory", InetSocketAddress(Ipv4Address::GetAny(), kColdPort));
        ApplicationContainer sinkApp = sink.Install(hqSrv);
        sinkApp.Start(Seconds(0.0));
        sinkApp.Stop(Seconds(cfg.simTime));

        InetSocketAddress dst(Ipv4Address("10.10.20.11"), kColdPort);
        dst.SetTos(0x48);
        OnOffHelper cold("ns3::TcpSocketFactory", dst);
        cold.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=0.04]"));
        cold.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0.06]"));
        cold.SetAttribute("PacketSize", UintegerValue(256));
        cold.SetAttribute("DataRate", DataRateValue(DataRate("300kbps")));
        ApplicationContainer srcApp = cold.Install(brCold);
        srcApp.Start(Seconds(0.35));
        srcApp.Stop(Seconds(cfg.simTime));
    }

    // 4. ERP Inventory Batch Sync (2 luong TCP CUBIC lon vao 10.10.20.10, dung chung CM-POS-COLD)
    for (uint32_t e = 0; e < 2; ++e)
    {
        uint16_t port = static_cast<uint16_t>(kErpPort + e);
        PacketSinkHelper sink("ns3::TcpSocketFactory", InetSocketAddress(Ipv4Address::GetAny(), port));
        ApplicationContainer sinkApp = sink.Install(hqSrv);
        sinkApp.Start(Seconds(0.0));
        sinkApp.Stop(Seconds(cfg.simTime));

        InetSocketAddress dst(Ipv4Address("10.10.20.10"), port);
        dst.SetTos(0x48);
        if (cfg.loadPct >= 100)
        {
            BulkSendHelper erp("ns3::TcpSocketFactory", dst);
            erp.SetAttribute("MaxBytes", UintegerValue(0));
            erp.SetAttribute("SendSize", UintegerValue(1360));
            ApplicationContainer srcApp = erp.Install(brErp);
            srcApp.Start(Seconds(0.5 + 0.05 * static_cast<double>(e)));
            srcApp.Stop(Seconds(cfg.simTime));
        }
        else
        {
            OnOffHelper erp("ns3::TcpSocketFactory", dst);
            erp.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=2.0]"));
            erp.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0.5]"));
            erp.SetAttribute("PacketSize", UintegerValue(1360));
            erp.SetAttribute("DataRate", DataRateValue(DataRate("2Mbps")));
            ApplicationContainer srcApp = erp.Install(brErp);
            srcApp.Start(Seconds(0.5 + 0.05 * static_cast<double>(e)));
            srcApp.Stop(Seconds(cfg.simTime));
        }
    }

    // 5. Camera IP TCP + Guest Wi-Fi TCP tai nen dieu chinh theo loadPct (70%, 90%, 100%, 120% WAN)
    double totalTargetMbps = cfg.wanRateMbps * (static_cast<double>(cfg.loadPct) / 100.0);
    double voipActualMbps = static_cast<double>(cfg.voipCalls) * 0.0912;
    double fgMeanMbps = voipActualMbps + 0.4 + 0.12 + 3.5;
    double bgTargetMbps = std::max(2.0, totalTargetMbps - fgMeanMbps);
    double camMbps = bgTargetMbps * 0.55;
    double guestMbps = bgTargetMbps * 0.45;

    // 2 luong Camera IP H.264/RTSP over TCP (VLAN 70 -> 10.10.70.10, DSCP BE 0x00)
    for (uint32_t i = 0; i < 2; ++i)
    {
        uint16_t port = static_cast<uint16_t>(kCamBasePort + i);
        PacketSinkHelper sink("ns3::TcpSocketFactory", InetSocketAddress(Ipv4Address::GetAny(), port));
        ApplicationContainer sinkApp = sink.Install(hqNvr);
        sinkApp.Start(Seconds(0.0));
        sinkApp.Stop(Seconds(cfg.simTime));

        InetSocketAddress dst(Ipv4Address("10.10.70.10"), port);
        dst.SetTos(0x00);
        if (cfg.loadPct >= 100)
        {
            BulkSendHelper cam("ns3::TcpSocketFactory", dst);
            cam.SetAttribute("MaxBytes", UintegerValue(0));
            cam.SetAttribute("SendSize", UintegerValue(1360));
            ApplicationContainer srcApp = cam.Install(brCam);
            srcApp.Start(Seconds(0.5 + 0.05 * static_cast<double>(i)));
            srcApp.Stop(Seconds(cfg.simTime));
        }
        else
        {
            std::ostringstream rateStr;
            rateStr << std::fixed << std::setprecision(2) << (camMbps * 0.5) << "Mbps";
            OnOffHelper cam("ns3::TcpSocketFactory", dst);
            cam.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=5.0]"));
            cam.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0.0]"));
            cam.SetAttribute("PacketSize", UintegerValue(1360));
            cam.SetAttribute("DataRate", DataRateValue(DataRate(rateStr.str())));
            ApplicationContainer srcApp = cam.Install(brCam);
            srcApp.Start(Seconds(0.5 + 0.05 * static_cast<double>(i)));
            srcApp.Stop(Seconds(cfg.simTime));
        }
    }

    // 3 luong Guest Wi-Fi TCP (VLAN 60 -> 8.8.8.8, DSCP BE 0x00)
    for (uint32_t i = 0; i < 3; ++i)
    {
        uint16_t port = static_cast<uint16_t>(kGuestBasePort + i);
        PacketSinkHelper sink("ns3::TcpSocketFactory", InetSocketAddress(Ipv4Address::GetAny(), port));
        ApplicationContainer sinkApp = sink.Install(inetSrv);
        sinkApp.Start(Seconds(0.0));
        sinkApp.Stop(Seconds(cfg.simTime));

        InetSocketAddress dst(Ipv4Address("8.8.8.8"), port);
        dst.SetTos(0x00);
        if (cfg.loadPct >= 100)
        {
            BulkSendHelper guest("ns3::TcpSocketFactory", dst);
            guest.SetAttribute("MaxBytes", UintegerValue(0));
            guest.SetAttribute("SendSize", UintegerValue(1360));
            ApplicationContainer srcApp = guest.Install(brGuest);
            srcApp.Start(Seconds(0.6 + 0.1 * static_cast<double>(i)));
            srcApp.Stop(Seconds(cfg.simTime));
        }
        else
        {
            std::ostringstream rateStr;
            rateStr << std::fixed << std::setprecision(2) << (guestMbps / 3.0) << "Mbps";
            OnOffHelper guest("ns3::TcpSocketFactory", dst);
            guest.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=5.0]"));
            guest.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0.0]"));
            guest.SetAttribute("PacketSize", UintegerValue(1360));
            guest.SetAttribute("DataRate", DataRateValue(DataRate(rateStr.str())));
            ApplicationContainer srcApp = guest.Install(brGuest);
            srcApp.Start(Seconds(0.6 + 0.1 * static_cast<double>(i)));
            srcApp.Stop(Seconds(cfg.simTime));
        }
    }

    FlowMonitorHelper flowMonHelper;
    Ptr<FlowMonitor> flowMon = flowMonHelper.InstallAll();

    Simulator::Stop(Seconds(cfg.simTime));
    Simulator::Run();

    flowMon->CheckForLostPackets();
    Ptr<Ipv4FlowClassifier> classifier = DynamicCast<Ipv4FlowClassifier>(flowMonHelper.GetClassifier());
    const FlowMonitor::FlowStatsContainer& stats = flowMon->GetFlowStats();

    ScenarioMetrics res;
    res.experiment = expName;
    res.scheme = cfg.scheme;
    res.loadPct = cfg.loadPct;
    res.targetMs = cfg.targetMs;
    res.voipPct = cfg.voipPct;
    res.voipCalls = cfg.voipCalls;

    double voipDelaySum = 0.0;
    double voipJitterSum = 0.0;
    uint64_t voipTx = 0;
    uint64_t voipRx = 0;
    double voipMaxP99 = 0.0;

    double posDelaySum = 0.0;
    double posMaxP95 = 0.0;
    double posMaxP99 = 0.0;
    uint64_t posTx = 0;
    uint64_t posRx = 0;
    uint64_t posRxBytes = 0;

    uint64_t bgRxBytes = 0;
    uint64_t totalRxBytes = 0;

    for (const auto& [flowId, st] : stats)
    {
        Ipv4FlowClassifier::FiveTuple t = classifier->FindFlow(flowId);
        // Chi thong ke chieu di (Forward direction BR -> HQ/Internet)
        if (t.destinationAddress == Ipv4Address("10.10.50.10"))
        {
            voipDelaySum += st.delaySum.GetSeconds() * 1000.0;
            voipJitterSum += st.jitterSum.GetSeconds() * 1000.0;
            voipTx += st.txPackets;
            voipRx += st.rxPackets;
            voipMaxP99 = std::max(voipMaxP99, HistogramQuantileMs(st.delayHistogram, 0.99));
            totalRxBytes += st.rxBytes;
        }
        else if (t.destinationAddress == Ipv4Address("10.10.20.10") ||
                 t.destinationAddress == Ipv4Address("10.10.20.11"))
        {
            // Phan biet giao dich nho POS/COLD (ports 8080/8443) voi ERP Sync (port 9000)
            if (t.destinationPort == kPosPort || t.destinationPort == kColdPort)
            {
                posDelaySum += st.delaySum.GetSeconds() * 1000.0;
                posTx += st.txPackets;
                posRx += st.rxPackets;
                posRxBytes += st.rxBytes;
                posMaxP95 = std::max(posMaxP95, HistogramQuantileMs(st.delayHistogram, 0.95));
                posMaxP99 = std::max(posMaxP99, HistogramQuantileMs(st.delayHistogram, 0.99));
            }
            totalRxBytes += st.rxBytes;
        }
        else if (t.destinationAddress == Ipv4Address("10.10.70.10") ||
                 t.destinationAddress == Ipv4Address("8.8.8.8"))
        {
            bgRxBytes += st.rxBytes;
            totalRxBytes += st.rxBytes;
        }
    }

    double activeDur = std::max(1.0, cfg.simTime - 0.5);
    res.voipDelayMeanMs = (voipRx > 0) ? (voipDelaySum / static_cast<double>(voipRx)) : 0.0;
    res.voipDelayP99Ms = voipMaxP99;
    res.voipJitterMs = (voipRx > cfg.voipCalls)
                           ? (voipJitterSum / static_cast<double>(voipRx - cfg.voipCalls))
                           : 0.0;
    res.voipLossPct = (voipTx > 0)
                          ? (100.0 * static_cast<double>(voipTx - voipRx) / static_cast<double>(voipTx))
                          : 0.0;
    res.voipG114Pass =
        (res.voipDelayMeanMs <= 150.0 && res.voipJitterMs <= 30.0 && res.voipLossPct < 1.0);

    res.posDelayMeanMs = (posRx > 0) ? (posDelaySum / static_cast<double>(posRx)) : 0.0;
    res.posDelayP95Ms = posMaxP95;
    res.posDelayP99Ms = posMaxP99;
    res.posLossPct = (posTx > 0)
                         ? (100.0 * static_cast<double>(posTx - posRx) / static_cast<double>(posTx))
                         : 0.0;
    res.posGoodputMbps = (static_cast<double>(posRxBytes) * 8.0) / (activeDur * 1e6);

    if (!isClassfulPrio)
    {
        res.band1SojournP50Ms = Quantile(rootSojourn.samplesMs, 0.50);
        res.band1SojournP95Ms = Quantile(rootSojourn.samplesMs, 0.95);
        res.band1SojournP99Ms = Quantile(rootSojourn.samplesMs, 0.99);
        res.band2SojournP95Ms = res.band1SojournP95Ms;
        res.band2SojournP99Ms = res.band1SojournP99Ms;
    }
    else
    {
        res.band1SojournP50Ms = Quantile(band1Sojourn.samplesMs, 0.50);
        res.band1SojournP95Ms = Quantile(band1Sojourn.samplesMs, 0.95);
        res.band1SojournP99Ms = Quantile(band1Sojourn.samplesMs, 0.99);
        res.band2SojournP95Ms = Quantile(band2Sojourn.samplesMs, 0.95);
        res.band2SojournP99Ms = Quantile(band2Sojourn.samplesMs, 0.99);
    }

    res.bgGoodputMbps = (static_cast<double>(bgRxBytes) * 8.0) / (activeDur * 1e6);
    res.totalGoodputMbps = (static_cast<double>(totalRxBytes) * 8.0) / (activeDur * 1e6);
    res.qdiscTotalDrops = rootQd->GetStats().nTotalDroppedPackets;

    Simulator::Destroy();
    return res;
}

} // namespace

int
main(int argc, char* argv[])
{
    SimConfig cfg;
    CommandLine cmd(__FILE__);
    cmd.AddValue("scheme", "All | DropTail | PfifoFast | CiscoBuggy | CiscoFixed | PrioRed | FqCoDel | Cobalt", cfg.scheme);
    cmd.AddValue("wanRate", "WAN bottleneck DataRate (e.g., 20Mbps)", cfg.wanRate);
    cmd.AddValue("wanRateMbps", "WAN bottleneck numeric Mbps", cfg.wanRateMbps);
    cmd.AddValue("wanDelay", "WAN propagation delay (e.g., 12ms)", cfg.wanDelay);
    cmd.AddValue("loadPct", "Total offered load percentage of WAN (70, 90, 100, 120)", cfg.loadPct);
    cmd.AddValue("targetMs", "CoDel/COBALT target queuing delay in ms (2, 5, 10)", cfg.targetMs);
    cmd.AddValue("intervalMs", "CoDel/COBALT interval in ms (50, 100)", cfg.intervalMs);
    cmd.AddValue("voipPct", "LLQ TBF policer share % of WAN (15, 20, 25)", cfg.voipPct);
    cmd.AddValue("voipCalls", "Concurrent G.711 VoIP calls", cfg.voipCalls);
    cmd.AddValue("simTime", "Simulation time in seconds", cfg.simTime);
    cmd.AddValue("outDir", "Output CSV directory", cfg.outDir);
    cmd.Parse(argc, argv);

    std::filesystem::create_directories(cfg.outDir);
    std::vector<ScenarioMetrics> results;

    if (cfg.scheme == "All")
    {
        uint32_t runIdx = 0;
        const uint32_t totalRuns = 35;
        // 1. Load Sweep (70%, 90%, 100%, 120%) across core schemes
        for (const char* s : {"DropTail", "CiscoBuggy", "CiscoFixed", "PrioRed", "FqCoDel", "Cobalt"})
        {
            for (uint32_t load : {70U, 90U, 100U, 120U})
            {
                ++runIdx;
                std::cout << "[Opt1-AQM " << runIdx << "/" << totalRuns << "] load_sweep scheme="
                          << s << " load=" << load << "%..." << std::endl;
                SimConfig c = cfg;
                c.scheme = s;
                c.loadPct = load;
                results.push_back(RunSingleExperiment(c, "load_sweep"));
            }
        }
        // 2. Target Sensitivity Sweep (2, 5, 10 ms) at 120% load
        for (const char* s : {"FqCoDel", "Cobalt"})
        {
            for (uint32_t t : {2U, 5U, 10U})
            {
                ++runIdx;
                std::cout << "[Opt1-AQM " << runIdx << "/" << totalRuns << "] target_sweep scheme="
                          << s << " target=" << t << "ms..." << std::endl;
                SimConfig c = cfg;
                c.scheme = s;
                c.loadPct = 120;
                c.targetMs = t;
                results.push_back(RunSingleExperiment(c, "target_sweep"));
            }
        }
        // 3. VoIP Policer Rate Sweep (15%, 20%, 25%) under 38-call peak (3.47 Mbps) & 50-call burst (4.56 Mbps)
        for (uint32_t vp : {15U, 20U, 25U})
        {
            ++runIdx;
            std::cout << "[Opt1-AQM " << runIdx << "/" << totalRuns << "] voip_rate_sweep voipPct="
                      << vp << "% calls=38..." << std::endl;
            SimConfig c = cfg;
            c.scheme = "FqCoDel";
            c.loadPct = 120;
            c.voipPct = vp;
            c.voipCalls = 38;
            results.push_back(RunSingleExperiment(c, "voip_rate_sweep"));
        }
        for (uint32_t vp : {20U, 25U})
        {
            ++runIdx;
            std::cout << "[Opt1-AQM " << runIdx << "/" << totalRuns << "] voip_burst_guard voipPct="
                      << vp << "% calls=50..." << std::endl;
            SimConfig c = cfg;
            c.scheme = "FqCoDel";
            c.loadPct = 120;
            c.voipPct = vp;
            c.voipCalls = 50;
            results.push_back(RunSingleExperiment(c, "voip_burst_guard"));
        }
    }
    else
    {
        results.push_back(RunSingleExperiment(cfg, "single"));
    }

    std::string csvPath = cfg.outDir + "/opt1_aqm_qos_comparison.csv";
    std::ofstream out(csvPath);
    out << "experiment,scheme,load_pct,target_ms,voip_pct,voip_calls,"
        << "voip_delay_mean_ms,voip_delay_p99_ms,voip_jitter_ms,voip_loss_pct,voip_g114_pass,"
        << "pos_delay_mean_ms,pos_delay_p95_ms,pos_delay_p99_ms,pos_loss_pct,pos_goodput_mbps,"
        << "band1_sojourn_p50_ms,band1_sojourn_p95_ms,band1_sojourn_p99_ms,"
        << "band2_sojourn_p95_ms,band2_sojourn_p99_ms,"
        << "bg_goodput_mbps,total_goodput_mbps,qdisc_total_drops\n";

    for (const auto& r : results)
    {
        out << r.experiment << "," << r.scheme << "," << r.loadPct << "," << r.targetMs << ","
            << r.voipPct << "," << r.voipCalls << ","
            << std::fixed << std::setprecision(3)
            << r.voipDelayMeanMs << "," << r.voipDelayP99Ms << "," << r.voipJitterMs << ","
            << r.voipLossPct << "," << (r.voipG114Pass ? "PASS" : "FAIL") << ","
            << r.posDelayMeanMs << "," << r.posDelayP95Ms << "," << r.posDelayP99Ms << ","
            << r.posLossPct << "," << r.posGoodputMbps << ","
            << r.band1SojournP50Ms << "," << r.band1SojournP95Ms << "," << r.band1SojournP99Ms << ","
            << r.band2SojournP95Ms << "," << r.band2SojournP99Ms << ","
            << r.bgGoodputMbps << "," << r.totalGoodputMbps << "," << r.qdiscTotalDrops << "\n";
    }
    out.close();

    std::cout << "Completed " << results.size() << " ns-3 scenario(s). Results saved to " << csvPath << std::endl;
    return 0;
}
