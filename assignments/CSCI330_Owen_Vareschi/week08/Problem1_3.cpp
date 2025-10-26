#include <iomanip>
#include <iostream>
#include <vector>

int main() {
  std::vector<double> temperatures = {68.5, 72.1, 69.8, 74.2, 71.5, 73.0, 70.2};
  std::cout << "Original temperatures:\n";

  for (double temp : temperatures) {
    std::cout << std::fixed << std::setprecision(1) << temp << " ";
  }
  std::cout << "\n";

  double sum = 0.0;
  for (double temp : temperatures) {
    sum += temp;
  }
  double average = sum / temperatures.size();
  std::cout << "Average temperature: " << average << "\n";

  int countAbove = 0;
  for (double temp : temperatures) {
    if (temp > average) {
      ++countAbove;
    }
  }
  std::cout << "Number of temperatures above average: " << countAbove << "\n";

  for (double& temp : temperatures) {
    temp += 2.0;
  }

  std::cout << "Modified temperatures (+2.0):\n";
  for (double temp : temperatures) {
    std::cout << std::fixed << std::setprecision(1) << temp << " ";
  }
  std::cout << "\n";

  return 0;
}
