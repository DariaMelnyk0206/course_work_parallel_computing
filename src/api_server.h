#ifndef SEARCH_ENGINE_API_SERVER_H_
#define SEARCH_ENGINE_API_SERVER_H_

#include <memory>

#include "config.h"
#include "httplib.h"
#include "search_service.h"

namespace search_engine {

class ApiServer {
 public:
  ApiServer(Config config, std::shared_ptr<SearchService> service);

  bool Listen();

  void Stop();

 private:
  void RegisterHealth();
  void RegisterIndex();
  void RegisterSearch();
  void RegisterStats();
  void RegisterWebSocket();
  void RegisterErrorHandling();

  Config config_;
  std::shared_ptr<SearchService> service_;
  httplib::Server server_;
};

}

#endif
