#include <iostream>
using namespace std;

template <typename T>
void swap_values(T& a, T& b) {
  T temp = a;
  a = b;
  b = temp;
}

int main() {
  int x = 5, y = 10;
  double p = 3.14, q = 2.71;

  cout << "Before swap<int>: x = " << x << ", y = " << y << endl;
  swap_values<int>(x, y);
  cout << "After swap<int>: x = " << x << ", y = " << y << endl << endl;

  cout << "Before swap (automatic deduction): p = " << p << ", q = " << q
       << endl;
  swap_values(p, q);
  cout << "After swap (automatic deduction): p = " << p << ", q = " << q
       << endl;

  return 0;
}
