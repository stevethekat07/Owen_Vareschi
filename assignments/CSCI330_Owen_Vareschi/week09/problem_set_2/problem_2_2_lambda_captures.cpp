#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

class DataProcessor {
 private:
  std::string processor_name;
  int processing_count;
  std::vector<int> results;

 public:
  DataProcessor(const std::string& name)
      : processor_name(name), processing_count(0) {}

  auto create_filter(int threshold) {
    return [this, threshold, name = processor_name](int value) mutable {
      ++processing_count;
      return value > threshold;
    };
  }

  auto create_transformer(int multiplier, int offset) {
    return [m = multiplier, o = offset](int value) { return value * m + o; };
  }

  auto create_accumulator() {
    int sum = 0;
    return [sum](int value) mutable {
      sum += value;
      return sum;
    };
  }

  void process_data(const std::vector<int>& input_data) {
    std::cout << "Processing with " << processor_name << ":\n";

    auto filter = create_filter(10);
    auto transform = create_transformer(2, 5);
    auto accumulate = create_accumulator();

    std::vector<int> filtered;
    std::copy_if(input_data.begin(), input_data.end(),
                 std::back_inserter(filtered), filter);

    std::vector<int> transformed;
    std::transform(filtered.begin(), filtered.end(),
                   std::back_inserter(transformed), transform);

    std::cout << "Filtered and transformed data: ";
    for (int val : transformed) {
      int total = accumulate(val);
      std::cout << val << " ";
      results.push_back(total);
    }
    std::cout << "\nRunning totals: ";
    for (int r : results) std::cout << r << " ";
    std::cout << "\nItems processed: " << processing_count << "\n";
  }

  auto create_problematic_lambda() {
    int local_var = 42;
    return [&local_var]() { return local_var; };
  }

  auto create_safe_lambda() {
    int local_var = 42;
    return [local_var]() { return local_var; };
  }
};

int main() {
  DataProcessor processor("NumberCruncher");
  std::vector<int> test_data = {5, 15, 8, 22, 3, 18, 12, 7};

  processor.process_data(test_data);

  std::cout << "\nTesting lambda lifetime:\n";
  auto bad_lambda = processor.create_problematic_lambda();
  auto safe_lambda = processor.create_safe_lambda();

  std::cout << "Safe lambda result: " << safe_lambda() << "\n";
  std::cout << "Problematic lambda result (undefined behavior if used): "
               "skipped for safety\n";

  return 0;
}
