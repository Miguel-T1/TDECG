#include "Scene1.h"


Scene1::Scene1()
{
	// Cria a câmera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(0.0f, 3.0f, 10.0f));
	pCamera->MovementSpeed = 100.0f;

	// Cria o Timer
	pTimer = NULL;
	pTimer = new CTimer();
	pTimer->Init();

	// Cria gerenciador de impressão de texto na tela
	pText = NULL;
	pText = new CText();
	pText->InitTextManager();

	// Cria os shaders
	pShader = NULL;
	pShader = new CShader();
	pShader->LoadShader("Grid", "Scenes/Common/grid.vert", "Scenes/Common/grid.frag");
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
	pShader->LoadShader("Primitives", "Scenes/Scene1/Primitives.vert", "Scenes/Scene1/Primitives.frag");



	// Cria o gerenciador de grid e axis
	pGridAxis = NULL;
	pGridAxis = new CGridAxis(50.0f);

	// Cria o gerenciador de texturas
	pTextures = NULL;
	//pTextures = new CTextures();
	

	// Cria as primitivas
	cube.generateCube(1.0f);
	cube.setupBuffers();

	sphere.generateSphere(1.0f);
	sphere.setupBuffers();

	cylinder.generateCylinder(0.5f, 3.0f);
	cylinder.setupBuffers();

	cone.generateCone(2.0f, 2.0f);
	cone.setupBuffers();

	plane.generatePlane(30.0f, 30.0f);
	plane.setupBuffers();
}

Scene1::~Scene1()
{
	cube.cleanup();
	sphere.cleanup();
	cylinder.cleanup();
	cone.cleanup();
	plane.cleanup();

	if (pCamera)
	{
		delete pCamera;
		pCamera = NULL;
	}

	if (pShader)
	{
		delete pShader;
		pShader = NULL;
	}

	if (pGridAxis)
	{
		delete pGridAxis;
		pGridAxis = NULL;
	}

	if (pTextures)
	{
		delete pTextures;
		pTextures = NULL;
	}

	if (pTimer)
	{
		delete pTimer;
		pTimer = NULL;
	}

	if (pText)
	{
		delete pText;
		pText = NULL;
	}


}

void Scene1::DrawScene(float deltaTime)
{
	// Update timer (must be called at start of frame)
	pTimer->Update();

	// Clear the color and depth buffers
	glClearColor(0.015f, 0.025f, 0.08f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Create transformations 
	// Note: In a real application, you would typically calculate the projection and view matrices 
	// once per frame and pass them to your shaders
	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Draw the 3D grid
	pShader->Use("Grid");
	pShader->SetMat4("uProj", projection);
	pShader->SetMat4("uView", view);
	pShader->SetFloat("uGridSpacing", 1.0f);
	pShader->SetFloat("uFadeStart", 18.f);
	pShader->SetFloat("uFadeEnd", 100.f);
	pShader->SetVec3("uCamPos", pCamera->Position);
	pGridAxis->DrawGrid();
	// Draw the 3D axis
	pShader->Use("Axis");
	pShader->SetMat4("uProj", projection);
	pShader->SetMat4("uView", view);
	pGridAxis->DrawAxis();

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (INÍCIO)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	// Configura o shader usado por todas as primitivas da cena.
	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);

	// Solo coberto de neve.
	model = glm::mat4(1.0);
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.90f, 0.94f, 1.0f, 1.0f));
	plane.render();

	// Pinheiros: cada chamada usa a função parametrizada solicitada no exercício.
	DrawTree(glm::vec3(-6.0f, 0.0f, -5.0f), glm::vec3(1.25f));
	DrawTree(glm::vec3(5.0f, 0.0f, -6.0f), glm::vec3(1.45f));
	DrawTree(glm::vec3(-7.5f, 0.0f, 2.0f), glm::vec3(1.0f));
	DrawTree(glm::vec3(7.0f, 0.0f, 3.0f), glm::vec3(0.9f));

	// Movimento contínuo do boneco de neve entre -45 e +45 graus.
	const float swayAngle = 45.0f * std::sin(pTimer->GetTime() * 0.002f);
	DrawSnowman(swayAngle);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (FIM)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Draw text on the screen (disable depth test and use orthographic projection)
	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));

	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);

	pText->RenderText(std::format("CamPosition\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 100.0f, 0.3f);
	pText->RenderText(std::format("CamFoward\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Front.x, pCamera->Front.y, pCamera->Front.z), 5.0f, 80.0f, 0.3f);

	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Scene1::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
	InputManager& input = InputManager::GetInstance();

	// Camera movement
	if (input.IsKeyPressed(GLFW_KEY_W))
		pCamera->ProcessKeyboard(FORWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_S))
		pCamera->ProcessKeyboard(BACKWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_A))
		pCamera->ProcessKeyboard(LEFT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_D))
		pCamera->ProcessKeyboard(RIGHT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_E))
		pCamera->ProcessKeyboard(UP, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_Q))
		pCamera->ProcessKeyboard(DOWN, deltaTime);

	// Increase/decrease movement speed
	if (input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT))
		pCamera->MovementSpeed = SPEED_MULTIPLIER;
	else
		pCamera->MovementSpeed = SPEED;

	// Process mouse movement
	glm::vec2 mouseDelta = input.GetMouseDelta();
	if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)
	{
		pCamera->ProcessMouseMovement(mouseDelta.x, mouseDelta.y);
	}

	// Process scroll
	float scrollOffset = input.GetScrollOffset();
	if (scrollOffset != 0.0f)
	{
		pCamera->ProcessMouseScroll(scrollOffset);
	}
}
void Scene1::DrawTree(glm::vec3 pos, glm::vec3 size)
{
	// O modelo base deixa a árvore ancorada no solo, independente da posição e escala.
	const glm::mat4 treeModel = glm::scale(glm::translate(glm::mat4(1.0f), pos), size);

	glm::mat4 model = glm::translate(treeModel, glm::vec3(0.0f, 1.5f, 0.0f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.40f, 0.20f, 0.06f, 1.0f));
	cylinder.render();

	// Três cones sobrepostos deixam a copa com a aparência de um pinheiro.
	model = glm::scale(glm::translate(treeModel, glm::vec3(0.0f, 2.4f, 0.0f)), glm::vec3(1.0f, 0.9f, 1.0f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.02f, 0.30f, 0.08f, 1.0f));
	cone.render();

	model = glm::scale(glm::translate(treeModel, glm::vec3(0.0f, 3.5f, 0.0f)), glm::vec3(0.78f, 0.78f, 0.78f));
	pShader->SetMat4("model", model);
	cone.render();

	model = glm::scale(glm::translate(treeModel, glm::vec3(0.0f, 4.4f, 0.0f)), glm::vec3(0.58f, 0.66f, 0.58f));
	pShader->SetMat4("model", model);
	cone.render();
}

void Scene1::DrawSnowman(float swayAngle)
{
	// A rotação é aplicada à raiz, no contato com o chão, para o boneco balançar inteiro.
	const glm::mat4 snowmanModel = glm::rotate(glm::mat4(1.0f), glm::radians(swayAngle), glm::vec3(0.0f, 0.0f, 1.0f));

	auto drawSphere = [&](const glm::vec3& position, const glm::vec3& scale, const glm::vec4& color)
	{
		glm::mat4 model = glm::scale(glm::translate(snowmanModel, position), scale);
		pShader->SetMat4("model", model);
		pShader->SetVec4("Color", color);
		sphere.render();
	};

	auto drawCube = [&](const glm::vec3& position, const glm::vec3& scale, const glm::vec4& color)
	{
		glm::mat4 model = glm::scale(glm::translate(snowmanModel, position), scale);
		pShader->SetMat4("model", model);
		pShader->SetVec4("Color", color);
		cube.render();
	};

	const glm::vec4 snow(0.96f, 0.98f, 1.0f, 1.0f);
	const glm::vec4 coal(0.05f, 0.05f, 0.07f, 1.0f);

	// Corpo: três esferas brancas.
	drawSphere(glm::vec3(0.0f, 1.15f, 0.0f), glm::vec3(1.15f), snow);
	drawSphere(glm::vec3(0.0f, 2.85f, 0.0f), glm::vec3(0.85f), snow);
	drawSphere(glm::vec3(0.0f, 4.15f, 0.0f), glm::vec3(0.65f), snow);

	// Olhos e botões voltados para a câmera, no lado positivo de Z.
	drawSphere(glm::vec3(-0.23f, 4.32f, 0.59f), glm::vec3(0.09f), coal);
	drawSphere(glm::vec3(0.23f, 4.32f, 0.59f), glm::vec3(0.09f), coal);
	drawSphere(glm::vec3(0.0f, 3.05f, 0.80f), glm::vec3(0.11f), coal);
	drawSphere(glm::vec3(0.0f, 2.62f, 0.82f), glm::vec3(0.11f), coal);

	// Nariz de cenoura, chapéu de copa e aba, todos feitos com primitivas básicas.
	glm::mat4 model = glm::scale(
		glm::rotate(glm::translate(snowmanModel, glm::vec3(0.0f, 4.10f, 0.70f)), glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)),
		glm::vec3(0.16f, 0.35f, 0.16f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(1.0f, 0.35f, 0.02f, 1.0f));
	cone.render();

	model = glm::scale(glm::translate(snowmanModel, glm::vec3(0.0f, 4.92f, 0.0f)), glm::vec3(0.55f, 0.22f, 0.55f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.10f, 0.18f, 0.72f, 1.0f));
	cylinder.render();

	drawCube(glm::vec3(0.0f, 4.70f, 0.0f), glm::vec3(1.45f, 0.16f, 1.45f), glm::vec4(0.08f, 0.13f, 0.56f, 1.0f));
}
