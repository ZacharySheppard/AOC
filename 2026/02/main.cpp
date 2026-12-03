
#include <algorithm>
#include <iterator>
#include <print>
#include <span>
#include <vector>

#ifndef INPUT_FILE_NAME
auto main() -> int { std::println("No input file provided during compilation"); }
#else
#include <algorithm>
#include <array>
#include <print>
#include <ranges>
#include <string>
#include <vector>

namespace stdv = std::views;
namespace stdr = std::ranges;

constexpr auto read_input() -> std::span<const char> {
  static constexpr char input_bytes[] = {
    #embed INPUT_FILE_NAME
  };
  return input_bytes;
}
auto instructions = std::array{'r', 'o', 'y', 'g', 'b', 'v'};

auto solve(auto input) -> void {
  auto sequence = stdv::repeat(instructions) | stdv::join;
  auto find_next = [sequence, current = 0](const char c) mutable {
    auto segment = sequence | stdv::drop(current);
    auto next = stdr::find(stdr::next(segment.begin()), segment.end(), c);
    auto distance = stdr::distance(segment.begin(), next);
    current += distance;
    return distance;
  };

  auto distances = std::vector<int>{};
  stdr::transform(input, std::back_inserter(distances), find_next);
  const auto result = stdr::fold_left(distances, 0, std::plus<int>());
  std::println("{}", result);
}

auto solution_1() -> void {
  std::println("solution 1:");
  const auto input = read_input();
  solve(input);
}

auto solution_2() -> void {
  std::println("solution 2:");
  auto input = read_input() | stdr::to<std::string>();

  constexpr auto instructions = std::array{'r', 'v', 'b', 'g', 'y', 'o'};
  constexpr auto instructions_rank = [](std::span<const char> order) {
    std::array<int, 256> rank{};
    rank.fill(256);
    for (int i = 0; i < static_cast<int>(order.size()); ++i) {
      rank[static_cast<unsigned char>(order[i])] = i;
    }
    return rank;
  }(instructions);

  auto rank_input = [&instructions_rank](unsigned char c) { return instructions_rank[c]; };

  std::ranges::sort(input, {}, rank_input);
  solve(input);
}

auto main() -> int {
  solution_1();
  solution_2();
}
#endif
