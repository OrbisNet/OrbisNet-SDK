# HTTP requests {#http}

@warning Requests block until they finish. Never send one from `Start()` or the game's main thread.

## Send a request

```cpp
void SendScore(int32_t Score)
{
    char Body[64];
    snprintf(Body, sizeof(Body), "{\"score\":%d}", Score);

    const OrbisNet::Http::Response Response =
        OrbisNet::Http::Request(ORBISNET_HTTP_POST, "https://game.example.com/scores")
            .SetHeader("Content-Type", "application/json")
            .SetBody(Body)
            .SetTimeout(5 * 1000 * 1000)
            .Send();

    if (!Response.IsValid())
    {
        OrbisNet::LogError("No response: 0x%08X", Response.GetResult());
        return;
    }
    if (!Response.IsOk())
    {
        OrbisNet::LogError("The server answered %d", Response.GetStatus());
        return;
    }
    OrbisNet::LogInfo("Saved: %s", Response.GetBody().c_str());
}
```

For a plain GET, use OrbisNet::Http::Get():

```cpp
std::string DownloadMessage()
{
    return OrbisNet::Http::Get("https://game.example.com/message").GetBody();
}
```

## Checking the result

| Check | Meaning |
| --- | --- |
| `IsValid()` | The server answered, with any status code |
| `IsOk()` | The status code is 200 to 299 |
| `GetResult()` | `0` if the server answered, otherwise a negative error code |

A 404 or 500 is still a valid response. Only `IsOk()` tells you the request succeeded.

## Limits

- Timeouts are in **microseconds**. The default is 8 seconds with the C++ classes, and 30 seconds in the C API when `TimeoutUsec` is `0`.
- Response bodies are cut off at about 16 MiB.

## C API

The C++ classes wrap these functions. If you use them directly, free every response:

```cpp
int32_t GetStatusOf(const char* Url)
{
    OrbisNetHttpRequest Request{};
    Request.Method = ORBISNET_HTTP_GET;
    Request.Url = Url;

    OrbisNetHttpResponseHandle Response = nullptr;
    const int32_t Result = OrbisNetHttpSend(&Request, &Response);
    if (Result < 0)
    {
        return Result;
    }

    const int32_t Status = OrbisNetHttpGetStatus(Response);
    OrbisNetHttpFreeResponse(Response);
    return Status;
}
```
