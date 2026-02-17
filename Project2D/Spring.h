#pragma once
#include "PhysicsObject.h"
#include "glm/vec2.hpp"
#include "glm/vec4.hpp"

class RigidBody;

class Spring : public PhysicsObject {
public:
	Spring(RigidBody* body1, RigidBody* body2, float springCoefficient, float restLength, float damping, glm::vec4 colour, glm::vec2 contact1 = glm::vec2(0,0), glm::vec2 contact2 = glm::vec2(0, 0));
	~Spring();

	glm::vec2 GetContact1();
	glm::vec2 GetContact2();


	virtual void FixedUpdate(float timeStep) override;
	virtual void Draw() override;

protected:
	RigidBody* m_body1;
	RigidBody* m_body2;

	glm::vec2 m_contact1;
	glm::vec2 m_contact2;

	float m_damping;
	float m_restLength;
	float m_springCoefficient;

	glm::vec4 m_colour;
};

