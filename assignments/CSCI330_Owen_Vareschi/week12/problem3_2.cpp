#include <iostream>
#include <string>
#include <unordered_set>

struct Student {
  std::string name;
  int id;
  std::string major;

  bool operator==(const Student& other) const { return id == other.id; }
};

struct StudentHash {
  std::size_t operator()(const Student& s) const {
    std::hash<int> intHasher;
    std::hash<std::string> stringHasher;

    size_t h1 = intHasher(s.id);
    size_t h2 = stringHasher(s.name);
    size_t h3 = stringHasher(s.major);

    return h1 ^ (h2 << 1) ^ (h3 << 2);
  }
};

int main() {
  std::unordered_set<Student, StudentHash> students;

  students.insert({"Alice", 101, "Computer Science"});
  students.insert({"Bob", 102, "Math"});
  students.insert({"Charlie", 103, "Physics"});
  students.insert({"Alice", 104, "Biology"});
  students.insert({"Bob", 102, "Math"});

  std::cout << "Students in the set:\n";
  for (const auto& s : students) {
    std::cout << "ID: " << s.id << ", Name: " << s.name
              << ", Major: " << s.major << "\n";
  }

  return 0;
}
