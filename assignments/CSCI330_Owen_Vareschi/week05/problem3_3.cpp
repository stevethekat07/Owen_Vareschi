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

struct Application {
  Logger* logger;

  Application(Logger* log) : logger(log) {}

  void run() {
    logger->log("Application started");
    do_some_work();
    logger->log("Application finished");
  }

 private:
  void do_some_work() {
    logger->log("Doing important work...");
    logger->log_error("Something went wrong!");
    logger->log("Recovered from error");
  }
};

int main() {
  ConsoleLogger consoleLogger;
  FileLogger fileLogger("log.txt");
  SilentLogger silentLogger;

  Application app1(&consoleLogger);
  app1.run();

  Application app2(&fileLogger);
  app2.run();

  Application app3(&silentLogger);
  app3.run();

  return 0;
}
