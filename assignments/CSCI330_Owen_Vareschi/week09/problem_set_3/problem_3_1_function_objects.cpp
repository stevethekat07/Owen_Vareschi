#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

class StatisticsAccumulator {
 private:
  int count;
  double sum;
  double sum_squares;
  double min_val;
  double max_val;

 public:
  StatisticsAccumulator()
      : count(0),
        sum(0),
        sum_squares(0),
        min_val(std::numeric_limits<double>::max()),
        max_val(std::numeric_limits<double>::lowest()) {}

  void operator()(double value) {
    count++;
    sum += value;
    sum_squares += value * value;
    if (value < min_val) min_val = value;
    if (value > max_val) max_val = value;
  }

  double get_mean() const { return count == 0 ? 0 : sum / count; }

  double get_variance() const {
    if (count <= 1) return 0;
    double mean = get_mean();
    return (sum_squares / count) - (mean * mean);
  }

  double get_std_dev() const { return std::sqrt(get_variance()); }

  double get_min() const { return min_val; }
  double get_max() const { return max_val; }
  int get_count() const { return count; }

  void reset() {
    count = 0;
    sum = 0;
    sum_squares = 0;
    min_val = std::numeric_limits<double>::max();
    max_val = std::numeric_limits<double>::lowest();
  }
};

class HistogramBuilder {
 private:
  std::vector<int> bins;
  double min_val;
  double max_val;
  double bin_width;

 public:
  HistogramBuilder(double min_val, double max_val, int num_bins)
      : bins(num_bins, 0), min_val(min_val), max_val(max_val) {
    bin_width = (max_val - min_val) / num_bins;
  }

  void operator()(double value) {
    if (value < min_val || value > max_val) return;
    int index = static_cast<int>((value - min_val) / bin_width);
    if (index == bins.size()) index--;  // edge case
    bins[index]++;
  }

  void print_histogram() const {
    for (size_t i = 0; i < bins.size(); ++i) {
      double bin_start = min_val + i * bin_width;
      double bin_end = bin_start + bin_width;
      std::cout << std::fixed << std::setprecision(1) << "[" << bin_start
                << " - " << bin_end << "): ";
      for (int j = 0; j < bins[i]; ++j) std::cout << "*";
      std::cout << "\n";
    }
  }
};

int main() {
  std::vector<double> data = {23.5, 45.2, 12.8, 67.1, 34.6, 89.3, 56.7, 78.9,
                              43.2, 29.1, 65.4, 87.6, 54.3, 32.8, 76.5};

  std::cout << "Processing " << data.size() << " data points:\n";

  StatisticsAccumulator stats;
  std::for_each(data.begin(), data.end(), std::ref(stats));

  std::cout << "Count: " << stats.get_count() << "\n";
  std::cout << "Mean: " << stats.get_mean() << "\n";
  std::cout << "Variance: " << stats.get_variance() << "\n";
  std::cout << "Std Dev: " << stats.get_std_dev() << "\n";
  std::cout << "Min: " << stats.get_min() << "\n";
  std::cout << "Max: " << stats.get_max() << "\n";

  HistogramBuilder histogram(0, 100, 10);
  std::for_each(data.begin(), data.end(), std::ref(histogram));

  std::cout << "\nHistogram:\n";
  histogram.print_histogram();

  return 0;
}
