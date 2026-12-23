# Hooking and patching {#hooking}

A hook replaces a function with your own. You can still call the original.

@warning Addresses change with every game update. Check that the code is what you expect before you hook or patch it, and do nothing if it isn't.

## Hook a game function

Find the function with a byte pattern, then install the hook:

```cpp
ORBISNET_DECLARE_HOOK(GetPlayerCount, int32_t, void* Session)

int32_t GetPlayerCount_Hook(void* Session)
{
    const int32_t Count = GetPlayerCount_Original(Session);
    OrbisNet::LogInfo("GetPlayerCount returned %d", Count);
    return Count;
}

bool InstallPlayerCountHook()
{
    OrbisNetModuleInfo Game{};
    if (!OrbisNetGetModuleInfo("", &Game))
    {
        return false;
    }

    const uint64_t Address = OrbisNetFindPattern(Game.TextStart, Game.TextSize, "55 48 89 E5 ?? 8B 47 10");
    if (!Address)
    {
        OrbisNet::LogError("GetPlayerCount was not found in this game version");
        return false;
    }

    ORBISNET_INSTALL_HOOK(GetPlayerCount, Address);
    return GetPlayerCount_Handle != nullptr;
}

void RemovePlayerCountHook()
{
    ORBISNET_REMOVE_HOOK(GetPlayerCount);
}
```

#ORBISNET_DECLARE_HOOK creates these names from the one you pass in:

| Name | What it is |
| --- | --- |
| `GetPlayerCount_Hook` | Your replacement. You write the body. |
| `GetPlayerCount_Original` | Calls the original function |
| `GetPlayerCount_Handle` | The hook handle, or `nullptr` if it isn't installed |

The return type and parameters must match the real function exactly.

## Hook a system library function

If you link against the function's library, you don't need an address or a signature:

```cpp
#include <kernel.h>

ORBISNET_DECLARE_LIBRARY_HOOK(sceKernelUsleep)

int sceKernelUsleep_Hook(SceKernelUseconds Microseconds)
{
    return sceKernelUsleep_Original(Microseconds);
}

bool InstallSleepHook()
{
    ORBISNET_INSTALL_LIBRARY_HOOK(sceKernelUsleep);
    return sceKernelUsleep_Handle != nullptr;
}
```

## Patch memory

OrbisNetWriteMemory() also works on code. Compare the old bytes first:

```cpp
bool PatchJump(uint64_t Address)
{
    const uint8_t Expected[] = { 0x74, 0x0A };
    const uint8_t Replacement[] = { 0xEB, 0x0A };

    if (memcmp(reinterpret_cast<const void*>(Address), Expected, sizeof(Expected)) != 0)
    {
        OrbisNet::LogError("Unexpected code at 0x%llX", static_cast<unsigned long long>(Address));
        return false;
    }
    return OrbisNetWriteMemory(Address, Replacement, sizeof(Replacement));
}
```

## Writing patterns

A pattern is a list of hex bytes separated by spaces. `?` or `??` matches any byte. Use it for parts that change between builds, such as call targets and offsets.

The search returns the **first** match, so make sure your pattern only occurs once.

## Finding modules

Pass an empty string to OrbisNetGetModuleInfo() to get the game itself. Its module isn't always called `eboot.bin`.

If a module isn't loaded, the call keeps looking for 20 seconds before it gives up. Don't use it in `Start()` to test whether an optional module exists, because the game waits the whole time.
