#pragma once
#include <glm/glm.hpp>

struct MouseInput
{
    bool leftPress = false, rightPress = false, middlePress = false;
    glm::vec2 position = glm::vec2(0);
    glm::vec2 scroll = glm::vec2(0);
    glm::vec2 offset = glm::vec2(0);
};

struct KeyboardInput
{
    bool a = false;
    bool b = false;
    bool c = false;
    bool d = false;
    bool e = false;
    bool f = false;
    bool g = false;
    bool h = false;
    bool i = false;
    bool j = false;
    bool k = false;
    bool l = false;
    bool m = false;
    bool n = false;
    bool o = false;
    bool p = false;
    bool q = false;
    bool r = false;
    bool s = false;
    bool t = false;
    bool u = false;
    bool v = false;
    bool w = false;
    bool x = false;
    bool y = false;
    bool z = false;

    bool space  = false;
    bool enter  = false;
    bool escape = false;
    bool tab    = false;
    bool backspace = false;
    bool capsLock  = false;

    bool leftShift  = false;
    bool leftCtrl   = false;
    bool leftAlt    = false;
    bool rightShift  = false;
    bool rightCtrl   = false;
    bool rightAlt    = false;

    bool up     = false;
    bool down   = false;
    bool left   = false;
    bool right  = false;

    bool f1  = false;
    bool f2  = false;
    bool f3  = false;
    bool f4  = false;
    bool f5  = false;
    bool f6  = false;
    bool f7  = false;
    bool f8  = false;
    bool f9  = false;
    bool f10 = false;
    bool f11 = false;
    bool f12 = false;


    bool home     = false;
    bool end      = false;
    bool pageUp   = false;
    bool pageDown = false;
    bool insert   = false;
    bool del      = false;

    bool minus        = false;
    bool equal        = false;
    bool leftBracket  = false;
    bool rightBracket = false;
    bool backslash    = false;
    bool semicolon    = false;
    bool apostrophe   = false;
    bool comma        = false;
    bool period       = false;
    bool slash        = false;

    bool numpad0 = false;
    bool numpad1 = false; 
    bool numpad2 = false;
    bool numpad3 = false;
    bool numpad4 = false; 
    bool numpad5 = false;
    bool numpad6 = false;
    bool numpad7 = false; 
    bool numpad8 = false;
    bool numpad9 = false;
    
    bool numpadAdd      = false;
    bool numpadSubtract = false;
    bool numpadMultiply = false;
    bool numpadDivide   = false;
    bool numpadEnter    = false;
    bool numpadDecimal  = false;

    bool printScreen = false;
    bool scrollLock = false;
    bool pause      = false;
};


struct Input
{
    MouseInput mouse;
    KeyboardInput keyboard;
};