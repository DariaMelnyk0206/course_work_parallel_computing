#ifndef SEARCH_ENGINE_CONFIG_H_
#define SEARCH_ENGINE_CONFIG_H_

#include <string>

namespace search_engine {

struct Config {
  int port = 8080;
  std::string dataset_dir = "./dataset";
  std::string web_dir = "./web";
  std::string ollama_host = "http://localhost:11434";
  std::string ollama_model = "qwen2.5:1.5b";
  int llm_timeout_ms = 5000;
  bool expansion_enabled = true;
  int request_threads = 64;
  int request_queue = 128;
  int max_index_threads = 256;
  int top_k = 20;

  static Config FromEnvironment();
};

}

#endif
