#ifndef REQUEST_H
#define REQUEST_H

#include <string>

/**
 * @brief A single web request that gets passed around the simulation.
 *
 * This is just a plain struct (not a full class) because a Request doesn't
 * really "do" anything on its own -- it's just a bundle of data that the
 * LoadBalancer and WebServer classes read and use.
 */
struct Request {
    std::string ipIn;   ///< IP address of whoever sent the request
    std::string ipOut;  ///< IP address the response should go back to
    int time;           ///< how many clock cycles it takes to process this request
    char jobType;        ///< 'p' = processing job, 's' = streaming job
};

#endif