// Integer formatting for zmij: https://github.com/vitaut/zmij/
//
// Copyright (c) 2025 - present, Victor Zverovich
// Distributed under the MIT license (see LICENSE) or alternatively
// the Boost Software License, Version 1.0.
//
// Self-contained: shares only zmij.h with the floating-point implementation.
// Kernels are selected by ISA: NEON, SSE4.1 (+ AVX2 wide paths and an FMA
// float-reciprocal kernel for the u128 top block), plain SSE2, and a scalar
// SWAR fallback.

#include "zmij-int-inl.h"

namespace zmij {
namespace detail {

#if ZMIJ_USE_IFMA
extern const bool ifma_enabled =
    __builtin_cpu_supports("avx512f") && __builtin_cpu_supports("avx512vl") &&
    __builtin_cpu_supports("avx512bw") && __builtin_cpu_supports("avx512dq") &&
    __builtin_cpu_supports("avx512ifma");

namespace {

ZMIJ_IFMA_TARGET ZMIJ_NOINLINE auto write_ifma(char* out,
                                               uint64_t value) noexcept
    -> char* {
  return itoa::ifma::write(out, value, itoa::static_data);
}

}  // namespace
#else
extern const bool ifma_enabled = false;
#endif

auto write_branchy(char* out, uint64_t value) noexcept -> char* {
#if ZMIJ_USE_IFMA
  if (ifma_enabled) return write_ifma(out, value);
#endif
  return itoa::write_branchy(out, value, itoa::static_data);
}

auto write_exact(char* out, uint64_t value, int len) noexcept -> char* {
#if ZMIJ_USE_IFMA
  if (ifma_enabled) return write_ifma(out, value);
#endif
  return itoa::write_exact(out, value, uint64_t(len), itoa::static_data);
}

template auto write_unsigned(char* out, uint32_t value) noexcept -> char*;
template auto write_unsigned(char* out, uint64_t value) noexcept -> char*;
template auto write_signed(char* out, int32_t value) noexcept -> char*;
template auto write_signed(char* out, int64_t value) noexcept -> char*;
#if ZMIJ_USE_INT128
template auto write_unsigned(char* out, uint128_t value) noexcept -> char*;
template auto write_signed(char* out, __int128 value) noexcept -> char*;
#endif

}  // namespace detail
}  // namespace zmij
