#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

int main() {
  // RAII: the file closes itself when input_file goes out of scope (like
  // Python's `with open()`). A stream used as a condition is true if -> it
  // opened or the last read succeeded.
  std::ifstream input_file("input.txt");
  if (!input_file) {
    std::cerr << "FAILED TO OPEN input.txt\n";
    return 1;
  }

  // std::map keeps keys sorted, so iteration order is predictable.
  // `input_file >> n` skips whitespace, reads the next int into n, and returns
  // the stream. the loop stops when a read fails (end of file or a non-number).
  // counts[n] inserts n with value 0 if missing (like defaultdict(int)), then
  // ++ increments it.
  std::map<int, int> counts{};
  for (int n; input_file >> n;) {
    ++counts[n];
  }

  // Copy the (number, count) pairs into a vector, because a map can't be
  // re-sorted by value.
  std::vector<std::pair<int, int>> by_freq(counts.begin(), counts.end());
  if (by_freq.size() < 3) {
    std::cerr << "NEED AT LEAST 3 NUMBERS\n";
    return 1;
  }

  // Lambda, like Python's `lambda`. `const auto&` = read-only reference: no
  // copy, any type.
  auto compare_seconds = [](const auto &a, const auto &b) {
    return a.second < b.second;
  };

  // Sort by count, ascending. stable_sort keeps tied counts in key order, so
  // results are repeatable.
  std::stable_sort(by_freq.begin(), by_freq.end(), compare_seconds);

  int lowest_first = by_freq[0].first;
  int lowest_second = by_freq[1].first;
  int lowest_third = by_freq[2].first;

  // end() points one past the last element, so end()[-1] is the last, like
  // Python's v[-1].
  int highest_first = by_freq.end()[-1].first;
  int highest_second = by_freq.end()[-2].first;
  int highest_third = by_freq.end()[-3].first;

  // 1LL makes the multiplication use long long; int * int * int can overflow.
  auto most_freq_three_multiplied =
      1LL * highest_first * highest_second * highest_third;
  std::cout << "MOST FREQ THREE MUL: " << most_freq_three_multiplied << "\n";
  auto least_freq_three_multiplied =
      1LL * lowest_first * lowest_second * lowest_third;
  std::cout << "LEAST FREQ THREE MUL: " << least_freq_three_multiplied << "\n";
  return 0;
}
