#include <iostream>
#include <string>
#include <vector>

void old_style_examples() {
  std::vector<double> grades{85.5, 92.0, 78.5, 96.0, 88.5};

  std::cout << "Grades: ";
  for (size_t i = 0; i < grades.size(); ++i) {
    std::cout << grades[i] << " ";
  }
  std::cout << "\n";

  double total = 0.0;
  for (auto it = grades.begin(); it != grades.end(); ++it) {
    total += *it;
  }
  std::cout << "Average: " << total / grades.size() << "\n";
}

void modern_style_examples() {
  std::vector<double> grades{85.5, 92.0, 78.5, 96.0, 88.5};

  std::cout << "Grades: ";
  for (double g : grades) {
    std::cout << g << " ";
  }
  std::cout << "\n";

  double total = 0.0;
  for (double g : grades) {
    total += g;
  }
  std::cout << "Average: " << total / grades.size() << "\n";
}

int main() {
  old_style_examples();
  return 0;
}
