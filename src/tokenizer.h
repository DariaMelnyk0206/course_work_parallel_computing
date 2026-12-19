#ifndef SEARCH_ENGINE_TOKENIZER_H_
#define SEARCH_ENGINE_TOKENIZER_H_

#include <cstdint>
#include <string>
#include <vector>

namespace search_engine {

struct TokenOffset {
  std::string token;
  uint32_t offset;
};

class Tokenizer {
 public:
  static std::vector<std::string> Tokenize(const std::string& text);

  static std::vector<TokenOffset> TokenizeWithOffsets(const std::string& text);
};

}

#endif
