#include <iostream>
#include <vector>

typedef bool (*Comparator)(int a, int b);

bool ascending(int a, int b) { return a < b; }

bool descending(int a, int b) { return a > b; }

void sort_with_comparator(std::vector<int>& data, Comparator comp) {
  for (size_t i = 0; i < data.size() - 1; ++i) {
    for (size_t j = 0; j < data.size() - i - 1; ++j) {
      if (!comp(data[j], data[j + 1])) {
        std::swap(data[j], data[j + 1]);
      }
    }
  }
}

void print_vector(const std::vector<int>& data) {
  for (int n : data) std::cout << n << " ";
  std::cout << "\n";
}

int main() {
  std::vector<int> numbers = {64, 34, 25, 12, 22, 11, 90};

  std::cout << "Original: ";
  print_vector(numbers);

  std::vector<int> asc = numbers;
  std::vector<int> desc = numbers;

  sort_with_comparator(asc, ascending);
  sort_with_comparator(desc, descending);

  std::cout << "Ascending: ";
  print_vector(asc);

  std::cout << "Descending: ";
  print_vector(desc);

  return 0;
}
