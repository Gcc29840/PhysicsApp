#pragma once
#include "Circle.h"
class Joint : public Circle {
public:
	Joint(glm::vec2 position, float staticFriction, float dynamicFriction, float mass, float elasticity, glm::vec4 colour);
	~Joint();

	void SetCollisionEnabled(bool enabled);

	bool GetCollisionEnabled() { return m_collisionEnabled; }

protected:
	bool m_collisionEnabled;
};

