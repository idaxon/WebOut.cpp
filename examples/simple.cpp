#include "webout++" // The file we just created
#include <chrono>
#include <iostream>
#include <thread>

int main() {
  // No initialization needed now!

  std::cout << "<h1>Welcome to WebOut++</h1>" << std::endl;
  std::cout << "<p>Just include the header and print.</p>" << std::endl;
  std::cout << "<ul>" << std::endl;

  for (int i = 1; i <= 5; ++i) {
    std::cout << "  <li>Item " << i << " generated live!</li>" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
  }

  std::cout << "</ul>" << std::endl;
  std::cout << "<button onclick='alert(\"Hello!\")'>Click Me</button>"
            << std::endl;

  return 0;
}
