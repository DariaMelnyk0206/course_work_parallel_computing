#ifndef SEARCH_ENGINE_INDEX_BUILDER_H_
#define SEARCH_ENGINE_INDEX_BUILDER_H_

#include <cstdint>
#include <memory>
#include <optional>
#include <string>

#include "inverted_index.h"

namespace search_engine {

struct IndexBuildResult {
  std::shared_ptr<const InvertedIndex> index;
  uint32_t documents_indexed = 0;
  int64_t time_ms = 0;
};

class IndexBuilder {
 public:
  static IndexBuildResult Build(const std::string& dataset_dir,
                                int num_threads);

  struct MetadataRow {
    std::string id;
    std::string title;
    std::string year;
  };

  static std::optional<MetadataRow> ParseMetadataLine(const std::string& line);
};

}

#endif
