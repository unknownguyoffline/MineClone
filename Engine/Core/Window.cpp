#include "Window.hpp"
#include <assert.h>
#include <print>

bool Window::sGlfwInitialize = false;

void windowCloseCallback(GLFWwindow *window)
{
    WindowUserPointer *userPointer = (WindowUserPointer *)(glfwGetWindowUserPointer(window));
    userPointer->dispatcher.Dispatch(WINDOW_CLOSE, nullptr);
}

void windowResizeCallback(GLFWwindow *window, int width, int height)
{
    WindowUserPointer *userPointer = (WindowUserPointer *)(glfwGetWindowUserPointer(window));
    glm::uvec2 size = { uint32_t(width), uint32_t(height) };
    userPointer->dispatcher.Dispatch(WINDOW_RESIZE, &size);
}

void windowMonitorCallback(GLFWwindow *window) {}

void Window::Create(uint32_t width, uint32_t height, const char *title)
{
    assert(mHandle == nullptr);

    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);

    if (sGlfwInitialize == false)
    {
        glfwInit();
        sGlfwInitialize = true;
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    mHandle = glfwCreateWindow(width, height, title, nullptr, nullptr);

    if (mHandle == nullptr)
    {
        std::println("Failed to create window");
        assert(false);
    }

    glfwSetWindowUserPointer(mHandle, &mUserPointer);
    glfwSetWindowCloseCallback(mHandle, windowCloseCallback);
    glfwSetWindowSizeCallback(mHandle, windowResizeCallback);
}

void Window::Destroy() { glfwDestroyWindow(mHandle); }

void Window::ToggleFullscreen()
{
    if (glfwGetWindowMonitor(mHandle) == nullptr)
        glfwSetWindowMonitor(mHandle, glfwGetPrimaryMonitor(), 0, 0, 1920, 1080, 0);
    else
        glfwSetWindowMonitor(mHandle, nullptr, 0, 0, 800, 600, 0);

    mEventDispatcher.Dispatch(WINDOW_MONITOR_CHANGE, nullptr);
}

glm::uvec2 Window::GetPosition() const
{
    int x, y;
    glfwGetWindowPos(mHandle, &x, &y);

    return { uint32_t(x), uint32_t(y) };
}

glm::uvec2 Window::GetFramebufferSize() const
{
    int width, height;
    glfwGetFramebufferSize(mHandle, &width, &height);

    return { uint32_t(width), uint32_t(height) };
}

void Window::SetSize(const glm::uvec2 &size) { glfwSetWindowSize(mHandle, size.x, size.y); }

void Window::SetPosition(const glm::uvec2 &position) { glfwSetWindowPos(mHandle, position.x, position.y); }

GLFWwindow *Window::GetHandle() { return mHandle; }

glm::uvec2 Window::GetSize() const
{
    int width, height;
    glfwGetWindowSize(mHandle, &width, &height);

    return { uint32_t(width), uint32_t(height) };
}

void PollEvent() { glfwPollEvents(); }

void Window::AddListener(EventListener &listener) { mEventDispatcher.AddListener(listener); }

void Window::ProcessEvents()
{
    double mousex, mousey;
    glfwGetCursorPos(mHandle, &mousex, &mousey);
    mInput.mouse.offset = glm::vec2(mousex, mousey) - mInput.mouse.position;
    mInput.mouse.position = glm::vec2(mousex, mousey);

    mInput.mouse.leftPress = glfwGetMouseButton(mHandle, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    mInput.mouse.rightPress = glfwGetMouseButton(mHandle, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
    mInput.mouse.middlePress = glfwGetMouseButton(mHandle, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS;

    if (glfwGetKey(mHandle, GLFW_KEY_A) == GLFW_PRESS)
    {
        mInput.keyboard.a = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_A) == GLFW_RELEASE)
    {
        mInput.keyboard.a = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_B) == GLFW_PRESS)
    {
        mInput.keyboard.b = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_B) == GLFW_RELEASE)
    {
        mInput.keyboard.b = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_C) == GLFW_PRESS)
    {
        mInput.keyboard.c = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_C) == GLFW_RELEASE)
    {
        mInput.keyboard.c = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_D) == GLFW_PRESS)
    {
        mInput.keyboard.d = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_D) == GLFW_RELEASE)
    {
        mInput.keyboard.d = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_E) == GLFW_PRESS)
    {
        mInput.keyboard.e = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_E) == GLFW_RELEASE)
    {
        mInput.keyboard.e = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F) == GLFW_PRESS)
    {
        mInput.keyboard.f = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F) == GLFW_RELEASE)
    {
        mInput.keyboard.f = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_G) == GLFW_PRESS)
    {
        mInput.keyboard.g = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_G) == GLFW_RELEASE)
    {
        mInput.keyboard.g = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_H) == GLFW_PRESS)
    {
        mInput.keyboard.h = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_H) == GLFW_RELEASE)
    {
        mInput.keyboard.h = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_I) == GLFW_PRESS)
    {
        mInput.keyboard.i = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_I) == GLFW_RELEASE)
    {
        mInput.keyboard.i = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_J) == GLFW_PRESS)
    {
        mInput.keyboard.j = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_J) == GLFW_RELEASE)
    {
        mInput.keyboard.j = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_K) == GLFW_PRESS)
    {
        mInput.keyboard.k = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_K) == GLFW_RELEASE)
    {
        mInput.keyboard.k = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_L) == GLFW_PRESS)
    {
        mInput.keyboard.l = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_L) == GLFW_RELEASE)
    {
        mInput.keyboard.l = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_M) == GLFW_PRESS)
    {
        mInput.keyboard.m = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_M) == GLFW_RELEASE)
    {
        mInput.keyboard.m = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_N) == GLFW_PRESS)
    {
        mInput.keyboard.n = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_N) == GLFW_RELEASE)
    {
        mInput.keyboard.n = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_O) == GLFW_PRESS)
    {
        mInput.keyboard.o = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_O) == GLFW_RELEASE)
    {
        mInput.keyboard.o = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_P) == GLFW_PRESS)
    {
        mInput.keyboard.p = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_P) == GLFW_RELEASE)
    {
        mInput.keyboard.p = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_Q) == GLFW_PRESS)
    {
        mInput.keyboard.q = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_Q) == GLFW_RELEASE)
    {
        mInput.keyboard.q = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_R) == GLFW_PRESS)
    {
        mInput.keyboard.r = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_R) == GLFW_RELEASE)
    {
        mInput.keyboard.r = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_S) == GLFW_PRESS)
    {
        mInput.keyboard.s = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_S) == GLFW_RELEASE)
    {
        mInput.keyboard.s = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_T) == GLFW_PRESS)
    {
        mInput.keyboard.t = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_T) == GLFW_RELEASE)
    {
        mInput.keyboard.t = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_U) == GLFW_PRESS)
    {
        mInput.keyboard.u = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_U) == GLFW_RELEASE)
    {
        mInput.keyboard.u = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_V) == GLFW_PRESS)
    {
        mInput.keyboard.v = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_V) == GLFW_RELEASE)
    {
        mInput.keyboard.v = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_W) == GLFW_PRESS)
    {
        mInput.keyboard.w = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_W) == GLFW_RELEASE)
    {
        mInput.keyboard.w = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_X) == GLFW_PRESS)
    {
        mInput.keyboard.x = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_X) == GLFW_RELEASE)
    {
        mInput.keyboard.x = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_Y) == GLFW_PRESS)
    {
        mInput.keyboard.y = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_Y) == GLFW_RELEASE)
    {
        mInput.keyboard.y = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_Z) == GLFW_PRESS)
    {
        mInput.keyboard.z = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_Z) == GLFW_RELEASE)
    {
        mInput.keyboard.z = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_SPACE) == GLFW_PRESS)
    {
        mInput.keyboard.space = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_SPACE) == GLFW_RELEASE)
    {
        mInput.keyboard.space = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_ENTER) == GLFW_PRESS)
    {
        mInput.keyboard.enter = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_ENTER) == GLFW_RELEASE)
    {
        mInput.keyboard.enter = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        mInput.keyboard.escape = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_ESCAPE) == GLFW_RELEASE)
    {
        mInput.keyboard.escape = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_TAB) == GLFW_PRESS)
    {
        mInput.keyboard.tab = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_TAB) == GLFW_RELEASE)
    {
        mInput.keyboard.tab = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_BACKSPACE) == GLFW_PRESS)
    {
        mInput.keyboard.backspace = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_BACKSPACE) == GLFW_RELEASE)
    {
        mInput.keyboard.backspace = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_CAPS_LOCK) == GLFW_PRESS)
    {
        mInput.keyboard.capsLock = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_CAPS_LOCK) == GLFW_RELEASE)
    {
        mInput.keyboard.capsLock = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
    {
        mInput.keyboard.leftShift = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_LEFT_SHIFT) == GLFW_RELEASE)
    {
        mInput.keyboard.leftShift = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
    {
        mInput.keyboard.leftCtrl = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_LEFT_CONTROL) == GLFW_RELEASE)
    {
        mInput.keyboard.leftCtrl = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_LEFT_ALT) == GLFW_PRESS)
    {
        mInput.keyboard.leftAlt = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_LEFT_ALT) == GLFW_RELEASE)
    {
        mInput.keyboard.leftAlt = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS)
    {
        mInput.keyboard.rightShift = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_RIGHT_SHIFT) == GLFW_RELEASE)
    {
        mInput.keyboard.rightShift = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS)
    {
        mInput.keyboard.rightCtrl = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_RIGHT_CONTROL) == GLFW_RELEASE)
    {
        mInput.keyboard.rightCtrl = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_RIGHT_ALT) == GLFW_PRESS)
    {
        mInput.keyboard.rightAlt = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_RIGHT_ALT) == GLFW_RELEASE)
    {
        mInput.keyboard.rightAlt = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_UP) == GLFW_PRESS)
    {
        mInput.keyboard.up = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_UP) == GLFW_RELEASE)
    {
        mInput.keyboard.up = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        mInput.keyboard.down = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_DOWN) == GLFW_RELEASE)
    {
        mInput.keyboard.down = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_LEFT) == GLFW_PRESS)
    {
        mInput.keyboard.left = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_LEFT) == GLFW_RELEASE)
    {
        mInput.keyboard.left = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_RIGHT) == GLFW_PRESS)
    {
        mInput.keyboard.right = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_RIGHT) == GLFW_RELEASE)
    {
        mInput.keyboard.right = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F1) == GLFW_PRESS)
    {
        mInput.keyboard.f1 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F1) == GLFW_RELEASE)
    {
        mInput.keyboard.f1 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F2) == GLFW_PRESS)
    {
        mInput.keyboard.f2 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F2) == GLFW_RELEASE)
    {
        mInput.keyboard.f2 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F3) == GLFW_PRESS)
    {
        mInput.keyboard.f3 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F3) == GLFW_RELEASE)
    {
        mInput.keyboard.f3 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F4) == GLFW_PRESS)
    {
        mInput.keyboard.f4 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F4) == GLFW_RELEASE)
    {
        mInput.keyboard.f4 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F5) == GLFW_PRESS)
    {
        mInput.keyboard.f5 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F5) == GLFW_RELEASE)
    {
        mInput.keyboard.f5 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F6) == GLFW_PRESS)
    {
        mInput.keyboard.f6 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F6) == GLFW_RELEASE)
    {
        mInput.keyboard.f6 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F7) == GLFW_PRESS)
    {
        mInput.keyboard.f7 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F7) == GLFW_RELEASE)
    {
        mInput.keyboard.f7 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F8) == GLFW_PRESS)
    {
        mInput.keyboard.f8 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F8) == GLFW_RELEASE)
    {
        mInput.keyboard.f8 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F9) == GLFW_PRESS)
    {
        mInput.keyboard.f9 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F9) == GLFW_RELEASE)
    {
        mInput.keyboard.f9 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F10) == GLFW_PRESS)
    {
        mInput.keyboard.f10 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F10) == GLFW_RELEASE)
    {
        mInput.keyboard.f10 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F11) == GLFW_PRESS)
    {
        mInput.keyboard.f11 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F11) == GLFW_RELEASE)
    {
        mInput.keyboard.f11 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F12) == GLFW_PRESS)
    {
        mInput.keyboard.f12 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_F12) == GLFW_RELEASE)
    {
        mInput.keyboard.f12 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_HOME) == GLFW_PRESS)
    {
        mInput.keyboard.home = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_HOME) == GLFW_RELEASE)
    {
        mInput.keyboard.home = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_END) == GLFW_PRESS)
    {
        mInput.keyboard.end = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_END) == GLFW_RELEASE)
    {
        mInput.keyboard.end = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_PAGE_UP) == GLFW_PRESS)
    {
        mInput.keyboard.pageUp = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_PAGE_UP) == GLFW_RELEASE)
    {
        mInput.keyboard.pageUp = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_PAGE_DOWN) == GLFW_PRESS)
    {
        mInput.keyboard.pageDown = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_PAGE_DOWN) == GLFW_RELEASE)
    {
        mInput.keyboard.pageDown = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_INSERT) == GLFW_PRESS)
    {
        mInput.keyboard.insert = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_INSERT) == GLFW_RELEASE)
    {
        mInput.keyboard.insert = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_DELETE) == GLFW_PRESS)
    {
        mInput.keyboard.del = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_DELETE) == GLFW_RELEASE)
    {
        mInput.keyboard.del = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_MINUS) == GLFW_PRESS)
    {
        mInput.keyboard.minus = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_MINUS) == GLFW_RELEASE)
    {
        mInput.keyboard.minus = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_EQUAL) == GLFW_PRESS)
    {
        mInput.keyboard.equal = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_EQUAL) == GLFW_RELEASE)
    {
        mInput.keyboard.equal = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_LEFT_BRACKET) == GLFW_PRESS)
    {
        mInput.keyboard.leftBracket = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_LEFT_BRACKET) == GLFW_RELEASE)
    {
        mInput.keyboard.leftBracket = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_RIGHT_BRACKET) == GLFW_PRESS)
    {
        mInput.keyboard.rightBracket = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_RIGHT_BRACKET) == GLFW_RELEASE)
    {
        mInput.keyboard.rightBracket = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_BACKSLASH) == GLFW_PRESS)
    {
        mInput.keyboard.backslash = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_BACKSLASH) == GLFW_RELEASE)
    {
        mInput.keyboard.backslash = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_SEMICOLON) == GLFW_PRESS)
    {
        mInput.keyboard.semicolon = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_SEMICOLON) == GLFW_RELEASE)
    {
        mInput.keyboard.semicolon = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_APOSTROPHE) == GLFW_PRESS)
    {
        mInput.keyboard.apostrophe = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_APOSTROPHE) == GLFW_RELEASE)
    {
        mInput.keyboard.apostrophe = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_COMMA) == GLFW_PRESS)
    {
        mInput.keyboard.comma = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_COMMA) == GLFW_RELEASE)
    {
        mInput.keyboard.comma = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_PERIOD) == GLFW_PRESS)
    {
        mInput.keyboard.period = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_PERIOD) == GLFW_RELEASE)
    {
        mInput.keyboard.period = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_SLASH) == GLFW_PRESS)
    {
        mInput.keyboard.slash = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_SLASH) == GLFW_RELEASE)
    {
        mInput.keyboard.slash = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_0) == GLFW_PRESS)
    {
        mInput.keyboard.numpad0 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_0) == GLFW_RELEASE)
    {
        mInput.keyboard.numpad0 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_1) == GLFW_PRESS)
    {
        mInput.keyboard.numpad1 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_1) == GLFW_RELEASE)
    {
        mInput.keyboard.numpad1 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_2) == GLFW_PRESS)
    {
        mInput.keyboard.numpad2 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_2) == GLFW_RELEASE)
    {
        mInput.keyboard.numpad2 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_3) == GLFW_PRESS)
    {
        mInput.keyboard.numpad3 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_3) == GLFW_RELEASE)
    {
        mInput.keyboard.numpad3 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_4) == GLFW_PRESS)
    {
        mInput.keyboard.numpad4 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_4) == GLFW_RELEASE)
    {
        mInput.keyboard.numpad4 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_5) == GLFW_PRESS)
    {
        mInput.keyboard.numpad5 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_5) == GLFW_RELEASE)
    {
        mInput.keyboard.numpad5 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_6) == GLFW_PRESS)
    {
        mInput.keyboard.numpad6 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_6) == GLFW_RELEASE)
    {
        mInput.keyboard.numpad6 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_7) == GLFW_PRESS)
    {
        mInput.keyboard.numpad7 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_7) == GLFW_RELEASE)
    {
        mInput.keyboard.numpad7 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_8) == GLFW_PRESS)
    {
        mInput.keyboard.numpad8 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_8) == GLFW_RELEASE)
    {
        mInput.keyboard.numpad8 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_9) == GLFW_PRESS)
    {
        mInput.keyboard.numpad9 = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_9) == GLFW_RELEASE)
    {
        mInput.keyboard.numpad9 = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_ADD) == GLFW_PRESS)
    {
        mInput.keyboard.numpadAdd = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_ADD) == GLFW_RELEASE)
    {
        mInput.keyboard.numpadAdd = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS)
    {
        mInput.keyboard.numpadSubtract = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_SUBTRACT) == GLFW_RELEASE)
    {
        mInput.keyboard.numpadSubtract = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_MULTIPLY) == GLFW_PRESS)
    {
        mInput.keyboard.numpadMultiply = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_MULTIPLY) == GLFW_RELEASE)
    {
        mInput.keyboard.numpadMultiply = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_DIVIDE) == GLFW_PRESS)
    {
        mInput.keyboard.numpadDivide = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_DIVIDE) == GLFW_RELEASE)
    {
        mInput.keyboard.numpadDivide = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_ENTER) == GLFW_PRESS)
    {
        mInput.keyboard.numpadEnter = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_ENTER) == GLFW_RELEASE)
    {
        mInput.keyboard.numpadEnter = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_DECIMAL) == GLFW_PRESS)
    {
        mInput.keyboard.numpadDecimal = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_KP_DECIMAL) == GLFW_RELEASE)
    {
        mInput.keyboard.numpadDecimal = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_PRINT_SCREEN) == GLFW_PRESS)
    {
        mInput.keyboard.printScreen = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_PRINT_SCREEN) == GLFW_RELEASE)
    {
        mInput.keyboard.printScreen = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_SCROLL_LOCK) == GLFW_PRESS)
    {
        mInput.keyboard.scrollLock = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_SCROLL_LOCK) == GLFW_RELEASE)
    {
        mInput.keyboard.scrollLock = false;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_PAUSE) == GLFW_PRESS)
    {
        mInput.keyboard.pause = true;
    }
    if (glfwGetKey(mHandle, GLFW_KEY_PAUSE) == GLFW_RELEASE)
    {
        mInput.keyboard.pause = false;
    }
}