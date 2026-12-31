#pragma once

#include <cstdint>

constexpr std::uint16_t load_be16(const unsigned char* p) {
  return static_cast<std::uint16_t>((p[0] << 8) | p[1]);
}

constexpr std::uint32_t load_be32(const unsigned char* p) {
  return (static_cast<std::uint32_t>(load_be16(p)) << 16) | load_be16(p + 2);
}

constexpr std::uint64_t load_be48(const unsigned char* p) {
  return (static_cast<std::uint64_t>(load_be32(p)) << 16) | load_be16(p + 4);
}

constexpr std::uint64_t load_be64(const unsigned char* p) {
  return (static_cast<std::uint64_t>(load_be32(p)) << 32) | load_be32(p + 4);
}

constexpr unsigned char kTest[] = {0x00, 0x24, 0x80, 0x00,
                                   0x00, 0x01, 0xFF, 0xFE};
static_assert(load_be16(kTest) == 36);
static_assert(load_be32(kTest) == 2392064);
static_assert(load_be32(kTest + 2) == 2147483649);
static_assert(load_be48(kTest) == 156766306305);
static_assert(load_be48(kTest + 2) == 140737488486398);
static_assert(load_be64(kTest) == 10273836650070014U);
