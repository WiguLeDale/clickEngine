#ifndef INPUT_H
#define INPUT_H

// stl
#include <map>
#include <array>

// SDL
#include <SDL3/SDL.h>

// Game
#include "math/Vec2.h"

namespace click{

enum class MouseButton : uint8_t {
    LEFT = 0,
    MIDDLE,
    RIGHT,
    NONE
};

struct MouseState {
    engmath::Vec2 pos;
    std::array<bool,3> buttonPressed= {false,false,false};
    std::array<bool,3> buttonHeld = {false,false,false};
    std::array<bool,3> buttonReleased = {false,false,false};
};

class Input
{

public:
    Input() = default;

    // Events are fed one by one by the owner of the event loop. "Pressed" and
    // "released" states accumulate until clearInputsForFrame() is called, which
    // must happen once the game logic has consumed them.
    void processEvent(const SDL_Event& event);
    void clearInputsForFrame();

    bool wasKeyPressed(SDL_Keycode key) const;
    bool wasKeyReleased(SDL_Keycode key) const;
    bool isKeyHeld(SDL_Keycode key) const;

    bool wasMouseButtonPressed(MouseButton button) const;
    bool wasMouseButtonReleased(MouseButton button) const;
    bool isMouseButtonHeld(MouseButton button) const;

    bool quitRequested() const;
    const engmath::Vec2& mousePosition() const;

private:
    //Methods
    void registerMousePosition(const SDL_Event& event);
    void keyDownEvent(const SDL_Event& event);
    void keyUpEvent(const SDL_Event& event);
    void mouseDownEvent(const SDL_Event& event);
    void mouseUpEvent(const SDL_Event& event);
    MouseButton getMouseButton(uint8_t button) const;
    static bool buttonState(const std::array<bool,3>& states, MouseButton button);

    // Members
    bool m_quitRequested = false;
    std::map<SDL_Keycode, bool> m_pressedKeys;
    std::map<SDL_Keycode, bool> m_heldKeys;
    std::map<SDL_Keycode, bool> m_releasedKeys;
    MouseState m_mouseState;
};

} // click

#endif // INPUT_H
