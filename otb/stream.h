#pragma once

#include "file.h"

#if __cpp_lib_bit_cast
#include <bit>
#endif

template <class T> auto read(otb::iterator &first, const otb::iterator &last) {
  constexpr decltype(last - first) len = sizeof(T);

  std::array<char, len> buf;
  auto start = buf.begin();

  while (start != buf.end() and first < last) {
    if (*first == otb::detail::ESCAPE) {
      ++first;
    }
    *start = *first;
    ++first;
    ++start;
  }

  if (start != buf.end()) {
    throw std::invalid_argument("Not enough bytes to read.");
  }

#if __cpp_lib_bit_cast
  return std::bit_cast<T>(buf);
#else
  T out;
  std::memcpy(&out, buf.begin(), len);
  return out;
#endif
}

std::string read_string(otb::iterator &first, const otb::iterator &last, std::size_t len);
void skip(otb::iterator &first, const otb::iterator &last, int len);
