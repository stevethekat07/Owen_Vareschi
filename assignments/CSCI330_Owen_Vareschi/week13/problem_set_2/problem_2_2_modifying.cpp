#include <iostream>
#include <string>
#include <vector>

int main() {
  std::vector<int> numbers{1, 2, 3, 4, 5};
  for (int& n : numbers) {
    n *= 2;
  }

  std::vector<std::string> words{"hello", "world", "cpp", "iterators"};
  for (std::string& w : words) {
    if (!w.empty()) {
      w[0] = std::toupper(w[0]);
    }
  }

  std::vector<int> mixed{-5, 3, -1, 8, 0, -2, 7};
  int positive_count = 0;
  for (int x : mixed) {
    if (x > 0) {
      ++positive_count;
    }
  }

  std::cout << "Doubled numbers: ";
  for (const auto& num : numbers) {
    std::cout << num << " ";
  }
  std::cout << "\n";

  return 0;
}
