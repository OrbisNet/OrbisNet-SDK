/**
 * @file
 * @brief A WebSocket client.
 */
#pragma once
#if defined(ORBISNET_OPENORBIS)
#error "OrbisNet::WebSocket requires the Sony SDK C++ ABI."
#endif

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string_view>

#include "OrbisNetSdk/Api.h"

/**
 * @defgroup websocket_api WebSocket
 * @brief A WebSocket client.
 *
 * See @ref websocket for an example and the threading rules.
 * @{
 */

namespace OrbisNet
{
    /** @brief A WebSocket client. It can be moved, but not copied. */
    class ORBISNET_CLASS WebSocket
    {
    public:
        /** @brief Called when the connection is open. */
        using ConnectedCallback = std::function<void()>;

        /** @brief Called for a message. `bTruncated` is `true` if it was too large and got cut off. */
        using MessageCallback   = std::function<void(std::string_view Data, bool bTruncated)>;

        /** @brief Called for a text message. */
        using TextCallback      = std::function<void(std::string_view Text)>;

        /** @brief Called when the connection has ended. `Code` is the WebSocket close code, or `1006` if the connection was lost. */
        using ClosedCallback    = std::function<void(int32_t Code, std::string_view Reason, bool bClean)>;

        /** @brief Called with a description when something goes wrong. */
        using ErrorCallback     = std::function<void(std::string_view Error)>;

        /** @brief Creates a socket that isn't connected. */
        WebSocket();

        /** @brief Closes the connection and waits for callbacks running on other threads. */
        ~WebSocket();

        WebSocket(const WebSocket&) = delete;
        WebSocket& operator=(const WebSocket&) = delete;

        /**
         * @brief Takes over another socket's connection and callbacks.
         * @param Other The socket to move from. It can't be used to connect afterwards.
         */
        WebSocket(WebSocket&& Other) noexcept;

        /**
         * @brief Closes this connection and takes over another one.
         * @param Other The socket to move from.
         * @return This socket.
         */
        WebSocket& operator=(WebSocket&& Other) noexcept;

        /**
         * @brief Connects to a server and waits for the handshake.
         *
         * If the socket is already connected, the old connection is closed.
         * @param Url A `ws://` or `wss://` URL.
         * @return `true` if the connection is open.
         */
        bool Connect(std::string_view Url);

        /** @brief Closes the connection. Does nothing if there is none. */
        void Close();

        /**
         * @brief Sends a text message.
         * @param Text The text, in UTF-8.
         * @return `true` if the message was sent or queued.
         */
        bool SendText(std::string_view Text);

        /**
         * @brief Sends a binary message.
         * @param Data The bytes to send. Can be `nullptr` if @p Size is `0`.
         * @param Size The number of bytes.
         * @return `true` if the message was sent or queued.
         */
        bool SendBinary(const void* Data, size_t Size);

        /**
         * @brief Returns `true` while the connection is open.
         * @return `true` while the connection is open.
         */
        bool    IsConnected() const;

        /**
         * @brief Returns the system's error code from the last failed send, or `0`.
         * @return The system's error code from the last failed send, or `0`.
         */
        int32_t GetLastSendError() const;

        /**
         * @brief Sets the callback for a new connection.
         * @param Callback Runs on the thread that called Connect().
         */
        void OnConnected(ConnectedCallback Callback);

        /**
         * @brief Sets the callback for binary messages, and for text messages if OnText() isn't set.
         * @param Callback Runs on the socket's own thread.
         */
        void OnMessage(MessageCallback Callback);

        /**
         * @brief Sets the callback for text messages.
         * @param Callback Runs on the socket's own thread.
         */
        void OnText(TextCallback Callback);

        /**
         * @brief Sets the callback for the end of a connection.
         * @param Callback Runs on the socket's own thread.
         */
        void OnClosed(ClosedCallback Callback);

        /**
         * @brief Sets the callback for errors.
         * @param Callback Runs on the thread where the error happened.
         */
        void OnError(ErrorCallback Callback);

    private:
        struct Impl;
        Impl* P = nullptr;
    };
}

/** @} */
