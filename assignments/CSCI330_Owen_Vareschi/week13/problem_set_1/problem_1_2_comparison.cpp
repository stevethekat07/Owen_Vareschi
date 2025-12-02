#include <iostream>
#include <string>
#include <vector>

int main() {
  std::vector<std::string> languages{"Python", "Java", "C++", "JavaScript"};

  std::cout << "Index-based:\n";
  for (size_t i = 0; i < languages.size(); ++i) {
    std::cout << languages[i] << std::endl;
  }

  std::cout << "Iterator-based:\n";
  for (std::vector<std::string>::iterator it = languages.begin();
       it != languages.end(); ++it) {
    std::cout << *it << std::endl;
  }

  std::cout << "Range-based:\n";
  for (const auto& lang : languages) {
    std::cout << lang << std::endl;
  }

  return 0;
}
// Range-based iteration is closest to Python’s for x in list and feels most
// natural because it avoids indexing and iterator syntax.