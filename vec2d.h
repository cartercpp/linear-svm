//
// Created by cartercpp on 7/19/26.
//

#ifndef LINEARSVM_VEC2D_H
#define LINEARSVM_VEC2D_H

#include <utility>
#include <concepts>

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T1, Number T2>
constexpr auto& operator+=(std::pair<T1, T1>& lArgRef, std::pair<T2, T2> rArg) noexcept
{
    lArgRef.first += rArg.first;
    lArgRef.second += rArg.second;
    return lArgRef;
}

template <Number T1, Number T2>
constexpr auto operator+(std::pair<T1, T1> lArg, std::pair<T2, T2> rArg) noexcept
{
    return lArg += rArg;
}

template <Number T1, Number T2>
constexpr auto& operator-=(std::pair<T1, T1>& lArgRef, std::pair<T2, T2> rArg) noexcept
{
    lArgRef.first -= rArg.first;
    lArgRef.second -= rArg.second;
    return lArgRef;
}

template <Number T1, Number T2>
constexpr auto operator-(std::pair<T1, T1> lArg, std::pair<T2, T2> rArg) noexcept
{
    return lArg -= rArg;
}

template <Number T1, Number T2>
constexpr auto operator*(std::pair<T1, T1> lArg, std::pair<T2, T2> rArg) noexcept
{
    return lArg.first * rArg.first + lArg.second * rArg.second;
}

template <Number T1, Number T2>
constexpr auto& operator*=(std::pair<T1, T1>& vecRef, T2 scalar) noexcept
{
    vecRef.first *= scalar;
    vecRef.second *= scalar;
    return vecRef;
}

template <Number T1, Number T2>
constexpr auto operator*(T1 scalar, std::pair<T2, T2> vec) noexcept
{
    return vec *= scalar;
}

template <Number T1, Number T2>
constexpr auto operator*(std::pair<T1, T1> vec, T2 scalar) noexcept
{
    return vec *= scalar;
}

template <Number T1, Number T2>
constexpr auto& operator/=(std::pair<T1, T1>& vecRef, T2 scalar) noexcept
{
    vecRef.first /= scalar;
    vecRef.second /= scalar;
    return vecRef;
}

template <Number T1, Number T2>
constexpr auto operator/(std::pair<T1, T1> vec, T2 scalar) noexcept
{
    return vec /= scalar;
}

#endif //LINEARSVM_VEC2D_H