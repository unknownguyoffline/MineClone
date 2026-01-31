#pragma once

#include "Renderer/Renderer.hpp"
#include <Core/Window.hpp>

class Game
{
public:
    void Initialize();
    void Terminate();
    void Run();

    void OnEvent(uint32_t eventCode, void* eventData);


    void OnWindowClose();

    void OnStart();
    void OnUpdate();
    void OnEnd();

    Game();
    ~Game();
private:
    Window mWindow;
    Renderer mRenderer;
    EventListener mWindowListener;
    Camera mCamera;

    bool mHideCursor; 
    
    bool mRunning;
};
