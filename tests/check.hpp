#pragma once

#include <cstdlib>
#include <iostream>

// Minimal assertion that stays active in release builds, unlike assert().
#define CHECK(condition)                                                                    \
    do {                                                                                    \
        if (!(condition)) {                                                                 \
            std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #condition << '\n'; \
            std::exit(EXIT_FAILURE);                                                        \
        }                                                                                   \
    } while (false)
