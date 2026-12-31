#pragma once
#ifdef _WIN32
    #include <io.h>
    #define WRITE _write
#else
    #include <unistd.h>
    #define WRITE write
#endif
#define ALPHABET 26
#define GRAM_SIZE ALPHABET * ALPHABET * ALPHABET
#include <felix/types.h>
namespace standard {
    using vector = array<unsigned int, GRAM_SIZE>;
    template <typename T> requires __is_integral(T) [[gnu::always_inline, gnu::const]] inline constexpr T tolower(T c) noexcept {
        constexpr const T b = 'a' - 'A';
        return (c >= 'A' && c <= 'Z') ? c + b : c;
    }
    [[nodiscard, gnu::always_inline, gnu::nonnull]] inline constexpr size_t strlen(const char *__restrict c) noexcept {
        if consteval {
            size_t s = 0;
            while (c[s]) ++s;
            return s;
        }
        return __builtin_strlen(c);
    }
    [[gnu::always_inline, gnu::nonnull]] inline void print(const char *text, size_t size) noexcept {
        do {
            auto written = WRITE(1, text, size);
            if (written <= 0) return;
            text += written;
            size -= static_cast<size_t>(written);
        } while (size > 0);
    }
    [[gnu::always_inline, gnu::nonnull]] inline void print(const char *text) noexcept {
        standard::print(text, standard::strlen(text));
    }
    [[gnu::always_inline]] standard::vector to_vector(const char* text) {
        standard::vector grams{};
        size_t len = standard::strlen(text);
        for (size_t i = 0; i + 2 < len; ++i) {
            int a = standard::tolower(text[i]) - 'a';
            int b = standard::tolower(text[i + 1]) - 'a';
            int c = standard::tolower(text[i + 2]) - 'a';
            if (a < 0 || a >= 26 || b < 0 || b >= 26 || c < 0 || c >= 26) continue; // skip which isn't characters between a-z
            int index = a * 26 * 26 + b * 26 + c;
            grams[index]++;
        }
        return grams;
    }
}