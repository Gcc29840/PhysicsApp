#pragma once

#include "Application.h"
#include "Renderer2D.h"
#include "PhysicsScene.h"

class Circle;

class Application2D : public aie::Application {
public:

	Application2D();
	virtual ~Application2D();

	virtual bool startup();
	virtual void shutdown();

	virtual void update(float deltaTime);
	virtual void draw();

	void SetAspectRatio(float aspectRatio) { m_aspectRatio = aspectRatio; }

	void SetUpDemo(glm::vec2 startPos, float incline, float speed, float gravity);

protected:

	aie::Renderer2D* m_2dRenderer;
	aie::Font* m_font;

	PhysicsScene* m_physicsScene;

	float m_aspectRatio;

	Circle* m_firstBall;
	Circle* m_secondBall;


};