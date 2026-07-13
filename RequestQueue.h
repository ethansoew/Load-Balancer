#ifndef REQUEST_QUEUE_H
#define REQUEST_QUEUE_H

#include <queue>
#include "Request.h"

/**
 * @brief A first-in-first-out queue of Request objects.
 *
 * This wraps the standard std::queue so the rest of our program only ever
 * has to think about "enqueue a request" / "dequeue a request" instead of
 * dealing with the STL queue directly everywhere.
 */
class RequestQueue {
public:
    RequestQueue();

    /// @brief Adds a request to the back of the queue.
    void enqueue(const Request &req);

    /**
     * @brief Removes and returns the request at the front of the queue.
     * Only call this if isEmpty() is false.
     * @return the request that was at the front of the queue
     */
    Request dequeue();

    /// @return true if there are no requests waiting
    bool isEmpty() const;

    /// @return how many requests are currently waiting in the queue
    int size() const;

private:
    std::queue<Request> requests;
};

#endif