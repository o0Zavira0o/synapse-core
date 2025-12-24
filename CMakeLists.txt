cmake_minimum_required(VERSION 3.15)
project(Synapse VERSION 0.8.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Optimization settings for maximum speed (Release Mode)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native")

include_directories(include)

# Common source files (all except main.cpp and benchmark.cpp)
set(COMMON_SOURCES
    src/MemoryArena.cpp
    src/ThreadPool.cpp
    src/AgentManager.cpp
    src/MessageBus.cpp
    src/OrderBook.cpp
    src/TcpServer.cpp
    src/WalManager.cpp
)

# Main application (Server)
add_executable(synapse_core src/main.cpp ${COMMON_SOURCES})

# Benchmark application (New)
add_executable(synapse_bench src/benchmark.cpp ${COMMON_SOURCES})