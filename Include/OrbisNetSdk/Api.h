/**
 * @file
 * @brief Export macros and the SDK version.
 */
#pragma once
#include <cstdint>

/**
 * @defgroup api SDK version
 * @brief Export macros and the SDK version.
 *
 * See @ref extensions for how to compare versions.
 * @{
 */

/** @brief The SDK version your extension is compiled against. `0x104` is version 1.04. */
#define ORBISNET_SDK_VERSION 0x104

#if defined(ORBISNET_OPENORBIS)
#define ORBISNET_API extern "C"
#define ORBISNET_CLASS
#define ORBISNET_EXTENSION_EXPORT extern "C" __attribute__((visibility("default")))
#elif defined(ORBISNET_SDK_IMPL)
#define ORBISNET_API extern "C" __declspec(dllexport)
#define ORBISNET_CLASS __declspec(dllexport)
#else
#define ORBISNET_API extern "C" __declspec(dllimport)
#define ORBISNET_CLASS __declspec(dllimport)
#endif

#if !defined(ORBISNET_OPENORBIS)
#define ORBISNET_EXTENSION_EXPORT extern "C" __declspec(dllexport)
#endif

/**
 * @def ORBISNET_API
 * @brief Marks a C function exported by OrbisNet.
 */

/**
 * @def ORBISNET_CLASS
 * @brief Marks a C++ class exported by OrbisNet.
 */

/**
 * @def ORBISNET_EXTENSION_EXPORT
 * @brief Marks a function that your extension exports to OrbisNet.
 */

/**
 * @brief Returns the current SDK version
 * @return Returns SDK Version
 */
ORBISNET_API uint32_t OrbisNetGetSdkVersion();

/** @} */
