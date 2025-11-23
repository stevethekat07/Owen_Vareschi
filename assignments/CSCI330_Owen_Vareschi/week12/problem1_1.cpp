#include <algorithm>
#include <iostream>
#include <vector>

int main() {
  std::vector<double> grades;

  grades.push_back(85.5);
  grades.push_back(92.0);
  grades.push_back(76.5);
  grades.push_back(88.0);
  grades.push_back(90.5);

  double sum = 0;
  for (double grade : grades) {
    sum += grade;
  }
  double average = sum / grades.size();

  double highest = *std::max_element(grades.begin(), grades.end());

  std::cout << "Grades using [] operator:\n";
  for (size_t i = 0; i < grades.size(); ++i) {
    std::cout << "Grade " << i << ": " << grades[i] << "\n";
  }

  std::cout << "\nGrades using at() method:\n";
  for (size_t i = 0; i < grades.size(); ++i) {
    std::cout << "Grade " << i << ": " << grades.at(i) << "\n";
  }

  std::cout << "\nAverage grade: " << average << "\n";
  std::cout << "Highest grade: " << highest << "\n";

  return 0;
}
