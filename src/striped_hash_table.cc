#include "striped_hash_table.h"

#include <algorithm>
#include <mutex>

namespace search_engine {

namespace {

constexpr std::uint64_t kFnvOffsetBasis = 14695981039346656037ULL;
constexpr std::uint64_t kFnvPrime = 1099511628211ULL;

std::size_t RoundUpToPowerOfTwo(std::size_t value) {
  std::size_t result = 1;
  while (result < value) {
    result <<= 1;
  }
  return result;
}

}

StripedHashTable::StripedHashTable(std::size_t num_buckets,
                                   std::size_t num_stripes)
    : num_buckets_(
          RoundUpToPowerOfTwo(std::max<std::size_t>(num_buckets, 1))),
      num_stripes_(std::min(RoundUpToPowerOfTwo(std::max<std::size_t>(
                                num_stripes, 1)),
                            num_buckets_)),
      buckets_(num_buckets_),
      stripes_(num_stripes_) {}

std::size_t StripedHashTable::BucketFor(std::uint64_t hash) const {
  return static_cast<std::size_t>(hash) & (num_buckets_ - 1);
}

std::size_t StripedHashTable::StripeFor(std::uint64_t hash) const {
  return BucketFor(hash) & (num_stripes_ - 1);
}

void StripedHashTable::InsertBatch(
    std::size_t stripe, const std::vector<StripedInsertItem>& items) {
  if (items.empty()) return;
  std::unique_lock<std::shared_mutex> lock(stripes_[stripe]);
  for (const StripedInsertItem& item : items) {
    if (StripeFor(item.hash) != stripe) continue;
    std::vector<Entry>& bucket = buckets_[BucketFor(item.hash)];
    auto it = std::find_if(bucket.begin(), bucket.end(),
                           [&](const Entry& e) { return e.term == item.term; });
    if (it == bucket.end()) {
      bucket.push_back(Entry{item.term, {Posting{item.doc_id, item.offset}}});
    } else if (it->postings.back().doc_id != item.doc_id) {
      it->postings.push_back(Posting{item.doc_id, item.offset});
    }
  }
}

std::vector<Posting> StripedHashTable::Lookup(const std::string& term,
                                              std::uint64_t hash) const {
  std::shared_lock<std::shared_mutex> lock(stripes_[StripeFor(hash)]);
  const std::vector<Entry>& bucket = buckets_[BucketFor(hash)];
  for (const Entry& entry : bucket) {
    if (entry.term == term) return entry.postings;
  }
  return {};
}

std::size_t StripedHashTable::UniqueTermCount() const {
  std::size_t total = 0;
  for (std::size_t stripe = 0; stripe < num_stripes_; ++stripe) {
    std::shared_lock<std::shared_mutex> lock(stripes_[stripe]);
    for (std::size_t bucket = stripe; bucket < num_buckets_;
         bucket += num_stripes_) {
      total += buckets_[bucket].size();
    }
  }
  return total;
}

std::uint64_t StripedHashTable::Fnv1aHash64(const std::string& term) {
  std::uint64_t hash = kFnvOffsetBasis;
  for (unsigned char c : term) {
    hash ^= c;
    hash *= kFnvPrime;
  }
  return hash;
}

}
