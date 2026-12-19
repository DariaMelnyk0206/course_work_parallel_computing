#ifndef SEARCH_ENGINE_LOGGER_H_
#define SEARCH_ENGINE_LOGGER_H_

#include <mutex>
#include <string>

namespace search_engine {

class Logger {
 public:
  static Logger& Instance();

  void Info(const std::string& message);
  void Warn(const std::string& message);
  void Error(const std::string& message);

 private:
  Logger() = default;
  void WriteLine(const char* level, const std::string& message);

  std::mutex mutex_;
};

}

#endif
