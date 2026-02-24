#define M_PI 3.14159265359
#include "Application2D.h"
#include "Texture.h"
#include "Font.h"
#include "Input.h"
#include "Gizmos.h"
#include "Circle.h"
#include "Plane.h"
#include "Box.h"
#include "Rope.h"
#include "SoftBody.h"
#include "glm\ext.hpp"
#include <iostream>

Application2D::Application2D() {
	m_physicsScene = nullptr;
	m_2dRenderer = nullptr;
	m_font = nullptr;
}

Application2D::~Application2D() {
}

bool Application2D::startup() {

	m_aspectRatio = 16/9.f;

	aie::Gizmos::create(255U, 255U, 65535U, 65535U);
	
	if (m_2dRenderer == nullptr) {
		m_2dRenderer = new aie::Renderer2D();
	}

	if (m_font == nullptr) {
		m_font = new aie::Font("./font/consolas.ttf", 32);
	}

	if (m_physicsScene == nullptr) {
		m_physicsScene = new PhysicsScene();
	}
	
	m_physicsScene->SetTimeStep(0.001f);
	m_physicsScene->SetGravity(glm::vec2(0, -98.0));
	m_physicsScene->SetAirResistance(0.3f);
	
	Plane* ground = new Plane(glm::vec2(0, 1), -50);
	m_physicsScene->AddActor(ground);


	Plane* roof = new Plane(glm::vec2(0, -1), -50);
	m_physicsScene->AddActor(roof);


	Plane* leftWall = new Plane(glm::vec2(1, 0), -50);
	m_physicsScene->AddActor(leftWall);


	Plane* rightWall = new Plane(glm::vec2(-1, 0), -50);
	m_physicsScene->AddActor(rightWall);


	//Rope* rope = new Rope(5, glm::vec2(0, 0), 2, glm::vec2(1, 0), 0.6, 0.3, 0.5f, 3.0f, 1000, 0, glm::vec4(0, 1, 1, 1));
	//m_physicsScene->AddActor(rope);

	//rope->SetJointPos(0, { 0,0 }, true);

	std::vector<std::string> asciiMapI = {
		"111111111",
		"111111111",
		"111111111",
		"000111000",
		"000111000",
		"000111000",
		"111111111",
		"111111111",
		"111111111"
	};

	SoftBody* jellyI = new SoftBody(asciiMapI, 2, { 0,0 }, 0.6, 0.3, 0.5f, 3.0f, 10000, 5, glm::vec4(0, 1, 1, 1));

	m_physicsScene->AddActor(jellyI);


	std::vector<std::string> asciiMapT = {
		"111111111",
		"111111111",
		"111111111",
		"000111000",
		"000111000",
		"000111000",
		"000111000",
		"000111000",
		"000111000"
	};

	SoftBody* jellyT = new SoftBody(asciiMapT, 2, { 0, -20 }, 0.6, 0.3, 0.5f, 3.0f, 10000, 5, glm::vec4(1, 0, 1, 1));

	m_physicsScene->AddActor(jellyT);


	//Box* box1 = new Box(glm::vec2(20, -20), glm::vec2(-20, 0), glm::vec2(0, 0), -10.f, glm::vec2(2, 3), 3.0f, glm::vec4(1, /0, /1, 1));
	//
	//m_physicsScene->AddActor(box1);

	/*Box* box2 = new Box(glm::vec2(-40, 20), glm::vec2(-20, 0), glm::vec2(0, 0), -10.f, glm::vec2(4, 5), 3.0f, 0.4, 0.8, 0.5, false, glm::vec4(1, 0, 1, 1));

	m_physicsScene->AddActor(box2);*/

	/*SetUpDemo(glm::vec2(-20, 0), 20, 20, -9.8);*/


	return true;
}

void Application2D::shutdown() {
	
	if (m_font) {
		delete m_font;
	}

	if (m_2dRenderer) {
		delete m_2dRenderer;
	}

	if (m_physicsScene) {
		delete m_physicsScene;
	}
}

void Application2D::update(float deltaTime) {

	// input example
	aie::Input* input = aie::Input::getInstance();

	aie::Gizmos::clear();

	m_physicsScene->Update(deltaTime);

	// exit the application
	if (input->isKeyDown(aie::INPUT_KEY_ESCAPE)) {
		quit();
	}

	if (input->isMouseButtonDown(0)) {
		int xScreen;
		int yScreen;

		input->getMouseXY(&xScreen, &yScreen);

		glm::vec2 worldPos = ScreenToWorld(glm::vec2(xScreen, yScreen));

		aie::Gizmos::add2DCircle(worldPos, 1, 24, { 0, 0, 1, 1 });
	}
	
}

void Application2D::draw() {

	// wipe the screen to the background colour
	clearScreen();

	// begin drawing sprites
	m_2dRenderer->begin();

	m_physicsScene->Draw();

	aie::Gizmos::draw2D(glm::ortho<float>(-100, 100, -100 / m_aspectRatio, 100 / m_aspectRatio, -1.0f, 1.0f));

	m_2dRenderer->drawText(m_font, "Press ESC to quit", 0, 0);

	// done drawing sprites
	m_2dRenderer->end();
}

glm::vec2 Application2D::ScreenToWorld(glm::vec2 screenPos) {

	glm::vec2 worldPos = screenPos;

	worldPos.x -= getWindowWidth() / 2;
	worldPos.y -= getWindowHeight() / 2;

	worldPos.x = worldPos.x * 2.f * extents / getWindowWidth();
	worldPos.y = worldPos.y * 2.f * extents / (aspectRatio * getWindowHeight());

	return worldPos;
}

void Application2D::SetUpDemo(glm::vec2 startPos, float incline, float speed, float gravity) {

	float t = 0;
	float tStep = 0.5f;
	float radius = 1.f;
	int segments = 20;
	glm::vec4 colour = glm::vec4(1, 0, 0, 1);


	float eulerX = startPos.x;
	float eulerY = startPos.y;
	float eulerVelocityX = cosf(incline * (M_PI / 180.f)) * speed;
	float eulerVelocityY = sinf(incline * (M_PI / 180.f)) * speed;

	float SIeulerX = startPos.x;
	float SIeulerY = startPos.y;
	float SIeulerVelocityX = eulerVelocityX;
	float SIeulerVelocityY = eulerVelocityY;

	float RKX = startPos.x;
	float RKY = startPos.y;
	float RKVelocityX = cosf(incline * (M_PI / 180.f)) * speed;
	float RKVelocityY = sinf(incline * (M_PI / 180.f)) * speed;
	float RKDeltaV = 0;


	//green
	glm::vec4 eulerColour = glm::vec4(0, 1, 0, 1);

	//blue
	glm::vec4 SIeulerColour = glm::vec4(0, 0, 1, 1);

	//purple
	glm::vec4 RKColour = glm::vec4(1, 0, 1, 1);


	while (t <= 5) {
		 
		t += tStep;
		//accurate physics

		float xVelocity = cosf(incline * (M_PI / 180.f)) * speed;

		float initialYVelocity = sinf(incline * (M_PI / 180.f)) * speed;

		float x = startPos.x + xVelocity * t;

		float currentYVelocity = initialYVelocity + (gravity * t);

		float y = startPos.y + initialYVelocity * t + (t / 2 * (currentYVelocity - initialYVelocity));

		aie::Gizmos::add2DCircle(glm::vec2(x, y), radius, segments, colour);



		//Euler integration
		
		eulerX = eulerX + eulerVelocityX * tStep;
		
		eulerY = eulerY + eulerVelocityY * tStep;
		eulerVelocityY = eulerVelocityY + gravity * tStep;

		aie::Gizmos::add2DCircle(glm::vec2(eulerX, eulerY), radius, segments, eulerColour);

		//semi implicit Euler

		SIeulerVelocityY = SIeulerVelocityY + gravity * tStep;
		 
		SIeulerX = SIeulerX + SIeulerVelocityX * tStep;
		SIeulerY = SIeulerY + SIeulerVelocityY * tStep;

		aie::Gizmos::add2DCircle(glm::vec2(SIeulerX, SIeulerY), radius, segments, SIeulerColour);

		//Runge-Kutta order 4

		float a = RKVelocityY;

		float b = RKVelocityY + (gravity * (tStep / 2));
		
		float c = RKVelocityY + (gravity * (tStep / 2));
		
		float d = RKVelocityY + (gravity * tStep);

		RKY = RKY + (tStep / 6) * (a + (2 * b) + (2 * c) + d);
		RKX = RKX + RKVelocityX * tStep;

		RKVelocityY = RKVelocityY + (gravity * tStep);

		aie::Gizmos::add2DCircle(glm::vec2(RKX, RKY), radius, segments, RKColour);

	}
}
