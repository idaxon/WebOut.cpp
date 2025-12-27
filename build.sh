#!/bin/bash
echo "Building WebOut++..."
clang++ -std=c++17 -o webout \
    src/main.cpp \
    src/server/server.cpp \
    src/watcher/file_watcher.cpp \
    src/runner/process_manager.cpp \
    -I./include

if [ $? -eq 0 ]; then
    echo "Build successful! Run ./webout examples/hello.cpp"
else
    echo "Build failed."
fi
