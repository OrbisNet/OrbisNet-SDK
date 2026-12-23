# OrbisNet SDK

Software development kit for OrbisNet extensions, also known internally as Title Service Config (TSC).

With this kit you can create `.sprx` files for games that need special hooks, redirects and so on.

## Getting started

The OrbisNet SDK supports two toolchains: the OSDK (official SDK) and the OOSDK (OpenOrbis SDK).

OrbisNet itself is written with the official SDK, so some features, such as WebSocket and PUIExt, only work there. We highly recommend the official SDK for the best compatibility.

Because the workflows differ, only the one for `.vcxproj` projects is explained here.

> [!IMPORTANT]
> Instructions on how to get the OSDK will not be provided!

1. Download the latest release and put it in your project. We recommend the root directory (next to the `.sln` file) or a `ThirdParty` folder.

2. Edit your `.vcxproj`, either in Visual Studio or in a text editor:
   - Add the SDK's `Include` folder to **Additional Include Directories**.
   - Add the path to `Lib\OrbisNet_stub_weak.a` to **Additional Dependencies**.
   - Set the C++ language standard to **C++17**.

3. Define `GetAssociatedTitleId`, `GetVersion` and `Start` in your code. `Start` is similar to `main` or `module_start`. See [`Extension.h`](Include/OrbisNetSdk/Extension.h) for details.

4. Build the project, sign the result as an `.sprx`, and copy it to `/data/OrbisNet/Extensions/` on your console.

## Documentation

The [getting started guide](Docs/GettingStarted.md) has a complete example. The other guides are in [`Docs`](Docs), and every function is documented in the headers in [`Include`](Include/OrbisNetSdk).
