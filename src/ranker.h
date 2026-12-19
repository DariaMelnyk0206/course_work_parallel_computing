#ifndef SEARCH_ENGINE_RANKER_H_
#define SEARCH_ENGINE_RANKER_H_

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "inverted_index.h"

namespace search_engine {

struct WeightedTerm {
  std::string term;
  uint64_t hash;
  double weight;
};

struct RankedDocument {
  uint32_t doc_index;
  double score;
  uint32_t anchor_offset;
  std::string anchor_term;
};

struct SearchResult {
  std::string doc_id;
  double score;
  std::string snippet;
  std::string title;
};

class Ranker {
 public:
  static std::vector<RankedDocument> Rank(
      const std::vector<WeightedTerm>& terms, const InvertedIndex& index,
      int top_k, size_t* total_matches = nullptr);
};

}

#endif
