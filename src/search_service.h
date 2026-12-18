#ifndef SEARCH_ENGINE_SEARCH_SERVICE_H_
#define SEARCH_ENGINE_SEARCH_SERVICE_H_

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "config.h"
#include "inverted_index.h"
#include "ollama_client.h"
#include "ranker.h"

namespace search_engine {

struct IndexStats {
  uint32_t documents = 0;
  int64_t index_build_time_ms = 0;
  int threads_used = 0;
};

enum class IndexOutcome { kOk, kAlreadyInProgress };

struct QueryExpansion {
  std::vector<std::string> original_terms;
  std::vector<std::string> new_terms;
  std::vector<std::string> expanded_terms;
  std::vector<WeightedTerm> weighted_terms;
  bool used_fallback = false;
};

struct KeywordSearchOutcome {
  std::vector<SearchResult> results;
  size_t total_matches = 0;
  int64_t search_time_ms = 0;
};

class SearchService {
 public:
  explicit SearchService(Config config);

  IndexOutcome BuildIndex(int num_threads, uint32_t* documents_indexed,
                          int64_t* time_ms);

  QueryExpansion ExpandQuery(const std::string& query);

  KeywordSearchOutcome RunKeywordSearch(const QueryExpansion& expansion);

  static std::vector<SearchResult> AttachSnippets(
      const std::string& dataset_dir, const InvertedIndex& index,
      const std::vector<RankedDocument>& ranked);

  IndexStats Stats() const;

  bool OllamaAvailable() const;

 private:
  std::shared_ptr<const InvertedIndex> CurrentIndex() const;
  void PublishIndex(std::shared_ptr<const InvertedIndex> next, uint32_t docs,
                    int64_t build_time_ms, int threads);

  Config config_;
  OllamaClient ollama_client_;

  mutable std::mutex index_mutex_;
  std::shared_ptr<const InvertedIndex> index_;
  IndexStats stats_;

  class IndexingGuard;

  std::atomic<bool> indexing_in_progress_{false};
};

}

#endif
