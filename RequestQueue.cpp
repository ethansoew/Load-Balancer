/**
 * @file RequestQueue.cpp
 * @brief Implementation of the RequestQueue class declared in RequestQueue.h.
 */

#include "RequestQueue.h"

RequestQueue::RequestQueue() {
    // std::queue starts out empty on its own, nothing else to set up
}

void RequestQueue::enqueue(const Request &req) {
    requests.push(req);
}

Request RequestQueue::dequeue() {
    Request front = requests.front();
    requests.pop();
    return front;
}

bool RequestQueue::isEmpty() const {
    return requests.empty();
}

int RequestQueue::size() const {
    return static_cast<int>(requests.size());
}