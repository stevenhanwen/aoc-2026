#include <cstddef>
#include <fstream>
#include <ios>
#include <iostream>
#include <iterator>
#include <map>

int PATTERN_LEN = 6;

enum class Color { red, orange, yellow, green, blue, violet };

Color get_color(char input) {
  if (input == 'r') {
    return Color::red;
  }
  if (input == 'o') {
    return Color::orange;
  }
  if (input == 'y') {
    return Color::yellow;
  }
  if (input == 'g') {
    return Color::green;
  }
  if (input == 'b') {
    return Color::blue;
  } else {
    return Color::violet;
  }
}

void solve_part_one() {
  std::ifstream program_file("program.txt");
  if (!program_file.is_open()) {
    std::cerr << "Error: Could not open the file.\n";
    return;
  }

  // waypoints appear in pattern of roygbvroygbv...
  // depending on where we are now, can directly calculate how much distance is
  // needed to get to the program file input.
  //
  // Formual: distance = pattern_len - index of curr_point + index of way_point.

  // std::cout << "reached here" << std::endl;

  int curr_index = 0; // starts at red.
  char way_point;
  int result = 0;

  while (program_file >> way_point) {
    // std::cout << "debug" << std::endl;
    Color index = get_color(way_point);
    if (static_cast<int>(index) > curr_index) {
      result += static_cast<int>(index) - curr_index;
    } else {
      result += PATTERN_LEN - curr_index + static_cast<int>(index);
    }
    curr_index = static_cast<int>(index);
  }

  std::cout << "Total travelled distance is: " << result << std::endl;
  program_file.close();
}

void solve_part_two() {
  std::ifstream program_file("program.txt");
  if (!program_file.is_open()) {
    std::cerr << "Error: Could not open the file.\n";
    return;
  }

  std::unordered_map<Color, int> color_map;
  char way_point;
  while (program_file >> way_point) {
    color_map[get_color(way_point)] += 1;
  }

  // For each color, the distance to itself is PATTERN_LEN.
  // Then it is PATTERN_LEN - 1, so the next furthest color.
  int result = 0;
  Color curr_color = Color::red;
  // handle red first since it starts there.
  result += PATTERN_LEN * color_map[curr_color];
  // std::cout << "Result after adding red: " << result << std::endl;

  // now start at the next best one and go downwards.
  int next_best = static_cast<int>(Color::violet);
  while (next_best >= static_cast<int>(Color::red) &&
         color_map[static_cast<Color>(next_best)] == 0) {
    --next_best;
  }

  // std::cout << "next best: " << next_best << std::endl;
  // std::cout << "curr_color: " << static_cast<int>(curr_color) << std::endl;

  // found the next best color.
  result += next_best - static_cast<int>(curr_color);
  color_map[static_cast<Color>(next_best)] -= 1;
  curr_color = static_cast<Color>(next_best);

  // std::cout << "Result after adding from red to first next best: " << result << std::endl;
  // now we can just go downwards.
  while (curr_color > Color::red) {
    // std::cout << "The current color is: " << static_cast<int>(curr_color) << std::endl;
    if (color_map[curr_color] >= 0) {
      // std::cout << color_map[curr_color] << std::endl;
      result += color_map[curr_color] * PATTERN_LEN;
    }

    // std::cout << "Result after multplying by pattern length: " << result << std::endl;

    // get to the next available position.
    next_best = static_cast<int>(curr_color) - 1;
    while (next_best >= static_cast<int>(Color::red) &&
           color_map[static_cast<Color>(next_best)] == 0) {
      --next_best;
    }

    if (next_best > 0) {
      result += 5 - static_cast<int>(curr_color) + next_best + 1;
      color_map[static_cast<Color>(next_best)] -= 1;
    }
    // std::cout << "Result after going to the next color: " << result << std::endl;

    curr_color = static_cast<Color>(next_best);
  }

  std::cout << "Best distance is: " << result << std::endl;

  program_file.close();
}

int main() {
  solve_part_one();
  solve_part_two();
  return 0;
}
