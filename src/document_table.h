#ifndef SEARCH_ENGINE_DOCUMENT_TABLE_H_
#define SEARCH_ENGINE_DOCUMENT_TABLE_H_

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace search_engine {

struct DocumentInfo {
  std::string name;
  std::string relative_path;
  std::string title;
  std::string snippet;
  bool valid = false;
};

class DocumentTable {
 public:
  explicit DocumentTable(std::size_t document_count);

  void Set(std::uint32_t doc_id, DocumentInfo info);
  const DocumentInfo& Get(std::uint32_t doc_id) const;
  std::size_t Size() const;

 private:
  std::vector<DocumentInfo> documents_;
};

}

#endif
