# Troubleshooting {#troubleshooting}

Start with the OrbisNet log. Lines about loading begin with `Extensions:`.

## My extension doesn't load

| Log message | Cause |
| --- | --- |
| `no extension directory at ...` | `/data/OrbisNet/Extensions` doesn't exist. Create it. |
| `cannot load ...` | The module isn't signed correctly, or it imports something that isn't available. An older OrbisNet may lack a function you use. |
| `module_start returned ...` | Your `module_start` must return `0`. |
| `does not export GetAssociatedTitleId, GetVersion and Start` | One of the three is missing. Include `OrbisNetSdk.h` in the file that defines them. |
| `skipping ... (made for ...)` | The title ID doesn't match the running game. Check the region. |
| `Start returned ...` | Your `Start()` returned an error. |
| Nothing at all | The player isn't signed in through Teka, or the file doesn't end in `.sprx` or `.prx`. |

## The game takes 20 seconds longer to start

OrbisNetGetModuleInfo() is waiting for a module that isn't loaded. Use an empty name for the game itself.

## My hook never runs

- Check that the handle isn't `nullptr`. The log also says `NOT HOOKED` when installing fails.
- Make sure the pattern finds the right function. The first match may be a different one.
- The game may have called the function before your hook was installed.

## My redirect does nothing

- If the URL has a port, `From` must cover it. Use `game.com*`.
- An earlier redirect may match first.
- The game may not use the system HTTP libraries. Many engines bring their own, and those need a hook.

## My header or query parameter is missing

Modifiers match the URL after redirects. `HostGlob` must match the new host.

## My menu doesn't open

- Call `SetOpenButton()`.
- Check `PUIExt::IsAvailable()`. It is `false` while Teka isn't connected.
- Look for `Teka refused menu` in the log.

## The game crashes when my extension stops

A hook, callback or thread still points into your module. In `module_stop`, remove your hooks and menus, close your sockets, and stop your threads.
