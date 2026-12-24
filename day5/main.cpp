#include <fstream>
#include <iostream>
#include <string>
#include <unordered_set>

// Get all the permutations to choose three buttons allowing repetitions.
void get_perms(std::vector<std::string> &curr_perm, std::vector<std::vector<std::string>> &perms,
               std::vector<std::string> &buttons);
int convert_to_octal(int num);
int backspace(int num);
int convert_A_to_B(std::string &button, int num);
int divide_A(std::string &button, int num);
int multiply_A(std::string &button, int num);
int append_A(std::string &button, int num);

int main() {
  std::ifstream input("puzzle_input.txt");

  if (!input.is_open()) {
    std::cerr << "Error opening file\n";
    return 1;
  }

  std::vector<std::string> buttons;
  std::string button;
  while (input >> button) {
    buttons.push_back(button);
  }

  std::vector<std::vector<std::string>> perms;
  std::vector<std::string> curr_perm = {};
  get_perms(curr_perm, perms, buttons);
  // generated all the permutations of three buttons.

  std::unordered_set<int> numbers;

  for (auto &perm : perms) {
    int num = 0;
    for (auto &button : perm) {
      // std::cout << button << " before: " << num << " after: ";
      if (button.find("oct") != std::string::npos) {
        // convert to octal representation.
        num = convert_to_octal(num);
      } else if (button.find("bksp") != std::string::npos) {
        // backspace
        num = backspace(num);
      } else if (button.find(">") != std::string::npos) {
        // convert values from A -> B
        num = convert_A_to_B(button, num);
      } else if (button.find("/") != std::string::npos) {
        // divide by A
        num = divide_A(button, num);
      } else if (button.find("*") != std::string::npos) {
        // multiply by A
        num = multiply_A(button, num);
      } else {
        // append value of A to end.
        num = append_A(button, num);
      }

      // std::cout << num << ", ";
    }

    // std::cout << std::endl;

    numbers.insert(num);
  }

  int total = 0;
  for (const auto &num : numbers) {
    total += num;
  }
  std::cout << "Total for part 1: " << total << std::endl;

  // true at the index means the number of that index was found.
  std::vector<bool> found_numbers(10000, false);
  std::queue<int> numbers_queue;
  found_numbers[0] = true; // 0 is automatically found.
  numbers_queue.push(0);   // push into queue for a bfs starting from 0.
  while (!numbers_queue.empty()) {
    int num = numbers_queue.front();
    numbers_queue.pop();

    // starting from this number we popped, we want to try every button on it.
    for (auto &button : buttons) {
      int temp = num;
      if (button.find("oct") != std::string::npos) {
        // convert to octal representation.
        temp = convert_to_octal(temp);
      } else if (button.find("bksp") != std::string::npos) {
        // backspace
        temp = backspace(temp);
      } else if (button.find(">") != std::string::npos) {
        // convert values from A -> B
        temp = convert_A_to_B(button, temp);
      } else if (button.find("/") != std::string::npos) {
        // divide by A
        temp = divide_A(button, temp);
      } else if (button.find("*") != std::string::npos) {
        // multiply by A
        temp = multiply_A(button, temp);
      } else {
        // append value of A to end.
        temp = append_A(button, temp);
      }

      // check if the new number is valid and already found.
      // If valid and not yet found, we can add to queue and update the found numbers vector.
      if (temp <= 9999 && found_numbers[temp] == false) {
        found_numbers[temp] = true;
        numbers_queue.push(temp);
      }
    }
  }

  total = 0;
  for (size_t i = 0; i < found_numbers.size(); ++i) {
    if (found_numbers[i] == true) {
      total += i;
    }
  }

  std::cout << "Total for part 2 is: " << total << std::endl;

  return 0;
}

int append_A(std::string &button, int num) {
  int a = button[1] - '0';
  num *= 10;
  num += a;
  return num;
}

int multiply_A(std::string &button, int num) {
  // go from / symbol to end bracket.
  auto start_it = button.find("*");
  auto end_it = button.find("]");
  int count = start_it - end_it - 1;
  int a = std::stoi(button.substr(start_it + 1, count));
  // std::cout << " multiplying " << num << " by " << a << " ";
  return num * a;
}

int divide_A(std::string &button, int num) {
  // go from / symbol to end bracket.
  auto start_it = button.find("/");
  auto end_it = button.find("]");
  int count = start_it - end_it - 1;
  int a = std::stoi(button.substr(start_it + 1, count));
  return num / a;
}

int convert_A_to_B(std::string &button, int num) {
  char a_char = button[1];
  char b_char = button[4];
  std::string num_str = std::to_string(num);

  for (auto &digit : num_str) {
    if (digit == a_char) {
      digit = b_char;
    }
  }

  return std::stoi(num_str);
}

int backspace(int num) {
  if (num == 0) {
    return num;
  }

  return num / 10;
}

int convert_to_octal(int num) {
  int result = 0;
  int quotient = num;
  int index = 1;
  while (quotient != 0) {
    int remainder = quotient % 8;
    quotient /= 8;
    result += remainder * index;
    index *= 10; // update the location of the next remainder.
  }

  return result;
}

void get_perms(std::vector<std::string> &curr_perm, std::vector<std::vector<std::string>> &perms,
               std::vector<std::string> &buttons) {
  if (curr_perm.size() >= 1) {
    perms.push_back(curr_perm);
  }

  if (curr_perm.size() == 3) {
    return;
  }

  for (size_t i = 0; i < buttons.size(); ++i) {
    curr_perm.push_back(buttons[i]);
    get_perms(curr_perm, perms, buttons);
    curr_perm.pop_back();
  }
}
