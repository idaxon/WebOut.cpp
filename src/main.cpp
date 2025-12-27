#include "server/server.hpp"
#include <iostream>
#include <string>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: webout <source_file.cpp> [port]" << std::endl;
    return 1;
  }

  std::string sourceFile = argv[1];
  int port = 8080;
  if (argc >= 3) {
    port = std::stoi(argv[2]);
  }

  webout::Server server(port, sourceFile);
  server.run();

  return 0;
}
