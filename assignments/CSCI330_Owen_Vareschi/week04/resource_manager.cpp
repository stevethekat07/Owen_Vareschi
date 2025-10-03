#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

template <typename T>
class ResourceManager {
 private:
  T* data;
  size_t sz;

 public:
  explicit ResourceManager(size_t n = 0)
      : data(n ? new T[n] : nullptr), sz(n) {}

  ~ResourceManager() { delete[] data; }
  ResourceManager(const ResourceManager& other) : ResourceManager(other.sz) {
    for (size_t i = 0; i < sz; i++) {
      data[i] = other.data[i];
    }
  }

  ResourceManager& operator=(const ResourceManager& other) {
    if (this != &other) {
      ResourceManager temp(other);
      swap(data, temp.data);
      swap(sz, temp.sz);
    }
    return *this;
  }

  T& operator[](size_t index) { return data[index]; }
  const T& operator[](size_t index) const { return data[index]; }

  size_t size() const { return sz; }

  void resize(size_t new_size) {
    ResourceManager temp(new_size);
    size_t copy_count = min(sz, new_size);

    for (size_t i = 0; i < copy_count; i++) {
      temp.data[i] = data[i];
    }

    swap(data, temp.data);
    swap(sz, temp.sz);
  }
};

struct Student {
  string name;
  int id;

  Student() : name(""), id(0) {}
  Student(const string& n, int i) : name(n), id(i) {}
};

class StudentDB {
 private:
  ResourceManager<Student> records;
  size_t count;

 public:
  StudentDB() : records(0), count(0) {}

  void add(const Student& student) {
    if (count >= records.size()) {
      records.resize(count ? count * 2 : 1);
    }
    records[count++] = student;
  }

  void list() const {
    cout << "=== Student Database ===" << endl;
    for (size_t i = 0; i < count; i++) {
      cout << "ID: " << records[i].id << ", Name: " << records[i].name << endl;
    }
    cout << "Total: " << count << " students" << endl;
  }

  size_t size() const { return count; }
};

int main() {
  cout << "ResourceManager Demo" << endl;
  cout << "===================" << endl;

  StudentDB db;
  db.add(Student("Alice Johnson", 1001));
  db.add(Student("Bob Smith", 1002));
  db.add(Student("Charlie Brown", 1003));
  db.add(Student("Diana Prince", 1004));

  db.list();

  cout << "\nResourceManager<int> test:" << endl;
  ResourceManager<int> numbers(3);
  numbers[0] = 10;
  numbers[1] = 20;
  numbers[2] = 30;

  cout << "Original: ";
  for (size_t i = 0; i < numbers.size(); i++) {
    cout << numbers[i] << " ";
  }
  cout << endl;

  ResourceManager<int> copy = numbers;
  copy[1] = 999;

  cout << "Modified copy: ";
  for (size_t i = 0; i < copy.size(); i++) {
    cout << copy[i] << " ";
  }
  cout << endl;

  return 0;
}