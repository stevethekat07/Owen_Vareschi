#include <iostream>
using namespace std;

template <typename T>
T absolute_value(T value) {
  return (value < 0) ? -value : value;
}

int main() {
  cout << "absolute_value(-5) = " << absolute_value(-5) << endl;
  cout << "absolute_value(-3.14) = " << absolute_value(-3.14) << endl;
  cout << "absolute_value(42) = " << absolute_value(42) << endl;
  return 0;
}
