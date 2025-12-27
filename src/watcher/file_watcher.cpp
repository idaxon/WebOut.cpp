#include "file_watcher.hpp"
#include <fcntl.h>
#include <iostream>
#include <sys/event.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

namespace webout {

FileWatcher::FileWatcher(const std::string &path)
    : filepath(path), kq_fd(-1), file_fd(-1) {
  kq_fd = kqueue();
  if (kq_fd == -1) {
    perror("kqueue");
    return;
  }

  file_fd = open(filepath.c_str(), O_RDONLY);
  if (file_fd == -1) {
    perror("open file to watch");
    return;
  }

  struct kevent change;
  EV_SET(&change, file_fd, EVFILT_VNODE, EV_ADD | EV_ENABLE | EV_CLEAR,
         NOTE_WRITE | NOTE_DELETE | NOTE_RENAME, 0, 0);

  if (kevent(kq_fd, &change, 1, nullptr, 0, nullptr) == -1) {
    perror("kevent register");
  }
}

FileWatcher::~FileWatcher() {
  if (file_fd != -1)
    close(file_fd);
  if (kq_fd != -1)
    close(kq_fd);
}

int FileWatcher::get_fd() const { return kq_fd; }

bool FileWatcher::process_events() {
  struct kevent event;
  struct timespec timeout = {0, 0};
  int nev = kevent(kq_fd, nullptr, 0, &event, 1, &timeout);

  if (nev > 0) {
    if (event.fflags & (NOTE_DELETE | NOTE_RENAME)) {
      // File deleted or moved, try to reopen?
      // For now just return true to trigger rebuild/error
      close(file_fd);
      file_fd = open(filepath.c_str(), O_RDONLY);
      struct kevent change;
      EV_SET(&change, file_fd, EVFILT_VNODE, EV_ADD | EV_ENABLE | EV_CLEAR,
             NOTE_WRITE | NOTE_DELETE | NOTE_RENAME, 0, 0);
      kevent(kq_fd, &change, 1, nullptr, 0, nullptr);
    }
    return true;
  }
  return false;
}

} // namespace webout
