#ifndef LOAD_BALANCER_H
#define LOAD_BALANCER_H

#include <string>
#include <vector>
#include "Request.h"
#include "RequestQueue.h"
#include "WebServer.h"

/**
 * @brief What kind of jobs a LoadBalancer instance will accept.
 *
 * ALL             - accepts any job type and queues it for its own servers.
 * PROCESSING_ONLY - only meant to receive 'p' jobs (used when we split work
 *                   across a "processing" LoadBalancer and a "streaming" one).
 * STREAMING_ONLY  - only meant to receive 's' jobs.
 * ROUTER          - has no servers/queue of its own. Instead it just looks
 *                   at each request's jobType and forwards it to whichever
 *                   other LoadBalancer instance is set up to handle that type.
 */
enum class LBMode {
    ALL,
    PROCESSING_ONLY,
    STREAMING_ONLY,
    ROUTER
};

/**
 * @brief Manages a pool of WebServers and a RequestQueue, and simulates
 * the passing of clock cycles.
 *
 * You can create more than one LoadBalancer instance at the same time -
 * for example one in PROCESSING_ONLY mode, one in STREAMING_ONLY mode, and
 * a third in ROUTER mode that just hands each incoming request off to
 * whichever of the first two matches its job type.
 */
class LoadBalancer {
public:
    /**
     * @brief Builds a LoadBalancer and its starting pool of web servers.
     * @param name a short label used in log output, e.g. "Processing"
     * @param initialServerCount how many WebServers to create right away
     *        (ROUTER instances should pass 0, since they don't process
     *        anything themselves)
     * @param mode which job types this instance handles
     */
    LoadBalancer(const std::string &name, int initialServerCount, LBMode mode);

    /// @brief Deletes every dynamically allocated WebServer we own.
    ~LoadBalancer();

    /**
     * @brief Only used when mode == ROUTER. Tells this LoadBalancer which
     * other LoadBalancer instances to forward 'p' and 's' jobs to.
     */
    void setRoutes(LoadBalancer *processingLB, LoadBalancer *streamingLB);

    /**
     * @brief Adds a request to this LoadBalancer.
     * In ROUTER mode this forwards the request to the correct sub-LoadBalancer
     * instead of queueing it here.
     */
    void addRequest(const Request &req);

    /**
     * @brief Advances the simulation by one clock cycle:
     * hands waiting requests to any free servers, ticks every server forward,
     * and checks whether we should add/remove a server to match demand.
     */
    void tick();

    int getQueueSize() const;
    int getServerCount() const;
    int getCurrentTime() const;
    int getTotalServersAdded() const;
    int getTotalServersRemoved() const;
    const std::string &getName() const;

private:
    std::string name;
    LBMode mode;
    RequestQueue queue;
    std::vector<WebServer *> servers;
    int currentTime;
    int nextServerId;

    int totalServersAdded;
    int totalServersRemoved;
    int minServers;
    int maxServers;

    // only used in ROUTER mode
    LoadBalancer *processingRoute;
    LoadBalancer *streamingRoute;

    /// @brief Creates one new WebServer with `new` and adds it to servers.
    void addServer();

    /// @brief Finds one idle (not busy) server, `delete`s it, and removes it
    /// from servers. Does nothing if every server is currently busy.
    void removeIdleServer();

    /// @brief Looks at queue size vs. server count and decides whether to
    /// grow or shrink the server pool this cycle.
    void adjustServerCount();
};

#endif
