#pragma once
#include <cstdio>
#include <iostream>

namespace webout {

// Automatic initializer to disable buffering on startup
struct AutoInit {
  AutoInit() {
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
    // Optional: Print a hidden marker so the server knows the library is
    // active? For now, standard functionality is enough.
  }
};

// Static instance triggers the constructor when the library is included
static AutoInit _initializer;

} // namespace webout
