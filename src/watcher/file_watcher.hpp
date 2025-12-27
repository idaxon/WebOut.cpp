#pragma once
#include <string>

namespace webout {

class FileWatcher {
public:
  FileWatcher(const std::string &filepath);
  ~FileWatcher();

  // Returns the kqueue file descriptor
  int get_fd() const;

  // Call this when the fd is ready to consume the event and re-arm if needed
  bool process_events();

private:
  int kq_fd;
  int file_fd;
  std::string filepath;
};

} // namespace webout
