#include <cstdlib>
#include <iostream>

#include "chess/core/engine_info.hpp"

int main() {
    if (chess::engine_version().empty()) {
        std::cerr << "engine_version() is empty\n";
        return EXIT_FAILURE;
    }

    const auto message = chess::startup_message();
    if (!message.starts_with(chess::engine_name) || !message.ends_with(chess::engine_version())) {
        std::cerr << "unexpected startup message: " << message << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
