#pragma once
#ifdef _WIN32
    #include <io.h>
    #define WRITE _write
#else
    #include <unistd.h>
    #define WRITE write
#endif
#define ALPHABET 27
#define GRAM_SIZE ALPHABET * ALPHABET * ALPHABET
#include <felix/types.h>
namespace standard {
    using vector = array<unsigned char, GRAM_SIZE>;
    template <typename T> requires __is_integral(T) [[nodiscard, gnu::always_inline, gnu::const]] inline constexpr T tolower(T c) noexcept {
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
    [[gnu::always_inline, gnu::nonnull]] inline void print(const char *__restrict text, size_t size) noexcept {
        do {
            auto written = WRITE(1, text, size);
            if (written <= 0) return;
            text += written;
            size -= static_cast<size_t>(written);
        } while (size > 0);
    }
    [[gnu::always_inline, gnu::nonnull]] inline void print(const char *__restrict text) noexcept {
        standard::print(text, standard::strlen(text));
    }
    [[nodiscard, gnu::always_inline, gnu::nonnull]] inline standard::vector to_vector(const char* text) {
        constexpr auto sym = [](char c) noexcept -> unsigned {
            c = standard::tolower(c);
            return (c >= 'a' && c <= 'z') ? unsigned(c - 'a') : 26u;
        };
        standard::vector grams{};
        unsigned a = 26, b = 26;
        for (const char* p = text;; ++p) {
            unsigned c = *p ? sym(*p) : 26u;
            if (a + b + c != 78) {
                auto& slot = grams[(a * ALPHABET + b) * ALPHABET + c];
                if (slot != 255) ++slot;
            }
            a = b;
            b = c;
            if ('\0' == *p) break;
        }
        return grams;
    }
    [[nodiscard, gnu::always_inline, gnu::hot]] inline constexpr unsigned int norm_sq(const standard::vector &__restrict vec) noexcept {
        unsigned int sum = 0;
        for (size_t i = 0; i < GRAM_SIZE; ++i) sum += unsigned(vec[i]) * unsigned(vec[i]);
        return sum;
    }
    [[nodiscard, gnu::always_inline, gnu::hot]] inline constexpr unsigned int dot(const standard::vector &__restrict a, const standard::vector &__restrict b) noexcept {
        unsigned int sum = 0;
        for (size_t i = 0; i < GRAM_SIZE; ++i) sum += unsigned(a[i]) * unsigned(b[i]);
        return sum;
    }
    [[nodiscard, gnu::always_inline, gnu::hot]] inline constexpr bool is_close(unsigned int dot, unsigned int sum1, unsigned int sum2, double similarity = 0.6) noexcept {
        if ((0 == sum1) | (0 == sum2)) return false;
        return double(dot) * dot >= similarity * similarity * double(sum1) * double(sum2);
    }
    [[gnu::always_inline, gnu::hot]] inline constexpr void generate(const standard::vector &__restrict grams, size_t length, rng &__restrict random, char *__restrict out) noexcept {
        constexpr auto sample_next = [](const standard::vector &__restrict grams, unsigned a, unsigned b, rng &__restrict random) noexcept -> unsigned {
            const unsigned base = (a * ALPHABET + b) * ALPHABET;
            unsigned total = 0;
            for (unsigned c = 0; c < ALPHABET; ++c) total += grams[base + c];
            if (0 == total) return 26u;
            unsigned r = random.below(total); // 0 .. 26 (total - 1)
            unsigned acc = 0;
            for (unsigned c = 0; c < ALPHABET; ++c) {
                acc += grams[base + c];
                if (r < acc) return c;
            }
            return 26u;
        };
        unsigned a = 26, b = 26;
        for (unsigned i = 0; i < GRAM_SIZE; ++i) if (grams[i]) {
            a = (i / (ALPHABET * ALPHABET)) % ALPHABET;
            b = (i / ALPHABET) % ALPHABET;
            break;
        }
        for (size_t i = 0; i < length; ++i) {
            unsigned c = sample_next(grams, a, b, random);
            out[i] = (c < 26u) ? char('a' + c) : ' ';
            a = b;
            b = c;
        }
        out[length] = '\0';
    }
}