#include <cassert>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <variant>

using ConfigValue = std::variant<int, double, std::string, bool>;

class ConfigParser {
 private:
  std::map<std::string, std::string> raw_data;

  template <typename T>
  static std::optional<T> parse(const std::string& s) {
    std::istringstream iss(s);
    T value;
    if constexpr (std::is_same_v<T, bool>) {
      if (s == "true") return true;
      if (s == "false") return false;
      return std::nullopt;
    } else if constexpr (std::is_same_v<T, std::string>) {
      return s;
    } else {
      if (iss >> value && iss.eof()) return value;
      return std::nullopt;
    }
  }

 public:
  ConfigParser(const std::map<std::string, std::string>& data)
      : raw_data(data) {}

  template <typename T>
  std::optional<T> get_value(const std::string& key) {
    auto it = raw_data.find(key);
    if (it == raw_data.end()) return std::nullopt;
    return parse<T>(it->second);
  }

  template <typename T>
  T get_value_or(const std::string& key, const T& default_value) {
    auto result = get_value<T>(key);
    if (result.has_value()) return *result;
    return default_value;
  }

  std::map<std::string, ConfigValue> get_all_parsed() {
    std::map<std::string, ConfigValue> parsed;

    for (const auto& [key, value_str] : raw_data) {
      if (auto v = parse<int>(value_str))
        parsed[key] = *v;
      else if (auto v = parse<double>(value_str))
        parsed[key] = *v;
      else if (auto v = parse<bool>(value_str))
        parsed[key] = *v;
      else
        parsed[key] = value_str;
    }
    return parsed;
  }
};

int main() {
  std::map<std::string, std::string> config_data = {
      {"port", "8080"},
      {"host", "localhost"},
      {"timeout", "30.5"},
      {"debug", "true"},
      {"invalid_number", "not_a_number"}};

  ConfigParser parser(config_data);

  assert(parser.get_value<int>("port") == 8080);
  assert(parser.get_value<std::string>("host") == "localhost");
  assert(parser.get_value<double>("timeout") == 30.5);

  assert(!parser.get_value<int>("invalid_number").has_value());

  assert(parser.get_value_or<int>("missing_key", 3000) == 3000);

  std::cout << "All tests passed!" << std::endl;
  return 0;
}
