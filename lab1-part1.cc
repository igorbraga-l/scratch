

#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/internet-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/netanim-module.h"
#include <stdio.h>
#include <stdlib.h> 

 
 // Default Network Topology
 //
 //       10.1.1.0
 // n0 -------------- n1
 //    point-to-point
 //
 
 using namespace ns3;
 
 NS_LOG_COMPONENT_DEFINE("FirstScriptExample");
 
 int main(int argc, char* argv[])
 {  
   uint32_t nClients = 1;
   uint32_t nPackets = 1;

   CommandLine cmd(__FILE__);
   cmd.AddValue("nClients", "Number of client nodes", nClients);
   cmd.AddValue("nPackets", "Number of packets each client sends", nPackets);
   cmd.Parse(argc, argv);
   if (nClients > 5){nClients = 5;}
   if (nPackets > 5){nPackets = 5;}


   Time::SetResolution(Time::NS);
   LogComponentEnable("UdpEchoClientApplication", LOG_LEVEL_INFO);
   LogComponentEnable("UdpEchoServerApplication", LOG_LEVEL_INFO);

   NodeContainer nodes;
   nodes.Create(nClients + 1);

   InternetStackHelper stack;
   stack.Install(nodes);


   PointToPointHelper pointToPoint;
   pointToPoint.SetDeviceAttribute("DataRate", StringValue("5Mbps"));
   pointToPoint.SetChannelAttribute("Delay", StringValue("2ms"));

   Ipv4AddressHelper address;
   Ipv4InterfaceContainer serverInterfaces;
   address.SetBase("10.1.1.0", "255.255.255.0");
   
   
   for (uint32_t i = 0; i < nClients; ++i)
   {
   
       NetDeviceContainer devices = pointToPoint.Install(nodes.Get(0), nodes.Get(i + 1));
       Ipv4InterfaceContainer interfaces = address.Assign(devices);
   
       if (i == 0)
       {
           serverInterfaces = interfaces;
       }

       address.NewNetwork();
   }

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();
 
    UdpEchoServerHelper echoServer(9);
    echoServer.SetAttribute("Port", UintegerValue(15));
    ApplicationContainer serverApps = echoServer.Install(nodes.Get(0));
    serverApps.Start(Seconds(1));
    serverApps.Stop(Seconds(20));
    Ipv4Address serverAddress = serverInterfaces.GetAddress(0);
    

    for (uint32_t i = 0; i < nClients; ++i)
    {
        UdpEchoClientHelper echoClient(serverAddress, 15);
        echoClient.SetAttribute("MaxPackets",UintegerValue(nPackets));
        echoClient.SetAttribute("Interval", TimeValue(Seconds(1)));
        echoClient.SetAttribute("PacketSize", UintegerValue(1024));

        ApplicationContainer clientApps = echoClient.Install(nodes.Get(i + 1));

        Ptr<UniformRandomVariable> rand = CreateObject<UniformRandomVariable>();
        rand->SetAttribute("Min", DoubleValue(2));
        rand->SetAttribute("Max", DoubleValue(7));
        double startTime = rand->GetValue();
        
        clientApps.Start(Seconds(startTime));
        clientApps.Stop(Seconds(20));
    }
   
   Simulator::Stop(Seconds(20));
   Simulator::Run();
   Simulator::Destroy();
   return 0;

 }
 