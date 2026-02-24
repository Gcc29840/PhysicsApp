#pragma once
#include "RigidBody.h"
#include "glm/vec4.hpp"
class Circle : public RigidBody {
public:
	Circle(glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float mass, float elasticity, float staticFriction, float dynamicFriction, bool isKinematic, float radius, glm::vec4 colour);
	~Circle();

	virtual void Draw() override;

	float GetRadius() { return m_radius; };
	glm::vec4 GetColour() { return m_colour; }

	virtual float GetMomentOfInertia() const override;

	virtual bool PointIntersects(glm::vec2 point) override;

protected:
	float m_radius;
	glm::vec4 m_colour;

};