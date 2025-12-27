# WebOut++ 🚀

**From `cout` to Browser — Instantly.**

WebOut++ is a lightweight C++ tool that fundamentally changes how you debug and visualize standard output. It redirects your terminal output (`std::cout`, `printf`) to a real-time web interface and includes a powerful hot-reload engine.

Change your C++ code, save the file, and watch the browser update instantly—no manual recompilation required.

![WebOut++ Demo](https://via.placeholder.com/800x400?text=WebOut+++Screenshot+Placeholder)

## ✨ Features

*   **Zero-Config Web Output**: Just include `<webout++>` and everything works.
*   **Live Hot Reload**: Monitors your source file. When you save, it kills the old process, recompiles, and restarts it automatically.
*   **Persistent Connection**: The web server stays alive even while your C++ program restarts.
*   **Embedded Frontend**: No external HTML/CSS files needed. The tool is a single self-contained binary.
*   **Clean Terminal**: The terminal shows only the server port. All messy logs go to the browser.
*   **Universal Access**: View your output on any device on your local network (phones, tablets).

## 📦 Installation

### Prerequisites
*   macOS or Linux (uses POSIX APIs).
*   `clang++` (recommended) or `g++`.
*   C++17 support.

### Install Script
We provide an automated installer that builds the tool and moves it to your system path.

```bash
git clone https://github.com/your-repo/webout-plus-plus.git
cd webout-plus-plus
chmod +x install.sh
./install.sh
```

*Note: This will ask for `sudo` permission to copy the `webout` binary to `/usr/local/bin` and headers to `/usr/local/include`.*

## 🚀 Usage

### 1. Write your C++ Code
Create a file, for example `main.cpp`. You don't need any special initialization logic. Just include the header.

```cpp
#include <webout++>
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    // You can output HTML directly!
    std::cout << "<h1>Hello from C++!</h1>" << std::endl;
    
    std::cout << "<ul>" << std::endl;
    for(int i = 0; i < 5; i++) {
        std::cout << "  <li>Dynamic Item " << i << "</li>" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    std::cout << "</ul>" << std::endl;
    
    return 0;
}
```

### 2. Run with WebOut
Do **not** compile manually with `clang++`. Let `webout` handle it.

```bash
webout main.cpp
```

### 3. View in Browser
Open the URL shown in your terminal (usually `http://localhost:8080`).

### 4. Live Reload
Try creating a syntax error or changing the text in `main.cpp` while it runs.
*   **Status updates** (Compiling/Running/Error) appear at the top of the web console.
*   **Compiler errors** are reported in the web console if the build fails.

## 🏗️ Architecture

WebOut++ uses a **Supervisor-Worker** architecture to ensure the web server survives application restarts.

1.  **Supervisor (`webout` process)**:
    *   Runs a single-threaded event loop using `select()`.
    *   Manages a TCP HTTP Server and WebSocket Server.
    *   Uses `kqueue` (macOS) to watch the user's source file for changes.
    *   Manages a child process (the user's compiled app).

2.  **Worker (User Logic)**:
    *   Run as a child process.
    *   Standard output (`stdout`) is piped back to the Supervisor.
    *   The `webout++` header ensures buffering is disabled (`_IONBF`) so data flows instantly.

3.  **Frontend**:
    *   A single-page HTML application embedded as a raw string literal inside `server.cpp`.
    *   Connects via WebSockets to receive logs and status updates.

## 📂 File Structure

```text
Include/
  └── webout.hpp        # The user-facing header (aliased to <webout++>)

Src/
  ├── main.cpp          # Tool entry point
  ├── server/           
  │   ├── server.cpp    # HTTP & WebSocket logic + Embedded HTML
  │   └── network...    # Socket handling
  ├── runner/
  │   └── process_manager.cpp # Handles fork/exec/kill and compilation
  ├── watcher/
  │   └── file_watcher.cpp    # Filesystem event handling
  └── utils/
      └── crypto.hpp    # SHA1 & Base64 for WebSocket handshake
```

## 🛠️ Advanced Configuration

### Port Selection
You can specify a custom port as the second argument:
```bash
webout main.cpp 9000
```
Then open `http://localhost:9000`.

### System Paths
The tool looks for headers in `/usr/local/include` by default during compilation. If you have custom dependencies, you may currently need to modify the compilation command in `src/runner/process_manager.cpp`.

## 🤝 Contributing
Pull requests are welcome!
1.  Fork the repo.
2.  Run `./build.sh` to test your changes locally.
3.  Submit a PR.

---
*Built with ❤️ by the WebOut++ Team*
