#pragma once

#include <string_view>

namespace uin {

// Version du programme, par exemple "0.5.0".
[[nodiscard]] std::string_view version();

} // namespace uin
