#include <algorithm>
#include <cmath>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

struct Student {
  std::string name;
  int grade;

  Student(const std::string& n, int g) : name(n), grade(g) {}
};

int main() {
  std::vector<Student> students = {{"Alice", 92}, {"Bob", 87}, {"Charlie", 78},
                                   {"Diana", 95}, {"Eve", 82}, {"Frank", 69}};

  std::cout << "All students:\n";
  std::for_each(students.begin(), students.end(), [](const Student& s) {
    std::cout << s.name << ": " << s.grade << "\n";
  });

  std::cout << "\nHonor roll students (grade >= 90):\n";
  std::for_each(students.begin(), students.end(), [](const Student& s) {
    if (s.grade >= 90) std::cout << s.name << ": " << s.grade << "\n";
  });

  int passing_count =
      std::count_if(students.begin(), students.end(),
                    [](const Student& s) { return s.grade >= 70; });

  double total = std::accumulate(
      students.begin(), students.end(), 0.0,
      [](double sum, const Student& s) { return sum + s.grade; });
  double average = std::round(total / students.size());

  int curve_points = 5;
  std::vector<Student> curved = students;
  std::transform(curved.begin(), curved.end(), curved.begin(),
                 [curve_points](Student s) {
                   s.grade = std::min(100, s.grade + curve_points);
                   return s;
                 });

  std::cout << "\nAfter applying " << curve_points << " point curve:\n";
  std::for_each(curved.begin(), curved.end(), [](const Student& s) {
    std::cout << s.name << ": " << s.grade << "\n";
  });

  std::cout << "\nStatistics:\n";
  std::cout << "Passing students: " << passing_count << "\n";
  // project says should be 85 but rounded up is 84
  std::cout << "Average grade: " << average << "\n";

  return 0;
}
