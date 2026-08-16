/*
  ==============================================================================

   This file is part of the JUCE library.
   Copyright (c) 2022 - Raw Material Software Limited

   JUCE is an open source library subject to commercial or open-source
   licensing.

   By using JUCE, you agree to the terms of both the JUCE 7 End-User License
   Agreement and JUCE Privacy Policy.

   End User License Agreement: www.juce.com/juce-7-licence
   Privacy Policy: www.juce.com/juce-privacy-policy

   Or: You may also use this code under the terms of the GPL v3 (see
   www.gnu.org/licenses).

   JUCE IS PROVIDED "AS IS" WITHOUT ANY WARRANTY, AND ALL WARRANTIES, WHETHER
   EXPRESSED OR IMPLIED, INCLUDING MERCHANTABILITY AND FITNESS FOR PURPOSE, ARE
   DISCLAIMED.

  ==============================================================================
*/

namespace juce
{

class MenuBarComponent::AccessibleItemComponent final : public Component
{
public:
    AccessibleItemComponent (MenuBarComponent& comp, const String& menuItemName)
        : owner (comp),
          name (removeMnemonicMarker (menuItemName)),
          accessKey (accessKeyFromMnemonic (menuItemName))
    {
        setInterceptsMouseClicks (false, false);
    }

    const String& getName() const noexcept       { return name; }
    const String& getAccessKey() const noexcept  { return accessKey; }

    /** Takes the marker out of a name like "&File", leaving what is displayed.
        A doubled "&&" is an escaped ampersand, as it is elsewhere.
    */
    static String removeMnemonicMarker (const String& menuItemName)
    {
        String result;

        for (auto c = menuItemName.getCharPointer(); ! c.isEmpty(); ++c)
        {
            if (*c == '&')
            {
                ++c;

                if (c.isEmpty())
                    break;
            }

            result += *c;
        }

        return result;
    }

    /** Returns the keystroke a name like "&File" describes, or nothing. */
    static String accessKeyFromMnemonic (const String& menuItemName)
    {
        for (auto c = menuItemName.getCharPointer(); ! c.isEmpty(); ++c)
        {
            if (*c != '&')
                continue;

            ++c;

            if (c.isEmpty())
                break;

            if (*c != '&')
                return "Alt+" + String::charToString (CharacterFunctions::toUpperCase (*c));
        }

        return {};
    }

private:
    std::unique_ptr<AccessibilityHandler> createAccessibilityHandler() override
    {
        class ComponentHandler final : public AccessibilityHandler
        {
        public:
            explicit ComponentHandler (AccessibleItemComponent& item)
                : AccessibilityHandler (item,
                                        AccessibilityRole::menuItem,
                                        getAccessibilityActions (item)),
                  itemComponent (item)
            {
            }

            String getTitle() const override      { return itemComponent.name; }
            String getAccessKey() const override  { return itemComponent.accessKey; }

            AccessibleState getCurrentState() const override
            {
                // a menu title opens a menu, so report that it expands and
                // whether it currently is: without this the expand/collapse
                // pattern is never offered and a reader cannot say "submenu"
                auto state = AccessibilityHandler::getCurrentState().withExpandable();

                const auto index = itemComponent.owner.indexOfItemComponent (&itemComponent);

                return itemComponent.owner.currentPopupIndex == index ? state.withExpanded()
                                                                      : state.withCollapsed();
            }

        private:
            static AccessibilityActions getAccessibilityActions (AccessibleItemComponent& item)
            {
                auto showMenu = [&item] { item.owner.showMenu (item.owner.indexOfItemComponent (&item)); };

                return AccessibilityActions().addAction (AccessibilityActionType::focus,
                                                         [&item] { item.owner.setItemUnderMouse (item.owner.indexOfItemComponent (&item)); })
                                             .addAction (AccessibilityActionType::press,    showMenu)
                                             .addAction (AccessibilityActionType::showMenu, showMenu);
            }

            AccessibleItemComponent& itemComponent;
        };

        return std::make_unique<ComponentHandler> (*this);
    }

    MenuBarComponent& owner;
    const String name;
    const String accessKey;
};

MenuBarComponent::MenuBarComponent (MenuBarModel* m)
{
    setRepaintsOnMouseActivity (true);
    setWantsKeyboardFocus (false);
    setMouseClickGrabsKeyboardFocus (false);

    setModel (m);
}

MenuBarComponent::~MenuBarComponent()
{
    setModel (nullptr);
    Desktop::getInstance().removeGlobalMouseListener (this);
}

MenuBarModel* MenuBarComponent::getModel() const noexcept
{
    return model;
}

void MenuBarComponent::setModel (MenuBarModel* const newModel)
{
    if (model != newModel)
    {
        if (model != nullptr)
            model->removeListener (this);

        model = newModel;

        if (model != nullptr)
            model->addListener (this);

        repaint();
        menuBarItemsChanged (nullptr);
    }
}

//==============================================================================
void MenuBarComponent::paint (Graphics& g)
{
    const auto isMouseOverBar = (currentPopupIndex >= 0 || itemUnderMouse >= 0 || isMouseOver());

    getLookAndFeel().drawMenuBarBackground (g, getWidth(), getHeight(), isMouseOverBar, *this);

    if (model == nullptr)
        return;

    for (size_t i = 0; i < itemComponents.size(); ++i)
    {
        const auto& itemComponent = itemComponents[i];
        const auto itemBounds = itemComponent->getBounds();

        Graphics::ScopedSaveState ss (g);

        g.setOrigin (itemBounds.getX(), 0);
        g.reduceClipRegion (0, 0, itemBounds.getWidth(), itemBounds.getHeight());

        getLookAndFeel().drawMenuBarItem (g,
                                          itemBounds.getWidth(),
                                          itemBounds.getHeight(),
                                          (int) i,
                                          itemComponent->getName(),
                                          (int) i == itemUnderMouse,
                                          (int) i == currentPopupIndex,
                                          isMouseOverBar,
                                          *this);
    }
}

void MenuBarComponent::resized()
{
    int x = 0;

    for (size_t i = 0; i < itemComponents.size(); ++i)
    {
        auto& itemComponent = itemComponents[i];

        auto w = getLookAndFeel().getMenuBarItemWidth (*this, (int) i, itemComponent->getName());
        itemComponent->setBounds (x, 0, w, getHeight());
        x += w;
    }
}

int MenuBarComponent::getItemAt (Point<int> p)
{
    for (size_t i = 0; i < itemComponents.size(); ++i)
        if (itemComponents[i]->getBounds().contains (p) && reallyContains (p, true))
            return (int) i;

    return -1;
}

void MenuBarComponent::repaintMenuItem (int index)
{
    if (isPositiveAndBelow (index, (int) itemComponents.size()))
    {
        auto itemBounds = itemComponents[(size_t) index]->getBounds();

        repaint (itemBounds.getX() - 2,
                 0,
                 itemBounds.getWidth() + 4,
                 itemBounds.getHeight());
    }
}

void MenuBarComponent::setItemUnderMouse (int index, bool moveAccessibilityFocus)
{
    if (itemUnderMouse == index)
        return;

    repaintMenuItem (itemUnderMouse);
    itemUnderMouse = index;
    repaintMenuItem (itemUnderMouse);

    if (moveAccessibilityFocus)
        if (isPositiveAndBelow (itemUnderMouse, (int) itemComponents.size()))
            if (auto* handler = itemComponents[(size_t) itemUnderMouse]->getAccessibilityHandler())
                handler->grabFocus();
}

void MenuBarComponent::setOpenItem (int index)
{
    if (currentPopupIndex != index)
    {
        if (currentPopupIndex < 0 && index >= 0)
            model->handleMenuBarActivate (true);
        else if (currentPopupIndex >= 0 && index < 0)
            model->handleMenuBarActivate (false);

        repaintMenuItem (currentPopupIndex);
        currentPopupIndex = index;
        repaintMenuItem (currentPopupIndex);

        auto& desktop = Desktop::getInstance();

        if (index >= 0)
            desktop.addGlobalMouseListener (this);
        else
            desktop.removeGlobalMouseListener (this);
    }
}

void MenuBarComponent::updateItemUnderMouse (Point<int> p)
{
    setItemUnderMouse (getItemAt (p));
}

void MenuBarComponent::showMenu (int index)
{
    showMenu (index, false);
}

// Opening from the keyboard puts the highlight on the first item, as a menu
// opened with the keyboard does elsewhere. Opening with the mouse does not, so
// that the pointer still decides.
void MenuBarComponent::showMenu (int index, bool selectFirstItem)
{
    if (index == currentPopupIndex)
        return;

    const auto needToOpenNewSubMenu = isPositiveAndBelow (index, (int) itemComponents.size());

    if (needToOpenNewSubMenu)
        ++numActiveMenus;

    PopupMenu::dismissAllActiveMenus();
    menuBarItemsChanged (nullptr);

    setOpenItem (index);
    setItemUnderMouse (index);

    if (needToOpenNewSubMenu)
    {
        const auto& itemComponent = itemComponents[(size_t) index];
        auto m = model->getMenuForIndex (itemUnderMouse, itemComponent->getName());

        if (m.lookAndFeel == nullptr)
            m.setLookAndFeel (&getLookAndFeel());

        auto itemBounds = itemComponent->getBounds();

        auto firstItemId = 0;

        if (selectFirstItem)
        {
            for (PopupMenu::MenuItemIterator iterator (m); iterator.next();)
            {
                const auto& item = iterator.getItem();

                if (item.isSeparator || ! item.isEnabled)
                    continue;

                firstItemId = item.itemID;
                break;
            }
        }

        const auto callback = [ref = SafePointer<MenuBarComponent> (this), index] (int result)
        {
            if (ref != nullptr)
                ref->menuDismissed (index, result);
        };

        m.showMenuAsync (PopupMenu::Options().withTargetComponent (this)
                                             .withTargetScreenArea (localAreaToGlobal (itemBounds))
                                             .withMinimumWidth (itemBounds.getWidth())
                                             .withInitiallySelectedItem (firstItemId),
                         callback);
    }
}

void MenuBarComponent::menuDismissed (int topLevelIndex, int itemId)
{
    topLevelIndexDismissed = topLevelIndex;
    --numActiveMenus;
    postCommandMessage (itemId);
}

void MenuBarComponent::handleCommandMessage (int commandId)
{
    updateItemUnderMouse (getMouseXYRelative());

    if (numActiveMenus == 0)
        setOpenItem (-1);

    // a menu closed without a choice being made, so focus comes back to the bar
    if (keyboardNavigationActive && numActiveMenus == 0 && commandId == 0)
    {
        grabKeyboardFocus();
        setItemUnderMouse (topLevelIndexDismissed);
        announceItemWhenSettled (topLevelIndexDismissed);
    }

    if (commandId != 0 && model != nullptr)
        model->menuItemSelected (commandId, topLevelIndexDismissed);
}

//==============================================================================
void MenuBarComponent::mouseEnter (const MouseEvent& e)
{
    if (e.eventComponent == this)
        updateItemUnderMouse (e.getPosition());
}

void MenuBarComponent::mouseExit (const MouseEvent& e)
{
    if (e.eventComponent == this)
        updateItemUnderMouse (e.getPosition());
}

void MenuBarComponent::mouseDown (const MouseEvent& e)
{
    if (currentPopupIndex < 0)
    {
        updateItemUnderMouse (e.getEventRelativeTo (this).getPosition());

        currentPopupIndex = -2;
        showMenu (itemUnderMouse);
    }
}

void MenuBarComponent::mouseDrag (const MouseEvent& e)
{
    const auto item = getItemAt (e.getEventRelativeTo (this).getPosition());

    if (item >= 0)
        showMenu (item);
}

void MenuBarComponent::mouseUp (const MouseEvent& e)
{
    const auto e2 = e.getEventRelativeTo (this);

    updateItemUnderMouse (e2.getPosition());

    if (itemUnderMouse < 0 && getLocalBounds().contains (e2.x, e2.y))
    {
        setOpenItem (-1);
        PopupMenu::dismissAllActiveMenus();
    }
}

void MenuBarComponent::mouseMove (const MouseEvent& e)
{
    const auto e2 = e.getEventRelativeTo (this);

    if (lastMousePos != e2.getPosition())
    {
        if (currentPopupIndex >= 0)
        {
            const auto item = getItemAt (e2.getPosition());

            if (item >= 0)
                showMenu (item);
        }
        else
        {
            updateItemUnderMouse (e2.getPosition());
        }

        lastMousePos = e2.getPosition();
    }
}

int MenuBarComponent::currentKeyboardItem() const
{
    const auto numMenus = (int) itemComponents.size();

    if (numMenus == 0)
        return -1;

    const auto index = currentPopupIndex >= 0 ? currentPopupIndex : itemUnderMouse;

    return jlimit (0, numMenus - 1, index);
}

// setItemUnderMouse only moves accessibility focus when the highlight changes,
// but the same item can need announcing again, such as on returning from a menu
void MenuBarComponent::announceItem (int index)
{
    if (! isPositiveAndBelow (index, (int) itemComponents.size()))
        return;

    if (auto* handler = itemComponents[(size_t) index]->getAccessibilityHandler())
        handler->grabFocus();
}

void MenuBarComponent::startKeyboardNavigation()
{
    if (itemComponents.empty())
        return;

    if (! keyboardNavigationActive)
        componentThatHadFocus = Component::getCurrentlyFocusedComponent();

    keyboardNavigationActive = true;

    // only focusable while being navigated, so that it is not a tab stop
    setWantsKeyboardFocus (true);
    grabKeyboardFocus();

    const auto index = jmax (0, currentKeyboardItem());
    setItemUnderMouse (index);
    announceItemWhenSettled (index);
}

// Used where focus has just arrived on the bar, either as navigation starts or
// on coming back from a menu. The bar only becomes focusable at that point, and
// a client that still has it cached as unfocusable ignores the focus that
// follows, so give it a moment to catch up before saying where we are.
void MenuBarComponent::announceItemWhenSettled (int index)
{
    Component::SafePointer<MenuBarComponent> safeThis (this);

    Timer::callAfterDelay (100, [safeThis, index]
    {
        if (safeThis != nullptr && safeThis->keyboardNavigationActive)
            safeThis->announceItem (index);
    });
}

void MenuBarComponent::stopKeyboardNavigation()
{
    if (! keyboardNavigationActive)
        return;

    keyboardNavigationActive = false;
    setItemUnderMouse (-1);
    setWantsKeyboardFocus (false);

    if (componentThatHadFocus != nullptr && componentThatHadFocus->isShowing())
        componentThatHadFocus->grabKeyboardFocus();

    componentThatHadFocus = nullptr;
}

void MenuBarComponent::focusLost (FocusChangeType)
{
    // clicking or tabbing away ends navigation, but opening a menu moves focus
    // to the popup, which should not
    if (keyboardNavigationActive && currentPopupIndex < 0)
    {
        keyboardNavigationActive = false;
        setItemUnderMouse (-1);
        setWantsKeyboardFocus (false);
        componentThatHadFocus = nullptr;
    }
}

bool MenuBarComponent::keyPressed (const KeyPress& key)
{
    const auto numMenus = (int) itemComponents.size();

    if (numMenus > 0)
    {
        const auto currentIndex = currentKeyboardItem();

        const auto moveTo = [this] (int index)
        {
            // with a menu open, moving along opens the next one, as it does
            // with the mouse held down. Otherwise just move the highlight.
            if (currentPopupIndex >= 0)
            {
                showMenu (index);
            }
            else
            {
                setItemUnderMouse (index);
                announceItem (index);
            }
        };

        if (key.isKeyCode (KeyPress::leftKey))
        {
            moveTo ((currentIndex + numMenus - 1) % numMenus);
            return true;
        }

        if (key.isKeyCode (KeyPress::rightKey))
        {
            moveTo ((currentIndex + 1) % numMenus);
            return true;
        }

        if (keyboardNavigationActive)
        {
            if (key.isKeyCode (KeyPress::returnKey)
                || key.isKeyCode (KeyPress::downKey)
                || key.isKeyCode (KeyPress::upKey))
            {
                showMenu (currentIndex, true);
                return true;
            }

            if (key.isKeyCode (KeyPress::homeKey))
            {
                moveTo (0);
                return true;
            }

            if (key.isKeyCode (KeyPress::endKey))
            {
                moveTo (numMenus - 1);
                return true;
            }

            if (key.isKeyCode (KeyPress::escapeKey))
            {
                stopKeyboardNavigation();
                return true;
            }
        }
    }

    return false;
}

void MenuBarComponent::menuBarItemsChanged (MenuBarModel*)
{
    StringArray newNames;

    if (model != nullptr)
        newNames = model->getMenuBarNames();

    auto itemsHaveChanged = [this, &newNames]
    {
        if ((int) itemComponents.size() != newNames.size())
            return true;

        for (size_t i = 0; i < itemComponents.size(); ++i)
            if (itemComponents[i]->getName() != newNames[(int) i])
                return true;

        return false;
    }();

    if (itemsHaveChanged)
    {
        updateItemComponents (newNames);

        repaint();
        resized();
    }
}

void MenuBarComponent::updateItemComponents (const StringArray& menuNames)
{
    itemComponents.clear();

    for (const auto& name : menuNames)
    {
        itemComponents.push_back (std::make_unique<AccessibleItemComponent> (*this, name));
        addAndMakeVisible (*itemComponents.back());
    }
}

int MenuBarComponent::indexOfItemComponent (AccessibleItemComponent* itemComponent) const
{
    const auto iter = std::find_if (itemComponents.cbegin(), itemComponents.cend(),
                                    [itemComponent] (const std::unique_ptr<AccessibleItemComponent>& c) { return c.get() == itemComponent; });

    if (iter != itemComponents.cend())
        return (int) std::distance (itemComponents.cbegin(), iter);

    jassertfalse;
    return -1;
}

void MenuBarComponent::menuCommandInvoked (MenuBarModel*, const ApplicationCommandTarget::InvocationInfo& info)
{
    if (model == nullptr || (info.commandFlags & ApplicationCommandInfo::dontTriggerVisualFeedback) != 0)
        return;

    for (size_t i = 0; i < itemComponents.size(); ++i)
    {
        const auto menu = model->getMenuForIndex ((int) i, itemComponents[i]->getName());

        if (menu.containsCommandItem (info.commandID))
        {
            // highlighting the menu a command came from is visual feedback, so
            // do not move accessibility focus onto it: pressing a shortcut
            // otherwise announces the name of the menu it happens to live in
            setItemUnderMouse ((int) i, false);
            startTimer (200);
            break;
        }
    }
}

void MenuBarComponent::timerCallback()
{
    stopTimer();
    updateItemUnderMouse (getMouseXYRelative());
}

//==============================================================================
std::unique_ptr<AccessibilityHandler> MenuBarComponent::createAccessibilityHandler()
{
    struct MenuBarComponentAccessibilityHandler final : public AccessibilityHandler
    {
        explicit MenuBarComponentAccessibilityHandler (MenuBarComponent& menuBarComponent)
            : AccessibilityHandler (menuBarComponent, AccessibilityRole::menuBar)
        {
        }

        AccessibleState getCurrentState() const override
        {
            // reachable by keyboard, so it should be reported rather than hidden
            return AccessibilityHandler::getCurrentState();
        }
    };

    return std::make_unique<MenuBarComponentAccessibilityHandler> (*this);
}

} // namespace juce
