#include <iostream>
#include <string>
using namespace std;

// General template
template <typename T>
class Printer {
 public:
  static void print(const T& value) { cout << "Value: " << value << endl; }
};

// Specialization for bool
template <>
class Printer<bool> {
 public:
  static void print(const bool& value) {
    cout << "Boolean: " << (value ? "true" : "false") << endl;
  }
};

// Specialization for string
template <>
class Printer<string> {
 public:
  static void print(const string& value) { cout << "Text: " << value << endl; }
};

int main() {
  Printer<int>::print(42);
  Printer<bool>::print(true);
  Printer<string>::print("hello world");
  Printer<double>::print(3.14);

  return 0;
}
