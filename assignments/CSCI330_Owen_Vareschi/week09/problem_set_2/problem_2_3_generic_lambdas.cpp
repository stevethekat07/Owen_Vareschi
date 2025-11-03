#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
  auto printer = [](const auto& item, const std::string& prefix = "") {
    std::cout << prefix << item << " ";
  };

  auto less_than = [](const auto& a, const auto& b) { return a < b; };

  auto doubler = [](auto item) {
    if constexpr (std::is_arithmetic_v<decltype(item)>)
      return item * 2;
    else
      return item + item;
  };

  std::vector<int> numbers = {1, 2, 3, 4, 5};
  std::cout << "Original numbers: ";
  std::for_each(numbers.begin(), numbers.end(),
                [&printer](const auto& n) { printer(n); });
  std::cout << "\n";

  std::vector<int> doubled_numbers(numbers.size());
  std::transform(numbers.begin(), numbers.end(), doubled_numbers.begin(),
                 doubler);
  std::cout << "Doubled numbers: ";
  std::for_each(doubled_numbers.begin(), doubled_numbers.end(), printer);
  std::cout << "\n";

  std::vector<std::string> words = {"hello", "world", "cpp", "lambda"};
  std::cout << "Original words: ";
  std::for_each(words.begin(), words.end(), printer);
  std::cout << "\n";

  std::vector<std::string> doubled_words(words.size());
  std::transform(words.begin(), words.end(), doubled_words.begin(), doubler);
  std::cout << "Doubled words: ";
  std::for_each(doubled_words.begin(), doubled_words.end(), printer);
  std::cout << "\n";

  std::cout << "5 < 10: " << less_than(5, 10) << "\n";
  std::cout << "hello < world: "
            << less_than(std::string("hello"), std::string("world")) << "\n";

  std::sort(numbers.begin(), numbers.end(), less_than);
  std::cout << "Sorted numbers: ";
  std::for_each(numbers.begin(), numbers.end(), printer);
  std::cout << "\n";

  std::sort(words.begin(), words.end(), less_than);
  std::cout << "Sorted words: ";
  std::for_each(words.begin(), words.end(), printer);
  std::cout << "\n";

  return 0;
}
