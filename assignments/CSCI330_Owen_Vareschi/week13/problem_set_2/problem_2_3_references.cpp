#include <iostream>
#include <string>
#include <vector>

int main() {
  std::vector<std::string> names{"Alice", "Bob", "Charlie", "Diana"};
  std::cout << "Names: ";
  for (const std::string& name : names) {
    std::cout << name << " ";
  }
  std::cout << "\n";

  std::cout << "Adding exclamation marks:\n";
  for (std::string& name : names) {
    name += "!";
    std::cout << name << "\n";
  }

  std::cout << "Efficient reading:\n";
  for (const std::string& name : names) {
    std::cout << "Hello, " << name << "\n";
  }

  return 0;
}
