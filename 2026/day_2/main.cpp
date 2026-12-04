#include <array>
#include <cctype>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

using namespace std;
const array<char, 6> COLORS{'r', 'o', 'y', 'g', 'b', 'v'};

int index_of(char c) {
  for (size_t i = 0; i < COLORS.size(); ++i) {
    if (c == COLORS[i])
      return i;
  }
  return -1;
}

int calculate_distance(vector<char> directions) {
  int total = static_cast<int>(COLORS.size());
  int total_distance{}, last_point{};

  for (char direction_ch : directions) {
    int target_idx = index_of(direction_ch);
    if (target_idx == -1) {
      continue;
    }
    int delta_till_the_end = (total - last_point);
    int total_steps_till_target = (delta_till_the_end + target_idx);
    if (total_steps_till_target > total) {
      total_steps_till_target = total_steps_till_target % total;
    }
    total_distance += total_steps_till_target;
    last_point = target_idx;
  }
  return total_distance;
}

vector<char> optimize_directions(vector<char> directions) {
  array<char, 6> optimized_order{'r', 'v', 'b', 'g', 'y', 'o'};
  vector<char> optimized_directions{};
  map<char, int> char_count{};
  for (char c : directions) {
    ++char_count[c];
  }
  for (char c : optimized_order) {
    int number_of_chars_to_add = char_count[c];
    optimized_directions.insert(optimized_directions.end(), char_count[c], c);
    // for (int i = 0; i < number_of_chars_to_add; i++) {
    //   optimized_directions.push_back(c);
    // }
  }
  return optimized_directions;
};

int main() {
  ifstream input_file("input.txt");
  if (!input_file) {
    cerr << "FAILED TO LOAD FILE input.txt";
    return 1;
  };

  vector<char> directions{};
  char target_char;
  while (input_file.get(target_char)) {
    if (isalpha(target_char)) {
      directions.push_back(target_char);
    }
  }
  auto total_distance = calculate_distance(directions);
  cout << total_distance << "\n";
  auto optimized_directions = optimize_directions(directions);

  auto total_optimized_distance = calculate_distance(optimized_directions);
  cout << total_optimized_distance;
  return 0;
}

// int main() {
//   int total_distance{}, last_point{};
//
//   ifstream input_file("input.txt");
//   if (!input_file) {
//     cerr << "FAILED TO LOAD FILE input.txt";
//     return 1;
//   };
//
//   char target_char;
//   while (input_file.get(target_char)) {
//     auto current_char = COLORS[last_point];
//
//     if (target_char == current_char) {
//       total_distance += COLORS.size();
//       last_point = index_of(target_char);
//       if (last_point == -1) {
//         cerr << "CHARACTER " << target_char << "IS NOT ONE OF roygbv";
//         return 1;
//       }
//     } else {
//       while (current_char != target_char and isalpha(target_char)) {
//         if (last_point == COLORS.size() - 1) {
//           last_point = 0;
//         } else {
//           last_point += 1;
//         }
//         current_char = COLORS[last_point];
//         total_distance += 1;
//       }
//     }
//   }
//   cout << total_distance;
//   return 0;
// }
