# Menus with PUIExt {#puiext}

PUIExt adds a menu to the PS4 system UI. Teka draws it, and your extension owns the values and reacts to input. It works well for settings and debug tools.

## Create a menu

```cpp
static bool g_bGodMode = false;
static float g_Speed = 1.0f;
static PUIExtMenuRef g_Menu;

void CreateMyMenu()
{
    g_Menu = PUIExt::CreateMenu("my-extension", PUIExtPlace::Overlay, "My Extension");
    g_Menu->SetOpenButton(PUIExtButton::R3);

    PUIExtSectionRef Player = g_Menu->CreateSection("Player");
    Player->AddToggle("god", "God mode")->Bind(&g_bGodMode);
    Player->AddSlider("speed", "Speed", 0.5, 3.0)->SetStep(0.1)->Bind(&g_Speed);
    Player->AddButton("reset", "Reset")->OnPressed([]()
    {
        g_bGodMode = false;
        g_Speed = 1.0f;
    });

    PUIExtSectionRef Info = g_Menu->CreateSection("Info");
    Info->AddText("state", "State")->BindText([]() { return std::string(g_bGodMode ? "Cheating" : "Playing fair"); });
}

void RemoveMyMenu()
{
    if (g_Menu)
    {
        g_Menu->Remove();
        g_Menu.reset();
    }
}
```

You can create menus before Teka is connected. They are sent as soon as it is.

@warning A menu without an open button can't be opened. Always call `SetOpenButton()`.

## Controls

| Input | Action |
| --- | --- |
| The open button (L2, R2, L3 or R3) | Opens the menu from the system UI |
| The same button again | Shows the next menu that uses this button, then closes |
| Left and right | Moves a slider by one step |
| L1 and R1 | Changes the page of a long menu |

## Items

| Item | Shows | React with | Bind to |
| --- | --- | --- | --- |
| `AddText` | A label and a value | - | `BindText`, or any variable |
| `AddButton` | A button | `OnPressed` | - |
| `AddToggle` | On or Off | `OnToggled` | `bool` |
| `AddSlider` | A number in a range | `OnMoved` | `int32_t` or `float` |

There are two ways to keep a value up to date:

- **Bind** a variable. The menu reads it about five times a second while it is open, and writes to it when the player changes something.
- **Set** the value yourself with `SetValue()`. Don't combine this with a binding, because the binding overwrites it.

`OnToggled` and `OnMoved` only run when the player changes the value, not when you call `SetValue()`.

## Threads and lifetime

- Callbacks run on OrbisNet's menu thread, not the game's. Don't call game functions that only work on the game's main thread. Set a flag and handle it there.
- Bound variables are read and written from that same thread, without a lock.
- Bound variables must exist until you remove the item. Never bind a local variable.
- Dropping a reference such as `g_Menu` doesn't remove anything. Call `Remove()`.
- Remove your menus in `module_stop`, so no callback points to unloaded code.

## IDs

Creating something twice returns the existing one:

- Menus are identified by their ID
- Sections are identified by their title within the same parent
- Items are identified by their ID within a section

## Limits

| What | Limit |
| --- | --- |
| Menus on the console | 16 |
| Sections in a menu | 32 |
| Items in a menu | 256 |
| IDs | 160 bytes, including the section titles in front |
| Titles, labels and values | 512 bytes |

Longer text is shortened. If a menu has too many sections or items, or an empty menu ID or section title, Teka refuses the whole layout and the OrbisNet log says why.

@note PUIExt needs the Sony SDK. It isn't available when `ORBISNET_OPENORBIS` is defined.
