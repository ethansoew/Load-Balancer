/**
 * @file main.cpp
 * @brief Driver program for the load balancer simulation.
 *
 * Sets up three LoadBalancer instances (Processing, Streaming, and a Router
 * that forwards to the other two based on job type), builds an initial
 * queue of random requests, then runs the simulation for a user-chosen
 * number of clock cycles, injecting new random requests along the way.
 * Every cycle is written to a log file, and a summary is printed at the end.
 */

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include "Request.h"
#include "RequestGenerator.h"
#include "LoadBalancer.h"

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    int numServers;
    int numCycles;

    std::cout << "How many web servers total? ";
    std::cin >> numServers;

    std::cout << "How many clock cycles should the simulation run? ";
    std::cin >> numCycles;

    // Split the servers between a "Processing" LoadBalancer and a
    // "Streaming" LoadBalancer. A third LoadBalancer (ROUTER mode) owns no
    // servers itself - it just looks at each request's job type and
    // forwards it to whichever of the other two should handle it.
    int processingServers = numServers / 2;
    int streamingServers = numServers - processingServers;

    LoadBalancer processingLB("Processing", processingServers, LBMode::PROCESSING_ONLY);
    LoadBalancer streamingLB("Streaming", streamingServers, LBMode::STREAMING_ONLY);
    LoadBalancer router("Router", 0, LBMode::ROUTER);
    router.setRoutes(&processingLB, &streamingLB);

    std::ofstream logFile("loadbalancer.log");
    logFile << "Load Balancer Simulation Log" << std::endl;
    logFile << "Servers requested: " << numServers
            << " (Processing: " << processingServers
            << ", Streaming: " << streamingServers << ")" << std::endl;
    logFile << "Clock cycles requested: " << numCycles << std::endl;
    logFile << "----------------------------------------" << std::endl;

    // Build the initial full queue - usually servers * 100 requests.
    int initialRequestCount = numServers * 100;
    for (int i = 0; i < initialRequestCount; i++) {
        router.addRequest(makeRandomRequest());
    }

    // Remember the starting numbers so we can compare against them later
    // for the end-of-run summary.
    int startingQueueTotal = processingLB.getQueueSize() + streamingLB.getQueueSize();
    int startingServerTotal = processingLB.getServerCount() + streamingLB.getServerCount();

    std::cout << "Initial queue sizes -> Processing: " << processingLB.getQueueSize()
              << ", Streaming: " << streamingLB.getQueueSize() << std::endl;
    std::cout << "Initial server counts -> Processing: " << processingLB.getServerCount()
              << ", Streaming: " << streamingLB.getServerCount() << std::endl;

    // Scale incoming request rate with server count instead of a flat chance,
    // otherwise the queue drains to empty once there are enough servers to
    // out-process a fixed arrival rate. Requests take 1-20 cycles (avg ~10.5),
    // so this keeps arrivals roughly in line with how fast servers can work.
    double avgProcessingTime = 10.5;
    double arrivalsPerCycle = numServers / avgProcessingTime;
    int guaranteedArrivals = (int)arrivalsPerCycle;        // e.g. 2.4 -> add 2 every cycle
    int extraChance = (int)((arrivalsPerCycle - guaranteedArrivals) * 100); // + 40% chance of one more

    // Main simulation loop.
    for (int cycle = 1; cycle <= numCycles; cycle++) {
        // Add the guaranteed requests, then roll for the leftover fraction
        // so the average lands on arrivalsPerCycle.
        for (int i = 0; i < guaranteedArrivals; i++) {
            router.addRequest(makeRandomRequest());
        }
        if (rand() % 100 < extraChance) {
            router.addRequest(makeRandomRequest());
        }

        processingLB.tick();
        streamingLB.tick();
        router.tick();

        logFile << "Cycle " << cycle
                << " | Processing: queue=" << processingLB.getQueueSize()
                << " servers=" << processingLB.getServerCount()
                << " | Streaming: queue=" << streamingLB.getQueueSize()
                << " servers=" << streamingLB.getServerCount()
                << std::endl;
    }

    int endingQueueTotal = processingLB.getQueueSize() + streamingLB.getQueueSize();
    int endingServerTotal = processingLB.getServerCount() + streamingLB.getServerCount();
    int totalAdded = processingLB.getTotalServersAdded() + streamingLB.getTotalServersAdded();
    int totalRemoved = processingLB.getTotalServersRemoved() + streamingLB.getTotalServersRemoved();

    logFile << "----------------------------------------" << std::endl;
    logFile << "Summary" << std::endl;
    logFile << "Starting queue size (total): " << startingQueueTotal << std::endl;
    logFile << "Ending queue size (total): " << endingQueueTotal << std::endl;
    logFile << "Starting web servers (total): " << startingServerTotal << std::endl;
    logFile << "Ending web servers (total): " << endingServerTotal << std::endl;
    logFile << "Total web servers added: " << totalAdded << std::endl;
    logFile << "Total web servers removed: " << totalRemoved << std::endl;
    logFile.close();

    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Starting queue size (total): " << startingQueueTotal << std::endl;
    std::cout << "Ending queue size (total): " << endingQueueTotal << std::endl;
    std::cout << "Starting web servers (total): " << startingServerTotal << std::endl;
    std::cout << "Ending web servers (total): " << endingServerTotal << std::endl;
    std::cout << "Total web servers added: " << totalAdded << std::endl;
    std::cout << "Total web servers removed: " << totalRemoved << std::endl;
    std::cout << "Full per-cycle log written to loadbalancer.log" << std::endl;

    return 0;
}