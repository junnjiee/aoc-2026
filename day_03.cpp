#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int main() {
  // read file input
  std::ifstream file {"./inputs/day_03.txt"};

  std::string row;
  std::vector<std::string> map;
  while (std::getline(file, row)) {
    map.push_back(row);
  }

  // part 1
  //
  // for each line, if its #, start loop from that # to the end of line
  // we can skip last row and last col
  // if another # found, check bottom L and R
  //   x coordinates keep the same, only need calc new y coord
  //   take difference between xL and xR, then add to y to get new y
  //   account for out of index on y axis

  int res {};

  for (int y = 0; y < map.size() - 1; ++y) {
    for (int xL = 0; xL < map[y].size() - 1; ++xL) {
      if (map[y][xL] == '.')
        continue;

      for (int xR = xL + 1; xR < map[y].size(); ++xR) {
        if (map[y][xR] == '.')
          continue;

        int y_new {xR - xL + y};
        if (y_new >= map.size())
          continue;

        if ((map[y_new][xL] == '#') && (map[y_new][xR] == '#'))
          ++res;
      }
    }
  }

  std::cout << res << "\n";

  // part 2
  //
  // separate algo for finding rotate squares only
  // means top L and R are on diff rows
  //
  // for each row's "#", we go through each element in the rows after curr row
  // if another "#" found, we do calculation to check if its a square
  //
  // to avoid counting the same square,
  // we count each square from exactly one edge,
  // since the same square can always be counted from 2 different edges

  int res2 {};

  for (int y1 = 0; y1 < map.size() - 1; ++y1) {
    for (int x1 = 0; x1 < map[y1].size() - 1; ++x1) {
      if (map[y1][x1] == '.')
        continue;

      for (int y2 = y1 + 1; y2 < map.size(); ++y2) {
        for (int x2 = 0; x2 < map[y2].size(); ++x2) {
          if (map[y2][x2] == '.')
            continue;

          // to avoid counting duplicate square, we only count from the edge where
          // the top left corner is lower than the top right
          if (x2 - x1 > 0)
            continue;

          int move_y = abs(x2 - x1);
          if ((y1 + move_y >= map.size()) || (y2 + move_y >= map.size()))
            continue;

          int move_x = y2 - y1;
          if ((x1 + move_x) < 0 || (x2 + move_x) < 0 ||
              (x1 + move_x) >= map[y1].size() || (x2 + move_x) >= map[y1].size())
            continue;

          if ((map[y1 + move_y][x1 + move_x]) == '#' && (map[y2 + move_y][x2 + move_x]) == '#') {
            ++res2;
          }
        }
      }
    }
  }

  std::cout << res2 << "\n";
}
