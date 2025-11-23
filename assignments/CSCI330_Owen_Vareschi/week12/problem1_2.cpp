#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class StudentRoster {
 private:
  std::vector<std::string> students;

 public:
  void addStudent(const std::string& name) { students.push_back(name); }

  void insertStudent(const std::string& name, size_t position) {
    if (position > students.size()) {
      std::cout << "Position out of range. Adding to the end.\n";
      students.push_back(name);
    } else {
      students.insert(students.begin() + position, name);
    }
  }

  void removeStudent(const std::string& name) {
    auto it = std::find(students.begin(), students.end(), name);
    if (it != students.end()) {
      students.erase(it);
      std::cout << name << " has been removed.\n";
    } else {
      std::cout << name << " not found.\n";
    }
  }

  void displayStudents() const {
    std::cout << "Student Roster:\n";
    for (size_t i = 0; i < students.size(); ++i) {
      std::cout << i << ": " << students[i] << "\n";
    }
  }
};

int main() {
  StudentRoster roster;

  roster.addStudent("Alice");
  roster.addStudent("Bob");
  roster.addStudent("Charlie");

  roster.displayStudents();

  std::cout << "\nInserting Dave at position 1:\n";
  roster.insertStudent("Dave", 1);
  roster.displayStudents();

  std::cout << "\nRemoving Bob:\n";
  roster.removeStudent("Bob");
  roster.displayStudents();

  return 0;
}
