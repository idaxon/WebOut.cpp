#include "webout.hpp"
#include <chrono>
#include <iostream>
#include <thread>

int main() {
  webout::init(); // Initialize (disable buffering)

  std::cout << "Starting the WebOut++ Hello World Demo..." << std::endl;

  for (int i = 1; i <= 1000; ++i) {
    std::cout << "Count: " << i << " - Hello from C++ HOT RELOAD SCENARIO!"
              << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    if (i % 10 == 0) {
      std::cout << "[INFO] Still running..." << std::endl;
    }
  }

  return 0;
}
