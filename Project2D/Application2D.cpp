#include "Application2D.h"
#include "Texture.h"
#include "Font.h"
#include "Input.h"
#include "Gizmos.h"
#include "glm\ext.hpp"

Application2D::Application2D() {

}

Application2D::~Application2D() {

}

bool Application2D::startup() {

	m_aspectRatio = (getWindowWidth() / getWindowHeight());

	aie::Gizmos::create(255U, 255U, 65535U, 65535U);
	
	if (!m_2dRenderer) {
		m_2dRenderer = new aie::Renderer2D();
	}

	if (!m_font) {
		m_font = new aie::Font("./font/consolas.ttf", 32);
	}

	if (!m_physicsScene) {
		m_physicsScene = new PhysicsScene();
	}

	m_physicsScene->Draw();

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
	if (input->isKeyDown(aie::INPUT_KEY_ESCAPE))
		quit();
}

void Application2D::draw() {

	// wipe the screen to the background colour
	clearScreen();

	// begin drawing sprites
	m_2dRenderer->begin();

	aie::Gizmos::draw2D(glm::ortho<float>(-100, 100, -100 / m_aspectRatio, 100 / m_aspectRatio, -1.0f, 1.0f));

	m_physicsScene->Draw();

	m_2dRenderer->drawText(m_font, "Press ESC to quit", 0, 0);

	// done drawing sprites
	m_2dRenderer->end();
}