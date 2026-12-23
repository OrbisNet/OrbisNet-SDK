/**
 * @file
 * @brief Redirects and changes the game's web requests.
 */
#pragma once
#include "OrbisNetSdk/Api.h"

/**
 * @defgroup title_service_api Title service
 * @brief Redirects and changes the game's web requests.
 *
 * See @ref title_service for matching rules and examples.
 * @{
 */

/** @brief Sends requests for one host or URL somewhere else. */
struct OrbisNetTitleServiceRedirect
{
    /** @brief What to match: a host, which can contain `*`, or the start of a full URL. Required. */
    const char* From;

    /** @brief The new host or URL. Required. */
    const char* To;

    /** @brief Set to `false` to ignore this entry. */
    bool bEnabled = true;
};

/** @brief A name and its value. */
struct OrbisNetTitleServiceKeyValue
{
    /** @brief The name. Must not be empty. */
    const char* Key;

    /** @brief The value. Must not be `nullptr`. */
    const char* Value;
};

/**
 * @brief Adds fixed values to matching requests. Initialize it with `{}`.
 *
 * It is matched against the URL after redirects.
 */
struct OrbisNetTitleServiceModifier
{
    /** @brief The host to match, which can contain `*`. `nullptr` matches every host. */
    const char*                         HostGlob;

    /** @brief The start of the path to match. `nullptr` matches every path. */
    const char*                         PathPrefix;

    /** @brief The HTTP methods to match, such as `"GET"`. Upper and lower case don't matter. */
    const char* const*                  Methods;

    /** @brief The number of methods. `0` matches every method. */
    uint32_t                            MethodCount;

    /** @brief Query parameters to add to the URL. They are URL-encoded for you. */
    const OrbisNetTitleServiceKeyValue* Query;

    /** @brief The number of query parameters. */
    uint32_t                            QueryCount;

    /** @brief Headers to set. They replace headers with the same name. */
    const OrbisNetTitleServiceKeyValue* Headers;

    /** @brief The number of headers. */
    uint32_t                            HeaderCount;

    /** @brief Accepted, but has no effect yet. */
    const OrbisNetTitleServiceKeyValue* Body;

    /** @brief The number of body fields. */
    uint32_t                            BodyCount;

    /** @brief Set to `false` to ignore this entry. */
    bool                                bEnabled = true;
};

/** @brief A set of redirects and modifiers. */
struct OrbisNetTitleServiceConfig
{
    /** @brief An array of redirects. Can be `nullptr` if #RedirectCount is `0`. */
    const OrbisNetTitleServiceRedirect* Redirects;

    /** @brief The number of redirects. */
    uint32_t                            RedirectCount;

    /** @brief An array of modifiers. Can be `nullptr` if #ModifierCount is `0`. */
    const OrbisNetTitleServiceModifier* Modifiers;

    /** @brief The number of modifiers. */
    uint32_t                            ModifierCount;
};

/**
 * @brief Creates the value of a query parameter for one request.
 *
 * Its parameters are:
 * - `OutValue`: the buffer for the null-terminated value
 * - `OutValueSize`: the size of the buffer, currently 1024 bytes
 * - `UserData`: the pointer from OrbisNetTitleServiceQueryProvider::UserData
 *
 * Return `true` if you wrote a value. Return `false` to send the request without the parameter.
 */
typedef bool (*OrbisNetTitleServiceValueProvider)(char* OutValue, uint32_t OutValueSize, void* UserData);

/** @brief Adds a query parameter whose value is created for each request. */
struct OrbisNetTitleServiceQueryProvider
{
    /** @brief The host to match after redirects, which can contain `*`. `nullptr` matches every host. */
    const char*                       HostGlob;

    /** @brief The start of the path to match. `nullptr` matches every path. */
    const char*                       PathPrefix;

    /** @brief The name of the query parameter. Required. */
    const char*                       Key;

    /** @brief The function that creates the value. Required. */
    OrbisNetTitleServiceValueProvider Provider;

    /** @brief Passed to #Provider. It must stay valid until the game closes. */
    void*                             UserData;
};

/**
 * @brief Adds redirects and modifiers. You can call it more than once.
 * @param Config The entries to add. Everything is copied.
 * @return `true` on success. `false` if an entry is invalid, and then nothing is added.
 */
ORBISNET_API bool OrbisNetTitleServiceAddConfig(const OrbisNetTitleServiceConfig* Config);

/**
 * @brief Adds a query parameter that is created for each request.
 * @param Provider The provider to add. Its strings are copied.
 * @return `true` on success. `false` if the key or the callback is missing.
 */
ORBISNET_API bool OrbisNetTitleServiceAddQueryProvider(const OrbisNetTitleServiceQueryProvider* Provider);

/** @} */
