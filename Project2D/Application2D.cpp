
/*
 
	Georgia Connolly 2026
	Custom physics engine with demo simulation.
	Simulates 2d classical mechanics including rigid and soft body collisions.


*/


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




	for (int i = 0; i < 4; i++) {
		m_scenes.push_back(new PhysicsScene());

		Plane* ground = new Plane(glm::vec2(0, 1), -50);
		Plane* roof = new Plane(glm::vec2(0, -1), -50);
		Plane* leftWall = new Plane(glm::vec2(1, 0), -50);
		Plane* rightWall = new Plane(glm::vec2(-1, 0), -50);

		m_scenes.back()->SetTimeStep(0.001f);
		m_scenes.back()->SetGravity(glm::vec2(0, -98.0));
		m_scenes.back()->SetAirResistance(0.3f);

		m_scenes.back()->AddActor(ground);
		m_scenes.back()->AddActor(roof);
		m_scenes.back()->AddActor(leftWall);
		m_scenes.back()->AddActor(rightWall);
	}

	
	m_currentScene = 0;
	m_physicsScene = m_scenes[m_currentScene];

	//first scene----------------------------------------------------------------------------
	
	m_rope = new Rope(8, glm::vec2(-50, 0), 2, glm::vec2(0, 1), 0.3, 0.3, 0.5, 1, 100, 1, { 1, 0, 0, 1 });
	m_rope->SetJointPos(0, { -50, 0 }, true);
	m_rope->SetJointPos(7, { 50, 0 }, true);

	m_scenes[0]->AddActor(m_rope);

	//second scene-------------------------------------------------------------------------------

	m_springCircle = new Circle(glm::vec2(0, -10), {0, 0}, {0, 0}, 3, 0.5, 0.3, 0.3, false, 2, {0, 1, 0, 1});
	m_scenes[1]->AddActor(m_springCircle);

	Circle* staticCircle = new Circle(glm::vec2(0, 10), {0, 0}, {0, 0}, 3, 0.5, 0.3, 0.3, true, 2, {0, 0, 1, 1});
	m_scenes[1]->AddActor(staticCircle);

	Spring* spring = new Spring(staticCircle, m_springCircle, 100, 20, 1, { 1, 1, 1, 1 });

	m_scenes[1]->AddActor(spring);


	//third scene--------------------------------------------------------------------------------

	m_softBodyBox = new Box({ 0, 0 }, { 0, 0 }, { 0, 0 }, 0, glm::vec2(15, 2), 1, 0.5, 0.3, 0.3, true, { 0, 1, 1, 1 });

	m_scenes[2]->AddActor(m_softBodyBox);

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

	m_jellyI = new SoftBody(asciiMapI, 2, { -10, 30 }, 0.6, 0.6, 0.5f, 3.0f, 10000, 5, glm::vec4(0, 1, 1, 1));

	m_scenes[2]->AddActor(m_jellyI);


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

	SoftBody* jellyT = new SoftBody(asciiMapT, 2, { 0, -20 }, 0.6, 0.6, 0.5f, 3.0f, 10000, 5, glm::vec4(1, 0, 1, 1));

	m_scenes[2]->AddActor(jellyT);

	m_boxEngaged = true;

	//fourth scene------------------------------------------------------------------------------

	m_rollingCircle = new Circle({ -10, -20 }, { 0, 0 }, { 0, 0 }, 3, 0.5, 0.3, 0.4, false, 2, { 0, 1, 1, 1 });

	Circle* otherCircle = new Circle({ 10, -20 }, { 0, 0 }, { 0, 0 }, 3, 0.5, 0.3, 0.4, false, 2, { 0.5, 0, 1, 1 });

	m_scenes[3]->AddActor(m_rollingCircle);
	m_scenes[3]->AddActor(otherCircle);

	return true;
}

void Application2D::shutdown() {
	
	if (m_font) {
		delete m_font;
	}

	if (m_2dRenderer) {
		delete m_2dRenderer;
	}

	for (int i = 0; i < m_scenes.size(); i++) {
		if (m_scenes[i]) {
			delete m_scenes[i];
			m_scenes[i] = nullptr;
		}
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
	//navigate between scenes
	if (input->wasKeyReleased(aie::INPUT_KEY_LEFT)) {

		m_currentScene = m_currentScene - 1;

		if (m_currentScene < 0) {
			m_currentScene = m_scenes.size() - 1;
		}

		m_physicsScene = m_scenes[m_currentScene];
	}
	if (input->wasKeyReleased(aie::INPUT_KEY_RIGHT)) {

		m_currentScene = m_currentScene + 1;

		if (m_currentScene >= m_scenes.size()) {
			m_currentScene = 0;
		}

		m_physicsScene = m_scenes[m_currentScene];
	}

	//interact with simulation
	if (input->wasKeyReleased(aie::INPUT_KEY_SPACE)) {
		switch (m_currentScene)
		{
		case 0:
			if (m_ropeAttached) {
				m_rope->SetJointPos(7, { 50, 0 }, false);
				m_ropeAttached = false;
			}
			else {
				m_rope->SetJointPos(7, { 50, 0 }, true);
				m_ropeAttached = true;
			}
			break;
		case 1:
			m_springCircle->ApplyImpulse({ 0, 100 }, { 0, -1 * m_springCircle->GetRadius() });
			break;
		case 2:
			if (m_boxEngaged) {
				m_softBodyBox->SetPosition({ -35, 0 });
				m_boxEngaged = false;
			}
			else {
				m_jellyI->SetPosition({ -10, 30 });
				m_softBodyBox->SetPosition({ 0, 0 });
				m_boxEngaged = true;
			}
			break;
		case 3:
			m_rollingCircle->ApplyImpulse({ 100, 0 }, {-1 * m_rollingCircle->GetRadius(), 0});
			break;
		default:
			break;
		}
	}
	
}

void Application2D::draw() {

	// wipe the screen to the background colour
	clearScreen();

	// begin drawing sprites
	m_2dRenderer->begin();

	m_physicsScene->Draw();

	aie::Gizmos::draw2D(glm::ortho<float>(-100, 100, -100 / m_aspectRatio, 100 / m_aspectRatio, -1.0f, 1.0f));

	m_2dRenderer->drawText(m_font, "Use Arrow Keys", 0, 400);
	m_2dRenderer->drawText(m_font, "to change scene", 0, 360);
	m_2dRenderer->drawText(m_font, "Press SPACE to", 0, 600);
	m_2dRenderer->drawText(m_font, "interact", 0, 560);
	m_2dRenderer->drawText(m_font, "Press ESC to quit", 0, 200);



	// done drawing sprites
	m_2dRenderer->end();
}

//converts screen pos to world pos
glm::vec2 Application2D::ScreenToWorld(glm::vec2 screenPos) {

	glm::vec2 worldPos = screenPos;

	worldPos.x -= getWindowWidth() / 2;
	worldPos.y -= getWindowHeight() / 2;

	worldPos.x = worldPos.x * 2.f * extents / getWindowWidth();
	worldPos.y = worldPos.y * 2.f * extents / (aspectRatio * getWindowHeight());

	return worldPos;
}

//this is a comparison between euler, semi implicit euler and runge-kutta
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
