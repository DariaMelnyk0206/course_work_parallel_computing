#ifndef SEARCH_ENGINE_STRIPED_HASH_TABLE_H_
#define SEARCH_ENGINE_STRIPED_HASH_TABLE_H_

#include <cstddef>
#include <cstdint>
#include <shared_mutex>
#include <string>
#include <vector>

namespace search_engine {

struct Posting {
  uint32_t doc_id;
  uint32_t offset;

  friend bool operator==(const Posting&, const Posting&) = default;
  friend auto operator<=>(const Posting&, const Posting&) = default;
};

struct StripedInsertItem {
  std::string term;
  uint64_t hash;
  uint32_t doc_id;
  uint32_t offset;
};

class StripedHashTable {
 public:
  struct Entry {
    std::string term;
    std::vector<Posting> postings;
  };

  explicit StripedHashTable(std::size_t num_buckets = (1u << 21),
                            std::size_t num_stripes = 1024);

  std::size_t StripeFor(std::uint64_t hash) const;

  void InsertBatch(std::size_t stripe,
                   const std::vector<StripedInsertItem>& items);

  std::vector<Posting> Lookup(const std::string& term,
                              std::uint64_t hash) const;

  std::size_t UniqueTermCount() const;

  static std::uint64_t Fnv1aHash64(const std::string& term);

 private:
  std::size_t BucketFor(std::uint64_t hash) const;

  std::size_t num_buckets_;
  std::size_t num_stripes_;
  std::vector<std::vector<Entry>> buckets_;
  mutable std::vector<std::shared_mutex> stripes_;
};

}

#endif
