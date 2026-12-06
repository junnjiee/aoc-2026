#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

int main() {
  // read file input
  std::fstream file("./inputs/day_02.txt");
  std::string instruction;
  std::getline(file, instruction);

  // part 1
  //
  // keep track of curr point & number of steps taken
  // iterate through each point in instruction
  // find out how many steps from curr point to next point
  // (next point - curr point)
  // if x <= 0, 6 - x to get steps
  std::unordered_map<char, int> waypoints{
      {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
  };

  int dist = 0;
  char curr = 'r';
  for (char ch : instruction) {
    int diff = waypoints[ch] - waypoints[curr];
    if (diff <= 0) {
      diff += 6;
    }
    dist += diff;
    curr = ch;
  }

  std::cout << dist << "\n";

  // part 2
  //
  // count all occurrences of each point in a hashmap
  // for 'r', 6 x num_red
  // go next furthest, in this order [r v b g y o]
  // 'v' onwards, take 6 x (num_occur - 1)
  // then add next - curr (+6 since itll always be negative)
  std::unordered_map<char, int> counts;
  for (char ch : instruction) {
    counts[ch]++;
  }

  char order[6] = {'r', 'v', 'b', 'g', 'y', 'o'};
  char curr2 = 'r';
  int max_dist = 0;

  for (char ch : order) {
    if (counts[ch] == 0) {
      continue;
    }
    max_dist += (counts[ch] - 1) * 6;

    int diff = waypoints[ch] - waypoints[curr2];
    if (diff <= 0) {
      diff += 6;
    }
    max_dist += diff;
    curr2 = ch;
  }

  std::cout << max_dist << "\n";
}
