
#include <print>
#ifndef INPUT_FILE_NAME
auto main() -> int { std::println("No input file provided during compilation"); }
#else
#include <algorithm>
#include <cstdint>

#include <ranges>

#include "utils.hpp"

#include <vector>

namespace stdr = std::ranges;
namespace stdv = std::views;

constexpr auto read_input() -> std::vector<uint32_t> {
  static constexpr char input_bytes[] = {
    #embed INPUT_FILE_NAME
  };

  // clang-format off
  return get_lines(input_bytes)
         | stdv::transform(parse_number<uint32_t>)                // convert to number
         | stdv::filter(&std::optional<uint32_t>::has_value)      // filter empty
         | stdv::transform([](const auto &opt) { return *opt; })  // get values
         | stdr::to<std::vector<uint32_t>>();
  // clang-format on
}

auto main() -> int {
  constexpr int num_to_take = 3;

  auto nums = read_input();
  stdr::sort(nums);

  auto chunks = stdv::chunk_by(nums, stdr::equal_to{}) | stdr::to<std::vector>();
  stdr::sort(chunks, stdr::greater{}, stdr::distance);
  {
    std::println("part 1:");
    const auto top_3 = chunks | stdv::take(num_to_take) | stdv::transform([](auto chunk) { return chunk.front(); });
    const int product = stdr::fold_left(top_3, 1, std::multiplies{});

    std::println("\tproduct: {} ", product);
    std::println("\tvalues {}", top_3);
  }
  {
    std::println("\npart 2:");
    const auto bot_3 =
        chunks | stdv::reverse | stdv::take(num_to_take) | stdv::transform([](auto chunk) { return chunk.front(); });
    const int product = stdr::fold_left(bot_3, 1, std::multiplies{});
    std::println("\tproduct: {} ", product);
    std::println("\tvalues {}", bot_3);
  }

  return 0;
}
#endif
