#include <iostream>
#include <string>
#include <vector>

class CSVParser {
 public:
  std::vector<std::string> parse_line(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool in_quotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
      char c = line[i];

      if (c == '"') {
        if (in_quotes && i + 1 < line.size() && line[i + 1] == '"') {
          field += '"';
          ++i;
        } else {
          in_quotes = !in_quotes;
        }
      } else if (c == ',' && !in_quotes) {
        fields.push_back(field);
        field.clear();
      } else {
        field += c;
      }
    }
    fields.push_back(field);

    return fields;
  }

  void print_parsed(const std::vector<std::string>& fields) {
    for (size_t i = 0; i < fields.size(); ++i) {
      std::cout << "Field " << i << ": '" << fields[i] << "'" << std::endl;
    }
  }
};

int main() {
  CSVParser parser;

  std::string simple = "John,Doe,30,Engineer";
  std::string quoted = "John,\"Doe, Jr.\",30,\"Software Engineer\"";
  std::string escaped = "John,\"He said \"\"Hello\"\"\",30,Engineer";

  std::cout << "Simple CSV:" << std::endl;
  parser.print_parsed(parser.parse_line(simple));

  std::cout << "\nQuoted CSV:" << std::endl;
  parser.print_parsed(parser.parse_line(quoted));

  std::cout << "\nEscaped CSV:" << std::endl;
  parser.print_parsed(parser.parse_line(escaped));

  return 0;
}
