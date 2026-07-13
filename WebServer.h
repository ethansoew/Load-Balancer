#ifndef WEBSERVER_H
#define WEBSERVER_H

#include "Request.h"

/**
 * @brief One simulated web server.
 *
 * A WebServer can hold exactly one Request at a time. Every clock cycle the
 * LoadBalancer calls tick() on each server. tick() counts down the time left
 * on whatever request the server is working on. When the countdown hits 0,
 * the server becomes free again and is ready to ask the LoadBalancer for
 * another request.
 */
class WebServer {
public:
    /**
     * @brief Creates a new, empty (not busy) web server.
     * @param serverId a simple integer id so we can tell servers apart in logs
     */
    WebServer(int serverId);

    /// @return true if this server is currently working on a request
    bool isBusy() const;

    /**
     * @brief Gives this server a new request to work on.
     * Only call this when isBusy() is false.
     * @param req the request to start processing
     */
    void startRequest(const Request &req);

    /**
     * @brief Advances this server by one clock cycle.
     * If the server is busy, its remaining time goes down by 1.
     * When it reaches 0, the server finishes the request and becomes free.
     */
    void tick();

    /// @return this server's id number
    int getId() const;

    /// @return how many requests this server has fully completed so far
    int getCompletedCount() const;

private:
    int id;
    bool busy;
    Request currentRequest;
    int timeRemaining;
    int completedCount;
};

#endif