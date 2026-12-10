#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
  // read file input
  std::fstream file("./inputs/day_01.txt");
  std::string line {};

  // part 1
  //
  // top k most frequent elements in array
  // create hashmap of ids-counts
  // find highest count
  // create bucket of vectors where index are the counts
  // add ids to vector in the bucket according to their count
  // take 3 highest counts by iterating from back
  std::unordered_map<std::string, int> idCounts;
  while (std::getline(file, line)) {
    idCounts[line]++;
  }

  int maxCount = idCounts.begin()->second;
  for (const auto &entry : idCounts) {
    if (entry.second > maxCount) {
      maxCount = entry.second;
    }
  }

  std::vector<std::vector<std::string>> buckets(maxCount + 1);
  for (const auto &entry : idCounts) {
    buckets[entry.second].push_back(entry.first);
  }

  std::array<int, 3> vals;
  int cnt {0};
  for (auto it = buckets.rbegin(); it != buckets.rend(); it++) {
    if (cnt > 2) {
      break;
    }
    const std::vector<std::string> &bucket = *it;

    for (std::string id : bucket) {
      vals[cnt] = std::stoi(id);
      cnt++;
      if (cnt > 2) {
        break;
      }
    }
  }

  int res = vals[0] * vals[1] * vals[2];
  std::cout << res << "\n";

  // part 2
  //
  // use the same bucket but iterate from the front to get k elements
  std::array<int, 3> vals2;
  int cnt2 {0};
  for (std::vector<std::string> bucket : buckets) {
    if (cnt2 > 2) {
      break;
    }
    for (std::string id : bucket) {
      vals2[cnt2] = std::stoi(id);
      cnt2++;
      if (cnt2 > 2) {
        break;
      }
    }
  }
  int res2 = vals2[0] * vals2[1] * vals2[2];
  std::cout << res2 << "\n";
}
