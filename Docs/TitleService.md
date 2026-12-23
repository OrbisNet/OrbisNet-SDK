# Redirecting a game to your server {#title_service}

The title service functions change a game's web requests without any hooks of your own. They cover requests made with the system HTTP libraries (`sceHttp` and `sceHttp2`). Redirects also apply to host name lookups.

Call them from `Start()`, so they are in place before the game goes online.

## Redirects

```cpp
void AddMyRedirects()
{
    const OrbisNetTitleServiceRedirect Redirects[] = {
        { "https://api.oldgame.com/v1/", "https://game.example.com/legacy/" },
        { "*.oldgame.com", "https://game.example.com" },
    };
    const OrbisNetTitleServiceConfig Config = { Redirects, 2, nullptr, 0 };

    if (!OrbisNetTitleServiceAddConfig(&Config))
    {
        OrbisNet::LogError("The redirects are invalid");
    }
}
```

`From` works in one of two ways:

| `From` | Matches | Result |
| --- | --- | --- |
| A host, or anything containing `*` | The host, ignoring case. `*` stands for any text. | The host is replaced. The path and query stay the same. |
| A full URL without `*` | Any URL that starts with exactly this text | The matching part is replaced with `To`. The rest is kept. |

- When a host is replaced and `To` has a scheme, the scheme changes too. Any path in `To` is ignored. Without a scheme, the original one is kept.
- The port counts as part of the host. `game.com` doesn't match `game.com:8080`, but `game.com*` does.
- The first matching redirect wins, so put specific entries first, as in the example.
- Redirects from OrbisNet's own configuration for the title are checked before yours.

## Adding headers and query parameters

A modifier adds fixed values to every request it matches:

```cpp
void AddMyApiKey()
{
    const char* Methods[] = { "GET", "POST" };
    const OrbisNetTitleServiceKeyValue Headers[] = { { "X-Client", "ps4" } };
    const OrbisNetTitleServiceKeyValue Query[] = { { "region", "eu" } };

    OrbisNetTitleServiceModifier Modifier{};
    Modifier.HostGlob = "game.example.com";
    Modifier.PathPrefix = "/v1/";
    Modifier.Methods = Methods;
    Modifier.MethodCount = 2;
    Modifier.Headers = Headers;
    Modifier.HeaderCount = 1;
    Modifier.Query = Query;
    Modifier.QueryCount = 1;

    const OrbisNetTitleServiceConfig Config = { nullptr, 0, &Modifier, 1 };
    OrbisNetTitleServiceAddConfig(&Config);
}
```

@note Modifiers see the URL **after** redirects. Match your new host, not the original one.

Leave out the host, path or methods to match everything. If the game already sends a header with the same name, yours replaces it.

@warning The `Body` fields are accepted but have no effect yet.

## Values that change

Use a query provider when the value has to be fresh for each request, such as a login code:

```cpp
static bool ProvideCode(char* OutValue, uint32_t OutValueSize, void* UserData)
{
    const char* Code = static_cast<const char*>(UserData);
    const int Length = snprintf(OutValue, OutValueSize, "%s", Code);
    return Length > 0 && static_cast<uint32_t>(Length) < OutValueSize;
}

void AddMyCodeProvider()
{
    static char Code[] = "example";
    const OrbisNetTitleServiceQueryProvider Provider = {
        "game.example.com", "/login", "code", &ProvideCode, Code
    };
    OrbisNetTitleServiceAddQueryProvider(&Provider);
}
```

The callback runs on the game's thread for every matching request, so it must be thread-safe and quick. Return `false` to send the request without the parameter.

OrbisNet copies all strings you pass in. Only `UserData` has to stay valid.

There is no function to remove a redirect, modifier or provider. They last until the game closes.
