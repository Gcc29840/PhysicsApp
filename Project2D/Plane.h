#pragma once
#include "StaticBody.h"
#include "glm\vec2.hpp"
#include "glm/vec4.hpp"


class Plane : public StaticBody {
public:
	Plane(glm::vec2 normal, float distance);
	~Plane();

	virtual void FixedUpdate(float timeStep) override;
	virtual void Draw() override;
	virtual void ResetPosition() override;

	virtual glm::vec2 GetNormal(glm::vec2 otherVelocity) override { return m_normal; }
	float GetDistance() { return m_distanceToOrigin; }
	
	virtual float GetNormalForce(float mass, float gravity) override;


protected:
	glm::vec2 m_normal;
	float m_distanceToOrigin;
	glm::vec4 m_colour;
};

