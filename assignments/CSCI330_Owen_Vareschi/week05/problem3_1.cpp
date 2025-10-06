#include <fstream>
#include <iostream>
#include <string>

struct Logger {
  virtual ~Logger() = default;
  virtual void log(const std::string& message) const = 0;
  virtual void log_error(const std::string& message) const {
    log("ERROR: " + message);
  }
};

struct ConsoleLogger : Logger {
  void log(const std::string& message) const override {
    std::cout << "[Console] " << message << std::endl;
  }
};

struct FileLogger : Logger {
  std::string filename;

  FileLogger(const std::string& file) : filename(file) {}

  void log(const std::string& message) const override {
    std::ofstream outfile(filename, std::ios::app);
    if (outfile.is_open()) {
      outfile << message << std::endl;
    }
  }
};

int main() {
  Logger* loggers[2] = {new ConsoleLogger(), new FileLogger("log.txt")};

  for (Logger* logger : loggers) {
    logger->log("System initialized.");
    logger->log_error("Disk not found.");
  }

  for (Logger* logger : loggers) {
    delete logger;
  }

  return 0;
}
