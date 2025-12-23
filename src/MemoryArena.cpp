#include "MemoryArena.hpp"
#include <iostream>
#include <cstdlib>
#include <stdexcept>

namespace Synapse {

    MemoryArena::MemoryArena(size_t size) : total_size(size), offset(0) {
        // Allocate raw memory from OS (malloc is fast enough for one-time alloc)
        memory_block = std::malloc(size);
        if (!memory_block) {
            throw std::runtime_error("CRITICAL: Failed to allocate initial memory arena!");
        }
        std::cout << "[MEM] Memory Arena Initialized: " << (size / 1024) << " KB" << std::endl;
    }

    MemoryArena::~MemoryArena() {
        if (memory_block) {
            std::free(memory_block);
            std::cout << "[MEM] Memory Arena Destroyed." << std::endl;
        }
    }

    void* MemoryArena::allocate(size_t size) {
        // Simple alignment logic (align to 8 bytes)
        const size_t alignment = 8;
        
        // Calculate current address
        uintptr_t current_ptr = reinterpret_cast<uintptr_t>(memory_block) + offset;
        
        // Calculate padding needed for alignment
        uintptr_t padding = (alignment - (current_ptr % alignment)) % alignment;
        
        if (offset + size + padding > total_size) {
            std::cerr << "[ERR] Memory Arena Out of Memory!" << std::endl;
            return nullptr;
        }

        offset += padding;
        void* ptr = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(memory_block) + offset);
        offset += size;

        return ptr;
    }

    void MemoryArena::reset() {
        offset = 0; // Just move the pointer back! Instant wipe.
        std::cout << "[MEM] Arena Reset." << std::endl;
    }

} // namespace Synapse