#include "process_manager.hpp"
#include <csignal>
#include <cstdlib>
#include <fcntl.h>
#include <iostream>
#include <sys/wait.h>
#include <unistd.h>

namespace webout {

ProcessManager::ProcessManager() : child_pid(-1) {
  stdout_pipe[0] = -1;
  stdout_pipe[1] = -1;
}

ProcessManager::~ProcessManager() { stop(); }

bool ProcessManager::compile(const std::string &sourceFile,
                             const std::string &outputFile) {
  std::string command = "clang++ -std=c++17 -I. -I/usr/local/include " +
                        sourceFile + " -o " + outputFile;
  int result = std::system(command.c_str());
  return (result == 0);
}

void ProcessManager::start(const std::string &binaryPath) {
  stop(); // Ensure previous is stopped

  if (pipe(stdout_pipe) < 0) {
    perror("pipe");
    return;
  }

  child_pid = fork();
  if (child_pid == 0) {
    // Child
    close(stdout_pipe[0]); // Close read end
    dup2(stdout_pipe[1], STDOUT_FILENO);
    dup2(stdout_pipe[1], STDERR_FILENO);
    close(stdout_pipe[1]);

    execl(binaryPath.c_str(), binaryPath.c_str(), nullptr);
    perror("execl");
    exit(1);
  } else if (child_pid > 0) {
    // Parent
    close(stdout_pipe[1]); // Close write end

    // Set read end to non-blocking
    int flags = fcntl(stdout_pipe[0], F_GETFL, 0);
    fcntl(stdout_pipe[0], F_SETFL, flags | O_NONBLOCK);
  } else {
    perror("fork");
  }
}

void ProcessManager::stop() {
  if (child_pid != -1) {
    kill(child_pid, SIGTERM);
    waitpid(child_pid, nullptr, 0);
    child_pid = -1;
  }
  if (stdout_pipe[0] != -1) {
    close(stdout_pipe[0]);
    stdout_pipe[0] = -1;
  }
}

bool ProcessManager::is_running() const {
  if (child_pid == -1)
    return false;
  int status;
  pid_t result = waitpid(child_pid, &status, WNOHANG);
  if (result == 0)
    return true; // Still running
  return false;  // Exited
}

int ProcessManager::get_output_fd() const { return stdout_pipe[0]; }

} // namespace webout
