#include <iostream>
using namespace std;

template <typename T>
class Calculator {
 private:
  T value;

 public:
  Calculator(T initial) : value(initial) {}

  void add(T amount) { value += amount; }

  void print() { cout << "Result: " << value << endl; }

  // I added template syntax for method defined outside the class
  T getValue();
};

// template syntax was different from class template
template <typename T>
T Calculator<T>::getValue() {
  return value;
}

// removed undefined operation
template <typename T>
void processValue(T val) {
  cout << "Processing value: " << val << endl;
}

int main() {
  Calculator<int> calc(10);
  calc.add(5);
  calc.print();
  cout << "Final value: " << calc.getValue() << endl;

  // processValue now works for ints
  processValue(42);

  return 0;
}
