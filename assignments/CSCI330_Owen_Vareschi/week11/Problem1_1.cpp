#include <cassert>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

class SafeStringProcessor {
 public:
  static std::optional<char> char_at(const std::string& str, size_t index) {
    if (index < str.size()) {
      return str[index];
    } else {
      return std::nullopt;
    }
  }

  static std::optional<size_t> find_char(const std::string& str, char c) {
    size_t pos = str.find(c);
    if (pos != std::string::npos) {
      return pos;
    } else {
      return std::nullopt;
    }
  }
  static std::optional<int> to_int(const std::string& str) {
    std::istringstream iss(str);
    int value;
    if (iss >> value && iss.eof()) {
      return value;
    } else {
      return std::nullopt;
    }
  }
};

int main() {
  assert(SafeStringProcessor::char_at("hello", 1) == 'e');
  assert(SafeStringProcessor::find_char("hello", 'l') == 2);
  assert(SafeStringProcessor::to_int("123") == 123);
  assert(!SafeStringProcessor::char_at("hello", 10).has_value());
  assert(!SafeStringProcessor::find_char("hello", 'x').has_value());
  assert(!SafeStringProcessor::to_int("not_a_number").has_value());

  std::cout << "All tests passed!" << std::endl;
  return 0;
}
