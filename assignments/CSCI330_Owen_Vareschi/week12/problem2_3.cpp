#include <iostream>
#include <map>
#include <set>
#include <string>

class StudentSystem {
 private:
  std::map<int, std::string> idToName;
  std::map<std::string, double> nameToGPA;
  std::set<std::string> honorRoll;

 public:
  void addStudent(int id, const std::string& name, double gpa) {
    idToName[id] = name;
    nameToGPA[name] = gpa;
    if (gpa >= 3.5) {
      honorRoll.insert(name);
    }
  }

  void findGPAByID(int id) const {
    auto it = idToName.find(id);
    if (it != idToName.end()) {
      const std::string& name = it->second;
      double gpa = nameToGPA.at(name);
      std::cout << "Student ID " << id << " (" << name << ") has GPA: " << gpa
                << "\n";
    } else {
      std::cout << "Student with ID " << id << " not found.\n";
    }
  }

  void listHonorRoll() const {
    std::cout << "Honor Roll Students (GPA >= 3.5):\n";
    for (const std::string& name : honorRoll) {
      std::cout << name << " (" << nameToGPA.at(name) << ")\n";
    }
  }

  void displayAllStudents() const {
    std::cout << "All Students:\n";
    for (const auto& [id, name] : idToName) {
      double gpa = nameToGPA.at(name);
      std::cout << "ID: " << id << ", Name: " << name << ", GPA: " << gpa
                << "\n";
    }
  }
};

int main() {
  StudentSystem system;

  system.addStudent(101, "Alice", 3.8);
  system.addStudent(102, "Bob", 3.2);
  system.addStudent(103, "Charlie", 3.6);
  system.addStudent(104, "Diana", 2.9);

  system.displayAllStudents();
  std::cout << "\n";
  system.findGPAByID(103);
  system.findGPAByID(105);
  std::cout << "\n";
  system.listHonorRoll();

  return 0;
}
