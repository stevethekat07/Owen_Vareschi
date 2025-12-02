#include <iostream>
#include <vector>

int main() {
  std::vector<int> data{1, 3, 5, 7, 9, 11, 13, 15};

  std::vector<int>::iterator it = data.begin() + 3;
  std::cout << *it << std::endl;

  for (std::vector<int>::iterator itr = data.begin(); itr < data.end();
       itr += 2) {
    std::cout << *itr << " ";
  }
  std::cout << std::endl;

  for (std::vector<int>::iterator itr = data.end() - 3; itr != data.end();
       ++itr) {
    std::cout << *itr << " ";
  }
  std::cout << std::endl;

  return 0;
}
