#pragma once

#include <boost/container_hash/hash.hpp>
#include <cstdint>
#include <format>

namespace common {

struct Coords {
  constexpr Coords() = default;
  constexpr Coords(uint16_t x, uint16_t y, uint8_t z) : x{x}, y{y}, z{z} {}
  constexpr bool operator==(const Coords &rhs) const { return x == rhs.x and y == rhs.y and z == rhs.z; }

  uint16_t x = 0;
  uint16_t y = 0;
  uint8_t z = 0;
};

} // namespace common

template <> struct std::formatter<common::Coords> {
  constexpr auto parse(format_parse_context &ctx) {
    // Parse the presentation format and store it in the formatter:
    auto it = ctx.begin();
    auto end = ctx.end();

    // Check if reached the end of the range:
    if (it != end && *it != '}') {
      throw format_error("invalid format");
    }

    // Return an iterator past the end of the parsed range:
    return it;
  }

  auto format(const common::Coords &c, std::format_context &ctx) const { return std::format_to(ctx.out(), "({:d}, {:d}, {:d})", c.x, c.y, c.z); }
};

template <> struct std::hash<common::Coords> {
  size_t operator()(const common::Coords &coords) const {
    size_t seed = 0;
    boost::hash_combine(seed, coords.x);
    boost::hash_combine(seed, coords.y);
    boost::hash_combine(seed, coords.z);
    return seed;
  }
};
