#pragma once
#include <map>
#include <netinet/in.h>
#include <string>
#include <vector>

#include "../runner/process_manager.hpp"
#include "../watcher/file_watcher.hpp"

namespace webout {

class Server {
public:
  Server(int port, const std::string &sourceFile);
  ~Server();

  void run();

private:
  int server_fd;
  int port;
  std::string sourceFile;

  ProcessManager processManager;
  FileWatcher *fileWatcher;

  struct Client {
    int fd;
    bool is_websocket;
    std::string buffer; // for partial reads
  };

  std::map<int, Client> clients;

  void handle_new_connection();
  void handle_client_data(int fd);
  void handle_process_output();
  void handle_file_change();

  void send_http_response(int fd, const std::string &content,
                          const std::string &type = "text/html");
  void perform_handshake(int fd, const std::string &request);
  void send_websocket_frame(int fd, const std::string &msg);
  void broadcast(const std::string &msg);

  std::string load_asset(const std::string &path);
};

} // namespace webout
