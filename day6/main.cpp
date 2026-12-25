#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>

std::unordered_map<int, int>
get_all_shortest_dists(std::unordered_map<int, std::vector<int>> &node_map);
int find_dist_from(int from, int to, std::unordered_map<int, std::vector<int>> &node_map);

int main() {
  std::ifstream input("puzzle_input.txt");

  if (!input.is_open()) {
    std::cerr << "Error opening file\n";
    return 1;
  }

  std::unordered_map<int, std::vector<int>> node_map;

  std::string line;
  while (std::getline(input, line)) {
    // value has the nodes value.
    std::stringstream ss(line);
    std::string item;
    std::getline(ss, item, '-');
    int node = std::stoi(item);

    while (std::getline(ss, item, ',')) {
      node_map[node].push_back(std::stoi(item));
      node_map[std::stoi(item)].push_back(node);
    }
  }

  // node_map is created.
  // This memo keeps track of a node's shortest distance to an edge.
  std::unordered_map<int, int> memo = get_all_shortest_dists(node_map);
  int center = 0;
  for (auto &[node, neighbor_vec] : node_map) {
    // the same shortest distance to some edge.
    if (neighbor_vec.size() < 4) {
      continue;
    }
    bool found_center = true;
    int neighbor_to_edge = memo[neighbor_vec[0]];
    for (size_t i = 1; i < neighbor_vec.size(); ++i) {
      int dist = memo[neighbor_vec[i]];
      if (dist != neighbor_to_edge) {
        found_center = false;
        break;
      }
    }

    if (found_center) {
      center = node;
      break;
    }
  }

  std::cout << "The center light is: " << center << std::endl;

  int dist_from_1 = find_dist_from(1, 2026, node_map);
  int dist_from_2 = find_dist_from(2, 2026, node_map);
  int dist_from_3 = find_dist_from(3, 2026, node_map);

  int largest_x = std::min({dist_from_1 + 47, dist_from_2 + 29, dist_from_3 + 56});
  int smallest_x = std::max({47 - dist_from_1, 29 - dist_from_2, 56 - dist_from_3});
  int largest_y = std::min({dist_from_1 + 30, dist_from_2 + 59, dist_from_3 + 35});
  int smallest_y = std::max({30 - dist_from_1, 59 - dist_from_2, 35 - dist_from_3});

  int result_x = -1;
  int result_y = -1;
  bool found = false;
  for (int x = smallest_x; x <= largest_x; ++x) {
    for (int y = smallest_y; y <= largest_y; ++y) {
      int dist1 = std::abs(x - 47) + std::abs(y - 30);
      int dist2 = std::abs(x - 29) + std::abs(y - 59);
      int dist3 = std::abs(x - 56) + std::abs(y - 35);

      if (dist1 == dist_from_1 && dist2 == dist_from_2 && dist3 == dist_from_3) {
        result_x = x;
        result_y = y;
        found = true;
        std::cout << "Coordinate of 2026 is: (" << result_x << ", " << result_y << ")\n";
      }
    }
  }

  input.close();
  return 0;
}

int find_dist_from(int from, int to, std::unordered_map<int, std::vector<int>> &node_map) {
  std::queue<int> node_queue;
  node_queue.push(from);
  std::unordered_map<int, int> memo;
  memo[from] = 0;

  while (!node_queue.empty()) {
    int curr = node_queue.front();
    node_queue.pop();

    for (auto neighbor : node_map[curr]) {
      if (neighbor == to) {
        return memo[curr] + 1;
      }
      if (memo.find(neighbor) == memo.end()) {
        // the dist of the neighbor would be one more than where its connected to.
        memo[neighbor] = memo[curr] + 1;
        node_queue.push(neighbor);
      }
    }
  }

  return -1; // did not find.
}

// Use this function to create a memo of distances to edges starting from outside
// going into the center.
//
// X  X  X  X  X
//
// X  X  X  X  X
//
// X  X  X  X  X
//       1
// X  X  X  X  X
//       1
// X  X  X  X  X
//       0
std::unordered_map<int, int>
get_all_shortest_dists(std::unordered_map<int, std::vector<int>> &node_map) {
  std::unordered_map<int, int> memo;
  std::queue<int> node_queue;

  for (auto &[node, neighbor_vec] : node_map) {
    if (neighbor_vec.size() < 4) {
      // is an edge
      memo[node] = 0;
      node_queue.push(node);
    }
  }

  while (!node_queue.empty()) {
    int curr = node_queue.front();
    node_queue.pop();

    for (auto neighbor : node_map[curr]) {
      if (memo.find(neighbor) == memo.end()) {
        // the dist of the neighbor would be one more than where its connected to.
        memo[neighbor] = memo[curr] + 1;
        node_queue.push(neighbor);
      }
    }
  }

  return memo;
}
