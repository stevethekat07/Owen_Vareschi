#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class StudentNotFoundException : public std::runtime_error {
 public:
  StudentNotFoundException(const std::string& message)
      : std::runtime_error(message) {}
};

class InvalidGradeException : public std::invalid_argument {
 public:
  InvalidGradeException(const std::string& message)
      : std::invalid_argument(message) {}
};

class Student {
 private:
  int id;
  std::string name;
  std::vector<double> grades;

 public:
  Student(int id, const std::string& name) : id(id), name(name) {}

  int get_id() const { return id; }
  const std::string& get_name() const { return name; }

  void add_grade(double grade) {
    if (grade < 0 || grade > 100) {
      throw InvalidGradeException("Grade must be 0-100");
    }
    grades.push_back(grade);
  }

  double calculate_gpa() const {
    if (grades.empty()) {
      throw std::runtime_error("No grades available for GPA calculation");
    }
    double sum = 0.0;
    for (double g : grades) sum += g;
    return sum / grades.size();
  }

  void display() const {
    std::cout << "ID: " << id << ", Name: " << name << ", Grades: ";
    if (grades.empty())
      std::cout << "None";
    else {
      for (double g : grades) std::cout << g << " ";
    }
    std::cout << std::endl;
  }

  std::string serialize() const {
    std::ostringstream oss;
    oss << id << ";" << name;
    for (double g : grades) oss << ";" << g;
    return oss.str();
  }

  static Student deserialize(const std::string& line) {
    std::istringstream iss(line);
    std::string token;
    std::getline(iss, token, ';');
    int id = std::stoi(token);
    std::getline(iss, token, ';');
    std::string name = token;
    Student s(id, name);
    while (std::getline(iss, token, ';')) {
      s.grades.push_back(std::stod(token));
    }
    return s;
  }
};

class StudentFileManager {
 private:
  std::string filename;

 public:
  StudentFileManager(const std::string& filename) : filename(filename) {}

  void save_students(const std::vector<Student>& students) {
    std::ofstream ofs(filename, std::ios::trunc);
    if (!ofs) throw std::runtime_error("Cannot open file for writing");
    for (const auto& s : students) {
      ofs << s.serialize() << "\n";
    }
  }

  std::vector<Student> load_students() {
    std::ifstream ifs(filename);
    std::vector<Student> students;
    if (!ifs) return students;
    std::string line;
    while (std::getline(ifs, line)) {
      if (!line.empty()) students.push_back(Student::deserialize(line));
    }
    return students;
  }
};

class StudentManagementSystem {
 private:
  std::vector<Student> students;
  StudentFileManager file_manager;

 public:
  StudentManagementSystem(const std::string& data_file)
      : file_manager(data_file) {
    try {
      students = file_manager.load_students();
    } catch (const std::exception& e) {
      std::cout << "Warning: Could not load existing data: " << e.what()
                << std::endl;
    }
  }

  ~StudentManagementSystem() {
    try {
      file_manager.save_students(students);
    } catch (const std::exception& e) {
      std::cout << "Warning: Could not save data: " << e.what() << std::endl;
    }
  }

  void run() {
    int choice;
    do {
      display_menu();
      std::cout << "Enter choice: ";
      if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input! Enter a number.\n";
        continue;
      }

      try {
        switch (choice) {
          case 1:
            add_student();
            break;
          case 2:
            remove_student();
            break;
          case 3:
            search_student();
            break;
          case 4:
            display_all_students();
            break;
          case 5:
            add_grade_to_student();
            break;
          case 0:
            std::cout << "Goodbye!" << std::endl;
            break;
          default:
            std::cout << "Invalid choice!" << std::endl;
        }
      } catch (const StudentNotFoundException& e) {
        std::cout << "Student Error: " << e.what() << std::endl;
      } catch (const InvalidGradeException& e) {
        std::cout << "Grade Error: " << e.what() << std::endl;
      } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
      }

    } while (choice != 0);
  }

 private:
  void display_menu() {
    std::cout << "\n=== Student Management System ===" << std::endl;
    std::cout << "1. Add Student" << std::endl;
    std::cout << "2. Remove Student" << std::endl;
    std::cout << "3. Search Student" << std::endl;
    std::cout << "4. Display All Students" << std::endl;
    std::cout << "5. Add Grade to Student" << std::endl;
    std::cout << "0. Exit" << std::endl;
  }

  void add_student() {
    int id;
    std::string name;
    std::cout << "Enter student ID: ";
    std::cin >> id;
    std::cin.ignore();
    std::cout << "Enter student name: ";
    std::getline(std::cin, name);
    students.emplace_back(id, name);
    std::cout << "Student added.\n";
  }

  void remove_student() {
    int id;
    std::cout << "Enter student ID to remove: ";
    std::cin >> id;
    auto it =
        std::remove_if(students.begin(), students.end(),
                       [id](const Student& s) { return s.get_id() == id; });
    if (it == students.end())
      throw StudentNotFoundException("Student not found");
    students.erase(it, students.end());
    std::cout << "Student removed.\n";
  }

  void search_student() {
    int id;
    std::cout << "Enter student ID to search: ";
    std::cin >> id;
    Student* s = find_student_by_id(id);
    if (!s) throw StudentNotFoundException("Student not found");
    s->display();
  }

  void display_all_students() {
    if (students.empty()) {
      std::cout << "No students found.\n";
      return;
    }
    for (const auto& s : students) s.display();
  }

  void add_grade_to_student() {
    int id;
    double grade;
    std::cout << "Enter student ID: ";
    std::cin >> id;
    Student* s = find_student_by_id(id);
    if (!s) throw StudentNotFoundException("Student not found");
    std::cout << "Enter grade (0-100): ";
    std::cin >> grade;
    s->add_grade(grade);
    std::cout << "Grade added.\n";
  }

  Student* find_student_by_id(int id) {
    for (auto& s : students) {
      if (s.get_id() == id) return &s;
    }
    return nullptr;
  }
};

int main() {
  try {
    StudentManagementSystem system("students.txt");
    system.run();
  } catch (const std::exception& e) {
    std::cout << "Fatal error: " << e.what() << std::endl;
    return 1;
  }
  return 0;
}
