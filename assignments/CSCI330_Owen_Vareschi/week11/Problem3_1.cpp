#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>
#include <variant>
#include <vector>

using DataPoint = std::variant<int, double, std::string>;
using ProcessingResult = std::tuple<size_t, size_t, double>;
using DataSummary =
    std::tuple<std::optional<double>, std::optional<double>, size_t>;

class TimedOperation {
 private:
  std::chrono::steady_clock::time_point start_time;
  std::string operation_name;

 public:
  TimedOperation(const std::string& name)
      : operation_name(name), start_time(std::chrono::steady_clock::now()) {}

  ~TimedOperation() {
    auto end = std::chrono::steady_clock::now();
    double ms =
        std::chrono::duration<double, std::milli>(end - start_time).count();
    std::cout << operation_name << " took " << ms << " ms\n";
  }

  double elapsed_ms() const {
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(end - start_time).count();
  }
};

class DataAnalyzer {
 private:
  std::vector<DataPoint> data;

  static std::optional<int> try_int(const std::string& s) {
    std::istringstream iss(s);
    int v;
    if (iss >> v && iss.eof()) return v;
    return std::nullopt;
  }

  static std::optional<double> try_double(const std::string& s) {
    std::istringstream iss(s);
    double v;
    if (iss >> v && iss.eof()) return v;
    return std::nullopt;
  }

 public:
  void add_data_point(const DataPoint& point) { data.push_back(point); }

  void load_from_strings(const std::vector<std::string>& raw_data) {
    for (const auto& s : raw_data) {
      if (auto iv = try_int(s)) {
        data.push_back(*iv);
      } else if (auto dv = try_double(s)) {
        data.push_back(*dv);
      } else {
        data.push_back(s);  // fallback as string
      }
    }
  }

  ProcessingResult process_data() {
    TimedOperation timer("Processing");

    size_t processed = 0;
    size_t errors = 0;

    for (auto& point : data) {
      processed++;
    }

    double time_ms = timer.elapsed_ms();
    return {processed, errors, time_ms};
  }

  DataSummary calculate_numeric_summary() {
    std::optional<double> min_val;
    std::optional<double> max_val;
    size_t count = 0;

    for (const auto& p : data) {
      if (std::holds_alternative<int>(p)) {
        double v = std::get<int>(p);
        if (!min_val || v < *min_val) min_val = v;
        if (!max_val || v > *max_val) max_val = v;
        count++;
      } else if (std::holds_alternative<double>(p)) {
        double v = std::get<double>(p);
        if (!min_val || v < *min_val) min_val = v;
        if (!max_val || v > *max_val) max_val = v;
        count++;
      }
    }

    return {min_val, max_val, count};
  }

  template <typename T>
  std::vector<T> get_data_of_type() {
    std::vector<T> result;
    for (const auto& p : data) {
      if (std::holds_alternative<T>(p)) {
        result.push_back(std::get<T>(p));
      }
    }
    return result;
  }

  std::optional<std::string> export_summary() {
    auto [min_val, max_val, count] = calculate_numeric_summary();

    size_t total = data.size();
    size_t strings = get_data_of_type<std::string>().size();

    std::string result =
        "Data Analysis Summary\n"
        "====================\n" +
        std::string("Total data points: ") + std::to_string(total) + "\n" +
        "Numeric values: " + std::to_string(count);

    if (count > 0) {
      result += " (min: " + std::to_string(*min_val) +
                ", max: " + std::to_string(*max_val) + ")\n";
    } else {
      result += "\n";
    }

    result += "String values: " + std::to_string(strings) + "\n";
    return result;
  }
};

int main() {
  DataAnalyzer analyzer;

  std::vector<std::string> raw_data = {"42",      "3.14159",     "hello", "99",
                                       "2.71828", "invalid_num", "world"};

  analyzer.load_from_strings(raw_data);

  auto [processed, errors, time_ms] = analyzer.process_data();
  auto [min_val, max_val, numeric_count] = analyzer.calculate_numeric_summary();

  assert(processed == 7);
  assert(errors == 0);
  assert(time_ms > 0);

  assert(min_val.has_value() && *min_val == 2.71828);
  assert(max_val.has_value() && *max_val == 99);
  assert(numeric_count == 4);

  auto strings = analyzer.get_data_of_type<std::string>();
  assert(strings.size() == 3);

  auto summary = analyzer.export_summary();
  assert(summary.has_value());

  std::cout << "\n" << *summary << std::endl;
}
