//----------------
#include "Input.h"
#include <stdexcept>
//----------------

using namespace click;

// Public Methods --------------------------------------------------------------
void Input::update()
{
    resetFrameState();

    SDL_Event event;

    while(SDL_PollEvent(&event))
    {
        processEvent(event);
    }
}

void Input::processEvent(const SDL_Event& event)
{
    switch(event.type)
    {
        case SDL_EVENT_KEY_DOWN: keyDownEvent(event); break;
        case SDL_EVENT_KEY_UP: keyUpEvent(event); break;
        case SDL_EVENT_MOUSE_MOTION : registerMousePosition(event); break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN: mouseDownEvent(event); break;
        case SDL_EVENT_MOUSE_BUTTON_UP: mouseUpEvent(event); break;

        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        {
            m_quitRequested = true;
        }
        break;

        default:
            break;
    }
}

void Input::resetFrameState()
{
    m_pressedKeys.clear();
    m_releasedKeys.clear();
    m_mouseState.buttonPressed = {};
    m_mouseState.buttonReleased = {};
}

void Input::keyDownEvent(const SDL_Event& event)
{
    if( !m_heldKeys[event.key.key] )
        m_pressedKeys[event.key.key] = true;

    m_heldKeys[event.key.key] = true;
}

void Input::keyUpEvent(const SDL_Event& event)
{
    m_releasedKeys[event.key.key] = true;
    m_heldKeys[event.key.key] = false;
}

void Input::mouseDownEvent(const SDL_Event& event)
{
    const MouseButton button = getMouseButton(event.button.button);
    const uint8_t index = static_cast<uint8_t>(button);

    if(!m_mouseState.buttonHeld[index])
        m_mouseState.buttonPressed[index] = true;

    m_mouseState.buttonHeld[index] = true;
}

void Input::mouseUpEvent(const SDL_Event& event)
{
    const MouseButton button = getMouseButton(event.button.button);
    const  uint8_t index = static_cast<uint8_t>(button);

    m_mouseState.buttonPressed[index] = false;
    m_mouseState.buttonHeld[index] = false;
    m_mouseState.buttonReleased[index] = true;
}

MouseButton Input::getMouseButton(uint8_t button) const
{
    switch(button)
    {
        case SDL_BUTTON_LEFT: return MouseButton::LEFT;
        case SDL_BUTTON_MIDDLE: return MouseButton::MIDDLE;
        case SDL_BUTTON_RIGHT: return MouseButton::RIGHT;

        // TODO : remove this exception later
        default : throw std::runtime_error("Unsupported mouse button");
    }
}

bool Input::wasKeyPressed(SDL_Keycode key) const
{
    const auto it = m_pressedKeys.find(key);
    return it != m_pressedKeys.end() ? it->second : false;
}

bool Input::wasKeyReleased(SDL_Keycode key) const
{
    const auto it = m_releasedKeys.find(key);
    return it != m_releasedKeys.end() ? it->second : false;
}

bool Input::isKeyHeld(SDL_Keycode key) const
{
    const auto it = m_heldKeys.find(key);
    return it != m_heldKeys.end() ? it->second : false;
}

bool Input::wasMouseButtonPressed(MouseButton button) const
{
    return m_mouseState.buttonPressed[static_cast<size_t>(button)];
}

bool Input::wasMouseButtonReleased(MouseButton button) const
{
    return m_mouseState.buttonReleased[static_cast<size_t>(button)];
}

bool Input::isMouseButtonHeld(MouseButton button) const
{
    return m_mouseState.buttonHeld[static_cast<size_t>(button)];
}

bool Input::quitRequested() const
{
    return m_quitRequested;
}

const engmath::Vec2& Input::mousePosition() const
{
    return m_mouseState.pos;
}

void Input::registerMousePosition(const SDL_Event& event)
{
    m_mouseState.pos = {static_cast<double>(event.motion.x),
                        static_cast<double>(event.motion.y)};
}
