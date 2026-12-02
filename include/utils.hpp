#pragma once
#include <charconv>
#include <optional>
#include <ranges>
#include <string_view>

namespace stdv = std::views;
constexpr auto to_sv = [](auto &&r) { return std::string_view(r.begin(), r.end()); };

template <typename T> constexpr std::optional<T> parse_number(std::string_view sv) {
  const auto first = sv.find_first_not_of(" \t\r\n");
  if (first == std::string_view::npos)
    return std::nullopt;
  const auto last = sv.find_last_not_of(" \t\r\n");
  sv = sv.substr(first, last - first + 1);

  T value = 0;
  auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value);

  if (ec == std::errc() && ptr == sv.data() + sv.size()) {
    return value;
  }
  return std::nullopt;
}

constexpr auto get_lines(const char *input_bytes) {
  return std::string_view(input_bytes, sizeof(input_bytes)) // wrap in view
         | stdv::split('\n')                                // break lines
         | stdv::transform(to_sv);                          // clunky adapter, thanks c++
}