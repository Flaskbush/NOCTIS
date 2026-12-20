#pragma once

struct GLFWwindow;

namespace Noctis {

class Renderer {
public:
    bool Initialize(GLFWwindow* window);

    void BeginFrame() const;
};

}
