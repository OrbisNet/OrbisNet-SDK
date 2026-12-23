/**
 * @file
 * @brief Writes to the OrbisNet log.
 */
#pragma once
#include <cstdarg>
#include <cstdio>

#include "OrbisNetSdk/Api.h"

/**
 * @defgroup log Logging
 * @brief Writes to the OrbisNet log.
 * @{
 */

/** @brief How serious a log message is. */
enum OrbisNetLogLevel : int32_t
{
    /** @brief Details that only help while developing. */
    ORBISNET_LOG_DEBUG   = 0,

    /** @brief Normal events. Unknown levels are treated as this one. */
    ORBISNET_LOG_INFO    = 1,

    /** @brief Something unexpected that the extension can handle. */
    ORBISNET_LOG_WARNING = 2,

    /** @brief Something failed. */
    ORBISNET_LOG_ERROR   = 3,

    /** @brief The extension can't continue. */
    ORBISNET_LOG_FATAL   = 4
};

/**
 * @brief Writes one message to the log.
 * @param Level One of #OrbisNetLogLevel.
 * @param Message The finished text. Nothing is formatted, so `%` is safe. `nullptr` is ignored.
 */
ORBISNET_API void OrbisNetLog(int32_t Level, const char* Message);

/** @brief C++ helpers of the OrbisNet SDK. */
namespace OrbisNet
{
    /**
     * @brief Writes a formatted message, using a `va_list`.
     * @param Level One of #OrbisNetLogLevel.
     * @param Format A `printf` format string.
     * @param Args The values for the format string.
     * @note Messages are cut off after 1023 characters.
     */
    inline void LogV(int32_t Level, const char* Format, va_list Args)
    {
        char Message[1024];
        vsnprintf(Message, sizeof(Message), Format, Args);
        OrbisNetLog(Level, Message);
    }

    /**
     * @brief Writes a formatted message.
     * @param Level One of #OrbisNetLogLevel.
     * @param Format A `printf` format string.
     * @note Messages are cut off after 1023 characters.
     */
    inline void Log(int32_t Level, const char* Format, ...) __attribute__((format(printf, 2, 3)));
    inline void Log(int32_t Level, const char* Format, ...)
    {
        va_list Args;
        va_start(Args, Format);
        LogV(Level, Format, Args);
        va_end(Args);
    }

    /**
     * @brief Writes a formatted message with #ORBISNET_LOG_INFO.
     * @param Format A `printf` format string.
     */
    inline void LogInfo(const char* Format, ...) __attribute__((format(printf, 1, 2)));
    inline void LogInfo(const char* Format, ...)
    {
        va_list Args;
        va_start(Args, Format);
        LogV(ORBISNET_LOG_INFO, Format, Args);
        va_end(Args);
    }

    /**
     * @brief Writes a formatted message with #ORBISNET_LOG_ERROR.
     * @param Format A `printf` format string.
     */
    inline void LogError(const char* Format, ...) __attribute__((format(printf, 1, 2)));
    inline void LogError(const char* Format, ...)
    {
        va_list Args;
        va_start(Args, Format);
        LogV(ORBISNET_LOG_ERROR, Format, Args);
        va_end(Args);
    }
}

/** @} */
