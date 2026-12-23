#include <fstream>
#include <iostream>
#include <string>

int get_min_instructions(const std::string &barcode) {
  size_t barcode_size = barcode.size();
  int min_instructions = barcode_size;

  // std::cout << "The barcode is: " << barcode << std::endl;

  // start from instruction of size 1
  // i represnts the min instructions we want.
  // break as soon as it works.
  for (size_t i = 1; i <= barcode_size; ++i) {
    std::unordered_map<int, char> instr_map;
    bool valid = true;
    // std::cout << "currently at length of: " << i << std::endl;
    for (size_t j = 0; j < barcode_size; ++j) {
      // std::cout << "Looking at character: " << barcode[j] << std::endl;
      if (instr_map.find(j % i) == instr_map.end()) {
        // location within some instruction size of i has not yet been looked at before.
        instr_map[j % i] = barcode[j];
      } else if (instr_map[j % i] == '?' && barcode[j] != '?') {
        // have to overwrite the question mark because this position must be the non question mark
        // char.
        instr_map[j % i] = barcode[j];
      } else {
        // Location within instruction size of i has previously been seen and we are not comapring
        // two question marks. Need to check if the same or ?. ? could either be current char in
        // barcode string or in map.
        if (barcode[j] != instr_map[j % i] && (barcode[j] != '?' && instr_map[j % i] != '?')) {
          // std::cout << "break because of barcode[j] is: " << barcode[j]
          //           << " and instr_map[j % i] is: " << instr_map[j % i] << std::endl;
          valid = false;
          break;
        }
      }
    }

    if (valid) {
      // std::cout << "Found valid with length of: " << i << std::endl;
      min_instructions = i;
      break;
    }
  }

  return min_instructions;
}

int main() {
  // std::ifstream input("example.txt");
  std::ifstream input("puzzle_input.txt");

  std::string barcode;
  std::string large_barcode = "";
  int part_one_result = 0;
  while (std::getline(input, barcode)) {
    large_barcode += barcode;
    part_one_result += get_min_instructions(barcode);
  }

  int part_two_result = get_min_instructions(large_barcode);

  std::cout << "Part one minimum instructions is: " << part_one_result << std::endl;
  std::cout << "Part two minimum instructions is: " << part_two_result << std::endl;

  input.close();
  return 0;
}
