#ifndef SEARCH_ENGINE_OLLAMA_CLIENT_H_
#define SEARCH_ENGINE_OLLAMA_CLIENT_H_

#include <chrono>
#include <mutex>
#include <string>
#include <vector>

namespace search_engine {

struct ExpansionResult {
  std::vector<std::string> new_terms;
  bool used_fallback = false;
};

class OllamaClient {
 public:
  OllamaClient(std::string host, std::string model,
               std::chrono::milliseconds timeout);

  ExpansionResult Expand(const std::string& original_query,
                         const std::vector<std::string>& original_terms);

  bool IsAvailable() const;

  static std::string BuildPrompt(const std::string& original_query);

 private:
  std::string host_;
  std::string model_;
  std::chrono::milliseconds timeout_;
  mutable std::timed_mutex generate_mutex_;
};

}

#endif
