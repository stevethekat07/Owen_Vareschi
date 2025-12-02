#include <iostream>
#include <vector>

int main() {
  std::vector<int> numbers{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

  for (auto it = numbers.begin(); it != numbers.end();) {
    if (*it % 2 == 0) {
      it = numbers.erase(it);
    } else {
      ++it;
    }
  }

  std::cout << "Odd numbers remaining: ";
  for (const auto& num : numbers) {
    std::cout << num << " ";
  }
  std::cout << "\n";

  return 0;
}
