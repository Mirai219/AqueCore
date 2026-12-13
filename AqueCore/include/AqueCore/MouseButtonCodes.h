#pragma once

#include <cstdint>
#include <ostream>

namespace AQC {

    enum class MouseButton : uint8_t
    {
        Button0 = 0,
        Button1 = 1,
        Button2 = 2,
        Button3 = 3,
        Button4 = 4,
        Button5 = 5,
        Button6 = 6,
        Button7 = 7,

        // Aliases
        Left = Button0,
        Right = Button1,
        Middle = Button2
    };

    inline const char* MouseButtonToString(MouseButton button)
    {
        switch (button)
        {
        case MouseButton::Left:    return "Left";
        case MouseButton::Right:   return "Right";
        case MouseButton::Middle:  return "Middle";
        case MouseButton::Button3: return "Button3";
        case MouseButton::Button4: return "Button4";
        case MouseButton::Button5: return "Button5";
        case MouseButton::Button6: return "Button6";
        case MouseButton::Button7: return "Button7";
        default:                   return "Unknown";
        }
    }

    inline std::ostream& operator<<(std::ostream& os, MouseButton button)
    {
        return os << MouseButtonToString(button);
    }
}
