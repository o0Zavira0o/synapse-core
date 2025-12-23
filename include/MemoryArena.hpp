/**
 * @file MemoryArena.hpp
 * @brief fast linear memory allocator for Synapse AI Agents.
 */

#ifndef SYNAPSE_MEMORY_ARENA_HPP
#define SYNAPSE_MEMORY_ARENA_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

namespace Synapse {

    class MemoryArena {
    public:
        // Constructor: Pre-allocates a large chunk of memory
        explicit MemoryArena(size_t size);
        
        // Destructor: Frees the memory back to OS
        ~MemoryArena();

        // Ban copy to prevent double-free issues
        MemoryArena(const MemoryArena&) = delete;
        MemoryArena& operator=(const MemoryArena&) = delete;

        // The magic function: gives you memory instantly
        void* allocate(size_t size);

        // Resets the arena (wipes everything instantly) - Ultra fast deallocation
        void reset();

        // Getters for stats
        size_t get_used_memory() const { return offset; }
        size_t get_total_size() const { return total_size; }

    private:
        void* memory_block;  // Pointer to the start of our land
        size_t total_size;   // Total size of the land
        size_t offset;       // Current usage marker
    };

} // namespace Synapse

#endif // SYNAPSE_MEMORY_ARENA_HPP