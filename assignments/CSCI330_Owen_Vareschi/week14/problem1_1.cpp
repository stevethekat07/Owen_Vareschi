#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

int main() {
  std::string name = "Alice";

  std::string greeting = "Hello, " + name;

  greeting += "!";

  std::cout << "Length: " << greeting.length() << std::endl;
  std::cout << "First: " << greeting[0] << std::endl;
  std::cout << "Last: " << greeting[greeting.length() - 1] << std::endl;
  std::transform(greeting.begin(), greeting.end(), greeting.begin(),
                 [](unsigned char c) { return std::toupper(c); });

  std::cout << greeting << std::endl;

  return 0;
}
