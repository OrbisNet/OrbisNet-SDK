# Getting started {#getting_started}

This page takes you from nothing to an extension that writes a line to the OrbisNet log.

## What you need

- A PS4 that runs OrbisNet, signed in through Teka
- The Sony PS4 SDK with its Visual Studio integration
- The latest release of the OrbisNet SDK, which contains the `Include` and `Lib` folders
- A tool that turns a `.prx` into a fake-signed `.sprx`, such as `make_fself.py`

@note The C functions also work with OpenOrbis if you define `ORBISNET_OPENORBIS`. WebSocket and PUIExt need the Sony SDK. This guide only covers `.vcxproj` projects with the Sony SDK.

## 1. Create the project

Put the OrbisNet SDK next to your `.sln` file, or in a `ThirdParty` folder.

Create a PS4 **PRX** (dynamic library) project and set:

| Setting | Value |
| --- | --- |
| C++ language standard | C++17 |
| Additional include directories | the SDK's `Include` folder |
| Additional dependencies | the path to `Lib\OrbisNet_stub_weak.a` |

@note Use the path to the file. `-lOrbisNet_stub_weak` doesn't work, because the linker then looks for `libOrbisNet_stub_weak.a`.

## 2. Write the extension

Replace `CUSA00000` with the title ID of your game.

```cpp
#include "OrbisNetSdk/OrbisNetSdk.h"

extern "C" int module_start(size_t, const void*)
{
    return 0;
}

extern "C" int module_stop(size_t, const void*)
{
    return 0;
}

const char* GetAssociatedTitleId()
{
    return "CUSA00000";
}

uint32_t GetVersion()
{
    return 0x100;
}

int32_t Start()
{
    OrbisNet::LogInfo("Hello from my extension, SDK 0x%X", OrbisNetGetSdkVersion());
    return 0;
}
```

## 3. Build and sign it

Build the project, then turn the result into an `.sprx`. With `make_fself.py`:

```
python make_fself.py --paid 0x3800000000000011 MyExtension.prx MyExtension.sprx
```

## 4. Install and run it

1. Copy the `.sprx` to `/data/OrbisNet/Extensions/` on the console.
2. Start the game.
3. Look for these lines in the OrbisNet log:

```
Extensions: starting /data/OrbisNet/Extensions/MyExtension.sprx version 0x100 for CUSA00000
Hello from my extension, SDK 0x104
Extensions: /data/OrbisNet/Extensions/MyExtension.sprx started
```

If they aren't there, see @ref troubleshooting.

## Next steps

- @ref extensions explains when your code runs and what it must not do there.
- @ref title_service sends the game to your own server.
- @ref hooking changes what the game does.
