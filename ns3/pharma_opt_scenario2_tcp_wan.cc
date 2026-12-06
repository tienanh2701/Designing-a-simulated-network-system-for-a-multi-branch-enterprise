/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
/*
 * Chuoi Nha thuoc & Duoc pham v2 - Digital Twin WAN (ns-3.42+)
 * Kich ban Toi uu 2: Dieu khien Tac nghen TCP tren Duong truyen WAN/Tunnel Suy hao
 *
 * Muc tieu mo phong:
 *   1. So sanh TcpNewReno (RFC 6582), TcpCubic (RFC 8312), TcpBbr (Model-based + Pacing)
 *      duoi tac dong cua RateErrorModel (0%, 0.1%, 0.5%, 1%, 3%, 5%) va BurstErrorModel
 *      (BurstSize Uniform[2, 6] goi mo phong nhieu 4G/ISP-B va DCI1).
 *   2. Kiem chung tham so ip mtu 1400 + ip tcp adjust-mss 1360 (EDGE1/DR-R/BR1-R1)
 *      doi chung voi MSS 1460 gay phan manh IP (IP fragmentation & 2x loss amplification).
 *   3. Do chuoi thoi gian CongestionWindow (cWnd), RTT, QueueDepth, va FlowMonitor stats
 *      cho tac vu dong bo ERP 10 MB qua DCI1 (20 Mbps, 38 ms RTT) va ISP-B/4G (10 Mbps, 64 ms RTT).
 *   4. Kiem dinh Jain's Fairness Index giua TcpBbr va TcpCubic khi dung chung hang doi
 *      DropTail/FifoQueueDisc (buffer nong 60p / sau 200p) vs FqCoDelQueueDisc (RFC 8290).
 *
 * Bien dich va chay tren Linux / WSL2 (ns-3.42+):
 *   ./ns3 run "pharma_opt_scenario2_tcp_wan --mode=loss-sweep --linkProfile=ISP-B --tcpAlgo=Bbr --lossRate=0.01"
 *   ./ns3 run "pharma_opt_scenario2_tcp_wan --mode=timeseries --tcpAlgo=Bbr"
 *   ./ns3 run "pharma_opt_scenario2_tcp_wan --mode=fairness --queueType=FqCoDel"
 *   ./ns3 run "pharma_opt_scenario2_tcp_wan --mode=all"
 */

#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/internet-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/traffic-control-module.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("PharmaOptScenario2TcpWan");

namespace
{

struct SimConfig
{
    std::string mode = "all";             // single | loss-sweep | burst | mss | timeseries | fairness | all
    std::string tcpAlgo = "Bbr";          // NewReno | Cubic | Bbr
    std::string linkProfile = "ISP-B";    // ISP-B (10M, 64ms) | DCI1 (20M, 38ms)
    std::string errorType = "Rate";       // None | Rate | Burst
    double lossRate = 0.01;               // Packet error rate for RateErrorModel or calibrated Burst rate
    uint32_t burstMin = 2;                // BurstErrorModel min packets
    uint32_t burstMax = 6;                // BurstErrorModel max packets
    uint32_t mss = 1360;                  // TcpSocket::SegmentSize (1360 vs 1460)
    uint32_t mtu = 1400;                  // Tunnel MTU (ip mtu 1400)
    std::string queueType = "FqCoDel";    // DropTail60 | Fifo200 | FqCoDel
    bool enablePacing = true;             // TcpSocketState::EnablePacing
    double simTime = 40.0;                // Simulation duration (s)
    double appStart = 1.0;                // Flow start time (s)
    uint32_t nCubicFlows = 1;             // Competing CUBIC flows in fairness mode
    uint32_t runSeed = 1;                 // RNG run index
    std::string outDir = "results";       // Output directory for CSV/XML traces
};

struct RunResult
{
    std::string experiment;
    std::string linkProfile;
    std::string scenarioLabel;
    std::string tcpAlgo;
    std::string queueDisc;
    uint32_t mtuBytes = 1400;
    uint32_t mssBytes = 1360;
    std::string errorModel;
    double lossRatePct = 0.0;
    double goodputMbps = 0.0;
    double linkUtilPct = 0.0;
    double avgRttMs = 0.0;
    double p99RttMs = 0.0;
    double lostPct = 0.0;
    double syncTime10MbSec = 0.0;
    double avgCwndKb = 0.0;
    double jainFairness = 1.0;
    std::string notes;
};

TypeId
ResolveTcpTypeId(const std::string& algo)
{
    if (algo == "NewReno" || algo == "TcpNewReno")
    {
        return TcpNewReno::GetTypeId();
    }
    if (algo == "Cubic" || algo == "TcpCubic")
    {
        return TcpCubic::GetTypeId();
    }
    if (algo == "Bbr" || algo == "TcpBbr")
    {
        return TcpBbr::GetTypeId();
    }
    NS_FATAL_ERROR("Unsupported TCP algorithm: " << algo);
    return TcpNewReno::GetTypeId();
}

double
ComputeJainFairness(const std::vector<double>& throughputs)
{
    if (throughputs.empty())
    {
        return 0.0;
    }
    double sum = 0.0;
    double sumSq = 0.0;
    for (double val : throughputs)
    {
        sum += val;
        sumSq += val * val;
    }
    if (sumSq <= 0.0)
    {
        return 0.0;
    }
    return (sum * sum) / (static_cast<double>(throughputs.size()) * sumSq);
}

double
ComputeP99FromHistogramMs(const Histogram& hist)
{
    uint64_t totalCount = 0;
    for (uint32_t i = 0; i < hist.GetNBins(); ++i)
    {
        totalCount += hist.GetBinCount(i);
    }
    if (totalCount == 0)
    {
        return 0.0;
    }
    uint64_t target = static_cast<uint64_t>(std::ceil(0.99 * static_cast<double>(totalCount)));
    uint64_t cum = 0;
    for (uint32_t i = 0; i < hist.GetNBins(); ++i)
    {
        cum += hist.GetBinCount(i);
        if (cum >= target)
        {
            // FlowMonitor delay histogram bins are in seconds; convert midpoint/upper bound to ms.
            return hist.GetBinEnd(i) * 1000.0;
        }
    }
    return hist.GetBinEnd(hist.GetNBins() - 1) * 1000.0;
}

class TraceCollector
{
  public:
    explicit TraceCollector(const std::string& csvPath, bool writeSamples)
        : m_writeSamples(writeSamples)
    {
        if (m_writeSamples && !csvPath.empty())
        {
            m_out.open(csvPath);
            if (m_out.is_open())
            {
                m_out << "Time_s,Cwnd_Bytes,Rtt_ms,Queue_Packets\n";
            }
        }
    }

    ~TraceCollector()
    {
        if (m_out.is_open())
        {
            m_out.close();
        }
    }

    void OnCwndChange(uint32_t /*oldCwnd*/, uint32_t newCwnd)
    {
        m_lastCwnd = newCwnd;
        m_cwndSumKb += static_cast<double>(newCwnd) / 1024.0;
        ++m_cwndSamples;
        RecordSample();
    }

    void OnRttChange(Time /*oldRtt*/, Time newRtt)
    {
        m_lastRttMs = newRtt.GetSeconds() * 1000.0;
        RecordSample();
    }

    void SampleQueue(Ptr<QueueDisc> qdisc, double intervalSec, double stopTime)
    {
        if (qdisc)
        {
            m_lastQueuePkts = qdisc->GetNPackets();
        }
        RecordSample();
        if (Simulator::Now().GetSeconds() + intervalSec < stopTime)
        {
            Simulator::Schedule(Seconds(intervalSec),
                                &TraceCollector::SampleQueue,
                                this,
                                qdisc,
                                intervalSec,
                                stopTime);
        }
    }

    double GetMeanCwndKb() const
    {
        return (m_cwndSamples > 0) ? (m_cwndSumKb / static_cast<double>(m_cwndSamples)) : 0.0;
    }

    bool HasCwndSamples() const
    {
        return m_cwndSamples > 0;
    }

  private:
    void RecordSample()
    {
        if (m_writeSamples && m_out.is_open())
        {
            m_out << std::fixed << std::setprecision(4) << Simulator::Now().GetSeconds() << ","
                  << m_lastCwnd << "," << std::setprecision(3) << m_lastRttMs << ","
                  << m_lastQueuePkts << "\n";
        }
    }

    bool m_writeSamples = false;
    std::ofstream m_out;
    uint32_t m_lastCwnd = 0;
    double m_lastRttMs = 0.0;
    uint32_t m_lastQueuePkts = 0;
    double m_cwndSumKb = 0.0;
    uint64_t m_cwndSamples = 0;
};

void
ConnectTcpSocketTraces(uint32_t nodeId, TraceCollector* collector, bool isRetry)
{
    if (isRetry && collector && collector->HasCwndSamples())
    {
        return;
    }

    std::ostringstream cwndPath;
    cwndPath << "/NodeList/" << nodeId << "/$ns3::TcpL4Protocol/SocketList/*/CongestionWindow";
    Config::ConnectWithoutContextFailSafe(
        cwndPath.str(), MakeCallback(&TraceCollector::OnCwndChange, collector));

    std::ostringstream rttPath;
    rttPath << "/NodeList/" << nodeId << "/$ns3::TcpL4Protocol/SocketList/*/RTT";
    Config::ConnectWithoutContextFailSafe(
        rttPath.str(), MakeCallback(&TraceCollector::OnRttChange, collector));
}

Ptr<ErrorModel>
BuildErrorModel(const SimConfig& cfg)
{
    if (cfg.errorType == "None" || cfg.lossRate <= 0.0)
    {
        return nullptr;
    }
    if (cfg.errorType == "Rate")
    {
        Ptr<RateErrorModel> em = CreateObject<RateErrorModel>();
        em->SetAttribute("ErrorRate", DoubleValue(cfg.lossRate));
        em->SetAttribute("ErrorUnit", EnumValue(RateErrorModel::ERROR_UNIT_PACKET));
        return em;
    }
    if (cfg.errorType == "Burst")
    {
        // Mean burst length = (burstMin + burstMax) / 2.0 (default 4 packets for [2, 6]).
        // Calibrate burst initiation probability so expected packet loss approximates cfg.lossRate.
        double meanBurst = 0.5 * static_cast<double>(cfg.burstMin + cfg.burstMax);
        double burstInitRate = std::min(0.25, cfg.lossRate / std::max(1.0, meanBurst));

        Ptr<UniformRandomVariable> burstSizeRv = CreateObject<UniformRandomVariable>();
        burstSizeRv->SetAttribute("Min", DoubleValue(static_cast<double>(cfg.burstMin)));
        burstSizeRv->SetAttribute("Max", DoubleValue(static_cast<double>(cfg.burstMax)));

        Ptr<BurstErrorModel> bem = CreateObject<BurstErrorModel>();
        bem->SetAttribute("ErrorRate", DoubleValue(burstInitRate));
        bem->SetAttribute("BurstSize", PointerValue(burstSizeRv));
        return bem;
    }
    NS_FATAL_ERROR("Unknown errorType: " << cfg.errorType);
    return nullptr;
}

RunResult
ExecuteSingleScenario(const SimConfig& cfg,
                      const std::string& expName,
                      const std::string& scenarioLabel,
                      bool isFairnessMode,
                      bool writeTimeSeriesCsv)
{
    RngSeedManager::SetSeed(2026);
    RngSeedManager::SetRun(cfg.runSeed);

    // Global TCP socket defaults matching router Tunnel settings:
    // ip mtu 1400 / ip tcp adjust-mss 1360, plus pacing for BBR.
    Config::SetDefault("ns3::TcpL4Protocol::SocketType", TypeIdValue(ResolveTcpTypeId(cfg.tcpAlgo)));
    Config::SetDefault("ns3::TcpSocket::SegmentSize", UintegerValue(cfg.mss));
    Config::SetDefault("ns3::TcpSocket::SndBufSize", UintegerValue(2 * 1024 * 1024));
    Config::SetDefault("ns3::TcpSocket::RcvBufSize", UintegerValue(2 * 1024 * 1024));
    Config::SetDefault("ns3::TcpSocket::DelAckCount", UintegerValue(2));
    Config::SetDefaultFailSafe("ns3::TcpSocketState::EnablePacing", BooleanValue(cfg.enablePacing));
    Config::SetDefault("ns3::Ipv4GlobalRouting::RespondToInterfaceEvents", BooleanValue(true));

    // Digital Twin WAN 10-node topology matching ns3_feasibility_and_optimization.md
    NodeContainer brSources;
    brSources.Create(2); // 0: BR-POS-COLD, 1: BR-CAM-OFFICE (for Fairness competing CUBIC)
    Ptr<Node> brPosCold = brSources.Get(0);
    Ptr<Node> brCamOffice = brSources.Get(1);

    Ptr<Node> brGw = CreateObject<Node>();
    Ptr<Node> ispA = CreateObject<Node>();
    Ptr<Node> ispB = CreateObject<Node>();
    Ptr<Node> edge1 = CreateObject<Node>();
    Ptr<Node> edge2 = CreateObject<Node>();
    Ptr<Node> drR = CreateObject<Node>();
    Ptr<Node> hqSrv1 = CreateObject<Node>();
    Ptr<Node> drSrv = CreateObject<Node>();

    NodeContainer allNodes;
    allNodes.Add(brSources);
    allNodes.Add(brGw);
    allNodes.Add(ispA);
    allNodes.Add(ispB);
    allNodes.Add(edge1);
    allNodes.Add(edge2);
    allNodes.Add(drR);
    allNodes.Add(hqSrv1);
    allNodes.Add(drSrv);

    InternetStackHelper internet;
    internet.Install(allNodes);

    // Override per-node TCP congestion control in Fairness mode (1 BBR + N CUBIC)
    if (isFairnessMode)
    {
        Config::Set("/NodeList/" + std::to_string(brPosCold->GetId()) +
                        "/$ns3::TcpL4Protocol/SocketType",
                    TypeIdValue(TcpBbr::GetTypeId()));
        Config::Set("/NodeList/" + std::to_string(brCamOffice->GetId()) +
                        "/$ns3::TcpL4Protocol/SocketType",
                    TypeIdValue(TcpCubic::GetTypeId()));
    }

    // Configure Point-to-Point links
    PointToPointHelper lanLink;
    lanLink.SetDeviceAttribute("DataRate", StringValue("1Gbps"));
    lanLink.SetDeviceAttribute("Mtu", UintegerValue(1500));
    lanLink.SetChannelAttribute("Delay", StringValue("0.5ms"));

    PointToPointHelper ispALink;
    ispALink.SetDeviceAttribute("DataRate", StringValue("20Mbps"));
    ispALink.SetDeviceAttribute("Mtu", UintegerValue(cfg.mtu));
    ispALink.SetChannelAttribute("Delay", StringValue("12ms"));

    // ISP-B / 4G backup link: 10 Mbps, 30.5 ms one-way WAN delay -> ~64 ms RTT end-to-end
    PointToPointHelper ispBLink;
    ispBLink.SetDeviceAttribute("DataRate", StringValue("10Mbps"));
    ispBLink.SetDeviceAttribute("Mtu", UintegerValue(cfg.mtu));
    ispBLink.SetChannelAttribute("Delay", StringValue("30.5ms"));

    // DCI1 Tunnel10 (EDGE1 <-> DR-R): 20 Mbps, 15 ms one-way DCI delay -> ~38 ms RTT end-to-end
    PointToPointHelper dci1Link;
    dci1Link.SetDeviceAttribute("DataRate", StringValue("20Mbps"));
    dci1Link.SetDeviceAttribute("Mtu", UintegerValue(cfg.mtu));
    dci1Link.SetChannelAttribute("Delay", StringValue("15ms"));

    PointToPointHelper dciAccessLink;
    dciAccessLink.SetDeviceAttribute("DataRate", StringValue("1Gbps"));
    dciAccessLink.SetDeviceAttribute("Mtu", UintegerValue(1500));
    dciAccessLink.SetChannelAttribute("Delay", StringValue("2ms"));

    PointToPointHelper metroLink;
    metroLink.SetDeviceAttribute("DataRate", StringValue("1Gbps"));
    metroLink.SetDeviceAttribute("Mtu", UintegerValue(1500));
    metroLink.SetChannelAttribute("Delay", StringValue("0.5ms"));

    NetDeviceContainer dBrPosGw = lanLink.Install(brPosCold, brGw);
    NetDeviceContainer dBrCamGw = lanLink.Install(brCamOffice, brGw);
    NetDeviceContainer dGwIspA = ispALink.Install(brGw, ispA);
    NetDeviceContainer dGwIspB = ispBLink.Install(brGw, ispB);
    NetDeviceContainer dIspAEdge1 = metroLink.Install(ispA, edge1);
    NetDeviceContainer dIspBEdge2 = metroLink.Install(ispB, edge2);
    NetDeviceContainer dIspBDrR = metroLink.Install(ispB, drR);
    NetDeviceContainer dEdge1DrR = dci1Link.Install(edge1, drR); // DCI1 (Tunnel10)
    NetDeviceContainer dEdge1Hq = dciAccessLink.Install(edge1, hqSrv1);
    NetDeviceContainer dEdge2Hq = metroLink.Install(edge2, hqSrv1);
    NetDeviceContainer dDrRDrSrv = dciAccessLink.Install(drR, drSrv);

    // Assign IPv4 addresses BEFORE replacing the default QueueDisc.
    // Note: Ipv4AddressHelper::Assign invokes TrafficControlHelper::Default() (FqCoDelQueueDisc)
    // if no RootQueueDisc exists yet; therefore we Uninstall & Install our chosen QueueDisc right after.
    Ipv4AddressHelper ipv4;
    auto assignSubnet = [&](NetDeviceContainer& devs, const char* base) {
        ipv4.SetBase(base, "255.255.255.252");
        return ipv4.Assign(devs);
    };

    assignSubnet(dBrPosGw, "10.100.0.0");
    assignSubnet(dBrCamGw, "10.100.2.0");
    assignSubnet(dGwIspA, "203.0.113.4");
    assignSubnet(dGwIspB, "198.51.100.8");
    assignSubnet(dIspAEdge1, "203.0.113.0");
    assignSubnet(dIspBEdge2, "198.51.100.0");
    assignSubnet(dIspBDrR, "198.51.100.4");
    assignSubnet(dEdge1DrR, "172.16.100.0"); // Tunnel10 DCI1
    assignSubnet(dEdge1Hq, "10.254.0.0");
    assignSubnet(dEdge2Hq, "10.254.0.8");
    Ipv4InterfaceContainer ifDrRDrSrv = assignSubnet(dDrRDrSrv, "10.11.20.0");

    // Configure TrafficControl QueueDisc on the active WAN bottleneck interface
    NetDeviceContainer bottleneckDevs;
    if (cfg.linkProfile == "DCI1")
    {
        bottleneckDevs.Add(dEdge1DrR.Get(0)); // EDGE1 Tunnel10 egress toward DR-R
    }
    else
    {
        bottleneckDevs.Add(dGwIspB.Get(0)); // BR-GW ISP-B egress toward ISP-B
    }

    TrafficControlHelper tch;
    if (cfg.queueType == "DropTail60")
    {
        tch.SetRootQueueDisc("ns3::FifoQueueDisc", "MaxSize", QueueSizeValue(QueueSize("60p")));
    }
    else if (cfg.queueType == "Fifo200" || cfg.queueType == "DropTail" || cfg.queueType == "Fifo")
    {
        tch.SetRootQueueDisc("ns3::FifoQueueDisc", "MaxSize", QueueSizeValue(QueueSize("200p")));
    }
    else
    {
        tch.SetRootQueueDisc("ns3::FqCoDelQueueDisc",
                             "Target", StringValue("5ms"),
                             "Interval", StringValue("100ms"),
                             "MaxSize", QueueSizeValue(QueueSize("1024p")));
    }
    tch.Uninstall(bottleneckDevs);
    QueueDiscContainer bottleneckQueues = tch.Install(bottleneckDevs);
    Ptr<QueueDisc> trackedQueue = bottleneckQueues.Get(0);

    // Populate Global Routing; set OSPF-aligned link metrics so:
    // - ISP-B profile routes BR -> BR-GW -> ISP-B -> DR-R -> DR-SRV (avoiding ISP-A unless needed)
    // - DCI1 profile routes HQ-SRV1 -> EDGE1 -> DR-R -> DR-SRV via Tunnel10 (20 Mbps, 38 ms RTT)
    if (cfg.linkProfile == "ISP-B")
    {
        // Prefer ISP-B path to DR-SRV in this test scenario by raising ISP-A metric
        auto setLinkMetric = [](NetDeviceContainer& link, uint16_t metric) {
            for (uint32_t i = 0; i < link.GetN(); ++i)
            {
                Ptr<NetDevice> dev = link.Get(i);
                Ptr<Ipv4> ip = dev->GetNode()->GetObject<Ipv4>();
                int32_t ifIdx = ip->GetInterfaceForDevice(dev);
                if (ifIdx >= 0)
                {
                    ip->SetMetric(static_cast<uint32_t>(ifIdx), metric);
                }
            }
        };
        setLinkMetric(dGwIspA, 500);
        setLinkMetric(dGwIspB, 10);
    }
    Ipv4GlobalRoutingHelper::PopulateRoutingTables();

    // Attach ErrorModel on the receiving NetDevice of the bottleneck WAN link
    Ptr<ErrorModel> em = BuildErrorModel(cfg);
    if (em)
    {
        if (cfg.linkProfile == "DCI1")
        {
            dEdge1DrR.Get(1)->SetAttribute("ReceiveErrorModel", PointerValue(em));
        }
        else
        {
            dGwIspB.Get(1)->SetAttribute("ReceiveErrorModel", PointerValue(em));
        }
    }

    // Install Applications
    Ptr<Node> primarySrc = (cfg.linkProfile == "DCI1") ? hqSrv1 : brPosCold;
    Ipv4Address sinkAddr = ifDrRDrSrv.GetAddress(1); // DR-SRV (10.11.20.2)
    uint16_t basePort = 5000;

    std::vector<Ptr<PacketSink>> sinks;

    // Primary flow (BBR or selected cfg.tcpAlgo)
    PacketSinkHelper sinkHelper("ns3::TcpSocketFactory",
                                InetSocketAddress(Ipv4Address::GetAny(), basePort));
    ApplicationContainer primarySinkApp = sinkHelper.Install(drSrv);
    primarySinkApp.Start(Seconds(0.5));
    primarySinkApp.Stop(Seconds(cfg.simTime));
    sinks.push_back(DynamicCast<PacketSink>(primarySinkApp.Get(0)));

    BulkSendHelper primaryBulk("ns3::TcpSocketFactory", InetSocketAddress(sinkAddr, basePort));
    primaryBulk.SetAttribute("MaxBytes", UintegerValue(0));
    primaryBulk.SetAttribute("SendSize", UintegerValue(cfg.mss));
    ApplicationContainer primarySrcApp = primaryBulk.Install(primarySrc);
    primarySrcApp.Start(Seconds(cfg.appStart));
    primarySrcApp.Stop(Seconds(cfg.simTime));

    // Optional competing CUBIC flows in Fairness mode
    if (isFairnessMode)
    {
        for (uint32_t k = 0; k < cfg.nCubicFlows; ++k)
        {
            uint16_t port = basePort + 1 + static_cast<uint16_t>(k);
            PacketSinkHelper cSinkHelper("ns3::TcpSocketFactory",
                                         InetSocketAddress(Ipv4Address::GetAny(), port));
            ApplicationContainer cSinkApp = cSinkHelper.Install(drSrv);
            cSinkApp.Start(Seconds(0.5));
            cSinkApp.Stop(Seconds(cfg.simTime));
            sinks.push_back(DynamicCast<PacketSink>(cSinkApp.Get(0)));

            BulkSendHelper cBulk("ns3::TcpSocketFactory", InetSocketAddress(sinkAddr, port));
            cBulk.SetAttribute("MaxBytes", UintegerValue(0));
            cBulk.SetAttribute("SendSize", UintegerValue(cfg.mss));
            ApplicationContainer cSrcApp = cBulk.Install(brCamOffice);
            cSrcApp.Start(Seconds(cfg.appStart));
            cSrcApp.Stop(Seconds(cfg.simTime));
        }
    }

    // Setup TraceCollector for CongestionWindow, RTT, and QueueDepth
    std::string traceCsvPath;
    if (writeTimeSeriesCsv)
    {
        std::filesystem::create_directories(cfg.outDir);
        traceCsvPath = cfg.outDir + "/ns3_timeseries_" + cfg.tcpAlgo + "_" + cfg.linkProfile + ".csv";
    }
    TraceCollector collector(traceCsvPath, writeTimeSeriesCsv);
    Simulator::Schedule(Seconds(cfg.appStart + 0.02),
                        &ConnectTcpSocketTraces,
                        primarySrc->GetId(),
                        &collector,
                        false);
    Simulator::Schedule(Seconds(cfg.appStart + 0.15),
                        &ConnectTcpSocketTraces,
                        primarySrc->GetId(),
                        &collector,
                        true);
    Simulator::Schedule(Seconds(cfg.appStart + 0.02),
                        &TraceCollector::SampleQueue,
                        &collector,
                        trackedQueue,
                        0.05,
                        cfg.simTime);

    // FlowMonitor for packet-level delay, histogram p99, loss, and throughput
    FlowMonitorHelper flowHelper;
    Ptr<FlowMonitor> monitor = flowHelper.InstallAll();

    Simulator::Stop(Seconds(cfg.simTime));
    Simulator::Run();

    monitor->CheckForLostPackets();
    Ptr<Ipv4FlowClassifier> classifier =
        DynamicCast<Ipv4FlowClassifier>(flowHelper.GetClassifier());
    const FlowMonitor::FlowStatsContainer& stats = monitor->GetFlowStats();

    double activeDuration = std::max(0.1, cfg.simTime - cfg.appStart);
    double capacityMbps = (cfg.linkProfile == "DCI1") ? 20.0 : 10.0;

    std::vector<double> flowGoodputsMbps;
    double totalRxBytes = 0.0;
    for (Ptr<PacketSink> s : sinks)
    {
        double rxB = static_cast<double>(s->GetTotalRx());
        totalRxBytes += rxB;
        flowGoodputsMbps.push_back((rxB * 8.0) / (activeDuration * 1e6));
    }

    double totalTxPackets = 0.0;
    double totalRxPackets = 0.0;
    double totalLostPackets = 0.0;
    double totalDelaySumSec = 0.0;
    double maxP99DelayMs = 0.0;

    for (const auto& kv : stats)
    {
        Ipv4FlowClassifier::FiveTuple tuple = classifier->FindFlow(kv.first);
        if (tuple.destinationAddress == sinkAddr && tuple.destinationPort >= basePort &&
            tuple.destinationPort < basePort + 10)
        {
            totalTxPackets += static_cast<double>(kv.second.txPackets);
            totalRxPackets += static_cast<double>(kv.second.rxPackets);
            totalLostPackets += static_cast<double>(kv.second.lostPackets);
            totalDelaySumSec += kv.second.delaySum.GetSeconds();
            maxP99DelayMs =
                std::max(maxP99DelayMs, ComputeP99FromHistogramMs(kv.second.delayHistogram));
        }
    }

    if (writeTimeSeriesCsv)
    {
        monitor->SerializeToXmlFile(
            cfg.outDir + "/ns3_flowmon_" + cfg.tcpAlgo + "_" + cfg.linkProfile + ".xml",
            true,
            true);
    }

    RunResult res;
    res.experiment = expName;
    res.linkProfile = (cfg.linkProfile == "DCI1") ? "DCI1_20M_38ms" : "ISP-B_10M_64ms";
    res.scenarioLabel = scenarioLabel;
    res.tcpAlgo = isFairnessMode ? ("BBR+" + std::to_string(cfg.nCubicFlows) + "CUBIC")
                                 : ("Tcp" + cfg.tcpAlgo);
    res.queueDisc = cfg.queueType;
    res.mtuBytes = cfg.mtu;
    res.mssBytes = cfg.mss;
    res.errorModel = (cfg.errorType == "Burst")
                         ? ("BurstErrorModel(" + std::to_string(cfg.burstMin) + "-" +
                            std::to_string(cfg.burstMax) + ")")
                         : (cfg.errorType == "Rate" ? "RateErrorModel" : "None");
    res.lossRatePct = cfg.lossRate * 100.0;
    res.goodputMbps = (totalRxBytes * 8.0) / (activeDuration * 1e6);
    res.linkUtilPct = std::min(100.0, (res.goodputMbps / capacityMbps) * 100.0);
    // Approximate RTT from one-way IP delay (plus symmetric ACK path delay)
    double oneWayDelayMs = (totalRxPackets > 0.0) ? ((totalDelaySumSec / totalRxPackets) * 1000.0) : 0.0;
    double basePropOneWayMs = (cfg.linkProfile == "DCI1") ? 19.0 : 32.0;
    res.avgRttMs = oneWayDelayMs + basePropOneWayMs;
    res.p99RttMs = maxP99DelayMs + basePropOneWayMs;
    res.lostPct = (totalTxPackets > 0.0) ? ((totalLostPackets / totalTxPackets) * 100.0) : 0.0;
    double bits10MB = 10.0 * 1024.0 * 1024.0 * 8.0;
    res.syncTime10MbSec = (res.goodputMbps > 0.001) ? (bits10MB / (res.goodputMbps * 1e6)) : 9999.0;
    res.avgCwndKb = collector.GetMeanCwndKb();
    res.jainFairness = isFairnessMode ? ComputeJainFairness(flowGoodputsMbps) : 1.0;

    if (isFairnessMode && flowGoodputsMbps.size() >= 2)
    {
        std::ostringstream note;
        note << std::fixed << std::setprecision(2) << "BBR=" << flowGoodputsMbps[0] << "Mbps; "
             << "CUBIC_each=" << flowGoodputsMbps[1] << "Mbps";
        res.notes = note.str();
    }
    else
    {
        res.notes = (cfg.mss > cfg.mtu - 40) ? "IP_Fragmentation_Active" : "MTU_Safe_NoFrag";
    }

    Simulator::Destroy();
    return res;
}

void
WriteResultsCsv(const std::string& path, const std::vector<RunResult>& rows)
{
    std::ofstream f(path);
    f << "Experiment,Link_Profile,Scenario_Label,TCP_Algo,Queue_Disc,MTU_Bytes,MSS_Bytes,"
         "Error_Model,Loss_Rate_Pct,Goodput_Mbps,Link_Util_Pct,Avg_RTT_ms,P99_RTT_ms,"
         "Lost_Pct,Sync_Time_10MB_s,Avg_Cwnd_KB,Jain_Fairness_Index,Notes\n";
    for (const auto& r : rows)
    {
        f << r.experiment << "," << r.linkProfile << "," << r.scenarioLabel << "," << r.tcpAlgo
          << "," << r.queueDisc << "," << r.mtuBytes << "," << r.mssBytes << "," << r.errorModel
          << "," << std::fixed << std::setprecision(3) << r.lossRatePct << "," << r.goodputMbps
          << "," << std::setprecision(2) << r.linkUtilPct << "," << r.avgRttMs << "," << r.p99RttMs
          << "," << r.lostPct << "," << r.syncTime10MbSec << "," << r.avgCwndKb << ","
          << std::setprecision(4) << r.jainFairness << "," << r.notes << "\n";
    }
}

} // namespace

int
main(int argc, char* argv[])
{
    SimConfig cfg;
    CommandLine cmd(__FILE__);
    cmd.AddValue("mode", "single | loss-sweep | burst | mss | timeseries | fairness | all", cfg.mode);
    cmd.AddValue("tcpAlgo", "NewReno | Cubic | Bbr", cfg.tcpAlgo);
    cmd.AddValue("linkProfile", "ISP-B | DCI1", cfg.linkProfile);
    cmd.AddValue("errorType", "None | Rate | Burst", cfg.errorType);
    cmd.AddValue("lossRate", "Packet loss rate (0.0 .. 0.05)", cfg.lossRate);
    cmd.AddValue("mss", "TcpSocket::SegmentSize (1360 vs 1460)", cfg.mss);
    cmd.AddValue("mtu", "PointToPointNetDevice::Mtu (1400)", cfg.mtu);
    cmd.AddValue("queueType", "DropTail60 | Fifo200 | FqCoDel", cfg.queueType);
    cmd.AddValue("enablePacing", "Enable TcpSocketState::EnablePacing", cfg.enablePacing);
    cmd.AddValue("simTime", "Simulation duration (seconds)", cfg.simTime);
    cmd.AddValue("outDir", "Output folder path", cfg.outDir);
    cmd.Parse(argc, argv);

    std::filesystem::create_directories(cfg.outDir);
    std::vector<RunResult> results;

    if (cfg.mode == "single")
    {
        results.push_back(ExecuteSingleScenario(cfg,
                                                "Single",
                                                "Custom_" + cfg.tcpAlgo,
                                                false,
                                                true));
    }
    else if (cfg.mode == "timeseries")
    {
        uint32_t tsIdx = 0;
        for (const char* algo : {"NewReno", "Cubic", "Bbr"})
        {
            ++tsIdx;
            std::cout << "[Opt2-TCP TimeSeries " << tsIdx << "/3] profile=" << cfg.linkProfile
                      << " algo=" << algo << " loss=1%..." << std::endl;
            SimConfig c = cfg;
            c.tcpAlgo = algo;
            c.errorType = "Rate";
            c.lossRate = 0.01;
            results.push_back(ExecuteSingleScenario(c,
                                                    "TimeSeries",
                                                    "TS_1pct_" + c.tcpAlgo,
                                                    false,
                                                    true));
        }
    }
    else
    {
        uint32_t runIdx = 0;
        // 1. RateErrorModel Sweep (0%, 0.1%, 0.5%, 1%, 3%, 5%) across ISP-B & DCI1
        if (cfg.mode == "loss-sweep" || cfg.mode == "all")
        {
            const std::vector<double> rates = {0.0, 0.001, 0.005, 0.01, 0.03, 0.05};
            for (const char* profile : {"ISP-B", "DCI1"})
            {
                for (double r : rates)
                {
                    for (const char* algo : {"NewReno", "Cubic", "Bbr"})
                    {
                        ++runIdx;
                        std::cout << "[Opt2-TCP run " << runIdx << "] LossSweep profile="
                                  << profile << " rate=" << (r * 100.0) << "% algo=" << algo
                                  << "..." << std::endl;
                        SimConfig c = cfg;
                        c.linkProfile = profile;
                        c.tcpAlgo = algo;
                        c.errorType = (r > 0.0) ? "Rate" : "None";
                        c.lossRate = r;
                        c.mss = 1360;
                        c.queueType = "FqCoDel";
                        std::ostringstream lbl;
                        lbl << "RateLoss_" << std::fixed << std::setprecision(1) << (r * 100.0) << "%";
                        bool saveTs = (std::string(profile) == "ISP-B" && std::abs(r - 0.01) < 1e-6);
                        results.push_back(ExecuteSingleScenario(c, "LossSweep", lbl.str(), false, saveTs));
                    }
                }
            }
        }

        // 2. BurstErrorModel (BurstSize 2..6) simulating 4G backup & micro-bursts
        if (cfg.mode == "burst" || cfg.mode == "all")
        {
            for (double r : {0.01, 0.03})
            {
                for (const char* algo : {"NewReno", "Cubic", "Bbr"})
                {
                    ++runIdx;
                    std::cout << "[Opt2-TCP run " << runIdx << "] BurstLoss rate="
                              << (r * 100.0) << "% algo=" << algo << "..." << std::endl;
                    SimConfig c = cfg;
                    c.linkProfile = "ISP-B";
                    c.tcpAlgo = algo;
                    c.errorType = "Burst";
                    c.lossRate = r;
                    c.mss = 1360;
                    std::ostringstream lbl;
                    lbl << "BurstLoss_" << std::fixed << std::setprecision(1) << (r * 100.0) << "%_b2-6";
                    results.push_back(ExecuteSingleScenario(c, "BurstLoss", lbl.str(), false, false));
                }
            }
        }

        // 3. MSS 1360 vs 1460 under Tunnel MTU 1400
        if (cfg.mode == "mss" || cfg.mode == "all")
        {
            for (uint32_t mssVal : {1360u, 1460u})
            {
                for (double r : {0.0, 0.01, 0.03})
                {
                    for (const char* algo : {"Cubic", "Bbr"})
                    {
                        ++runIdx;
                        std::cout << "[Opt2-TCP run " << runIdx << "] MssCompare mss=" << mssVal
                                  << " rate=" << (r * 100.0) << "% algo=" << algo << "..."
                                  << std::endl;
                        SimConfig c = cfg;
                        c.linkProfile = "ISP-B";
                        c.tcpAlgo = algo;
                        c.mss = mssVal;
                        c.mtu = 1400;
                        c.errorType = (r > 0.0) ? "Rate" : "None";
                        c.lossRate = r;
                        std::ostringstream lbl;
                        lbl << "MSS" << mssVal << "_Loss" << std::fixed << std::setprecision(1)
                            << (r * 100.0) << "%";
                        results.push_back(ExecuteSingleScenario(c, "MssComparison", lbl.str(), false, false));
                    }
                }
            }
        }

        // 4. Inter-protocol Fairness (TcpBbr vs TcpCubic) on DropTail/FIFO vs FqCoDel
        if (cfg.mode == "fairness" || cfg.mode == "all")
        {
            for (const char* q : {"DropTail60", "Fifo200", "FqCoDel"})
            {
                for (uint32_t nCubic : {1u, 3u})
                {
                    ++runIdx;
                    std::cout << "[Opt2-TCP run " << runIdx << "] Fairness queue=" << q
                              << " nCubic=" << nCubic << "..." << std::endl;
                    SimConfig c = cfg;
                    c.linkProfile = "ISP-B";
                    c.errorType = "None";
                    c.lossRate = 0.0;
                    c.queueType = q;
                    c.nCubicFlows = nCubic;
                    std::string lbl = "Fairness_1BBR_" + std::to_string(nCubic) + "CUBIC_" + q;
                    results.push_back(ExecuteSingleScenario(c, "Fairness", lbl, true, false));
                }
            }
        }
    }

    std::string csvName = (cfg.mode == "timeseries")
                              ? "ns3_opt2_timeseries_summary.csv"
                              : "ns3_opt2_tcp_wan_comparison.csv";
    std::string outCsv = cfg.outDir + "/" + csvName;
    WriteResultsCsv(outCsv, results);

    std::cout << "[ns-3] Completed " << results.size() << " runs. Summary CSV -> " << outCsv << "\n";
    for (const auto& r : results)
    {
        std::cout << "  " << std::left << std::setw(14) << r.experiment << " | " << std::setw(15)
                  << r.linkProfile << " | " << std::setw(26) << r.scenarioLabel << " | "
                  << std::setw(12) << r.tcpAlgo << " | Goodput=" << std::fixed
                  << std::setprecision(2) << r.goodputMbps << " Mbps | RTT=" << r.avgRttMs
                  << " ms | 10MB_Sync=" << r.syncTime10MbSec << " s | Jain=" << std::setprecision(4)
                  << r.jainFairness << "\n";
    }
    return 0;
}
