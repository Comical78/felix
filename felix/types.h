#pragma once
using int32_t = signed int;
using uint32_t = unsigned int;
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