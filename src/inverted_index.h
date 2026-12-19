#ifndef SEARCH_ENGINE_INVERTED_INDEX_H_
#define SEARCH_ENGINE_INVERTED_INDEX_H_

#include <cstdint>

#include "document_table.h"
#include "striped_hash_table.h"

namespace search_engine {

class InvertedIndex {
 public:
  InvertedIndex(StripedHashTable table, DocumentTable documents,
                uint32_t document_count);

  const StripedHashTable& Table() const;
  const DocumentTable& Documents() const;
  uint32_t DocumentCount() const;

 private:
  StripedHashTable table_;
  DocumentTable documents_;
  uint32_t document_count_;
};

}

#endif
