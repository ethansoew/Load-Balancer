/**
 * @file LoadBalancer.cpp
 * @brief Implementation of the LoadBalancer class declared in LoadBalancer.h.
 */
#include "LoadBalancer.h"

// Thresholds that control when we grow/shrink the server pool.
// These are "waiting requests per server" averages, not hard counts, so the
// same LoadBalancer logic works whether it owns 2 servers or 20.
static const double HIGH_LOAD_PER_SERVER = 5.0; // above this -> add a server
static const double LOW_LOAD_PER_SERVER = 1.0;  // below this -> remove a server

LoadBalancer::LoadBalancer(const std::string &lbName, int initialServerCount, LBMode lbMode)
    : name(lbName), mode(lbMode), currentTime(0), nextServerId(1),
      totalServersAdded(0), totalServersRemoved(0), minServers(1),
      processingRoute(nullptr), streamingRoute(nullptr) {

    // cap growth at 5x the starting size (at least 5), just so a LoadBalancer
    // can't grow forever if the queue keeps piling up
    maxServers = (initialServerCount * 5 > 5) ? initialServerCount * 5 : 5;

    for (int i = 0; i < initialServerCount; i++) {
        addServer();
    }

    // addServer() bumps totalServersAdded, but these are our STARTING
    // servers, not ones added while the simulation was running - reset it.
    totalServersAdded = 0;
}

LoadBalancer::~LoadBalancer() {
    for (WebServer *server : servers) {
        delete server;
    }
    servers.clear();
}

void LoadBalancer::setRoutes(LoadBalancer *processingLB, LoadBalancer *streamingLB) {
    processingRoute = processingLB;
    streamingRoute = streamingLB;
}

void LoadBalancer::addRequest(const Request &req) {
    if (mode == LBMode::ROUTER) {
        if (req.jobType == 'p' && processingRoute != nullptr) {
            processingRoute->addRequest(req);
        } else if (req.jobType == 's' && streamingRoute != nullptr) {
            streamingRoute->addRequest(req);
        }
        return;
    }

    queue.enqueue(req);
}

void LoadBalancer::tick() {
    currentTime++;

    if (mode == LBMode::ROUTER) {
        return; // a router has no queue/servers of its own to advance
    }

    // hand the next waiting request to any server that is free
    for (WebServer *server : servers) {
        if (!server->isBusy() && !queue.isEmpty()) {
            Request next = queue.dequeue();
            server->startRequest(next);
        }
    }

    // move every server forward by one clock cycle
    for (WebServer *server : servers) {
        server->tick();
    }

    adjustServerCount();
}

void LoadBalancer::addServer() {
    servers.push_back(new WebServer(nextServerId));
    nextServerId++;
    totalServersAdded++;
}

void LoadBalancer::removeIdleServer() {
    for (size_t i = 0; i < servers.size(); i++) {
        if (!servers[i]->isBusy()) {
            delete servers[i];
            servers.erase(servers.begin() + i);
            totalServersRemoved++;
            return;
        }
    }
    // every server is busy right now - nothing safe to remove this cycle
}

void LoadBalancer::adjustServerCount() {
    int serverCount = static_cast<int>(servers.size());

    if (serverCount == 0) {
        addServer(); // never let a real LoadBalancer run with zero servers
        return;
    }

    double loadPerServer = static_cast<double>(queue.size()) / serverCount;

    if (loadPerServer > HIGH_LOAD_PER_SERVER && serverCount < maxServers) {
        addServer();
    } else if (loadPerServer < LOW_LOAD_PER_SERVER && serverCount > minServers) {
        removeIdleServer();
    }
}

int LoadBalancer::getQueueSize() const {
    return queue.size();
}

int LoadBalancer::getServerCount() const {
    return static_cast<int>(servers.size());
}

int LoadBalancer::getCurrentTime() const {
    return currentTime;
}

int LoadBalancer::getTotalServersAdded() const {
    return totalServersAdded;
}

int LoadBalancer::getTotalServersRemoved() const {
    return totalServersRemoved;
}

const std::string &LoadBalancer::getName() const {
    return name;
}