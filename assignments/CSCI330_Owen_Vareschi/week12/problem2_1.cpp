#include <iostream>
#include <map>
#include <string>

int main() {
  std::map<std::string, int> wordCount;
  std::string word;

  std::cout << "Enter words (type 'quit' to finish):\n";

  while (true) {
    std::cin >> word;
    if (word == "quit") {
      break;
    }
    wordCount[word]++;
  }

  std::cout << "\nWord frequencies:\n";
  for (const auto& pair : wordCount) {
    std::cout << pair.first << ": " << pair.second << "\n";
  }

  std::string mostFrequent;
  int maxCount = 0;
  for (const auto& pair : wordCount) {
    if (pair.second > maxCount) {
      mostFrequent = pair.first;
      maxCount = pair.second;
    }
  }

  if (!mostFrequent.empty()) {
    std::cout << "\nMost frequent word: " << mostFrequent << " (" << maxCount
              << " times)\n";
  }

  return 0;
}
