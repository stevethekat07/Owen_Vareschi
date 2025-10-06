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
    std::cout << "[Console] " << message << "\n";
  }
};

struct FileLogger : Logger {
  std::string filename;

  FileLogger(const std::string& file) : filename(file) {}

  void log(const std::string& message) const override {
    std::ofstream out(filename, std::ios::app);
    if (out) {
      out << "[File] " << message << "\n";
    }
  }
};

struct SilentLogger : Logger {
  void log(const std::string& message) const override { (void)message; }
};

int main() {
  Logger* loggers[3] = {new ConsoleLogger(), new FileLogger("log.txt"),
                        new SilentLogger()};

  for (Logger* logger : loggers) {
    logger->log("System started successfully.");
    logger->log_error("Low memory warning.");
  }
  for (Logger* logger : loggers) {
    delete logger;
  }
  return 0;
}
