#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class FuzzyMatcher {
 public:
  int levenshtein_distance(const std::string& s1, const std::string& s2) {
    int n = s1.size();
    int m = s2.size();

    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1));

    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    for (int i = 1; i <= n; i++) {
      for (int j = 1; j <= m; j++) {
        int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;

        dp[i][j] = std::min(
            {dp[i - 1][j] + 1, dp[i][j - 1] + 1, dp[i - 1][j - 1] + cost});
      }
    }
    return dp[n][m];
  }

  double similarity_ratio(const std::string& s1, const std::string& s2) {
    if (s1.empty() && s2.empty()) return 1.0;

    int dist = levenshtein_distance(s1, s2);
    int max_len = std::max(s1.size(), s2.size());

    return 1.0 - (static_cast<double>(dist) / max_len);
  }

  std::vector<std::string> find_similar(
      const std::string& query, const std::vector<std::string>& candidates,
      double threshold = 0.6) {
    std::vector<std::string> results;

    for (const auto& c : candidates) {
      double sim = similarity_ratio(query, c);
      if (sim >= threshold) {
        results.push_back(c);
      }
    }

    return results;
  }

  bool contains_pattern(const std::string& text, const std::string& pattern) {
    size_t t_pos = 0, p_pos = 0;
    size_t star_text = 0, star_pattern = std::string::npos;

    while (t_pos < text.size()) {
      if (p_pos < pattern.size() &&
          (pattern[p_pos] == text[t_pos] || pattern[p_pos] == '?')) {
        t_pos++;
        p_pos++;
      } else if (p_pos < pattern.size() && pattern[p_pos] == '*') {
        star_pattern = p_pos++;
        star_text = t_pos;
      } else if (star_pattern != std::string::npos) {
        p_pos = star_pattern + 1;
        t_pos = ++star_text;
      } else {
        return false;
      }
    }

    while (p_pos < pattern.size() && pattern[p_pos] == '*') {
      p_pos++;
    }

    return p_pos == pattern.size();
  }
};

int main() {
  FuzzyMatcher matcher;

  std::cout << "Edit distance between 'kitten' and 'sitting': "
            << matcher.levenshtein_distance("kitten", "sitting") << std::endl;

  std::cout << "Similarity ratio: " << matcher.similarity_ratio("hello", "helo")
            << std::endl;

  std::vector<std::string> words = {"hello", "world", "help",
                                    "hero",  "hell",  "welcome"};
  auto similar = matcher.find_similar("hello", words, 0.6);

  std::cout << "Words similar to 'hello':" << std::endl;
  for (const auto& word : similar) {
    std::cout << "  " << word
              << " (similarity: " << matcher.similarity_ratio("hello", word)
              << ")" << std::endl;
  }

  std::cout << "\nPattern matching:" << std::endl;
  std::cout << "he*o matches hello: "
            << (matcher.contains_pattern("hello", "he*o") ? "Yes" : "No")
            << std::endl;
  std::cout << "he*o matches world: "
            << (matcher.contains_pattern("world", "he*o") ? "Yes" : "No")
            << std::endl;

  return 0;
}
