#include <cmath>
#include <iostream>
using namespace std;

int main() {
  // Bug 1: Integer division problem
  // Just switching it to a double will solve the porblem
  double total_items = 17;
  double groups = 5;
  double average = total_items / groups;  // Should be 3.4, but gives 3.0
  cout << "Average: " << average << endl;

  // Bug 2: Signed/unsigned comparison
  // by making them both signed itll work right
  int signed_value = -1;
  int unsigned_value = 1;
  if (signed_value < unsigned_value) {
    cout << "This might not print when you expect!" << endl;
  }

  // Bug 3: Loss of precision
  // using the round() function from cmath will make it work
  double precise_value = 3.99999;
  int rounded = std::round(precise_value);  // We want to round, not truncate
  cout << "Rounded value should be 4, got: " << rounded << endl;

  return 0;
}