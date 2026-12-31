#pragma once
using size_t = decltype(sizeof(0));
template <typename T, size_t size> class matrix {
public:
    [[gnu::always_inline]] inline constexpr matrix& operator+=(const matrix &__restrict other) {
        for (size_t i = 0; i < size; ++i) for (size_t j = 0; j < size; ++j) mat[i][j] += other.mat[i][j];
        return *this;
    }
    [[gnu::always_inline]] inline constexpr matrix& operator-=(const matrix &__restrict other) {
        for (size_t i = 0; i < size; ++i) for (size_t j = 0; j < size; ++j) mat[i][j] -= other.mat[i][j];
        return *this;
    }
    [[gnu::hot]] inline constexpr matrix& operator*=(const matrix &__restrict other) {
        matrix result;
        for (size_t i = 0; i < size; ++i) for (size_t k = 0; k < size; ++k) for (size_t j = 0; j < size; ++j) result.mat[i][j] += mat[i][k] * other.mat[k][j];
        *this = result;
        return *this;
    }
    [[gnu::always_inline]] inline constexpr matrix operator+(const matrix &__restrict other) const noexcept {
        matrix result = *this;
        result += other;
        return result;
    }
    [[gnu::always_inline]] inline constexpr matrix operator-(const matrix &__restrict other) const noexcept {
        matrix result = *this;
        result -= other;
        return result;
    }
    inline constexpr matrix operator*(const matrix &__restrict other) const noexcept {
        matrix result = *this;
        result *= other;
        return result;
    }
private:
    T mat[size][size];
};
template <typename T, size_t _size> class array {
public:
    [[gnu::always_inline]] inline constexpr T& operator[](size_t index) noexcept {
        return vec[index];
    }
    [[gnu::always_inline]] inline constexpr const T& operator[](size_t index) const noexcept {
        return vec[index];
    }
    [[gnu::always_inline]] inline constexpr size_t size() const noexcept {
        return _size;
    }
    [[gnu::always_inline]] inline constexpr void fill(const T &__restrict value) noexcept {
        for (size_t i = 0; i < _size; ++i) vec[i] = value;
    }
    [[gnu::always_inline]] inline constexpr T* data() noexcept {
        return vec;
    }
    [[gnu::always_inline]] inline constexpr const T* data() const noexcept {
        return vec;
    }
private:
    T vec[_size]{}; // {} needed for constexpr, consteval & constinit, without it can't be made at compile-time
};
struct rng { // random generator type
    unsigned long long int s;
    explicit constexpr rng(unsigned long long int seed) noexcept : s(seed) {}
    [[nodiscard, gnu::always_inline]] inline unsigned long long int next() noexcept {
        unsigned long long int z = (s += 0x9E3779B97F4A7C15ull);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return z ^ (z >> 31);
    }
    [[nodiscard, gnu::always_inline]] inline unsigned below(unsigned n) noexcept {
        return unsigned((__uint128_t(next()) * n) >> 64);
    }
};