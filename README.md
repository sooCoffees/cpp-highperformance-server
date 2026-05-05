# cpp-highperformance-server

`cpp-highperformance-server` is a C++11 high-performance network server project. It is designed as a learning-focused backend systems project that shows how an event-driven TCP server is organized from the ground up.

The server currently runs a minimal HTTP demo on port `8080`. When it receives a request, it returns a fixed HTML response and closes the connection.

## Project Goals

This project is built to practice real backend engineering concepts:

- event-driven network programming
- Reactor architecture
- one event loop per thread
- TCP connection lifecycle management
- asynchronous logging
- custom memory allocation
- cache eviction strategy
- cross-platform C++ compatibility
- CMake-based build workflows

## What This Project Implements

The core server architecture uses a `Poller` abstraction so different operating systems can use different I/O multiplexing backends:

- Linux uses `EPollPoller`, based on `epoll`.
- macOS uses `PollPoller`, based on POSIX `poll`.

This keeps the higher-level server code portable. `EventLoop`, `Channel`, `TcpServer`, and `TcpConnection` do not need to know which platform-specific polling API is being used.

## macOS Compatibility

macOS does not provide some Linux-specific APIs commonly used in high-performance server examples. This project handles those differences with conditional compilation:

- `eventfd` is replaced with a non-blocking pipe for waking an `EventLoop`.
- `accept4` is replaced with `accept` plus `fcntl`.
- `timerfd` code is guarded because macOS does not provide `timerfd`.
- Linux-style `sendfile` is guarded because macOS has a different API signature.
- `pthread_threadid_np` is used to get a valid macOS thread id.
- libc differences such as `strerror_r`, `fwrite_unlocked`, and byte-order macros are handled.

## Why macOS Uses `poll`

macOS has two practical options for this project:

- `poll`: simple, portable, and good enough for learning the architecture.
- `kqueue`: more scalable and native to macOS/BSD, but requires a larger platform-specific implementation.

This project uses `poll` first because it makes the macOS version easier to understand and maintain. A future improvement would be adding a `KqueuePoller` for stronger macOS performance.

## Development Environment

Recommended macOS tools:

- Xcode Command Line Tools
- CMake
- Make
- curl

Install the tools:

```bash
xcode-select --install
brew install cmake
```

## Project Structure

```text
cpp_server/
├── include/          # Header files
├── src/              # Core networking and server implementation
├── log/              # Asynchronous logging module
├── memory/           # Custom memory pool module
├── CMakeLists.txt    # Root CMake configuration
├── Dockerfile        # Optional Linux container build
└── README.md         # Project overview
```

Generated folders such as `build/`, `bin/`, `lib/`, and runtime logs should not be committed to Git.

## Build on macOS

From the project root:

```bash
cmake -S . -B build-macos
cmake --build build-macos -j
```

The executable is generated at:

```text
bin/main
```

## Run on macOS

Start the server:

```bash
./bin/main
```

Test it from another terminal:

```bash
curl -i http://127.0.0.1:8080/
```

Expected response:

```text
HTTP/1.1 200 OK
Content-Type: text/html; charset=utf-8
Connection: close
```

## Linux Build

On Linux, the project uses `epoll` by default:

```bash
mkdir -p build
cd build
cmake ..
make -j
```

Run:

```bash
./bin/main
```

## Main Modules

### Networking

- `EventLoop`: owns the event loop and dispatches active channels.
- `Channel`: binds a file descriptor to read, write, close, and error callbacks.
- `Poller`: defines the common I/O multiplexing interface.
- `EPollPoller`: Linux `epoll` implementation.
- `PollPoller`: macOS-compatible `poll` implementation.
- `TcpServer`: accepts new connections and assigns them to event loops.
- `TcpConnection`: manages one TCP connection.
- `Buffer`: manages input and output buffers.

### Logging

The logging module uses asynchronous buffering so networking threads do not block on disk writes during normal request handling.

### Memory Pool

The memory pool is used to practice custom allocation and object construction patterns. It is useful for understanding how allocation overhead can affect backend systems.

### LFU Cache

The LFU cache removes the least frequently used entries first. It is included as a systems-design learning component for cache eviction strategy.

## Current Limitations

- macOS uses `poll`, not `kqueue`.
- `sendFile` is currently Linux-only.
- The timer queue needs a full macOS implementation before timer-heavy workloads are supported.
- The HTTP response is intentionally minimal and is used to validate the networking path.

## Resume Description

```text
Built a C++ high-performance network server with Reactor-based event loops, asynchronous logging, a custom memory pool, LFU caching, and macOS/Linux polling backends using CMake.
```

## Git Notes

Before committing:

```bash
git status --short
```

Do not commit:

- build outputs
- generated binaries
- generated libraries
- runtime logs
- `.env` files
- `LEARNING_PLAN.md`
