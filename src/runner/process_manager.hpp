#pragma once
#include <string>
#include <sys/types.h>
#include <unistd.h>
#include <vector>

namespace webout {

class ProcessManager {
public:
  ProcessManager();
  ~ProcessManager();

  // Compile the source file using g++/clang++
  bool compile(const std::string &sourceFile, const std::string &outputFile);

  // Start the process
  void start(const std::string &binaryPath);

  // Stop the running process
  void stop();

  // Check if running
  bool is_running() const;

  // Get the file descriptor for stdout to read from
  int get_output_fd() const;

private:
  pid_t child_pid;
  int stdout_pipe[2]; // Pipe for reading child output
};

} // namespace webout
