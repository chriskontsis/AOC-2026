#include <array>
#include <cstddef>
#include <string_view>

/**********************************
Read in input at compile time
***********************************/
constexpr char raw_inpt[] = {
#embed "input.txt"
};

/**********************************
Mapping Colors at Compile Time
***********************************/
constexpr std::array<char, 6> waypoints{'r', 'o', 'y', 'g', 'b', 'v'};
consteval auto makeCharMap(std::string_view chars) noexcept {
  std::array<int8_t, 256> color_map;
  color_map.fill(-1);

  for (std::size_t i = 0; i < chars.size(); ++i)
    color_map[static_cast<unsigned char>(chars[i])] = static_cast<int8_t>(i);

  return color_map;
}
constexpr auto color_map = makeCharMap("roygbv");

constexpr int8_t lookupChar(char c) noexcept {
  return color_map[static_cast<unsigned char>(c)];
}

/**********************************
Find Distance
***********************************/
consteval auto findDistance() {
  int64_t total_distance{0};
  char current_char = 'r';
  const int totalChars = 6;

  for (char c : raw_inpt) {
    if (c == '\n')
      continue;

    auto current_pos = lookupChar(current_char);
    auto next_pos = lookupChar(c);

    total_distance +=
        ((next_pos - current_pos - 1 + totalChars) % totalChars) + 1;

    current_char = c;
  }

  return total_distance;
}

constexpr auto distance = findDistance();

int main() { static_assert(distance == 3969, "you dumb af"); }