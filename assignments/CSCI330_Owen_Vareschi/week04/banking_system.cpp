#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

class BankAccount {
 protected:
  static int nextAccountNumber;
  static int totalAccounts;
  int accountNumber;
  string owner;
  double balance;

 public:
  BankAccount()
      : accountNumber(++nextAccountNumber), owner("Unknown"), balance(0.0) {
    totalAccounts++;
    cout << "[Constructor] Account #" << accountNumber
         << " created (default)\n";
  }

  BankAccount(string name, double initialBalance)
      : accountNumber(++nextAccountNumber),
        owner(name),
        balance(initialBalance) {
    totalAccounts++;
    cout << "[Constructor] Account #" << accountNumber << ": " << owner << ", $"
         << balance << "\n";
  }

  BankAccount(const BankAccount& other)
      : accountNumber(++nextAccountNumber),
        owner(other.owner),
        balance(other.balance) {
    totalAccounts++;
    cout << "[Copy Constructor] Account #" << accountNumber << " copied from #"
         << other.accountNumber << "\n";
  }

  BankAccount& operator=(const BankAccount& other) {
    if (this != &other) {
      owner = other.owner;
      balance = other.balance;
      cout << "[Assignment] Account #" << accountNumber << " assigned from #"
           << other.accountNumber << "\n";
    }
    return *this;
  }

  virtual ~BankAccount() {
    cout << "[Destructor] Account #" << accountNumber
         << " destroyed: Final balance $" << balance << "\n";
    totalAccounts--;
  }

  void deposit(double amount) {
    if (amount < 0) throw invalid_argument("Cannot deposit negative amount");
    balance += amount;
  }

  virtual void withdraw(double amount) {
    if (amount > balance) throw runtime_error("Insufficient funds");
    balance -= amount;
  }

  int getAccountNumber() const { return accountNumber; }
  double getBalance() const { return balance; }
  string getOwner() const { return owner; }
  static int getTotalAccounts() { return totalAccounts; }
};

int BankAccount::nextAccountNumber = 1000;
int BankAccount::totalAccounts = 0;

class CheckingAccount : public BankAccount {
  double overdraftLimit;

 public:
  CheckingAccount(string name, double balance, double overdraft)
      : BankAccount(name, balance), overdraftLimit(overdraft) {
    cout << "[Constructor] Checking Account #" << accountNumber
         << " with overdraft $" << overdraftLimit << "\n";
  }

  void withdraw(double amount) override {
    if (amount > getBalance() + overdraftLimit)
      throw runtime_error("Overdraft limit exceeded");
    BankAccount::withdraw(amount);
  }
};

class TransactionLogger {
  ofstream logFile;

 public:
  TransactionLogger(const string& filename) {
    logFile.open(filename, ios::app);
    cout << "[RAII Logger] Transaction log opened: " << filename << "\n";
  }

  ~TransactionLogger() {
    cout << "[RAII Logger] Transaction log closed automatically\n";
    logFile.close();
  }

  void log(const string& entry) {
    logFile << "[Transaction Log] " << entry << "\n";
    cout << "[Transaction Log] " << entry << "\n";
  }
};

class BalanceBackup {
  BankAccount& account;
  double oldBalance;

 public:
  BalanceBackup(BankAccount& acc)
      : account(acc), oldBalance(acc.getBalance()) {}
  ~BalanceBackup() {
    double currentBalance = account.getBalance();
    if (oldBalance > currentBalance) {
      account.deposit(oldBalance - currentBalance);
    } else if (oldBalance < currentBalance) {
      account.withdraw(currentBalance - oldBalance);
    }
  }
};

void safeTransfer(BankAccount& from, BankAccount& to, double amount) {
  TransactionLogger logger("bank_transactions.log");
  logger.log("Transfer initiated: #" + to_string(from.getAccountNumber()) +
             " -> #" + to_string(to.getAccountNumber()) + ", $" +
             to_string(amount));

  BalanceBackup backupFrom(from), backupTo(to);

  try {
    from.withdraw(amount);
    to.deposit(amount);
    logger.log("[Success] Transfer completed successfully");
  } catch (exception& e) {
    logger.log(string("[Failure] Transfer rolled back: ") + e.what());
    throw;
  }
}

int main() {
  cout << "Chapter 04: Object Lifecycle - Banking System with RAII Demo\n";
  cout << "===========================================================\n";

  {
    BankAccount acc1("John Doe", 1000);
    CheckingAccount acc2("Jane Smith", 1500, 500);

    cout << "\n[Performing Transfer]\n";
    try {
      safeTransfer(acc1, acc2, 200);
    } catch (...) {
      cout << "[Error] Transfer failed\n";
    }

    cout << "\n[End of scope, destructors will run]\n";
  }

  cout << "\nSummary: " << BankAccount::getTotalAccounts()
       << " accounts remaining\n";
  return 0;
}