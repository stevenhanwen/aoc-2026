#include <fstream>
#include <iostream>
#include <vector>

struct IdInfo {
  int count = 0;
  bool in_top_frequent = false;
};

int main() {
  std::ifstream puzzle_1_file("puzzle_1_input.txt");
  // std::ifstream puzzle_1_file("test_input.txt");

  if (!puzzle_1_file.is_open()) {
    std::cerr << "Error: Could not open the file.\n";
    return 1;
  }

  int id;
  std::vector<int> id_vec;
  while (puzzle_1_file >> id) {
    id_vec.push_back(id);
  }

  std::vector<int> top_frequent;
  std::vector<int> least_frequent;
  top_frequent.reserve(3);
  least_frequent.reserve(3);
  // the pair store count and also whether it is already in top frequent.
  std::unordered_map<int, IdInfo> id_map;

  for (size_t i = 0; i < id_vec.size(); ++i) {
    id_map[id_vec[i]].count += 1;
    if (top_frequent.size() < 3) {
      if (!id_map[id_vec[i]].in_top_frequent) {
        top_frequent.push_back(id_vec[i]);
        id_map[id_vec[i]].in_top_frequent = true;
      }
    } else {
      int least_in_top = top_frequent[0];
      int least_in_top_idx = 0;
      for (size_t j = 1; j < top_frequent.size(); ++j) {
        if (id_map[top_frequent[j]].count < id_map[least_in_top].count) {
          least_in_top = top_frequent[j];
          least_in_top_idx = j;
        }
      }

      // replace if more occurences.
      if (!id_map[id_vec[i]].in_top_frequent &&
          id_map[id_vec[i]].count > id_map[least_in_top].count) {
        top_frequent.erase(top_frequent.begin() + least_in_top_idx);
        id_map[least_in_top].in_top_frequent = false;
        top_frequent.push_back(id_vec[i]);
        id_map[id_vec[i]].in_top_frequent = true;
      }
    }
  }

  // find the the top least frequent.
  for (const auto &[id, info] : id_map) {
    if (least_frequent.size() < 3) {
      least_frequent.push_back(id);
    } else {
      // see if any counts in least_frequent are greater.
      int highest_in_least = least_frequent[0];
      int highest_in_least_idx = 0;
      for (size_t i = 1; i < least_frequent.size(); ++i) {
        if (id_map[least_frequent[i]].count > id_map[highest_in_least].count) {
          highest_in_least = least_frequent[i];
          highest_in_least_idx = i;
        }
      }

      if (info.count < id_map[highest_in_least].count) {
        least_frequent.erase(least_frequent.begin() + highest_in_least_idx);
        least_frequent.push_back(id);
      }
    }
  }

  // get product of most frequent
  int product = 1;
  std::cout << "the most frequent ids are: ";
  for (size_t i = 0; i < top_frequent.size(); ++i) {
    product *= top_frequent[i];
    std::cout << top_frequent[i] << " ";
  }
  std::cout << std::endl;
  std::cout << "product of three most common IDs is: " << product << std::endl;

  product = 1;
  std::cout << "the least frequent ids are: ";
  for (size_t i = 0; i < least_frequent.size(); ++i) {
    product *= least_frequent[i];
    std::cout << least_frequent[i] << " ";
  }
  std::cout << std::endl;
  std::cout << "product of three least common IDs is: " << product << std::endl;

  puzzle_1_file.close();
  return 0;
}
