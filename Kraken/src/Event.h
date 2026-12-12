#pragma once

#include <functional>
#include <string>
#include <string_view>
#include <format>

enum class EventType
{
    NONE = 0,
    WINDOW_CLOSED, WINDOW_RESIZED,
    MOUSE_MOVED, MOUSE_BUTTON_PRESSED, MOUSE_BUTTON_RELEASED,
    KEYBOARD_BUTTON_PRESSED, KEYBOARD_BUTTON_RELEASED,
};

#define EVENT_CLASS_TYPE(type)  static EventType GetStaticType()                                { return EventType::type; }\
                                [[nodiscard]] virtual EventType GetEventType() const override   { return GetStaticType(); }\
                                [[nodiscard]] virtual std::string_view GetName() const override { return #type; }

class Event
{
public:
    virtual ~Event() = default;

    [[nodiscard]] virtual EventType GetEventType() const = 0;
    [[nodiscard]] virtual std::string_view GetName() const = 0;
    [[nodiscard]] virtual std::string ToString() const { return std::string(GetName()); }

public:
    bool Handled = false;
};

class WindowClosedEvent : public Event
{
public:
    WindowClosedEvent() = default;
    EVENT_CLASS_TYPE(WINDOW_CLOSED)
};

class WindowResizedEvent : public Event
{
public:
    WindowResizedEvent(const int width, const int height) : m_Width(width), m_Height(height) {}
    EVENT_CLASS_TYPE(WINDOW_RESIZED)

    [[nodiscard]] int GetWidth() const { return m_Width; }
    [[nodiscard]] int GetHeight() const { return m_Height; }
private:
    int m_Width, m_Height;
};

class MouseMovedEvent : public Event
{
public:
    MouseMovedEvent(const double x, const double y) : m_X(x), m_Y(y) {}

    [[nodiscard]] double GetX() const { return m_X; }
    [[nodiscard]] double GetY() const { return m_Y; }

    EVENT_CLASS_TYPE(MOUSE_MOVED)
private:
    double m_X, m_Y;
};

class MouseButtonEvent : public Event
{
public:
    explicit MouseButtonEvent(const int button) : m_Button(button) {}
    [[nodiscard]] int GetButton() const { return m_Button; }

protected:
    int m_Button;
};

class MouseButtonPressedEvent : public MouseButtonEvent
{
public:
    explicit MouseButtonPressedEvent(const int button) : MouseButtonEvent(button) {}

    EVENT_CLASS_TYPE(MOUSE_BUTTON_PRESSED)
};

class MouseButtonReleasedEvent : public MouseButtonEvent
{
public:
    explicit MouseButtonReleasedEvent(const int button) : MouseButtonEvent(button) {}

    EVENT_CLASS_TYPE(MOUSE_BUTTON_RELEASED)
};

class KeyboardButtonEvent : public Event
{
public:
    explicit KeyboardButtonEvent(int keyCode) : m_KeyCode(keyCode) {}
    [[nodiscard]] int GetKeyCode() const { return m_KeyCode; }
protected:
    int m_KeyCode;
};

class KeyboardButtonPressedEvent : public KeyboardButtonEvent
{
public:
    explicit KeyboardButtonPressedEvent(int keyCode) : KeyboardButtonEvent(keyCode) {}

    EVENT_CLASS_TYPE(KEYBOARD_BUTTON_PRESSED)
};

class KeyboardButtonReleasedEvent : public KeyboardButtonEvent
{
public:
    KeyboardButtonReleasedEvent(int keycode) : KeyboardButtonEvent(keycode) {}

    EVENT_CLASS_TYPE(KEYBOARD_BUTTON_RELEASED)
};

class EventDispatcher
{
    template<std::derived_from<Event> T>
    using EventFn = std::function<bool(T&)>;
public:
    EventDispatcher(Event& e) : m_Event(e) {}

    template<typename T>
    bool Dispatch(EventFn<T> fn) {
        if (m_Event.GetEventType() == T::GetStaticType() && !m_Event.Handled) {
            m_Event.Handled = fn(*static_cast<T*>(&m_Event));
            return true;
        }

        return false;
    }

private:
    Event& m_Event;
};
