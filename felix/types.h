#pragma once
using size_t = decltype(sizeof(0));
template <typename T, size_t size> class matrix {
public:
    [[gnu::always_inline]] inline constexpr matrix& operator+=(const matrix& other) {
        for (size_t i = 0; i < size; ++i) for (size_t j = 0; j < size; ++j) mat[i][j] += other.mat[i][j];
        return *this;
    }
    [[gnu::always_inline]] inline constexpr matrix& operator-=(const matrix& other) {
        for (size_t i = 0; i < size; ++i) for (size_t j = 0; j < size; ++j) mat[i][j] -= other.mat[i][j];
        return *this;
    }
    [[gnu::hot]] inline constexpr matrix& operator*=(const matrix& other) {
        matrix result;
        for (size_t i = 0; i < size; ++i) for (size_t k = 0; k < size; ++k) for (size_t j = 0; j < size; ++j) result.mat[i][j] += mat[i][k] * other.mat[k][j];
        *this = result;
        return *this;
    }
    [[gnu::always_inline]] inline constexpr matrix operator+(const matrix& other) const noexcept {
        matrix result = *this;
        result += other;
        return result;
    }
    [[gnu::always_inline]] inline constexpr matrix operator-(const matrix& other) const noexcept {
        matrix result = *this;
        result -= other;
        return result;
    }
    inline constexpr matrix operator*(const matrix& other) const noexcept {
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
    [[gnu::always_inline]] inline constexpr void fill(const T& value) noexcept {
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