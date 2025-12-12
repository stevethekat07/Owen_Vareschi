#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

class TextAnalyzer {
 private:
  std::string text;

 public:
  TextAnalyzer(const std::string& input) : text(input) {}

  int count_words() {
    std::istringstream iss(text);
    std::string word;
    int count = 0;

    while (iss >> word) {
      count++;
    }
    return count;
  }

  int count_sentences() {
    int count = 0;
    for (char c : text) {
      if (c == '.' || c == '!' || c == '?') {
        count++;
      }
    }
    return count;
  }

  std::map<char, int> character_frequency() {
    std::map<char, int> freq;

    for (char c : text) {
      if (std::isalpha(static_cast<unsigned char>(c))) {
        char lower = std::tolower(static_cast<unsigned char>(c));
        freq[lower]++;
      }
    }
    return freq;
  }

  std::string most_common_word() {
    std::map<std::string, int> word_count;
    std::string cleaned;

    for (char c : text) {
      if (std::isalnum(static_cast<unsigned char>(c))) {
        cleaned += std::tolower(static_cast<unsigned char>(c));
      } else {
        cleaned += ' ';
      }
    }

    std::istringstream iss(cleaned);
    std::string word;

    while (iss >> word) {
      word_count[word]++;
    }

    int max_count = 0;
    std::string most_common;

    for (const auto& pair : word_count) {
      if (pair.second > max_count) {
        max_count = pair.second;
        most_common = pair.first;
      }
    }

    return most_common;
  }

  void print_statistics() {
    std::cout << "Words: " << count_words() << std::endl;
    std::cout << "Sentences: " << count_sentences() << std::endl;
    std::cout << "Most common word: " << most_common_word() << std::endl;

    std::cout << "Character frequencies:" << std::endl;
    auto freq = character_frequency();
    for (const auto& pair : freq) {
      std::cout << "  " << pair.first << ": " << pair.second << std::endl;
    }
  }
};

int main() {
  std::string text =
      "The quick brown fox jumps over the lazy dog. "
      "The dog was sleeping in the sun. What a beautiful day!";

  TextAnalyzer analyzer(text);
  analyzer.print_statistics();

  return 0;
}
