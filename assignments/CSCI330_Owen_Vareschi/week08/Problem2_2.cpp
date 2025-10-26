#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

class FileProcessor {
 private:
  std::ifstream file;
  std::string filename;

 public:
  FileProcessor(const std::string& fname) : filename(fname) {
    file.open(filename);
    if (!file.is_open()) {
      throw std::runtime_error("Cannot open file: " + filename);
    }
  }

  ~FileProcessor() {
    if (file.is_open()) {
      file.close();
      std::cout << "File '" << filename << "' closed automatically.\n";
    }
  }

  FileProcessor(const FileProcessor&) = delete;
  FileProcessor& operator=(const FileProcessor&) = delete;

  int count_lines() {
    file.clear();
    file.seekg(0);
    int lines = 0;
    std::string line;
    while (std::getline(file, line)) {
      ++lines;
    }
    file.clear();
    file.seekg(0);
    return lines;
  }

  int count_words() {
    file.clear();
    file.seekg(0);
    int words = 0;
    std::string word;
    while (file >> word) {
      ++words;
    }
    file.clear();
    file.seekg(0);
    return words;
  }

  int count_characters() {
    file.clear();
    file.seekg(0);
    int chars = 0;
    char c;
    while (file.get(c)) {
      ++chars;
    }
    file.clear();
    file.seekg(0);
    return chars;
  }
};

void test_file_processing(const std::string& filename) {
  try {
    FileProcessor processor(filename);

    std::cout << "Lines: " << processor.count_lines() << std::endl;
    std::cout << "Words: " << processor.count_words() << std::endl;
    std::cout << "Characters: " << processor.count_characters() << std::endl;

    if (processor.count_lines() > 100) {
      throw std::runtime_error("File too large!");
    }

  } catch (const std::exception& e) {
    std::cout << "Error: " << e.what() << std::endl;
  }
}

int main() {
  std::string filename;

  std::cout << "Enter filename to process: ";
  std::cin >> filename;

  test_file_processing(filename);

  return 0;
}
