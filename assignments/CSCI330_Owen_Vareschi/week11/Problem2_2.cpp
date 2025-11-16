#include <algorithm>
#include <cassert>
#include <chrono>
#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <tuple>

using BenchmarkResult = std::tuple<double, double, double>;

class Benchmarker {
 public:
  template <typename Func>
  static BenchmarkResult benchmark(Func function, int iterations = 1000) {
    using namespace std::chrono;

    double min_time = std::numeric_limits<double>::max();
    double max_time = 0.0;
    double total_time = 0.0;

    for (int i = 0; i < iterations; ++i) {
      auto start = high_resolution_clock::now();
      function();
      auto end = high_resolution_clock::now();

      double ms = duration<double, std::milli>(end - start).count();
      min_time = std::min(min_time, ms);
      max_time = std::max(max_time, ms);
      total_time += ms;
    }

    double avg_time = total_time / iterations;
    return {min_time, max_time, avg_time};
  }

  static std::string format_results(const BenchmarkResult& results) {
    double min_t = std::get<0>(results);
    double max_t = std::get<1>(results);
    double avg_t = std::get<2>(results);

    return "min: " + std::to_string(min_t) +
           " ms, max: " + std::to_string(max_t) +
           " ms, avg: " + std::to_string(avg_t) + " ms";
  }

  static std::optional<std::string> compare_results(
      const BenchmarkResult& result1, const BenchmarkResult& result2,
      const std::string& name1 = "Function 1",
      const std::string& name2 = "Function 2") {
    double avg1 = std::get<2>(result1);
    double avg2 = std::get<2>(result2);

    if (avg1 == avg2) return std::nullopt;

    if (avg1 < avg2) {
      return name1 + " is faster (" + std::to_string(avg1) + " ms vs " +
             std::to_string(avg2) + " ms)";
    } else {
      return name2 + " is faster (" + std::to_string(avg2) + " ms vs " +
             std::to_string(avg1) + " ms)";
    }
  }
};

int main() {
  auto fast_function = []() {
    int sum = 0;
    for (int i = 0; i < 100; ++i) sum += i;
    return sum;
  };

  auto slow_function = []() {
    int sum = 0;
    for (int i = 0; i < 10000; ++i) sum += i;
    return sum;
  };

  auto fast_results = Benchmarker::benchmark(fast_function, 1000);
  auto slow_results = Benchmarker::benchmark(slow_function, 100);

  std::cout << "Fast function: " << Benchmarker::format_results(fast_results)
            << std::endl;

  std::cout << "Slow function: " << Benchmarker::format_results(slow_results)
            << std::endl;

  auto comparison =
      Benchmarker::compare_results(fast_results, slow_results, "Fast", "Slow");
  if (comparison) {
    std::cout << *comparison << std::endl;
  }

  return 0;
}
