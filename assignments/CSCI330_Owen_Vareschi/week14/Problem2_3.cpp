#include <iostream>
#include <map>
#include <regex>
#include <string>

class TemplateEngine {
 private:
  std::map<std::string, std::string> variables;

 public:
  void set_variable(const std::string& name, const std::string& value) {
    variables[name] = value;
  }

  std::string render(const std::string& template_text) {
    std::string output = template_text;

    std::regex var_pattern(R"(\{\{([a-zA-Z0-9_]+)\}\})");
    std::smatch match;

    std::string temp = output;
    while (std::regex_search(temp, match, var_pattern)) {
      std::string var_name = match[1].str();
      std::string value = variables.count(var_name) ? variables[var_name] : "";
      output.replace(output.find(match[0]), match[0].length(), value);
      temp = match.suffix();
    }

    return output;
  }

  std::string render_with_conditionals(const std::string& template_text) {
    std::string output = template_text;
    std::regex if_pattern(R"(\{\{#if ([a-zA-Z0-9_]+)\}\}(.*?)\{\{\/if\}\})");
    std::regex unless_pattern(
        R"(\{\{#unless ([a-zA-Z0-9_]+)\}\}(.*?)\{\{\/unless\}\})");
    std::smatch match;

    while (std::regex_search(output, match, if_pattern)) {
      std::string var = match[1].str();
      std::string body = match[2].str();

      bool present = variables.count(var) && !variables[var].empty();
      std::string replacement = present ? body : "";
      output.replace(match.position(0), match.length(0), replacement);
    }
    while (std::regex_search(output, match, unless_pattern)) {
      std::string var = match[1].str();
      std::string body = match[2].str();

      bool present = variables.count(var) && !variables[var].empty();
      std::string replacement = present ? "" : body;
      output.replace(match.position(0), match.length(0), replacement);
    }
    return render(output);
  }
};

int main() {
  TemplateEngine engine;
  engine.set_variable("name", "Alice");
  engine.set_variable("age", "25");
  engine.set_variable("city", "New York");

  std::string basic_template =
      "Hello {{name}}! You are {{age}} years old and live in {{city}}.";

  std::cout << engine.render(basic_template) << std::endl;

  std::string conditional_template =
      "Welcome {{name}}! "
      "{{#if age}}You are {{age}} years old. {{/if}}"
      "{{#unless phone}}Please provide your phone number. {{/unless}}";

  std::cout << engine.render_with_conditionals(conditional_template)
            << std::endl;

  return 0;
}
