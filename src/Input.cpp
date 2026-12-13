//----------------
#include "Input.h"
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

        case SDL_EVENT_QUIT:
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

    // Unsupported buttons (X1, X2...) have no slot in the state arrays.
    if(button == MouseButton::NONE)
        return;

    const uint8_t index = static_cast<uint8_t>(button);

    if(!m_mouseState.buttonHeld[index])
        m_mouseState.buttonPressed[index] = true;

    m_mouseState.buttonHeld[index] = true;
}

void Input::mouseUpEvent(const SDL_Event& event)
{
    const MouseButton button = getMouseButton(event.button.button);

    if(button == MouseButton::NONE)
        return;

    const uint8_t index = static_cast<uint8_t>(button);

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

        default: return MouseButton::NONE;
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
    return buttonState(m_mouseState.buttonPressed, button);
}

bool Input::wasMouseButtonReleased(MouseButton button) const
{
    return buttonState(m_mouseState.buttonReleased, button);
}

bool Input::isMouseButtonHeld(MouseButton button) const
{
    return buttonState(m_mouseState.buttonHeld, button);
}

bool Input::quitRequested() const
{
    return m_quitRequested;
}

const engmath::Vec2& Input::mousePosition() const
{
    return m_mouseState.pos;
}

bool Input::buttonState(const std::array<bool,3>& states, MouseButton button)
{
    if(button == MouseButton::NONE)
        return false;

    return states[static_cast<size_t>(button)];
}

void Input::registerMousePosition(const SDL_Event& event)
{
    m_mouseState.pos = {static_cast<double>(event.motion.x),
                        static_cast<double>(event.motion.y)};
}
