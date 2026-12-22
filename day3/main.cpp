#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int count_squares(std::vector<std::vector<char>> &forest_vec) {
  size_t rows = forest_vec.size();
  size_t cols = forest_vec[0].size();
  int result = 0;
  // Can start from a 2x2 square upwards.
  // Then goes up to a rowsxcols size square.
  // For each nxn square size, iterate through all the rows and cols to see there is a hash at the
  // right locations.
  for (size_t n = 2; n <= rows; ++n) {
    for (size_t i = 0; i <= rows - n; ++i) {
      for (size_t j = 0; j <= cols - n; ++j) {
        // check all four corners of the square.
        char top_left = forest_vec[i][j];
        char top_right = forest_vec[i][j + n - 1];
        char bottom_left = forest_vec[i + n - 1][j];
        char bottom_right = forest_vec[i + n - 1][j + n - 1];

        if (top_left == '#' && top_right == '#' && bottom_left == '#' && bottom_right == '#') {
          ++result;
        }
      }
    }
  }
  return result;
}

int count_all_squares(std::vector<std::vector<char>> &forest_vec) {
  size_t rows = forest_vec.size();
  size_t cols = forest_vec[0].size();
  int result = 0;

  for (size_t n = 2; n <= rows; ++n) {
    for (size_t i = 0; i <= rows - n; ++i) {
      for (size_t j = 0; j <= cols - n; ++j) {
        // Look at the outer bounding square, then search for the '#' and check all corresponding
        // locations. Have to do this for all # found on first row.
        for (size_t k = j; k < j + n - 1; ++k) {
          if (forest_vec[i][k] != '#') {
            continue;
          }

          int dist_from_top_left = k - j;

          char pos_0 = forest_vec[i][k];
          char pos_1 = forest_vec[i + dist_from_top_left][j + n - 1];
          char pos_2 = forest_vec[i + n - 1][j + n - 1 - dist_from_top_left];
          char pos_3 = forest_vec[i + n - 1 - dist_from_top_left][j];

          if (pos_0 == '#' && pos_1 == '#' && pos_2 == '#' && pos_3 == '#') {
            ++result;
          }
        }
      }
    }
  }

  return result;
}

int main() {
  // std::ifstream forest_file("test1.txt");
  // std::ifstream forest_file("test3.txt");
  // std::ifstream forest_file("test5.txt");
  std::ifstream forest_file("puzzle_input.txt");

  if (!forest_file.is_open()) {
    std::cerr << "Could not open file" << std::endl;
    return 1;
  }

  std::vector<std::vector<char>> forest_vec;
  std::string line;
  int row = 0;
  while (std::getline(forest_file, line)) {
    forest_vec.push_back({});
    for (size_t i = 0; i < line.size(); ++i) {
      forest_vec[row].push_back(line[i]);
    }
    ++row;
  }

  std::cout << "Total number of rows: " << forest_vec.size() << std::endl;
  std::cout << "Total number of cols: " << forest_vec[0].size() << std::endl;

  std::cout << "Total number of squares is: " << count_squares(forest_vec) << std::endl;
  std::cout << "Total number of squares including rotations is: " << count_all_squares(forest_vec)
            << std::endl;

  return 0;
}
