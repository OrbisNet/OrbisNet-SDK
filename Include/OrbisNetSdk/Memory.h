/**
 * @file
 * @brief Finds modules and code, and writes to memory.
 */
#pragma once
#include "OrbisNetSdk/Api.h"

/**
 * @defgroup memory Memory
 * @brief Finds modules and code, and writes to memory.
 *
 * See @ref hooking for complete examples.
 * @{
 */

/** @brief Where a loaded module is in memory. */
struct OrbisNetModuleInfo
{
    /** @brief The module's lowest address. */
    uint64_t Base;

    /** @brief The size of the whole module in bytes. */
    uint64_t Size;

    /** @brief The start of the code. */
    uint64_t TextStart;

    /** @brief The size of the code in bytes. */
    uint64_t TextSize;

    /** @brief The start of the writable data. */
    uint64_t DataStart;

    /** @brief The size of the writable data in bytes. */
    uint64_t DataSize;
};

/**
 * @brief Finds a loaded module.
 * @param ModuleName The file name, with or without its extension. An empty string means the game itself. Must not be `nullptr`.
 * @param OutInfo Receives the addresses.
 * @return `true` if the module was found.
 * @warning If the module isn't loaded, this waits up to 20 seconds for it.
 */
ORBISNET_API bool     OrbisNetGetModuleInfo(const char* ModuleName, OrbisNetModuleInfo* OutInfo);

/**
 * @brief Searches memory for a byte pattern.
 * @param Start The address to start at. The whole range must be readable.
 * @param Size The number of bytes to search.
 * @param Pattern Hex bytes separated by spaces, such as `"48 8B ?? 05"`. `?` and `??` match any byte. Must not be `nullptr`.
 * @return The address of the first match, or `0` if there is none or the pattern is invalid.
 */
ORBISNET_API uint64_t OrbisNetFindPattern(uint64_t Start, uint64_t Size, const char* Pattern);

/**
 * @brief Writes bytes to memory, including read-only memory and code.
 * @param Address The address to write to.
 * @param Bytes The bytes to write.
 * @param Size The number of bytes.
 * @return `true` on success. `false` if a parameter is zero or the memory can't be made writable.
 */
ORBISNET_API bool     OrbisNetWriteMemory(uint64_t Address, const void* Bytes, uint64_t Size);

/** @} */
