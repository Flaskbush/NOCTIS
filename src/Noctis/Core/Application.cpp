#include "Noctis/Core/Application.hpp"

#include "Noctis/Platform/Window.hpp"
#include "Noctis/Renderer/Renderer.hpp"

#include <iostream>

namespace Noctis {

int Application::Run() {
    Window window;

    if (!window.Create(1280, 720, "NOCTIS")) {
        return -1;
    }

    Renderer renderer;

    if (!renderer.Initialize(window.GetNativeWindow())) {
        return -1;
    }

    std::cout << "[NOCTIS] Application started.\n";

    while (!window.ShouldClose()) {
        renderer.BeginFrame();

        window.SwapBuffers();
        window.PollEvents();
    }

    std::cout << "[NOCTIS] Application shutting down.\n";

    return 0;
}

}
