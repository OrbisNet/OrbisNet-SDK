# WebSockets {#websocket}

OrbisNet::WebSocket is a client for `ws://` and `wss://` servers.

```cpp
static OrbisNet::WebSocket g_Socket;

bool ConnectToServer()
{
    g_Socket.OnConnected([]()
    {
        g_Socket.SendText("hello");
    });
    g_Socket.OnText([](std::string_view Text)
    {
        OrbisNet::LogInfo("Received %.*s", static_cast<int>(Text.size()), Text.data());
    });
    g_Socket.OnClosed([](int32_t Code, std::string_view Reason, bool bClean)
    {
        OrbisNet::LogInfo("Closed with %d (%s)", Code, bClean ? "clean" : "connection lost");
    });
    g_Socket.OnError([](std::string_view Error)
    {
        OrbisNet::LogError("%.*s", static_cast<int>(Error.size()), Error.data());
    });

    return g_Socket.Connect("wss://game.example.com/socket");
}
```

Set your callbacks before you connect, or you can miss events.

## Threads

- `Connect()` blocks until the handshake succeeds or fails. Call it from your own thread.
- `OnConnected` runs on the thread that called `Connect()`, before `Connect()` returns.
- Message and close callbacks run on the socket's own thread. Protect data you share with the game.
- Text and data passed to a callback are only valid until it returns. Copy what you want to keep.

## Text and binary messages

Text messages go to `OnText`. If you haven't set `OnText`, they go to `OnMessage` like binary messages.

Messages over 256 KiB are cut off. `OnMessage` reports that through `bTruncated`, but `OnText` can't. If you expect large text messages, use only `OnMessage`.

## Sending

`SendText()` and `SendBinary()` return `false` if the socket isn't connected or sending failed. On `wss://` connections, `true` can mean the message is queued, not that it was already sent.

## Closing and reconnecting

There is no automatic reconnect. Call `Connect()` again on the same object. It closes the old connection, and events from that connection are no longer delivered.

Destroying the object closes the connection. The destructor waits for callbacks running on other threads, and none run after that. Don't hold a lock that a callback needs while you destroy it.

@note WebSocket needs the Sony SDK. It isn't available when `ORBISNET_OPENORBIS` is defined.
