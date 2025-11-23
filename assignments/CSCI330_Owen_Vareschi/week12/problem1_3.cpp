#include <chrono>
#include <iostream>
#include <list>
#include <vector>

int main() {
  const int N = 10000;

  std::vector<int> vec;
  std::list<int> lst;

  auto start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < N; ++i) {
    vec.insert(vec.begin(), i);
  }
  auto end = std::chrono::high_resolution_clock::now();
  auto vec_front_time =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < N; ++i) {
    lst.push_front(i);
  }
  end = std::chrono::high_resolution_clock::now();
  auto list_front_time =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  vec.clear();
  lst.clear();

  start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < N; ++i) {
    vec.push_back(i);
  }
  end = std::chrono::high_resolution_clock::now();
  auto vec_back_time =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < N; ++i) {
    lst.push_back(i);
  }
  end = std::chrono::high_resolution_clock::now();
  auto list_back_time =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  volatile int middle_vec = vec[N / 2];
  end = std::chrono::high_resolution_clock::now();
  auto vec_middle_time =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  auto it = lst.begin();
  std::advance(it, N / 2);
  volatile int middle_list = *it;
  end = std::chrono::high_resolution_clock::now();
  auto list_middle_time =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  // Report results
  std::cout << "Adding elements to the front:\n";
  std::cout << "Vector: " << vec_front_time << " µs\n";
  std::cout << "List:   " << list_front_time << " µs\n";

  std::cout << "\nAdding elements to the back:\n";
  std::cout << "Vector: " << vec_back_time << " µs\n";
  std::cout << "List:   " << list_back_time << " µs\n";

  std::cout << "\nAccessing middle element:\n";
  std::cout << "Vector: " << vec_middle_time << " µs\n";
  std::cout << "List:   " << list_middle_time << " µs\n";

  return 0;
}
