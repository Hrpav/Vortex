#pragma once

#include <string>
#include <string_view>

namespace chess {

inline constexpr std::string_view engine_name = "Vortex";

// The version comes from project() in the top-level CMakeLists.txt.
[[nodiscard]] std::string_view engine_version() noexcept;

// One-line message shown when the engine starts.
[[nodiscard]] std::string startup_message();

}  // namespace chess
