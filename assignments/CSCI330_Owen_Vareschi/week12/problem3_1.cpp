#include <chrono>
#include <cstdlib>
#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>

int main() {
  const int N = 100000;
  const int LOOKUPS = 10000;

  std::vector<int> data;
  data.reserve(N);

  for (int i = 0; i < N; ++i) {
    data.push_back(rand());
  }

  std::map<int, int> orderedMap;
  auto start = std::chrono::high_resolution_clock::now();
  for (int x : data) {
    orderedMap[x] = x;
  }
  auto end = std::chrono::high_resolution_clock::now();
  auto mapInsertTime =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
          .count();

  std::unordered_map<int, int> unorderedMap;
  start = std::chrono::high_resolution_clock::now();
  for (int x : data) {
    unorderedMap[x] = x;
  }
  end = std::chrono::high_resolution_clock::now();
  auto unorderedInsertTime =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
          .count();

  std::vector<int> keys;
  keys.reserve(LOOKUPS);
  for (int i = 0; i < LOOKUPS; ++i) {
    keys.push_back(data[rand() % N]);
  }

  start = std::chrono::high_resolution_clock::now();
  volatile int dummy;
  for (int key : keys) {
    dummy = orderedMap[key];
  }
  end = std::chrono::high_resolution_clock::now();
  auto mapLookupTime =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  for (int key : keys) {
    dummy = unorderedMap[key];
  }
  end = std::chrono::high_resolution_clock::now();
  auto unorderedLookupTime =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
          .count();

  std::cout << "Insertion time (ms):\n";
  std::cout << "std::map:         " << mapInsertTime << "\n";
  std::cout << "std::unordered_map: " << unorderedInsertTime << "\n\n";

  std::cout << "Lookup time for 10,000 searches (ms):\n";
  std::cout << "std::map:         " << mapLookupTime << "\n";
}
