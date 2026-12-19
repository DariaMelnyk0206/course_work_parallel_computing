#ifndef SEARCH_ENGINE_SNIPPET_H_
#define SEARCH_ENGINE_SNIPPET_H_

#include <cstdint>
#include <optional>
#include <string>

namespace search_engine {

std::optional<std::string> BuildKwicSnippet(const std::string& file_path,
                                            uint32_t offset,
                                            const std::string& term);

std::string MakeSnippet(const std::string& content);

}

#endif
