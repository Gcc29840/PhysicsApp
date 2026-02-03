#pragma once
#include "PhysicsObject.h"
#include "glm/vec2.hpp"

class RigidBody : public PhysicsObject {
public:
	RigidBody(ShapeType shapeID, glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float orientation, float mass);

	~RigidBody();

	virtual void FixedUpdate(float timeStep) override;

	void ApplyImpulse(glm::vec2 impulse);
	void ApplyImpulseToActor(RigidBody* otherActor, glm::vec2 impulse);

	glm::vec2 GetPosition() { return m_position; }
	float GetOrientation() { return m_orientation; }

	void Accelerate(glm::vec2 acceleration);

	glm::vec2 GetVelocity() { return m_velocity; }
	glm::vec2 GetAcceleration() { return m_acceleration; }
	float GetMass() { return m_mass; }

protected:
	glm::vec2 m_position;
	float m_orientation;

	glm::vec2 m_velocity;
	glm::vec2 m_acceleration;
	float m_mass;
};

