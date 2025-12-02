#include <iostream>
#include <vector>

template <typename Container, typename T>
bool contains(const Container& container, const T& value) {
  for (auto it = container.begin(); it != container.end(); ++it) {
    if (*it == value) {
      return true;
    }
  }
  return false;
}

template <typename Container, typename T>
size_t count_occurrences(const Container& container, const T& value) {
  size_t count = 0;
  for (auto it = container.begin(); it != container.end(); ++it) {
    if (*it == value) {
      ++count;
    }
  }
  return count;
}

template <typename Container>
void print_reverse(const Container& container) {
  for (auto rit = container.rbegin(); rit != container.rend(); ++rit) {
    std::cout << *rit << " ";
  }
}

int main() {
  std::vector<int> data{1, 3, 7, 3, 9, 3, 5};

  std::cout << "Contains 7: " << contains(data, 7) << "\n";
  std::cout << "Contains 4: " << contains(data, 4) << "\n";
  std::cout << "Count of 3: " << count_occurrences(data, 3) << "\n";
  std::cout << "Reverse: ";
  print_reverse(data);
  std::cout << "\n";

  return 0;
}
