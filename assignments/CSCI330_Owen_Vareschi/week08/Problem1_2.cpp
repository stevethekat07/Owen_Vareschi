#include <iostream>

int main() {
  int size;
  char mode;

  std::cout << "Enter pattern size (1-10): ";
  std::cin >> size;

  if (size < 1 || size > 10) {
    std::cout << "Invalid size. Must be between 1 and 10.\n";
    return 1;
  }

  std::cout << "Show all rows (a) or odd rows only (o)? ";
  std::cin >> mode;

  if (mode != 'a' && mode != 'o') {
    std::cout << "Invalid mode. Must be 'a' or 'o'.\n";
    return 1;
  }

  for (int row = 1; row <= size; ++row) {
    if (mode == 'o' && row % 2 == 0) {
      continue;
    }

    for (int col = 1; col <= row; ++col) {
      std::cout << col;
    }
    std::cout << "\n";
  }

  return 0;
}
