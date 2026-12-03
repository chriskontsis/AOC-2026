#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

std::vector<int64_t> read_nums(const std::filesystem::path &path) {
  std::ifstream file(path);
  std::vector<int64_t> nums;
  int64_t val;

  while (file >> val) {
    nums.push_back(val);
  }

  return nums;
}

int main(int argc, char *argv[]) {
  const std::filesystem::path path = (argc > 1) ? argv[1] : "1/input.txt";
  auto nums = read_nums(path);

  std::unordered_map<int64_t, int32_t> freq;
  for (int v : nums)
    ++freq[v];

  using NumFreq = std::pair<int64_t, int64_t>;
  std::priority_queue<NumFreq, std::vector<NumFreq>, std::greater<>> pq;

  for (const auto &[num, f] : freq) {
    if (pq.size() < 3) {
      pq.emplace(NumFreq{f, num});
    } else if (pq.top().first < f) {
      pq.pop();
      pq.push(NumFreq{f, num});
    }
  }

  uint64_t mult = 1;
  while (!pq.empty()) {
    mult *= pq.top().second;
    pq.pop();
  }

  std::cout << mult << '\n';
}