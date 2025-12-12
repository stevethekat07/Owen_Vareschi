#include <cctype>
#include <iostream>
#include <string>

bool is_valid_password(const std::string& password) {
  if (password.length() < 8) return false;

  bool has_upper = false;
  bool has_lower = false;
  bool has_digit = false;

  for (char c : password) {
    if (std::isupper(static_cast<unsigned char>(c))) has_upper = true;
    if (std::islower(static_cast<unsigned char>(c))) has_lower = true;
    if (std::isdigit(static_cast<unsigned char>(c))) has_digit = true;
  }

  return has_upper && has_lower && has_digit;
}

bool is_palindrome(const std::string& text) {
  std::string cleaned;

  for (char c : text) {
    if (!std::isspace(static_cast<unsigned char>(c))) {
      cleaned += std::tolower(static_cast<unsigned char>(c));
    }
  }

  int left = 0;
  int right = cleaned.length() - 1;

  while (left < right) {
    if (cleaned[left] != cleaned[right]) return false;
    left++;
    right--;
  }

  return true;
}

int main() {
  std::cout << "Password1: "
            << (is_valid_password("Password1") ? "Valid" : "Invalid")
            << std::endl;
  std::cout << "weak: " << (is_valid_password("weak") ? "Valid" : "Invalid")
            << std::endl;

  std::cout << "racecar: "
            << (is_palindrome("racecar") ? "Palindrome" : "Not palindrome")
            << std::endl;
  std::cout << "hello: "
            << (is_palindrome("hello") ? "Palindrome" : "Not palindrome")
            << std::endl;

  return 0;
}
