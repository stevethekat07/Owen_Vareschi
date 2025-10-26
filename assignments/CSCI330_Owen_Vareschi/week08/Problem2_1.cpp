#include <iostream>
#include <limits>
#include <stdexcept>

double safe_divide(double numerator, double denominator) {
  if (denominator == 0.0) {
    throw std::runtime_error("Division by zero is not allowed");
  }
  return numerator / denominator;
}

int main() {
  double a, b;
  char operation;

  while (true) {
    std::cout << "Enter calculation (a op b) or 'q' to quit: ";

    if (!(std::cin >> a)) {
      std::string input;
      std::cin.clear();
      std::cin >> input;
      if (input == "q" || input == "Q") {
        break;
      } else {
        std::cout << "Error: Invalid input format\n";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        continue;
      }
    }

    if (!(std::cin >> operation >> b)) {
      std::cout << "Error: Invalid input format\n";
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      continue;
    }

    try {
      double result;
      switch (operation) {
        case '+':
          result = a + b;
          break;
        case '-':
          result = a - b;
          break;
        case '*':
          result = a * b;
          break;
        case '/':
          result = safe_divide(a, b);
          break;
        default:
          throw std::invalid_argument("Unsupported operation");
      }

      std::cout << "Result: " << result << "\n";
    } catch (const std::runtime_error& e) {
      std::cout << "Error: " << e.what() << "\n";
    } catch (const std::invalid_argument& e) {
      std::cout << "Error: " << e.what() << "\n";
    } catch (...) {
      std::cout << "Error: Unknown exception occurred\n";
    }
  }

  return 0;
}
