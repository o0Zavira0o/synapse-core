# Synapse Core 🧠⚡

**Synapse** is a high-performance, ultra-low latency cryptocurrency exchange engine built from scratch in C++20. It is designed to demonstrate the raw power of systems programming, achieving over **25 million orders per second** on consumer hardware.

## 🚀 Features

* **Hyper-Scale Performance:** Benchmarked at ~25M OPS (Orders Per Second) on i9-14900HX.
* **Custom Memory Arena:** Zero-allocation runtime using linear memory allocation strategies.
* **Linux Epoll Networking:** Non-blocking, event-driven TCP server handling thousands of connections.
* **WAL Persistence:** Crash-recovery system using binary Write-Ahead Logging.
* **Hybrid API:** Supports both raw Telnet (TCP) for speed and HTTP/JSON for web integration.
* **Concurrency:** Lock-free match-making logic distributed across a custom ThreadPool.

## 🛠️ Tech Stack

* **Language:** C++20
* **Build System:** CMake
* **Dependencies:** None (Standard Library & Linux Syscalls only)
* **Platform:** Linux (Tested on Fedora)

## 📦 How to Build

```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make
./synapse_bench # -- Running the Benchmark --

=== Running the Server ===
./synapse_core
# Telnet Access: telnet localhost 8080 -> BUY 90000
# Web Access: Open http://localhost:8080/book in your browser
```

* **Expected Output:**
[RESULT] Throughput:   24,938,952 Orders/Sec
>>> VERDICT: HYPER-SCALE ENGINE (Google Scale) <<<