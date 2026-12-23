/**
 * @file
 * @brief Replaces functions with your own.
 */
#pragma once
#include "OrbisNetSdk/Api.h"

/**
 * @defgroup hooks Hooks
 * @brief Replaces functions with your own.
 *
 * See @ref hooking for complete examples.
 * @{
 */

/** @brief Identifies an installed hook. */
typedef struct OrbisNetHook_* OrbisNetHookHandle;

/* 
 * How to use hooks and stuff
 * 
 */

/**
 * @brief Installs and enables a hook.
 * @param Name A name for the log.
 * @param Target The address of the function to replace.
 * @param Detour Your replacement. It needs the same signature as the target.
 * @param OutOriginal Receives a pointer that calls the original function. It is `nullptr` if installing fails.
 * @return The hook, or `nullptr` if a parameter is null or the hook couldn't be installed.
 */
ORBISNET_API OrbisNetHookHandle OrbisNetHookInstall(const char* Name, void* Target, void* Detour, void** OutOriginal);

/**
 * @brief Disables and removes a hook.
 * @param Hook The hook to remove. `nullptr` and unknown handles are ignored.
 * @note Don't call the original function pointer after this.
 */
ORBISNET_API void               OrbisNetHookRemove(OrbisNetHookHandle Hook);

/**
 * @brief Declares the names for a hook: `name_t`, `name_Original`, `name_Handle` and `name_Hook`.
 * @param name The base name.
 * @param ret The return type of the function.
 * @param ... The parameters of the function.
 */
#define ORBISNET_DECLARE_HOOK(name, ret, ...) \
    using name##_t = ret (*)(__VA_ARGS__); \
    inline name##_t name##_Original = nullptr; \
    inline OrbisNetHookHandle name##_Handle = nullptr; \
    ret name##_Hook(__VA_ARGS__);

/**
 * @brief Like #ORBISNET_DECLARE_HOOK, but takes the signature from an existing declaration.
 * @param name A function that is already declared, such as one from a system header.
 */
#define ORBISNET_DECLARE_LIBRARY_HOOK(name) \
    using name##_t = decltype(&name); \
    inline name##_t name##_Original = nullptr; \
    inline OrbisNetHookHandle name##_Handle = nullptr; \
    decltype(name) name##_Hook;

/**
 * @brief Installs a hook declared with #ORBISNET_DECLARE_HOOK.
 *
 * Check `name_Handle` afterwards. It is `nullptr` if installing failed.
 * @param name The base name.
 * @param target The address of the function to replace.
 */
#define ORBISNET_INSTALL_HOOK(name, target) \
    (name##_Handle = OrbisNetHookInstall(#name, (void*)(target), (void*)&name##_Hook, (void**)&name##_Original))

/**
 * @brief Installs a hook declared with #ORBISNET_DECLARE_LIBRARY_HOOK.
 * @param name The library function. Your extension must link against its library.
 */
#define ORBISNET_INSTALL_LIBRARY_HOOK(name) ORBISNET_INSTALL_HOOK(name, &name)

/**
 * @brief Removes a hook and resets its handle and original pointer. Safe to use if the hook isn't installed.
 * @param name The base name.
 */
#define ORBISNET_REMOVE_HOOK(name) \
    do { OrbisNetHookRemove(name##_Handle); name##_Handle = nullptr; name##_Original = nullptr; } while (0)

/** @} */
