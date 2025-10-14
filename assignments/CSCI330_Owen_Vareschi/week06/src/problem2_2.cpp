#include <iostream>
#include <string>
using namespace std;

template <typename T>
class SimpleArray {
 private:
  T* data;
  size_t array_size;

 public:
  SimpleArray(size_t size) : array_size(size) { data = new T[size]; }

  ~SimpleArray() { delete[] data; }

  void set(size_t index, const T& value) {
    if (index >= array_size) {
      cout << "Error: Index " << index << " out of bounds." << endl;
      return;
    }
    data[index] = value;
  }

  T get(size_t index) const {
    if (index >= array_size) {
      cout << "Error: Index " << index << " out of bounds." << endl;
      return T();
    }
    return data[index];
  }

  size_t size() const { return array_size; }
};

int main() {
  SimpleArray<int> numbers(5);
  numbers.set(0, 100);
  numbers.set(1, 200);
  cout << "numbers[0] = " << numbers.get(0) << endl;
  cout << "numbers[1] = " << numbers.get(1) << endl;
  cout << "Size: " << numbers.size() << endl;

  SimpleArray<string> words(3);
  words.set(0, "apple");
  words.set(1, "banana");
  cout << "words[0] = " << words.get(0) << endl;
  cout << "words[1] = " << words.get(1) << endl;
  cout << "Size: " << words.size() << endl;

  return 0;
}
