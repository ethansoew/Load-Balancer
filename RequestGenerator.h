#ifndef REQUEST_GENERATOR_H
#define REQUEST_GENERATOR_H

#include <string>
#include "Request.h"

/**
 * @brief Builds one random-looking IPv4 address string, e.g. "192.168.4.201".
 * @return the random IP as a string
 */
std::string randomIP();

/**
 * @brief Builds one fully random Request: random ipIn, random ipOut,
 * a random processing time, and a random job type ('p' or 's').
 * @return a new Request filled with random values
 */
Request makeRandomRequest();

#endif