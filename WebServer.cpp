/**
 * @file WebServer.cpp
 * @brief Implementation of the WebServer class declared in WebServer.h.
 */

#include "WebServer.h"

WebServer::WebServer(int serverId) {
    id = serverId;
    busy = false;
    timeRemaining = 0;
    completedCount = 0;
}

bool WebServer::isBusy() const {
    return busy;
}

void WebServer::startRequest(const Request &req) {
    currentRequest = req;
    timeRemaining = req.time;
    busy = true;
}

void WebServer::tick() {
    if (!busy) {
        return; // nothing to do, server is idle
    }

    timeRemaining--;

    if (timeRemaining <= 0) {
        busy = false;       // done! server can take a new request now
        completedCount++;
    }
}

int WebServer::getId() const {
    return id;
}

int WebServer::getCompletedCount() const {
    return completedCount;
}