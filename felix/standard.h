#pragma once
#include <felix/types.h>
namespace standard {
    [[gnu::always_inline, gnu::const]] inline constexpr char tolower(char c) noexcept {
        constexpr const char b = 'a' - 'A';
        return (c >= 'A' && c <= 'Z') ? c + b : c;
    }
}