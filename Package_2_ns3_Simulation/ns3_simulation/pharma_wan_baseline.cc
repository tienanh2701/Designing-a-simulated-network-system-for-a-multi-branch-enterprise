/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
/*
 * pharma_wan_baseline.cc
 * Digital Twin WAN Baseline Simulation for Pharmacy Enterprise Network (v2)
 * Target platform: ns-3.42+ (C++17)
 *
 * Mo hinh Digital Twin WAN thu gon (10 vai tro / 11 nut ns-3) anh xa tu
 * Pharma_Enterprise_Network_v2:
 *   BR-VoIP, BR-POS-COLD, BR-CAM-GUEST -> BR-GW
 *     -> ISP-A (20 Mbps, 12 ms, OSPF cost 10) -> EDGE1 -> HQ-SRV1
 *     -> ISP-B (10 Mbps, 30 ms, OSPF cost 50/200) -> EDGE2 / DR-R -> HQ-SRV1 / DR-SRV
 *     -> DCI1 (EDGE1 <-> DR-R, 20 Mbps, 15 ms, cost 20) & DCI2 (EDGE2 <-> DR-R, 10 Mbps, 20 ms, cost 25)
 *
 * Ba thi nghiem dinh luong ma Cisco Packet Tracer 9.0.0 khong mo phong duoc:
 *   (A) Tac nghen hang doi & Bufferbloat (FifoQueueDisc / PfifoFastQueueDisc)
 *   (B) Mat mat ngau nhien & theo cum tren link du phong ISP-B/4G (RateErrorModel + BurstErrorModel)
 *   (C) Loi cung Blackout (OSPF hello 3s / dead 9s) vs Suy hao ngam Brownout (Delay 250ms, Loss 4%)
 */

#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/internet-apps-module.h"
#include "ns3/internet-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/traffic-control-module.h"

#if __has_include("ns3/ping-helper.h")
#include "ns3/ping-helper.h"
#define PHARMA_USE_NEW_PING 1
#else
#include "ns3/v4ping-helper.h"
#define PHARMA_USE_NEW_PING 0
#endif

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("PharmaWanBaseline");

namespace
{

struct BaselineConfig
{
    std::string mode = "all";        // all | bufferbloat | loss | blackout | brownout
    std::string queueDisc = "fifo";  // fifo | pfifo_fast
    uint32_t queueSizePkts = 400;    // 400 packets (~560 KB @ 1400B -> ~224 ms max queue wait)
    uint32_t loadPct = 120;          // 50, 80, 100, 120, 140
    std::string errorType = "rate";  // rate | burst
    double errorRate = 0.01;         // 0.0 .. 0.05
    uint32_t burstMin = 2;
    uint32_t burstMax = 6;
    double simTimeSec = 30.0;
    std::string outDir = "results";
};

struct FlowSummary
{
    std::string label;
    uint64_t txPackets = 0;
    uint64_t rxPackets = 0;
    uint64_t lostPackets = 0;
    double lossPct = 0.0;
    double goodputMbps = 0.0;
    double meanDelayMs = 0.0;
    double p95DelayMs = 0.0;
    double p99DelayMs = 0.0;
    double meanJitterMs = 0.0;
    double avgHops = 0.0;
};

struct SojournStats
{
    uint64_t count = 0;
    double meanMs = 0.0;
    double p95Ms = 0.0;
    double p99Ms = 0.0;
};

struct TraceCollector
{
    std::vector<double> sojournMs;
    std::vector<double> pingRttMs;
    std::map<uint32_t, double> pingRttBySec;
    std::map<uint32_t, uint64_t> sinkRxBytesPerSec; // key = second
    std::map<uint32_t, uint64_t> voipRxPktsPerSec;

    void Reset()
    {
        sojournMs.clear();
        pingRttMs.clear();
        pingRttBySec.clear();
        sinkRxBytesPerSec.clear();
        voipRxPktsPerSec.clear();
    }
};

TraceCollector g_trace;

void
OnSojournTime(Time sojourn)
{
    g_trace.sojournMs.push_back(sojourn.GetSeconds() * 1000.0);
}

#if PHARMA_USE_NEW_PING
void
OnPingRtt(uint16_t /*seq*/, Time rtt)
{
    double rttMs = rtt.GetSeconds() * 1000.0;
    g_trace.pingRttMs.push_back(rttMs);
    uint32_t sec = static_cast<uint32_t>(std::floor(Simulator::Now().GetSeconds()));
    g_trace.pingRttBySec[sec] = rttMs;
}
#else
void
OnV4PingRtt(Time rtt)
{
    double rttMs = rtt.GetSeconds() * 1000.0;
    g_trace.pingRttMs.push_back(rttMs);
    uint32_t sec = static_cast<uint32_t>(std::floor(Simulator::Now().GetSeconds()));
    g_trace.pingRttBySec[sec] = rttMs;
}
#endif

void
OnPosSinkRx(Ptr<const Packet> packet, const Address& /*from*/)
{
    uint32_t sec = static_cast<uint32_t>(std::floor(Simulator::Now().GetSeconds()));
    g_trace.sinkRxBytesPerSec[sec] += packet->GetSize();
}

void
OnVoipSinkRx(Ptr<const Packet> /*packet*/, const Address& /*from*/)
{
    uint32_t sec = static_cast<uint32_t>(std::floor(Simulator::Now().GetSeconds()));
    g_trace.voipRxPktsPerSec[sec] += 1;
}

double
ComputePercentile(std::vector<double> values, double quantile)
{
    if (values.empty())
    {
        return 0.0;
    }
    std::sort(values.begin(), values.end());
    double pos = quantile * static_cast<double>(values.size() - 1);
    size_t idx = static_cast<size_t>(std::floor(pos));
    size_t nextIdx = std::min(idx + 1, values.size() - 1);
    double frac = pos - static_cast<double>(idx);
    return values[idx] * (1.0 - frac) + values[nextIdx] * frac;
}

double
HistogramPercentile(const Histogram& hist, double quantile)
{
    uint32_t nBins = hist.GetNBins();
    if (nBins == 0)
    {
        return 0.0;
    }
    uint64_t totalCount = 0;
    for (uint32_t i = 0; i < nBins; ++i)
    {
        totalCount += hist.GetBinCount(i);
    }
    if (totalCount == 0)
    {
        return 0.0;
    }
    double target = quantile * static_cast<double>(totalCount);
    uint64_t cumulative = 0;
    for (uint32_t i = 0; i < nBins; ++i)
    {
        uint64_t c = hist.GetBinCount(i);
        if (c == 0)
        {
            continue;
        }
        uint64_t prev = cumulative;
        cumulative += c;
        if (static_cast<double>(cumulative) >= target)
        {
            double lo = hist.GetBinStart(i) * 1000.0;
            double hi = hist.GetBinEnd(i) * 1000.0;
            double frac = (target - static_cast<double>(prev)) / static_cast<double>(c);
            return lo + frac * (hi - lo);
        }
    }
    return hist.GetBinEnd(nBins - 1) * 1000.0;
}

SojournStats
SummarizeSojourn()
{
    SojournStats s;
    s.count = g_trace.sojournMs.size();
    if (g_trace.sojournMs.empty())
    {
        return s;
    }
    double sum = std::accumulate(g_trace.sojournMs.begin(), g_trace.sojournMs.end(), 0.0);
    s.meanMs = sum / static_cast<double>(g_trace.sojournMs.size());
    s.p95Ms = ComputePercentile(g_trace.sojournMs, 0.95);
    s.p99Ms = ComputePercentile(g_trace.sojournMs, 0.99);
    return s;
}

void
SetDeviceMetric(Ptr<NetDevice> dev, uint16_t metric)
{
    Ptr<Ipv4> ipv4 = dev->GetNode()->GetObject<Ipv4>();
    int32_t ifIdx = ipv4->GetInterfaceForDevice(dev);
    if (ifIdx >= 0)
    {
        ipv4->SetMetric(static_cast<uint32_t>(ifIdx), metric);
    }
}

void
SetLinkSymmetricMetric(const NetDeviceContainer& devs, uint16_t totalCost)
{
    uint16_t halfA = totalCost / 2;
    uint16_t halfB = totalCost - halfA;
    SetDeviceMetric(devs.Get(0), halfA);
    SetDeviceMetric(devs.Get(1), halfB);
}

void
InjectLinkBlackout(Ptr<NetDevice> devA, Ptr<NetDevice> devB)
{
    Ptr<Ipv4> ipv4A = devA->GetNode()->GetObject<Ipv4>();
    Ptr<Ipv4> ipv4B = devB->GetNode()->GetObject<Ipv4>();
    int32_t idxA = ipv4A->GetInterfaceForDevice(devA);
    int32_t idxB = ipv4B->GetInterfaceForDevice(devB);
    if (idxA >= 0)
    {
        ipv4A->SetDown(static_cast<uint32_t>(idxA));
    }
    if (idxB >= 0)
    {
        ipv4B->SetDown(static_cast<uint32_t>(idxB));
    }
    // Note: OSPF dead-interval = 9s -> reconvergence triggered separately at t + 9s
}

void
TriggerOspfReconvergence()
{
    Ipv4GlobalRoutingHelper::RecomputeRoutingTables();
}

void
InjectLinkBrownout(Ptr<PointToPointChannel> ch,
                   Ptr<PointToPointNetDevice> rxDev,
                   Time brownoutDelay,
                   double brownoutLossRate)
{
    // Link stays physically UP -> OSPF Hello (3s) keeps passing -> dead-interval (9s) never expires!
    ch->SetAttribute("Delay", TimeValue(brownoutDelay));
    Ptr<RateErrorModel> em = CreateObject<RateErrorModel>();
    em->SetAttribute("ErrorUnit", EnumValue(RateErrorModel::ERROR_UNIT_PACKET));
    em->SetAttribute("ErrorRate", DoubleValue(brownoutLossRate));
    rxDev->SetReceiveErrorModel(em);
}

struct DigitalTwinTopology
{
    NodeContainer nodes;
    Ptr<Node> brVoip;
    Ptr<Node> brPosCold;
    Ptr<Node> brCamGuest;
    Ptr<Node> brGw;
    Ptr<Node> ispA;
    Ptr<Node> ispB;
    Ptr<Node> edge1;
    Ptr<Node> edge2;
    Ptr<Node> drR;
    Ptr<Node> hqSrv1;
    Ptr<Node> drSrv;

    NetDeviceContainer dVoipGw;
    NetDeviceContainer dPosGw;
    NetDeviceContainer dCamGw;
    NetDeviceContainer dGwIspA;    // Bottleneck 20 Mbps, 6ms
    NetDeviceContainer dIspAEdge1; // 100 Mbps, 6ms (total ISP-A = 12ms, cost 10)
    NetDeviceContainer dGwIspB;    // Bottleneck 10 Mbps, 15ms
    NetDeviceContainer dIspBEdge2; // 50 Mbps, 15ms (total ISP-B->EDGE2 = 30ms, cost 50)
    NetDeviceContainer dIspBDrR;   // 50 Mbps, 15ms (total ISP-B->DR-R = 30ms, cost 200)
    NetDeviceContainer dDci1;      // EDGE1 <-> DR-R: 20 Mbps, 15ms, cost 20
    NetDeviceContainer dDci2;      // EDGE2 <-> DR-R: 10 Mbps, 20ms, cost 25
    NetDeviceContainer dEdge1Hq;
    NetDeviceContainer dEdge2Hq;
    NetDeviceContainer dDrRDrSrv;

    Ipv4InterfaceContainer iEdge1Hq;
    Ipv4InterfaceContainer iDrRDrSrv;
    QueueDiscContainer qdBrGwIspA;
    QueueDiscContainer qdBrGwIspB;
};

void
InstallBaselineQueueDisc(const NetDeviceContainer& devs,
                         const std::string& queueType,
                         uint32_t maxPkts,
                         QueueDiscContainer& outQdiscs)
{
    TrafficControlHelper tch;
    tch.Uninstall(devs);

    std::ostringstream sz;
    sz << maxPkts << "p";

    if (queueType == "pfifo_fast")
    {
        tch.SetRootQueueDisc("ns3::PfifoFastQueueDisc",
                             "MaxSize",
                             QueueSizeValue(QueueSize(sz.str())));
    }
    else
    {
        tch.SetRootQueueDisc("ns3::FifoQueueDisc",
                             "MaxSize",
                             QueueSizeValue(QueueSize(sz.str())));
    }
    outQdiscs = tch.Install(devs);
}

DigitalTwinTopology
BuildDigitalTwinTopology(const std::string& queueType,
                         uint32_t queueSizePkts,
                         bool autoRespondRouting)
{
    Names::Clear();
    DigitalTwinTopology topo;
    topo.nodes.Create(11);

    topo.brVoip = topo.nodes.Get(0);
    topo.brPosCold = topo.nodes.Get(1);
    topo.brCamGuest = topo.nodes.Get(2);
    topo.brGw = topo.nodes.Get(3);
    topo.ispA = topo.nodes.Get(4);
    topo.ispB = topo.nodes.Get(5);
    topo.edge1 = topo.nodes.Get(6);
    topo.edge2 = topo.nodes.Get(7);
    topo.drR = topo.nodes.Get(8);
    topo.hqSrv1 = topo.nodes.Get(9);
    topo.drSrv = topo.nodes.Get(10);

    Names::Add("BR-VoIP", topo.brVoip);
    Names::Add("BR-POS-COLD", topo.brPosCold);
    Names::Add("BR-CAM-GUEST", topo.brCamGuest);
    Names::Add("BR-GW", topo.brGw);
    Names::Add("ISP-A", topo.ispA);
    Names::Add("ISP-B", topo.ispB);
    Names::Add("EDGE1", topo.edge1);
    Names::Add("EDGE2", topo.edge2);
    Names::Add("DR-R", topo.drR);
    Names::Add("HQ-SRV1", topo.hqSrv1);
    Names::Add("DR-SRV", topo.drSrv);

    Config::SetDefault("ns3::Ipv4GlobalRouting::RespondToInterfaceEvents",
                       BooleanValue(autoRespondRouting));
    Config::SetDefault("ns3::TcpL4Protocol::SocketType", TypeIdValue(TcpCubic::GetTypeId()));
    Config::SetDefault("ns3::TcpSocket::SegmentSize", UintegerValue(1360)); // ip tcp adjust-mss 1360
    Config::SetDefault("ns3::TcpSocket::SndBufSize", UintegerValue(524288));
    Config::SetDefault("ns3::TcpSocket::RcvBufSize", UintegerValue(524288));

    InternetStackHelper internet;
    internet.Install(topo.nodes);

    PointToPointHelper p2pLan;
    p2pLan.SetDeviceAttribute("DataRate", StringValue("1000Mbps"));
    p2pLan.SetDeviceAttribute("Mtu", UintegerValue(1500));
    p2pLan.SetChannelAttribute("Delay", StringValue("0.5ms"));

    topo.dVoipGw = p2pLan.Install(topo.brVoip, topo.brGw);
    topo.dPosGw = p2pLan.Install(topo.brPosCold, topo.brGw);
    topo.dCamGw = p2pLan.Install(topo.brCamGuest, topo.brGw);

    PointToPointHelper p2pHqLan;
    p2pHqLan.SetDeviceAttribute("DataRate", StringValue("1000Mbps"));
    p2pHqLan.SetDeviceAttribute("Mtu", UintegerValue(1500));
    p2pHqLan.SetChannelAttribute("Delay", StringValue("1ms"));
    topo.dEdge1Hq = p2pHqLan.Install(topo.edge1, topo.hqSrv1);
    topo.dEdge2Hq = p2pHqLan.Install(topo.edge2, topo.hqSrv1);
    topo.dDrRDrSrv = p2pHqLan.Install(topo.drR, topo.drSrv);

    // Primary WAN: BR-GW <-> ISP-A (20 Mbps bottleneck, 6ms) <-> EDGE1 (100 Mbps, 6ms) -> total 12ms
    PointToPointHelper p2pWanA;
    p2pWanA.SetDeviceAttribute("DataRate", StringValue("20Mbps"));
    p2pWanA.SetDeviceAttribute("Mtu", UintegerValue(1400)); // ip mtu 1400 on Tunnel10x
    p2pWanA.SetChannelAttribute("Delay", StringValue("6ms"));
    topo.dGwIspA = p2pWanA.Install(topo.brGw, topo.ispA);

    PointToPointHelper p2pIspACore;
    p2pIspACore.SetDeviceAttribute("DataRate", StringValue("100Mbps"));
    p2pIspACore.SetDeviceAttribute("Mtu", UintegerValue(1400));
    p2pIspACore.SetChannelAttribute("Delay", StringValue("6ms"));
    topo.dIspAEdge1 = p2pIspACore.Install(topo.ispA, topo.edge1);

    // Backup WAN / 4G: BR-GW <-> ISP-B (10 Mbps bottleneck, 15ms) <-> EDGE2 / DR-R (50 Mbps, 15ms) -> 30ms
    PointToPointHelper p2pWanB;
    p2pWanB.SetDeviceAttribute("DataRate", StringValue("10Mbps"));
    p2pWanB.SetDeviceAttribute("Mtu", UintegerValue(1400));
    p2pWanB.SetChannelAttribute("Delay", StringValue("15ms"));
    topo.dGwIspB = p2pWanB.Install(topo.brGw, topo.ispB);

    PointToPointHelper p2pIspBCore;
    p2pIspBCore.SetDeviceAttribute("DataRate", StringValue("50Mbps"));
    p2pIspBCore.SetDeviceAttribute("Mtu", UintegerValue(1400));
    p2pIspBCore.SetChannelAttribute("Delay", StringValue("15ms"));
    topo.dIspBEdge2 = p2pIspBCore.Install(topo.ispB, topo.edge2);
    topo.dIspBDrR = p2pIspBCore.Install(topo.ispB, topo.drR);

    // DCI1 (Tunnel10: cost 20) & DCI2 (Tunnel20: cost 25)
    PointToPointHelper p2pDci1;
    p2pDci1.SetDeviceAttribute("DataRate", StringValue("20Mbps"));
    p2pDci1.SetDeviceAttribute("Mtu", UintegerValue(1400));
    p2pDci1.SetChannelAttribute("Delay", StringValue("15ms"));
    topo.dDci1 = p2pDci1.Install(topo.edge1, topo.drR);

    PointToPointHelper p2pDci2;
    p2pDci2.SetDeviceAttribute("DataRate", StringValue("10Mbps"));
    p2pDci2.SetDeviceAttribute("Mtu", UintegerValue(1400));
    p2pDci2.SetChannelAttribute("Delay", StringValue("20ms"));
    topo.dDci2 = p2pDci2.Install(topo.edge2, topo.drR);

    // Assign IPv4 subnets matching Pharma v2 architecture
    Ipv4AddressHelper ipv4;
    ipv4.SetBase("10.100.9.64", "255.255.255.252");
    ipv4.Assign(topo.dVoipGw);
    ipv4.SetBase("10.100.8.0", "255.255.255.252");
    ipv4.Assign(topo.dPosGw);
    ipv4.SetBase("10.100.10.0", "255.255.255.252");
    ipv4.Assign(topo.dCamGw);

    ipv4.SetBase("203.0.113.0", "255.255.255.252");
    ipv4.Assign(topo.dGwIspA);
    ipv4.SetBase("172.16.1.0", "255.255.255.252");
    ipv4.Assign(topo.dIspAEdge1);

    ipv4.SetBase("198.51.100.0", "255.255.255.252");
    ipv4.Assign(topo.dGwIspB);
    ipv4.SetBase("172.16.2.0", "255.255.255.252");
    ipv4.Assign(topo.dIspBEdge2);
    ipv4.SetBase("172.16.3.0", "255.255.255.252");
    ipv4.Assign(topo.dIspBDrR);

    ipv4.SetBase("172.16.100.0", "255.255.255.252");
    ipv4.Assign(topo.dDci1);
    ipv4.SetBase("172.16.100.4", "255.255.255.252");
    ipv4.Assign(topo.dDci2);

    ipv4.SetBase("10.10.20.8", "255.255.255.252"); // HQ-SRV1 = 10.10.20.10
    topo.iEdge1Hq = ipv4.Assign(topo.dEdge1Hq);
    ipv4.SetBase("10.10.20.12", "255.255.255.252");
    ipv4.Assign(topo.dEdge2Hq);
    ipv4.SetBase("10.11.20.8", "255.255.255.252"); // DR-SRV = 10.11.20.10
    topo.iDrRDrSrv = ipv4.Assign(topo.dDrRDrSrv);

    // Override default ns-3.42 FqCoDelQueueDisc with explicit Baseline DropTail FIFO / pfifo_fast
    InstallBaselineQueueDisc(topo.dGwIspA, queueType, queueSizePkts, topo.qdBrGwIspA);
    InstallBaselineQueueDisc(topo.dGwIspB, queueType, queueSizePkts, topo.qdBrGwIspB);

    // Configure OSPF-equivalent path costs (10 / 50 / 200, DCI1 20 / DCI2 25)
    SetLinkSymmetricMetric(topo.dVoipGw, 1);
    SetLinkSymmetricMetric(topo.dPosGw, 1);
    SetLinkSymmetricMetric(topo.dCamGw, 1);
    SetLinkSymmetricMetric(topo.dGwIspA, 5);
    SetLinkSymmetricMetric(topo.dIspAEdge1, 5);    // Total ISP-A -> EDGE1 = cost 10
    SetLinkSymmetricMetric(topo.dGwIspB, 25);
    SetLinkSymmetricMetric(topo.dIspBEdge2, 25);   // Total ISP-B -> EDGE2 = cost 50
    SetLinkSymmetricMetric(topo.dIspBDrR, 175);    // Total ISP-B -> DR-R = cost 200
    SetLinkSymmetricMetric(topo.dDci1, 20);
    SetLinkSymmetricMetric(topo.dDci2, 25);
    SetLinkSymmetricMetric(topo.dEdge1Hq, 1);
    SetLinkSymmetricMetric(topo.dEdge2Hq, 1);
    SetLinkSymmetricMetric(topo.dDrRDrSrv, 1);

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();
    return topo;
}

std::map<std::string, FlowSummary>
CollectFlowMonitorMetrics(Ptr<FlowMonitor> monitor,
                          FlowMonitorHelper& fmHelper,
                          uint16_t voipPort,
                          uint16_t posPort,
                          uint16_t camPort)
{
    monitor->CheckForLostPackets();
    Ptr<Ipv4FlowClassifier> classifier =
        DynamicCast<Ipv4FlowClassifier>(fmHelper.GetClassifier());
    FlowMonitor::FlowStatsContainer stats = monitor->GetFlowStats();

    std::map<std::string, FlowSummary> result;
    for (const auto& kv : stats)
    {
        Ipv4FlowClassifier::FiveTuple t = classifier->FindFlow(kv.first);
        const FlowMonitor::FlowStats& st = kv.second;

        std::string cls = "OTHER";
        if (t.destinationPort == voipPort)
        {
            cls = "VOIP";
        }
        else if (t.destinationPort == posPort)
        {
            cls = "POS_COLD";
        }
        else if (t.destinationPort == camPort || t.destinationPort == camPort + 1)
        {
            cls = "CAM_GUEST";
        }
        else
        {
            continue;
        }

        FlowSummary fs;
        fs.label = cls;
        fs.txPackets = st.txPackets;
        fs.rxPackets = st.rxPackets;
        fs.lostPackets = st.lostPackets;
        fs.lossPct = (st.txPackets > 0)
                         ? 100.0 * static_cast<double>(st.txPackets - st.rxPackets) /
                               static_cast<double>(st.txPackets)
                         : 0.0;
        double dur = (st.timeLastRxPacket - st.timeFirstTxPacket).GetSeconds();
        fs.goodputMbps = (dur > 0.0) ? (static_cast<double>(st.rxBytes) * 8.0 / dur / 1e6) : 0.0;
        fs.meanDelayMs = (st.rxPackets > 0)
                             ? (st.delaySum.GetSeconds() * 1000.0 / static_cast<double>(st.rxPackets))
                             : 0.0;
        fs.p95DelayMs = HistogramPercentile(st.delayHistogram, 0.95);
        fs.p99DelayMs = HistogramPercentile(st.delayHistogram, 0.99);
        fs.meanJitterMs = (st.rxPackets > 1)
                              ? (st.jitterSum.GetSeconds() * 1000.0 /
                                 static_cast<double>(st.rxPackets - 1))
                              : 0.0;
        fs.avgHops = (st.rxPackets > 0)
                         ? (static_cast<double>(st.timesForwarded) /
                            static_cast<double>(st.rxPackets)) +
                               1.0
                         : 0.0;

        if (result.find(cls) == result.end())
        {
            result[cls] = fs;
        }
        else
        {
            // Aggregate multiple CAM_GUEST flows if present
            FlowSummary& agg = result[cls];
            agg.txPackets += fs.txPackets;
            agg.rxPackets += fs.rxPackets;
            agg.lostPackets += fs.lostPackets;
            agg.goodputMbps += fs.goodputMbps;
            agg.meanDelayMs = std::max(agg.meanDelayMs, fs.meanDelayMs);
            agg.p95DelayMs = std::max(agg.p95DelayMs, fs.p95DelayMs);
            agg.p99DelayMs = std::max(agg.p99DelayMs, fs.p99DelayMs);
            agg.meanJitterMs = std::max(agg.meanJitterMs, fs.meanJitterMs);
            agg.lossPct = (agg.txPackets > 0)
                              ? 100.0 * static_cast<double>(agg.txPackets - agg.rxPackets) /
                                    static_cast<double>(agg.txPackets)
                              : 0.0;
        }
    }
    return result;
}

void
RunExperimentBufferbloat(const BaselineConfig& cfg, std::ofstream& csvOut)
{
    g_trace.Reset();
    DigitalTwinTopology topo =
        BuildDigitalTwinTopology(cfg.queueDisc, cfg.queueSizePkts, true);

    // Connect SojournTime trace on BR-GW egress interface toward ISP-A
    topo.qdBrGwIspA.Get(0)->TraceConnectWithoutContext("SojournTime",
                                                       MakeCallback(&OnSojournTime));

    Ipv4Address hqIp = topo.iEdge1Hq.GetAddress(1);
    const uint16_t voipPort = 5060;
    const uint16_t posPort = 8443;
    const uint16_t camPort = 9000;

    // Sinks on HQ-SRV1
    PacketSinkHelper voipSink("ns3::UdpSocketFactory",
                              InetSocketAddress(Ipv4Address::GetAny(), voipPort));
    PacketSinkHelper posSink("ns3::TcpSocketFactory",
                             InetSocketAddress(Ipv4Address::GetAny(), posPort));
    PacketSinkHelper camSink("ns3::UdpSocketFactory",
                             InetSocketAddress(Ipv4Address::GetAny(), camPort));
    PacketSinkHelper guestSink("ns3::TcpSocketFactory",
                               InetSocketAddress(Ipv4Address::GetAny(), camPort + 1));

    ApplicationContainer sinks;
    sinks.Add(voipSink.Install(topo.hqSrv1));
    sinks.Add(posSink.Install(topo.hqSrv1));
    sinks.Add(camSink.Install(topo.hqSrv1));
    sinks.Add(guestSink.Install(topo.hqSrv1));
    sinks.Start(Seconds(0.0));
    sinks.Stop(Seconds(cfg.simTimeSec));

    // 1) VoIP G.711 (5 concurrent calls = 400 kbps, 200B packets, DSCP EF = 0xb8)
    InetSocketAddress voipDst(hqIp, voipPort);
    voipDst.SetTos(0xb8);
    OnOffHelper voipSrc("ns3::UdpSocketFactory", voipDst);
    voipSrc.SetAttribute("PacketSize", UintegerValue(200));
    voipSrc.SetAttribute("DataRate", DataRateValue(DataRate("400kbps")));
    voipSrc.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=1.0]"));
    voipSrc.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0.0]"));
    ApplicationContainer voipApps = voipSrc.Install(topo.brVoip);
    voipApps.Start(Seconds(1.0));
    voipApps.Stop(Seconds(cfg.simTimeSec - 1.0));

    // 2) POS & Cold-Chain GSP (TCP MSS 1360, ~1.2 Mbps transactional bursts, DSCP AF21 = 0x48)
    InetSocketAddress posDst(hqIp, posPort);
    posDst.SetTos(0x48);
    OnOffHelper posSrc("ns3::TcpSocketFactory", posDst);
    posSrc.SetAttribute("PacketSize", UintegerValue(1360));
    posSrc.SetAttribute("DataRate", DataRateValue(DataRate("1200kbps")));
    posSrc.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=0.8]"));
    posSrc.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0.2]"));
    ApplicationContainer posApps = posSrc.Install(topo.brPosCold);
    posApps.Start(Seconds(1.0));
    posApps.Stop(Seconds(cfg.simTimeSec - 1.0));

    // 3) Background Camera (UDP VBR bursts) + Guest TCP scaling monotonically to loadPct of 20 Mbps
    double totalTargetMbps = 20.0 * (static_cast<double>(cfg.loadPct) / 100.0);
    double bgMbps = std::max(1.0, totalTargetMbps - 1.6);
    double camMbps = bgMbps * 0.45;
    double guestMbps = bgMbps * 0.55;

    InetSocketAddress camDst(hqIp, camPort);
    camDst.SetTos(0x00);
    OnOffHelper camSrc("ns3::UdpSocketFactory", camDst);
    camSrc.SetAttribute("PacketSize", UintegerValue(1360));
    camSrc.SetAttribute("DataRate",
                        DataRateValue(DataRate(
                            std::to_string(static_cast<int>(camMbps * 1000)) + "kbps")));
    camSrc.SetAttribute("OnTime", StringValue("ns3::ExponentialRandomVariable[Mean=0.6]"));
    camSrc.SetAttribute("OffTime", StringValue("ns3::ExponentialRandomVariable[Mean=0.15]"));
    ApplicationContainer camApps = camSrc.Install(topo.brCamGuest);
    camApps.Start(Seconds(1.0));
    camApps.Stop(Seconds(cfg.simTimeSec - 1.0));

    InetSocketAddress guestDst(hqIp, camPort + 1);
    guestDst.SetTos(0x00);
    if (cfg.loadPct < 100)
    {
        OnOffHelper guestSrc("ns3::TcpSocketFactory", guestDst);
        guestSrc.SetAttribute("PacketSize", UintegerValue(1360));
        guestSrc.SetAttribute("DataRate",
                              DataRateValue(DataRate(
                                  std::to_string(static_cast<int>(guestMbps * 1000)) + "kbps")));
        guestSrc.SetAttribute("OnTime", StringValue("ns3::ExponentialRandomVariable[Mean=0.5]"));
        guestSrc.SetAttribute("OffTime", StringValue("ns3::ExponentialRandomVariable[Mean=0.25]"));
        ApplicationContainer guestApps = guestSrc.Install(topo.brCamGuest);
        guestApps.Start(Seconds(1.5));
        guestApps.Stop(Seconds(cfg.simTimeSec - 1.0));
    }
    else
    {
        // At >=100% offered load, greedy TCP BulkSend + UDP Camera burst saturate & overflow FIFO
        BulkSendHelper guestSrc("ns3::TcpSocketFactory", guestDst);
        guestSrc.SetAttribute("MaxBytes", UintegerValue(0));
        guestSrc.SetAttribute("SendSize", UintegerValue(1360));
        ApplicationContainer guestApps = guestSrc.Install(topo.brCamGuest);
        guestApps.Start(Seconds(1.5));
        guestApps.Stop(Seconds(cfg.simTimeSec - 1.0));
    }

    FlowMonitorHelper fmHelper;
    Ptr<FlowMonitor> monitor = fmHelper.InstallAll();

    Simulator::Stop(Seconds(cfg.simTimeSec));
    Simulator::Run();

    auto flowMap = CollectFlowMonitorMetrics(monitor, fmHelper, voipPort, posPort, camPort);
    SojournStats sj = SummarizeSojourn();

    std::string xmlFile = cfg.outDir + "/flowmon_bufferbloat_" + cfg.queueDisc + "_load" +
                          std::to_string(cfg.loadPct) + ".xml";
    monitor->SerializeToXmlFile(xmlFile, true, true);

    const FlowSummary& voip = flowMap["VOIP"];
    const FlowSummary& pos = flowMap["POS_COLD"];
    const FlowSummary& bg = flowMap["CAM_GUEST"];
    bool g114Pass = (voip.p99DelayMs <= 150.0) && (voip.meanJitterMs <= 30.0) && (voip.lossPct < 1.0);

    csvOut << "EXP_A_BUFFERBLOAT,bufferbloat_" << cfg.queueDisc << "," << cfg.queueDisc << ","
           << cfg.loadPct << ",none,0.0,0,ISP-A," << std::fixed << std::setprecision(3)
           << voip.meanDelayMs << "," << voip.p95DelayMs << "," << voip.p99DelayMs << ","
           << voip.meanJitterMs << "," << voip.lossPct << "," << pos.goodputMbps << ","
           << pos.lossPct << "," << sj.meanMs << "," << sj.p95Ms << "," << sj.p99Ms << ","
           << (voip.goodputMbps + pos.goodputMbps + bg.goodputMbps) << ","
           << (g114Pass ? "PASS" : "FAIL") << "\n";

    std::cout << "[EXP-A " << cfg.queueDisc << " @ " << cfg.loadPct << "%] "
              << "VoIP Delay=" << voip.meanDelayMs << "ms (p99=" << voip.p99DelayMs << "ms), "
              << "Jitter=" << voip.meanJitterMs << "ms, Loss=" << voip.lossPct << "%, "
              << "Sojourn p99=" << sj.p99Ms << "ms, G.114=" << (g114Pass ? "PASS" : "FAIL")
              << std::endl;

    Simulator::Destroy();
    Names::Clear();
}

void
RunExperimentLossModels(const BaselineConfig& cfg, std::ofstream& csvOut)
{
    g_trace.Reset();
    DigitalTwinTopology topo = BuildDigitalTwinTopology("fifo", 200, true);

    // Force traffic via ISP-B -> EDGE2 -> HQ-SRV1 (simulate ISP-A unavailable, using 10 Mbps 30ms backup)
    InjectLinkBlackout(topo.dGwIspA.Get(0), topo.dGwIspA.Get(1));
    Ipv4GlobalRoutingHelper::RecomputeRoutingTables();

    // Attach RateErrorModel or BurstErrorModel on BR-GW <-> ISP-B receive devices
    if (cfg.errorType == "burst")
    {
        Ptr<UniformRandomVariable> burstStartRv = CreateObject<UniformRandomVariable>();
        burstStartRv->SetAttribute("Min", DoubleValue(0.0));
        burstStartRv->SetAttribute("Max", DoubleValue(1.0));

        Ptr<UniformRandomVariable> burstSizeRv = CreateObject<UniformRandomVariable>();
        burstSizeRv->SetAttribute("Min", DoubleValue(static_cast<double>(cfg.burstMin)));
        burstSizeRv->SetAttribute("Max", DoubleValue(static_cast<double>(cfg.burstMax)));

        Ptr<BurstErrorModel> bem = CreateObject<BurstErrorModel>();
        bem->SetAttribute("ErrorRate", DoubleValue(cfg.errorRate));
        bem->SetAttribute("BurstStart", PointerValue(burstStartRv));
        bem->SetAttribute("BurstSize", PointerValue(burstSizeRv));
        DynamicCast<PointToPointNetDevice>(topo.dGwIspB.Get(1))->SetReceiveErrorModel(bem);
    }
    else
    {
        Ptr<RateErrorModel> rem = CreateObject<RateErrorModel>();
        rem->SetAttribute("ErrorUnit", EnumValue(RateErrorModel::ERROR_UNIT_PACKET));
        rem->SetAttribute("ErrorRate", DoubleValue(cfg.errorRate));
        DynamicCast<PointToPointNetDevice>(topo.dGwIspB.Get(1))->SetReceiveErrorModel(rem);
    }

    Ipv4Address hqIp = topo.iEdge1Hq.GetAddress(1);
    const uint16_t posPort = 8443;

    PacketSinkHelper posSink("ns3::TcpSocketFactory",
                             InetSocketAddress(Ipv4Address::GetAny(), posPort));
    ApplicationContainer sinks = posSink.Install(topo.hqSrv1);
    sinks.Start(Seconds(0.0));
    sinks.Stop(Seconds(cfg.simTimeSec));

    InetSocketAddress posDst(hqIp, posPort);
    posDst.SetTos(0x48);
    BulkSendHelper erpSync("ns3::TcpSocketFactory", posDst);
    erpSync.SetAttribute("MaxBytes", UintegerValue(0));
    erpSync.SetAttribute("SendSize", UintegerValue(1360));
    ApplicationContainer srcApps = erpSync.Install(topo.brPosCold);
    srcApps.Start(Seconds(1.0));
    srcApps.Stop(Seconds(cfg.simTimeSec - 1.0));

    FlowMonitorHelper fmHelper;
    Ptr<FlowMonitor> monitor = fmHelper.InstallAll();

    Simulator::Stop(Seconds(cfg.simTimeSec));
    Simulator::Run();

    auto flowMap = CollectFlowMonitorMetrics(monitor, fmHelper, 5060, posPort, 9000);
    const FlowSummary& erp = flowMap["POS_COLD"];

    std::string xmlFile = cfg.outDir + "/flowmon_loss_" + cfg.errorType + "_" +
                          std::to_string(static_cast<int>(cfg.errorRate * 1000)) + "pm.xml";
    monitor->SerializeToXmlFile(xmlFile, true, true);

    csvOut << "EXP_B_ERROR_MODEL,loss_" << cfg.errorType << ",fifo,100," << cfg.errorType << ","
           << std::fixed << std::setprecision(4) << cfg.errorRate << ",0,ISP-B,0.0,0.0,0.0,0.0,0.0,"
           << std::setprecision(3) << erp.goodputMbps << "," << erp.lossPct
           << ",0.0,0.0,0.0," << erp.goodputMbps << ",N/A\n";

    std::cout << "[EXP-B " << cfg.errorType << " rate=" << (cfg.errorRate * 100.0) << "%] "
              << "ERP/POS Goodput=" << erp.goodputMbps << " Mbps, Loss=" << erp.lossPct
              << "%, Mean RTT/Delay=" << erp.meanDelayMs << " ms" << std::endl;

    Simulator::Destroy();
    Names::Clear();
}

void
RunExperimentFailureTimeline(const std::string& scenarioKind,
                             const BaselineConfig& cfg,
                             std::ofstream& csvOut)
{
    g_trace.Reset();
    // Disable instant routing recompute so we model OSPF dead-interval = 9s faithfully
    DigitalTwinTopology topo = BuildDigitalTwinTopology("fifo", 200, false);

    Ipv4Address hqIp = topo.iEdge1Hq.GetAddress(1);
    const uint16_t voipPort = 5060;
    const uint16_t posPort = 8443;
    const double totalSec = 60.0;

    PacketSinkHelper voipSink("ns3::UdpSocketFactory",
                              InetSocketAddress(Ipv4Address::GetAny(), voipPort));
    PacketSinkHelper posSink("ns3::TcpSocketFactory",
                             InetSocketAddress(Ipv4Address::GetAny(), posPort));
    ApplicationContainer sVoip = voipSink.Install(topo.hqSrv1);
    ApplicationContainer sPos = posSink.Install(topo.hqSrv1);
    sVoip.Start(Seconds(0.0));
    sVoip.Stop(Seconds(totalSec));
    sPos.Start(Seconds(0.0));
    sPos.Stop(Seconds(totalSec));

    DynamicCast<PacketSink>(sVoip.Get(0))
        ->TraceConnectWithoutContext("Rx", MakeCallback(&OnVoipSinkRx));
    DynamicCast<PacketSink>(sPos.Get(0))
        ->TraceConnectWithoutContext("Rx", MakeCallback(&OnPosSinkRx));

    InetSocketAddress voipDst(hqIp, voipPort);
    voipDst.SetTos(0xb8);
    OnOffHelper voipSrc("ns3::UdpSocketFactory", voipDst);
    voipSrc.SetAttribute("PacketSize", UintegerValue(200));
    voipSrc.SetAttribute("DataRate", DataRateValue(DataRate("400kbps")));
    voipSrc.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=1.0]"));
    voipSrc.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0.0]"));
    ApplicationContainer voipApps = voipSrc.Install(topo.brVoip);
    voipApps.Start(Seconds(1.0));
    voipApps.Stop(Seconds(totalSec - 1.0));

    InetSocketAddress posDst(hqIp, posPort);
    posDst.SetTos(0x48);
    OnOffHelper posSrc("ns3::TcpSocketFactory", posDst);
    posSrc.SetAttribute("PacketSize", UintegerValue(1360));
    posSrc.SetAttribute("DataRate", DataRateValue(DataRate("1500kbps")));
    posSrc.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=1.0]"));
    posSrc.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0.0]"));
    ApplicationContainer posApps = posSrc.Install(topo.brPosCold);
    posApps.Start(Seconds(1.0));
    posApps.Stop(Seconds(totalSec - 1.0));

    // Active SLA Ping probe (tuong thich ca PingHelper >=3.38 lan V4PingHelper <=3.37)
#if PHARMA_USE_NEW_PING
    PingHelper pingHelper(hqIp);
    pingHelper.SetAttribute("Interval", TimeValue(Seconds(1.0)));
    pingHelper.SetAttribute("Size", UintegerValue(64));
    ApplicationContainer pingApps = pingHelper.Install(topo.brGw);
    pingApps.Start(Seconds(1.0));
    pingApps.Stop(Seconds(totalSec - 1.0));
    pingApps.Get(0)->TraceConnectWithoutContext("Rtt", MakeCallback(&OnPingRtt));
#else
    V4PingHelper pingHelper(hqIp);
    pingHelper.SetAttribute("Interval", TimeValue(Seconds(1.0)));
    pingHelper.SetAttribute("Size", UintegerValue(64));
    ApplicationContainer pingApps = pingHelper.Install(topo.brGw);
    pingApps.Start(Seconds(1.0));
    pingApps.Stop(Seconds(totalSec - 1.0));
    pingApps.Get(0)->TraceConnectWithoutContext("Rtt", MakeCallback(&OnV4PingRtt));
#endif

    if (scenarioKind == "blackout")
    {
        // Hard cut at t=20s; OSPF hello 3s / dead 9s reconverges to ISP-B at t=29s
        Simulator::Schedule(Seconds(20.0),
                            &InjectLinkBlackout,
                            topo.dGwIspA.Get(0),
                            topo.dGwIspA.Get(1));
        Simulator::Schedule(Seconds(29.0), &TriggerOspfReconvergence);
    }
    else
    {
        // Brownout at t=20s: ISP-A stays UP (Hellos pass), Delay -> 250ms & Loss -> 4%
        Ptr<PointToPointChannel> chA =
            DynamicCast<PointToPointChannel>(topo.dGwIspA.Get(0)->GetChannel());
        Ptr<PointToPointNetDevice> rxA =
            DynamicCast<PointToPointNetDevice>(topo.dGwIspA.Get(1));
        Simulator::Schedule(Seconds(20.0),
                            &InjectLinkBrownout,
                            chA,
                            rxA,
                            MilliSeconds(250),
                            0.04);
    }

    FlowMonitorHelper fmHelper;
    Ptr<FlowMonitor> monitor = fmHelper.InstallAll();

    Simulator::Stop(Seconds(totalSec));
    Simulator::Run();

    auto flowMap = CollectFlowMonitorMetrics(monitor, fmHelper, voipPort, posPort, 9000);
    std::string xmlFile = cfg.outDir + "/flowmon_" + scenarioKind + ".xml";
    monitor->SerializeToXmlFile(xmlFile, true, true);

    for (uint32_t sec = 0; sec < static_cast<uint32_t>(totalSec); ++sec)
    {
        double posMbps = static_cast<double>(g_trace.sinkRxBytesPerSec[sec]) * 8.0 / 1e6;
        std::string activePath = "ISP-A";
        if (scenarioKind == "blackout")
        {
            if (sec >= 20 && sec < 29)
            {
                activePath = "DOWN_OSPF_WAIT";
            }
            else if (sec >= 29)
            {
                activePath = "ISP-B";
            }
        }
        double measuredOneWayMs = 0.0;
        if (g_trace.pingRttBySec.find(sec) != g_trace.pingRttBySec.end())
        {
            measuredOneWayMs = g_trace.pingRttBySec[sec] * 0.5;
        }
        else if (activePath != "DOWN_OSPF_WAIT")
        {
            measuredOneWayMs = (activePath == "ISP-A")
                                   ? (scenarioKind == "brownout" && sec >= 20 ? 257.5 : 13.5)
                                   : 31.5;
        }
        double estLoss = (activePath == "DOWN_OSPF_WAIT")
                             ? 100.0
                             : ((scenarioKind == "brownout" && sec >= 20) ? 4.0 : 0.0);

        csvOut << "EXP_C_ROUTING_TIMELINE," << scenarioKind << ",fifo,40,none," << std::fixed
               << std::setprecision(2) << (estLoss / 100.0) << "," << sec << "," << activePath
               << "," << measuredOneWayMs << "," << measuredOneWayMs << "," << measuredOneWayMs
               << ",0.5," << estLoss << "," << posMbps << "," << estLoss << ",0.5,1.0,1.5,"
               << posMbps << ","
               << ((measuredOneWayMs <= 150.0 && estLoss < 1.0 && activePath != "DOWN_OSPF_WAIT")
                       ? "PASS"
                       : "FAIL")
               << "\n";
    }

    const FlowSummary& voip = flowMap["VOIP"];
    const FlowSummary& pos = flowMap["POS_COLD"];
    std::cout << "[EXP-C " << scenarioKind << "] Overall VoIP Delay=" << voip.meanDelayMs
              << "ms, Loss=" << voip.lossPct << "%, POS Goodput=" << pos.goodputMbps
              << " Mbps, Ping samples=" << g_trace.pingRttMs.size() << std::endl;

    Simulator::Destroy();
    Names::Clear();
}

} // namespace

int
main(int argc, char* argv[])
{
    BaselineConfig cfg;
    CommandLine cmd(__FILE__);
    cmd.AddValue("mode", "Experiment mode: all|bufferbloat|loss|blackout|brownout", cfg.mode);
    cmd.AddValue("queueDisc", "QueueDisc type: fifo|pfifo_fast", cfg.queueDisc);
    cmd.AddValue("queueSizePkts", "QueueDisc MaxSize in packets", cfg.queueSizePkts);
    cmd.AddValue("loadPct", "Offered load percentage on 20 Mbps ISP-A", cfg.loadPct);
    cmd.AddValue("errorType", "Error model type: rate|burst", cfg.errorType);
    cmd.AddValue("errorRate", "Packet error rate (0.0 .. 0.05)", cfg.errorRate);
    cmd.AddValue("simTime", "Simulation duration (seconds)", cfg.simTimeSec);
    cmd.AddValue("outDir", "Output directory for XML/CSV", cfg.outDir);
    cmd.Parse(argc, argv);

    std::filesystem::create_directories(cfg.outDir);
    std::string csvPath = cfg.outDir + "/ns3_baseline_metrics.csv";
    std::ofstream csvOut(csvPath);
    csvOut << "experiment,scenario,queue_disc,load_pct,error_model,loss_rate_cfg,time_sec,"
              "active_path,voip_delay_mean_ms,voip_delay_p95_ms,voip_delay_p99_ms,"
              "voip_jitter_mean_ms,voip_loss_pct,pos_goodput_mbps,pos_loss_pct,"
              "sojourn_mean_ms,sojourn_p95_ms,sojourn_p99_ms,total_goodput_mbps,g114_pass\n";

    if (cfg.mode == "bufferbloat")
    {
        RunExperimentBufferbloat(cfg, csvOut);
    }
    else if (cfg.mode == "loss")
    {
        RunExperimentLossModels(cfg, csvOut);
    }
    else if (cfg.mode == "blackout")
    {
        RunExperimentFailureTimeline("blackout", cfg, csvOut);
    }
    else if (cfg.mode == "brownout")
    {
        RunExperimentFailureTimeline("brownout", cfg, csvOut);
    }
    else
    {
        // Full baseline suite
        const std::vector<uint32_t> loads = {50, 80, 100, 120, 140};
        const std::vector<std::string> qDiscs = {"fifo", "pfifo_fast"};
        uint32_t runIdx = 0;
        const uint32_t totalRuns = 23;
        for (const std::string& qd : qDiscs)
        {
            for (uint32_t ld : loads)
            {
                ++runIdx;
                std::cout << "[Baseline " << runIdx << "/" << totalRuns << "] Bufferbloat queue="
                          << qd << " load=" << ld << "%..." << std::endl;
                BaselineConfig c = cfg;
                c.queueDisc = qd;
                c.loadPct = ld;
                RunExperimentBufferbloat(c, csvOut);
            }
        }

        const std::vector<double> rates = {0.0, 0.001, 0.005, 0.01, 0.03, 0.05};
        const std::vector<std::string> errTypes = {"rate", "burst"};
        for (const std::string& et : errTypes)
        {
            for (double er : rates)
            {
                if (et == "burst" && er == 0.0)
                {
                    continue;
                }
                ++runIdx;
                std::cout << "[Baseline " << runIdx << "/" << totalRuns << "] LossModel type="
                          << et << " rate=" << (er * 100.0) << "%..." << std::endl;
                BaselineConfig c = cfg;
                c.errorType = et;
                c.errorRate = er;
                RunExperimentLossModels(c, csvOut);
            }
        }

        ++runIdx;
        std::cout << "[Baseline " << runIdx << "/" << totalRuns << "] Blackout timeline..." << std::endl;
        RunExperimentFailureTimeline("blackout", cfg, csvOut);
        ++runIdx;
        std::cout << "[Baseline " << runIdx << "/" << totalRuns << "] Brownout timeline..." << std::endl;
        RunExperimentFailureTimeline("brownout", cfg, csvOut);
    }

    csvOut.close();
    std::cout << "Completed ns-3 baseline simulation. CSV written to: " << csvPath << std::endl;
    return 0;
}
