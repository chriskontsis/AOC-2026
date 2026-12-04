#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <iostream>

/*****************************************
READ INPUT COMOPILE TIME (C++26)
*****************************************/
inline constexpr char raw_inpt[] = {
#embed "input.txt"
};

consteval std::size_t countNums() {
  size_t count = 0;
  bool in_num = false;

  for (char c : raw_inpt) {
    if (c >= '0' && c <= '9') {
      if (!in_num) {
        ++count;
        in_num = true;
      }
    } else {
      in_num = false;
    }
  }

  return count;
}

template <std::size_t N> consteval std::array<int64_t, N> parseAll() {
  std::array<int64_t, N> result{};
  size_t idx = 0;
  int64_t cur = 0;
  bool in_num = false;

  for (char c : raw_inpt) {
    if (c >= '0' && c <= '9') {
      cur = cur * 10 + (c - '0');
      in_num = true;
    } else if (in_num) {
      result[idx++] = cur;
      cur = 0;
      in_num = false;
    }
  }

  if (in_num) {
    result[idx++] = cur;
  }

  return result;
}
inline constexpr auto nums = parseAll<countNums()>();

/*****************************************
COMOPILE TIME TOP K
*****************************************/
struct FreqNum {
  int64_t val{};
  int64_t cnt{};

  // min heap compare
  constexpr bool operator>(const FreqNum &other) const noexcept {
    return cnt > other.cnt;
  }
};

template <std::size_t N>
consteval uint64_t top3FrequentMult(std::array<int64_t, N> data) {
  std::ranges::sort(data);
  std::array<FreqNum, 4> heap{};
  size_t sz = 0;

  auto pushTop3 = [&](FreqNum entry) {
    heap[sz++] = entry;
    std::ranges::push_heap(heap.begin(), heap.begin() + sz, std::greater<>{});
    if (sz > 3) {
      std::ranges::pop_heap(heap.begin(), heap.begin() + sz, std::greater<>{});
      --sz;
    }
  };

  int64_t cur_val = data[0];
  int64_t cnt = 1;

  for (std::size_t i = 1; i < N; ++i) {
    if (data[i] == cur_val) {
      ++cnt;
    } else {
      pushTop3({cur_val, cnt});
      cur_val = data[i];
      cnt = 1;
    }
  }

  pushTop3({cur_val, cnt});

  int64_t ans{1};
  for (std::size_t i = 0; i < sz; ++i) {
    ans *= heap[i].val;
  }
  return ans;
}
inline constexpr auto top3 = top3FrequentMult(nums);

int main() { static_assert(top3 == 206750750, "invalid"); }