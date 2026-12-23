# How extensions work {#extensions}

An extension belongs to exactly one title ID. If a game has several regional title IDs, build one extension for each.

## Required exports

| Function | Purpose |
| --- | --- |
| `GetAssociatedTitleId()` | The title ID this extension is for. It must match the running game exactly. |
| `GetVersion()` | Your own version number. OrbisNet only writes it to the log. |
| `Start()` | Your entry point. Return `0` on success. |

`Extension.h` already declares all three as exports, so you only write the bodies. Your `module_start` must return `0`, or the extension is unloaded.

## Loading order

1. OrbisNet signs in through Teka and installs its own hooks.
2. It loads the game's title service extension, if there is one.
3. It loads every `.sprx` and `.prx` in `/data/OrbisNet/Extensions/`, in alphabetical order.
4. It unloads the ones made for another title and calls `Start()` on the rest, one after another.

If the player isn't signed in through Teka, the extensions in that folder are not loaded. The title service extension still is.

Every module is loaded before its title ID is checked, so `module_start` also runs in games your extension isn't for. Leave it empty and do your work in `Start()`.

## Title service extensions

OrbisNet can deliver an extension for a title by itself. It downloads the module, checks it against a SHA-512 hash, and keeps it in `/data/OrbisNet/Extensions/Titles/`. The module is a normal extension with the same three exports.

## Rules for Start()

- **Be quick.** The game's startup waits until `Start()` returns. Do slow work, such as HTTP requests, on your own thread.
- **Avoid large local variables.** `Start()` runs on a thread with a small stack. Use static or heap memory for big buffers.
- **Clean up when you fail.** A non-zero result is logged as an error, but the module stays loaded. Remove any hooks you already installed before you return.

## SDK versions

`ORBISNET_SDK_VERSION` is the version you compiled against. OrbisNetGetSdkVersion() returns the version of the OrbisNet that is running. Compare them if you rely on newer behaviour:

```cpp
bool HasRequiredSdk()
{
    if (OrbisNetGetSdkVersion() >= ORBISNET_SDK_VERSION)
    {
        return true;
    }
    OrbisNet::LogError("This extension needs OrbisNet SDK 0x%X or newer", ORBISNET_SDK_VERSION);
    return false;
}
```
