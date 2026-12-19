#include "document_table.h"

#include <utility>

namespace search_engine {

DocumentTable::DocumentTable(std::size_t document_count)
    : documents_(document_count) {}

void DocumentTable::Set(std::uint32_t doc_id, DocumentInfo info) {
  documents_.at(doc_id) = std::move(info);
}

const DocumentInfo& DocumentTable::Get(std::uint32_t doc_id) const {
  return documents_.at(doc_id);
}

std::size_t DocumentTable::Size() const { return documents_.size(); }

}
