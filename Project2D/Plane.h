#pragma once
#include "PhysicsObject.h"
#include "glm\vec2.hpp"
#include "glm/vec4.hpp"


class Plane : public PhysicsObject {
public:
	Plane(glm::vec2 normal, float distance);
	~Plane();

	virtual void FixedUpdate(float timeStep) override;
	virtual void Draw() override;
	virtual void ResetPosition() override;

	glm::vec2 GetNormal() { return m_normal; }
	float GetDistance() { return m_distanceToOrigin; }
	

protected:
	glm::vec2 m_normal;
	float m_distanceToOrigin;
	glm::vec4 m_colour;
};

