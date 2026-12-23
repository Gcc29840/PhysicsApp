#pragma once

#include "Application.h"
#include "Renderer2D.h"
#include "PhysicsScene.h"
#include "Rope.h"
#include "Box.h"
#include "Circle.h"
#include "SoftBody.h"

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

	glm::vec2 ScreenToWorld(glm::vec2 screenPos);

	void SetUpDemo(glm::vec2 startPos, float incline, float speed, float gravity);

protected:

	aie::Renderer2D* m_2dRenderer;
	aie::Font* m_font;

	PhysicsScene* m_physicsScene;

	float m_aspectRatio;

	const float extents = 100;
	const float aspectRatio = 16.f / 9.f;

	std::vector<PhysicsScene*> m_scenes;

	int m_currentScene;


	Rope* m_rope;
	Circle* m_springCircle;
	Box* m_softBodyBox;
	SoftBody* m_jellyI;
	Circle* m_rollingCircle;

	bool m_boxEngaged;
	bool m_ropeAttached;
};