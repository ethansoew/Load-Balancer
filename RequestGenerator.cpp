/**
 * @file RequestGenerator.cpp
 * @brief Implementation of the random request-generating functions declared
 * in RequestGenerator.h.
 */

#include "RequestGenerator.h"
#include <cstdlib>

// NOTE: srand() is called once in main.cpp so we get different random
// numbers each time we run the program. We don't call srand() in here.

std::string randomIP() {
    int a = rand() % 256;
    int b = rand() % 256;
    int c = rand() % 256;
    int d = rand() % 256;

    return std::to_string(a) + "." + std::to_string(b) + "." +
           std::to_string(c) + "." + std::to_string(d);
}

Request makeRandomRequest() {
    Request r;
    r.ipIn = randomIP();
    r.ipOut = randomIP();
    r.time = (rand() % 20) + 1;               // takes 1-20 clock cycles
    r.jobType = (rand() % 2 == 0) ? 'p' : 's'; // 50/50 processing vs streaming

    return r;
}