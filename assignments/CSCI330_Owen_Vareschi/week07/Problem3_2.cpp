#include <iostream>
#include <string>
using namespace std;

class Student {
 private:
  string name;
  double gpa;

 public:
  Student(const string& name, double gpa) : name(name), gpa(gpa) {}

  bool operator<(const Student& other) const { return gpa < other.gpa; }

  Student mergeWith(const Student& other) const {
    return Student(name + " & " + other.name, (gpa + other.gpa) / 2);
  }

  void enroll(const string& course) const {
    cout << name << " enrolled in " << course << endl;
  }

  string get_name() const { return name; }
  double get_gpa() const { return gpa; }

  friend ostream& operator<<(ostream& os, const Student& s) {
    return os << s.name << " (GPA: " << s.gpa << ")";
  }
};

class BankAccount {
 private:
  string account_number;
  double balance;

 public:
  BankAccount(const string& account_number, double initial_balance = 0.0)
      : account_number(account_number), balance(initial_balance) {}

  BankAccount& operator+=(double amount) {
    balance += amount;
    return *this;
  }

  bool operator>(const BankAccount& other) const {
    return balance > other.balance;
  }

  void transferTo(BankAccount& target, double amount) {
    if (amount <= balance) {
      balance -= amount;
      target.balance += amount;
    }
  }

  double get_balance() const { return balance; }
  string get_account_number() const { return account_number; }
};

int main() {
  Student alice("Alice", 3.8);
  Student bob("Bob", 3.2);

  cout << "Students:" << endl;
  cout << "Alice: " << alice << endl;
  cout << "Bob: " << bob << endl;

  Student combined = alice.mergeWith(bob);
  cout << "Combined student: " << combined << endl;

  alice.enroll("Mathematics");
  alice.enroll("Physics");

  BankAccount account1("12345", 1000.0);
  BankAccount account2("67890", 500.0);

  cout << "\nBank accounts:" << endl;
  cout << "Account1 balance: $" << account1.get_balance() << endl;
  cout << "Account2 balance: $" << account2.get_balance() << endl;

  account1 += 200.0;
  cout << "After deposit, Account1: $" << account1.get_balance() << endl;

  account1.transferTo(account2, 300.0);
  cout << "After transferring $300 from Account1 to Account2:" << endl;
  cout << "Account1 balance: $" << account1.get_balance() << endl;
  cout << "Account2 balance: $" << account2.get_balance() << endl;

  if (account1 > account2) {
    cout << "Account1 has more money than Account2." << endl;
  } else {
    cout << "Account2 has more money or equal balance." << endl;
  }

  return 0;

  // TODO: For each questionable operator overload above, suggest a better
  // alternative Write your analysis and improvements here:

  /*
  Your analysis:

  Design 1 (Student class):
  - operator+(): [Bad] Theres No natural meaning
  - operator<(): [Good] Logical for gpa comparison
  - operator<<(): [Bad?] It misuses stream syntax
  - Better alternatives:
  using mergeWith()

  Design 2 (BankAccount class):
  - operator+(): [Bad?] it Should modify in place
  - operator-(): [Bad] Theres no clear meaning
  - operator>(): [Good] Logical for balance comparison
  - Better alternatives:
  Usuing Use transferTo() for operator-()
  */
}
