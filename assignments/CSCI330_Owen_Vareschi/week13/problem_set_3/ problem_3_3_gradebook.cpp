#include <iostream>
#include <string>
#include <vector>

struct Student {
  std::string name;
  std::vector<double> grades;

  double calculate_average() const {
    double sum = 0.0;
    for (auto it = grades.begin(); it != grades.end(); ++it) {
      sum += *it;
    }
    return sum / grades.size();
  }
};

int main() {
  std::vector<Student> class_roster{{"Alice", {85.0, 92.0, 78.0, 95.0}},
                                    {"Bob", {88.0, 76.0, 92.0, 85.0}},
                                    {"Charlie", {92.0, 88.0, 95.0, 90.0}}};

  for (const Student& s : class_roster) {
    std::cout << s.name << ": " << s.calculate_average() << "\n";
  }

  auto best_it = class_roster.begin();
  for (auto it = class_roster.begin(); it != class_roster.end(); ++it) {
    if (it->calculate_average() > best_it->calculate_average()) {
      best_it = it;
    }
  }
  std::cout << "Top student: " << best_it->name << "\n";

  size_t count_above_85 = 0;
  for (const Student& s : class_roster) {
    if (s.calculate_average() > 85.0) {
      ++count_above_85;
    }
  }
  std::cout << "Students above 85: " << count_above_85 << "\n";

  return 0;
}
