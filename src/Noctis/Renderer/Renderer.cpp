
#include "Noctis/Renderer/Renderer.hpp"

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <iostream>

static void APIENTRY OpenGLDebugCallback(
    GLenum source,
    GLenum type,
    GLuint id,
    GLenum severity,
    GLsizei length,
    const GLchar* message,
    const void* userParam
) {
    if (severity == GL_DEBUG_SEVERITY_NOTIFICATION) {
        return;
    }

    std::cerr << "[OPENGL] " << message << '\n';
}

namespace Noctis {

bool Renderer::Initialize(GLFWwindow* window) {
    if (!window) {
        std::cerr << "[NOCTIS] Renderer received an invalid window.\n";
        return false;
    }

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        std::cerr << "[NOCTIS] Failed to initialize GLAD.\n";
        return false;
    }

    std::cout << "[NOCTIS] OpenGL version: "
              << glGetString(GL_VERSION) << '\n';

    std::cout << "[NOCTIS] GPU renderer: "
              << glGetString(GL_RENDERER) << '\n';

    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

    glDebugMessageCallback(
        OpenGLDebugCallback,
        nullptr
    );

    glEnable(GL_DEPTH_TEST);

    int width = 0;
    int height = 0;

    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    glClearColor(0.025f, 0.025f, 0.04f, 1.0f);

    return true;
}

void Renderer::BeginFrame() const {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
}
