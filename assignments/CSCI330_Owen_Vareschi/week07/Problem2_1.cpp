#include <iomanip>
#include <iostream>
using namespace std;

class Money {
 private:
  int cents;

 public:
  Money(int dollars = 0, int c = 0) : cents(dollars * 100 + c) {}

  Money operator+(const Money& other) const {
    return Money(0, cents + other.cents);
  }

  Money operator-(const Money& other) const {
    return Money(0, cents - other.cents);
  }

  Money& operator+=(const Money& other) {
    cents += other.cents;
    return *this;
  }

  Money& operator-=(const Money& other) {
    cents -= other.cents;
    return *this;
  }

  bool operator==(const Money& other) const { return cents == other.cents; }

  bool operator<(const Money& other) const { return cents < other.cents; }

  void print() const {
    cout << "$" << cents / 100 << "." << setfill('0') << setw(2)
         << abs(cents % 100);
  }

  int get_cents() const { return cents; }
};

int main() {
  Money wallet(25, 50);
  Money coffee(4, 75);
  Money lunch(12, 30);

  cout << "Starting amount: ";
  wallet.print();
  cout << endl;

  Money after_coffee = wallet - coffee;
  cout << "After buying coffee: ";
  after_coffee.print();
  cout << endl;

  after_coffee -= lunch;
  cout << "After buying lunch: ";
  after_coffee.print();
  cout << endl;

  Money total_spent = coffee + lunch;
  cout << "Total spent: ";
  total_spent.print();
  cout << endl;

  if (after_coffee < Money(10, 0)) {
    cout << "Running low on money!" << endl;
  }

  return 0;
}
