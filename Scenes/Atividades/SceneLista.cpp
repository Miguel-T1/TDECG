#include "SceneLista.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>
#include <stdexcept>

namespace {
struct Vertice { float x,y,z,nx,ny,nz,u,v; };
void quad(std::vector<Vertice>& out, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d, float u0, float v0, float u1, float v1) {
    auto add = [&](glm::vec3 p, float u, float v) { out.push_back({p.x,p.y,p.z,0,1,0,u,v}); };
    add(a,u0,v0); add(b,u1,v0); add(c,u1,v1);
    add(a,u0,v0); add(c,u1,v1); add(d,u0,v1);
}
}

SceneLista::SceneLista(unsigned int n) : numero(n), camera(n == 2 ? glm::vec3(0,6,19) : glm::vec3(24,14,38), glm::vec3(0,1,0), n == 2 ? -90.0f : -122.3f, n == 2 ? 0.0f : -12.0f) {
    camera.MovementSpeed = SPEED;
    shader.LoadShader("Lista", "Scenes/Atividades/lista.vert", "Scenes/Atividades/lista.frag");
    cubo.generateCube(1.0f); cubo.setupBuffers();
    plano.generatePlane(70.0f,70.0f); plano.setupBuffers();
    texturas.LoadTextureMipMap(0,"Scenes/Atividades/grama.bmp");
    texturas.LoadTextureMipMap(1,"Scenes/Atividades/CRATE.BMP");
    texturas.LoadTextureMipMap(2,"Scenes/Atividades/CasaAtlas.jpg");
    texturas.LoadTextureMipMap(3,"Scenes/Atividades/CasaTex.jpg", true);
    if (numero == 3 || numero == 4) carregarCasa();
}

SceneLista::~SceneLista() {
    if (vbo) glDeleteBuffers(1,&vbo);
    if (vao) glDeleteVertexArrays(1,&vao);
}

void SceneLista::carregarCasa() {
    std::vector<Vertice> data;
    if (numero == 4) {
        std::ifstream arq("Scenes/Atividades/Casa.txt");
        if (!arq) throw std::runtime_error("Nao foi possivel abrir Casa.txt");
        std::string conteudo((std::istreambuf_iterator<char>(arq)), std::istreambuf_iterator<char>());
        std::replace(conteudo.begin(),conteudo.end(),',',' ');
        std::istringstream entrada(conteudo);
        float x,y,z,u,v;
        while (entrada >> x) {
            if (!(entrada >> y >> z >> u >> v)) throw std::runtime_error("Casa.txt incompleto");
            data.push_back({x,y,z,0,1,0,u,v});
        }
        if (data.empty() || data.size()%3 != 0) throw std::runtime_error("Casa.txt nao contem triangulos validos");
    } else {
        // Atlas: o quadrante inferior esquerdo tem madeira; o superior direito, telhas.
        quad(data,{-7,0,3},{7,0,3},{7,5,3},{-7,5,3},0.01f,0.01f,0.48f,0.48f);
        quad(data,{7,0,-3},{-7,0,-3},{-7,5,-3},{7,5,-3},0.01f,0.01f,0.48f,0.48f);
        quad(data,{-7,0,-3},{-7,0,3},{-7,5,3},{-7,5,-3},0.01f,0.01f,0.48f,0.48f);
        quad(data,{7,0,3},{7,0,-3},{7,5,-3},{7,5,3},0.01f,0.01f,0.48f,0.48f);
        quad(data,{-7.4f,5,3.5f},{7.4f,5,3.5f},{7.4f,7,0},{-7.4f,7,0},0.51f,0.51f,0.99f,0.99f);
        quad(data,{7.4f,5,-3.5f},{-7.4f,5,-3.5f},{-7.4f,7,0},{7.4f,7,0},0.51f,0.51f,0.99f,0.99f);
        // Porta e janela são regiões específicas do atlas, ligeiramente à frente da parede.
        quad(data,{1,0,3.01f},{2.6f,0,3.01f},{2.6f,2.9f,3.01f},{1,2.9f,3.01f},0.19f,0.50f,0.34f,0.79f);
        quad(data,{-4.4f,2,3.02f},{-2.2f,2,3.02f},{-2.2f,4,3.02f},{-4.4f,4,3.02f},0.66f,0.17f,0.86f,0.38f);
    }
    vertices = static_cast<int>(data.size());
    glGenVertexArrays(1,&vao); glGenBuffers(1,&vbo);
    glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,data.size()*sizeof(Vertice),data.data(),GL_STATIC_DRAW);
    glEnableVertexAttribArray(0); glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vertice),(void*)0);
    glEnableVertexAttribArray(1); glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(Vertice),(void*)(3*sizeof(float)));
    glEnableVertexAttribArray(2); glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(Vertice),(void*)(6*sizeof(float)));
    glBindVertexArray(0);
}

void SceneLista::desenharPrimitiva(CPrimitives& forma, glm::mat4 modelo, int textura, glm::vec3 cor) {
    shader.SetMat4("model",modelo); shader.SetVec3("color",cor);
    shader.SetInt("textured",textura >= 0 ? 1 : 0);
    shader.SetFloat("uvScale", &forma == &plano ? 20.0f : 1.0f);
    if (textura >= 0) texturas.ApplyTexture(textura);
    forma.render();
}
void SceneLista::desenharMalha(int textura) {
    shader.SetMat4("model",glm::mat4(1.0f)); shader.SetVec3("color",glm::vec3(1));
    shader.SetInt("textured",1); shader.SetFloat("uvScale",1.0f); texturas.ApplyTexture(textura);
    glBindVertexArray(vao); glDrawArrays(GL_TRIANGLES,0,vertices); glBindVertexArray(0);
}
void SceneLista::DrawScene(float dt) {
    if (numero == 2) {
        tempo += dt;
        static std::mt19937 gerador(std::random_device{}());
        while (tempo >= 1.0f) {
            tempo -= 1.0f;
            if (completa) { alturas.fill(0); completa=false; }
            std::vector<int> livres;
            for(int i=0;i<5;++i) if(alturas[i]<10) livres.push_back(i);
            int p=livres[std::uniform_int_distribution<int>(0,static_cast<int>(livres.size())-1)(gerador)];
            std::uniform_real_distribution<float> cor(0.15f,1.0f);
            cores[p][alturas[p]++] = glm::vec3(cor(gerador),cor(gerador),cor(gerador));
            completa=std::all_of(alturas.begin(),alturas.end(),[](int h){ return h==10; });
        }
    }
    glClearColor(0.02f,0.025f,0.04f,1); glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    shader.Use("Lista"); shader.SetMat4("projection",glm::perspective(glm::radians(camera.Zoom),ASPECT_RATIO,Z_NEAR,Z_FAR));
    shader.SetMat4("view",camera.GetViewMatrix()); shader.SetInt("image",0);
    if (numero == 2) {
        for(int p=0;p<5;++p) for(int h=0;h<alturas[p];++h) {
            auto m=glm::translate(glm::mat4(1),glm::vec3((p-2)*2.0f,h+0.5f,0));
            desenharPrimitiva(cubo,m,-1,cores[p][h]);
        }
    } else {
        desenharPrimitiva(plano,glm::mat4(1),0,glm::vec3(1));
        desenharMalha(numero==3 ? 2 : 3);
        if(numero==3) for(int i=0;i<3;++i) {
            glm::vec3 dimensoes = i==0 ? glm::vec3(3,5,3) : glm::vec3(2,2,2);
            glm::vec3 pos = i==0 ? glm::vec3(12,2.5f,0) : glm::vec3(9.5f,1.0f+(i-1)*2.0f,1);
            auto m=glm::scale(glm::translate(glm::mat4(1),pos),dimensoes);
            desenharPrimitiva(cubo,m,1,glm::vec3(1));
        }
    }
}
void SceneLista::ProcessSceneInput(GLFWwindow*, float dt) {
    InputManager& input=InputManager::GetInstance();
    if(input.IsKeyPressed(GLFW_KEY_W)) camera.ProcessKeyboard(FORWARD,dt);
    if(input.IsKeyPressed(GLFW_KEY_S)) camera.ProcessKeyboard(BACKWARD,dt);
    if(input.IsKeyPressed(GLFW_KEY_A)) camera.ProcessKeyboard(LEFT,dt);
    if(input.IsKeyPressed(GLFW_KEY_D)) camera.ProcessKeyboard(RIGHT,dt);
    if(input.IsKeyPressed(GLFW_KEY_E)) camera.ProcessKeyboard(UP,dt);
    if(input.IsKeyPressed(GLFW_KEY_Q)) camera.ProcessKeyboard(DOWN,dt);
    glm::vec2 delta=input.GetMouseDelta();
    if(delta.x!=0 || delta.y!=0) camera.ProcessMouseMovement(delta.x,delta.y);
    float scroll=input.GetScrollOffset(); if(scroll!=0) camera.ProcessMouseScroll(scroll);
}
