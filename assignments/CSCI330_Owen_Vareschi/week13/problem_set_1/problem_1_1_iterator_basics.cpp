#include <iostream>
#include <vector>

int main() {
  std::vector<int> numbers{10, 20, 30, 40, 50};
  std::vector<int>::iterator it = numbers.begin();
  std::cout << "First: " << *it << std::endl;
  std::vector<int>::iterator it_last = numbers.end() - 1;
  std::cout << "Last: " << *it_last << std::endl;
  std::cout << "All: ";
  for (std::vector<int>::iterator itr = numbers.begin(); itr != numbers.end();
       ++itr) {
    std::cout << *itr << " ";
  }
  std::cout << std::endl;

  return 0;
}
