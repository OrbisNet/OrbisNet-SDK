/**
 * @file
 * @brief The three functions every extension must define.
 */
#pragma once
#include "OrbisNetSdk/Api.h"

/**
 * @defgroup extension Extension entry points
 * @brief The three functions every extension must define.
 *
 * See @ref extensions for the loading order and rules.
 * @{
 */

/**
 *  @brief decides which Title the extension should load for
 *  @return a Title ID Example of this CUSAXXXXX
 */
ORBISNET_EXTENSION_EXPORT const char* GetAssociatedTitleId();

/**
 * @brief Returns the version of the extension
 * @return Version of extension
 */
ORBISNET_EXTENSION_EXPORT uint32_t    GetVersion();

/**
 * @brief Main of the Extension, will be called at startup when OrbisNet loads
 * @return 0 if launched successfully, anything below as a error
 */
ORBISNET_EXTENSION_EXPORT int32_t     Start();

/** @} */
