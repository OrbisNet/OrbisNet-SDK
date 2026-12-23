/**
 * @file
 * @brief Menus in the PS4 system UI.
 */
#pragma once
#if defined(ORBISNET_OPENORBIS)
#error "PUIExt requires the Sony SDK."
#endif

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include <string_view>

#include "OrbisNetSdk/Api.h"

/**
 * @defgroup puiext_api PUIExt
 * @brief Menus in the PS4 system UI.
 *
 * See @ref puiext for an example, the threading rules and the limits.
 * @{
 */

/** @brief Where a menu appears. */
enum class PUIExtPlace : uint32_t
{
    /** @brief On top of the system UI. */
    Overlay = 1,
};

/** @brief The button that opens a menu. */
enum class PUIExtButton : uint8_t
{
    /** @brief No button. The menu can't be opened. */
    None = 0,
    L2 = 1,
    R2 = 2,
    L3 = 3,
    R3 = 4,
};

class PUIExtItem;
class PUIExtSection;
class PUIExtMenu;

/** @brief A shared reference to an item. */
using PUIExtItemRef = std::shared_ptr<PUIExtItem>;

/** @brief A shared reference to a section. */
using PUIExtSectionRef = std::shared_ptr<PUIExtSection>;

/** @brief A shared reference to a menu. */
using PUIExtMenuRef = std::shared_ptr<PUIExtMenu>;

struct PUIExtItemImpl;
struct PUIExtSectionImpl;
struct PUIExtMenuImpl;

/** @brief One row of a menu. */
class ORBISNET_CLASS PUIExtItem
{
public:
    /** @brief Writes a null-terminated text into the buffer it receives. */
    using TextGetter = std::function<void(char* OutText, size_t OutTextSize)>;

    /**
     * @brief For internal use. Use the `Add` functions of PUIExtSection instead.
     * @param InImpl Internal.
     */
    explicit PUIExtItem(PUIExtItemImpl* InImpl);

    /** @brief Drops this reference. The item stays in the menu. */
    ~PUIExtItem();
    PUIExtItem(const PUIExtItem&) = delete;
    PUIExtItem& operator=(const PUIExtItem&) = delete;

    /**
     * @brief Sets the text of a text item.
     * @param Text The text. `nullptr` means empty.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef SetValue(const char* Text);

    /**
     * @brief Sets the text of a text item.
     * @param Text The text.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef SetValue(std::string_view Text);

    /**
     * @brief Switches a toggle on or off. Doesn't call OnToggled().
     * @param bValue The new state.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef SetValue(bool bValue);

    /**
     * @brief Sets a slider or shows a number. Doesn't call OnMoved().
     * @param Value The new value.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef SetValue(int32_t Value);

    /**
     * @brief Sets a slider or shows a number. Doesn't call OnMoved().
     * @param Value The new value.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef SetValue(double Value);

    /**
     * @brief Connects a toggle to a variable.
     * @param bValue The variable. It must exist until the item is removed.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef Bind(bool* bValue);

    /**
     * @brief Connects a slider to a whole number. Values are rounded.
     * @param Value The variable. It must exist until the item is removed.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef Bind(int32_t* Value);

    /**
     * @brief Connects a slider to a number.
     * @param Value The variable. It must exist until the item is removed.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef Bind(float* Value);

    /**
     * @brief Shows the text that a function writes into a buffer. BindText() is easier to use.
     * @param Getter Runs about five times a second while the menu is open.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef BindTextBuffer(TextGetter Getter);

    /**
     * @brief Shows the text that a function returns.
     * @param GetText Returns a `std::string`. Runs about five times a second while the menu is open.
     * @return This item, so calls can be chained.
     */
    template <typename Getter>
    PUIExtItemRef BindText(Getter GetText)
    {
        return BindTextBuffer([GetText](char* OutText, size_t OutTextSize)
        {
            const std::string Text = GetText();
            snprintf(OutText, OutTextSize, "%s", Text.c_str());
        });
    }

    /**
     * @brief Sets how far a slider moves per press. The default is 1.
     * @param Step The step. It must be greater than `0`, or it is ignored.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef SetStep(double Step);

    /**
     * @brief Sets what a button does.
     * @param Handler Runs on OrbisNet's menu thread.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef OnPressed(std::function<void()> Handler);

    /**
     * @brief Sets what happens when the player changes a toggle.
     * @param Handler Receives the new state. Runs on OrbisNet's menu thread.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef OnToggled(std::function<void(bool bValue)> Handler);

    /**
     * @brief Sets what happens when the player moves a slider.
     * @param Handler Receives the new value. Runs on OrbisNet's menu thread.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef OnMoved(std::function<void(double Value)> Handler);

    /**
     * @brief Shows or hides the item.
     * @param bVisible `false` hides it.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef SetVisible(bool bVisible);

    /**
     * @brief Allows or prevents using the item.
     * @param bEnabled `false` greys it out.
     * @return This item, so calls can be chained.
     */
    PUIExtItemRef SetEnabled(bool bEnabled);

    /** @brief Removes the item with its callbacks and bindings. */
    void Remove();

private:
    PUIExtItemImpl* P = nullptr;
};

/** @brief A group of items under a heading. */
class ORBISNET_CLASS PUIExtSection
{
public:
    /**
     * @brief For internal use. Call PUIExtMenu::CreateSection() instead.
     * @param InImpl Internal.
     */
    explicit PUIExtSection(PUIExtSectionImpl* InImpl);

    /** @brief Drops this reference. The section stays in the menu. */
    ~PUIExtSection();
    PUIExtSection(const PUIExtSection&) = delete;
    PUIExtSection& operator=(const PUIExtSection&) = delete;

    /**
     * @brief Adds a section inside this one, or returns the one with this title.
     * @param Title The heading. Must not be empty.
     * @return The section.
     */
    PUIExtSectionRef CreateSection(std::string_view Title);

    /**
     * @brief Adds a label with a value that the player can't change.
     * @param Id An ID that is unique in this section.
     * @param Label The text on the left.
     * @return The item. If the ID exists, the existing item.
     */
    PUIExtItemRef AddText(std::string_view Id, std::string_view Label);

    /**
     * @brief Adds a button. React to it with PUIExtItem::OnPressed().
     * @param Id An ID that is unique in this section.
     * @param Label The button's text.
     * @return The item. If the ID exists, the existing item.
     */
    PUIExtItemRef AddButton(std::string_view Id, std::string_view Label);

    /**
     * @brief Adds an on/off switch. It starts off.
     * @param Id An ID that is unique in this section.
     * @param Label The text on the left.
     * @return The item. If the ID exists, the existing item.
     */
    PUIExtItemRef AddToggle(std::string_view Id, std::string_view Label);

    /**
     * @brief Adds a number that the player can change. It starts at @p Min.
     * @param Id An ID that is unique in this section.
     * @param Label The text on the left.
     * @param Min The lowest value.
     * @param Max The highest value. If it is lower than @p Min, the range becomes 0 to 0.
     * @return The item. If the ID exists, the existing item.
     */
    PUIExtItemRef AddSlider(std::string_view Id, std::string_view Label, double Min, double Max);

private:
    PUIExtSectionImpl* P = nullptr;
};

/** @brief A menu. Create it with PUIExt::CreateMenu(). */
class ORBISNET_CLASS PUIExtMenu
{
public:
    /**
     * @brief For internal use. Call PUIExt::CreateMenu() instead.
     * @param InImpl Internal.
     */
    explicit PUIExtMenu(PUIExtMenuImpl* InImpl);

    /** @brief Drops this reference. The menu stays until you call Remove(). */
    ~PUIExtMenu();
    PUIExtMenu(const PUIExtMenu&) = delete;
    PUIExtMenu& operator=(const PUIExtMenu&) = delete;

    /**
     * @brief Adds a section, or returns the one with this title.
     * @param Title The heading. Must not be empty.
     * @return The section.
     */
    PUIExtSectionRef CreateSection(std::string_view Title);

    /**
     * @brief Sets the button that opens the menu. Menus can share a button.
     * @param Button The button.
     */
    void SetOpenButton(PUIExtButton Button);

    /**
     * @brief Returns `true` while the player has the menu open.
     * @return `true` while the player has the menu open.
     */
    bool IsOpen() const;

    /**
     * @brief Removes the menu and all its callbacks and bindings.
     *
     * Waits for a callback that is running on another thread.
     */
    void Remove();

private:
    PUIExtMenuImpl* P = nullptr;
};

/** @brief Creates menus. */
class ORBISNET_CLASS PUIExt
{
public:
    /**
     * @brief Creates a menu.
     * @param Id A unique ID. If your game already has a menu with this ID, you get that one, with its original title.
     * @param Place Where the menu appears.
     * @param Title The title shown at the top.
     * @return The menu.
     */
    static PUIExtMenuRef CreateMenu(std::string_view Id, PUIExtPlace Place, std::string_view Title);

    /**
     * @brief Returns `true` while Teka is connected and can show menus.
     * @return `true` while Teka is connected and can show menus.
     */
    static bool IsAvailable();
};

/** @} */
