cmake_minimum_required(VERSION 3.15)

# Project Name and Version
project(Synapse VERSION 0.1.0 LANGUAGES CXX)

# Specify C++ Standard (We need C++20 for coroutines and concepts)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Compiler Warnings (High strictness is professional)
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Include directories
include_directories(include)

# Define the executable
add_executable(synapse_core 
    src/main.cpp
    src/MemoryArena.cpp
    src/ThreadPool.cpp
    src/AgentManager.cpp
    src/MessageBus.cpp
    src/OrderBook.cpp
    src/TcpServer.cpp
    src/WalManager.cpp
)
# Output directory for binaries

set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)