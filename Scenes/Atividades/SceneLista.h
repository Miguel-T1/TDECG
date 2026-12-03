#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CPrimitives.h"
#include <array>

class SceneLista : public CSceneBase {
public:
    explicit SceneLista(unsigned int numero);
    ~SceneLista();
    void DrawScene(float deltaTime) override;
    void ProcessSceneInput(GLFWwindow* window, float deltaTime) override;
private:
    unsigned int numero, vao = 0, vbo = 0;
    int vertices = 0;
    float tempo = 0.0f;
    bool completa = false;
    std::array<int, 5> alturas{};
    std::array<std::array<glm::vec3, 10>, 5> cores{};
    CCamera camera;
    CShader shader;
    CTextures texturas;
    CPrimitives cubo, plano;
    void carregarCasa();
    void desenharPrimitiva(CPrimitives& forma, glm::mat4 modelo, int textura, glm::vec3 cor);
    void desenharMalha(int textura);
};
