// A double-to-string conversion library: https://github.com/vitaut/zmij/
//
// Copyright (c) 2025 - present, Victor Zverovich
// Distributed under the MIT license (see LICENSE) or alternatively
// the Boost Software License, Version 1.0.

#include "zmij-inl.h"

namespace zmij {
namespace detail {

template auto write_padded_digits(char*, uint32_t) noexcept -> int;
template auto write_padded_digits(char*, uint64_t) noexcept -> int;

template auto to_decimal(float value) noexcept -> dec_fp<>;
template auto to_decimal(double value) noexcept -> dec_fp<>;

template auto write(char* buffer, float value) noexcept -> char*;
template auto write(char* buffer, double value) noexcept -> char*;

template auto write_big(char* out, size_t n, double value, int precision,
                        format fmt) noexcept -> size_t;

template auto write_scientific(char* buffer, float value,
                               int precision) noexcept -> char*;
template auto write_scientific(char* buffer, double value,
                               int precision) noexcept -> char*;

template auto write_general(char* buffer, float value, int precision) noexcept
    -> char*;
template auto write_general(char* buffer, double value, int precision) noexcept
    -> char*;

template auto write_fixed(char* buffer, float value, int precision) noexcept
    -> char*;
template auto write_fixed(char* buffer, double value, int precision) noexcept
    -> char*;

template auto write_hex(char* buffer, double value, bool prefix) noexcept
    -> char*;
template auto write_hex(char* out, size_t n, double value, int precision,
                        bool prefix) noexcept -> size_t;

// long double instantiations, only needed when it differs from double; else
// the public wrappers forward long double to the double path.
#if LDBL_MANT_DIG != DBL_MANT_DIG && ZMIJ_USE_LONG_DOUBLE
template auto to_decimal_big(long double value) noexcept -> dec_fp<uint128_t>;
template auto write_big(char* out, size_t n, long double value) noexcept
    -> size_t;
template auto write_big(char* out, size_t n, long double value, int precision,
                        format fmt) noexcept -> size_t;
template auto write_hex(char* buffer, long double value, bool prefix) noexcept
    -> char*;
template auto write_hex(char* out, size_t n, long double value, int precision,
                        bool prefix) noexcept -> size_t;
#endif

}  // namespace detail
}  // namespace zmij
