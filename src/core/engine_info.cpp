#include "chess/core/engine_info.hpp"

namespace chess {

std::string_view engine_version() noexcept {
    return VORTEX_VERSION;
}

std::string startup_message() {
    std::string message{engine_name};
    message += ' ';
    message += engine_version();
    return message;
}

}  // namespace chess
