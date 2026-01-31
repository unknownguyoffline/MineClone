#pragma once
#include "Core/Input.hpp"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <Core/Events.hpp>

struct WindowUserPointer
{
    EventDispatcher& dispatcher;

    WindowUserPointer(EventDispatcher& dispatch) : dispatcher(dispatch) {}
};

enum WindowEvent
{
    WINDOW_CLOSE,
    WINDOW_RESIZE,
    WINDOW_MONITOR_CHANGE
};

class Window
{
    public:
        Window(): mHandle(nullptr), mUserPointer(mEventDispatcher) {}
        void Create(uint32_t width, uint32_t height, const char* title);
        void Destroy();
        void ToggleFullscreen();
        
        glm::uvec2 GetSize() const;
        glm::uvec2 GetPosition() const;
        glm::uvec2 GetFramebufferSize() const;

        void SetSize(const glm::uvec2& size);
        void SetPosition(const glm::uvec2& position);

        GLFWwindow* GetHandle();


        void AddListener(EventListener& listener);
        
        const Input& GetInput() { return mInput; }

        void ProcessEvents();

        private:
        GLFWwindow* mHandle;
        EventDispatcher mEventDispatcher;
        WindowUserPointer mUserPointer;
        Input mInput;

        static bool sGlfwInitialize;
};

void PollEvent();