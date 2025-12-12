#include <iostream>
#include <string>

std::string extract_domain(const std::string& email) {
  std::size_t at_pos = email.find('@');
  return email.substr(at_pos + 1);
}

std::string extract_filename(const std::string& path) {
  std::size_t slash_pos = path.rfind('/');
  return path.substr(slash_pos + 1);
}

int main() {
  std::string email = "alice.smith@university.edu";
  std::string path = "/home/projects/cpp/main.cpp";

  std::cout << "Domain: " << extract_domain(email) << std::endl;
  std::cout << "Filename: " << extract_filename(path) << std::endl;

  return 0;
}
