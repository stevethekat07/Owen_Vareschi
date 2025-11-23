#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>

std::set<int> setUnion(const std::set<int>& set1, const std::set<int>& set2) {
  std::set<int> result;
  std::set_union(set1.begin(), set1.end(), set2.begin(), set2.end(),
                 std::inserter(result, result.begin()));
  return result;
}

std::set<int> setIntersection(const std::set<int>& set1,
                              const std::set<int>& set2) {
  std::set<int> result;
  std::set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(),
                        std::inserter(result, result.begin()));
  return result;
}

std::set<int> setDifference(const std::set<int>& set1,
                            const std::set<int>& set2) {
  std::set<int> result;
  std::set_difference(set1.begin(), set1.end(), set2.begin(), set2.end(),
                      std::inserter(result, result.begin()));
  return result;
}

void printSet(const std::set<int>& s) {
  std::cout << "{ ";
  for (int elem : s) {
    std::cout << elem << " ";
  }
  std::cout << "}\n";
}

int main() {
  std::set<int> setA = {1, 2, 3, 5, 7};
  std::set<int> setB = {3, 4, 5, 6, 8};

  std::set<int> u = setUnion(setA, setB);
  std::set<int> i = setIntersection(setA, setB);
  std::set<int> d = setDifference(setA, setB);

  std::cout << "Set A: ";
  printSet(setA);
  std::cout << "Set B: ";
  printSet(setB);

  std::cout << "\nUnion: ";
  printSet(u);

  std::cout << "Intersection: ";
  printSet(i);

  std::cout << "Difference (A - B): ";
  printSet(d);

  return 0;
}
