#include "RigidBody.h"
#include "glm/ext.hpp"

RigidBody::RigidBody(ShapeType shapeID, glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float orientation, float mass) : PhysicsObject(shapeID, DYNAMIC) {
	m_position = position;
	m_velocity = velocity;
	m_acceleration = acceleration;
	m_angularVelocity = 0;
	m_orientation = orientation;
	m_mass = mass;
	m_gravity = glm::vec2(0, 0);
}

RigidBody::~RigidBody() {

}

void RigidBody::FixedUpdate(float timeStep) {

	m_position += m_velocity * timeStep;
	m_velocity += m_acceleration * timeStep;

	m_orientation += m_angularVelocity * timeStep;
}

void RigidBody::ApplyImpulse(glm::vec2 impulse, glm::vec2 position) {

	float radius = glm::dot(position, position);

	m_velocity += (impulse / GetEffectiveMass(radius));
	m_angularVelocity += (impulse.y * position.x - impulse.x * position.y) / GetMomentOfInertia();
}

void RigidBody::ApplyImpulseToActor(RigidBody* otherActor, glm::vec2 impulse, glm::vec2 worldPosition) {

	glm::vec2 relativePos = worldPosition - m_position;
	glm::vec2 otherRelativePos = worldPosition - otherActor->GetPosition();

	otherActor->ApplyImpulse(impulse, otherRelativePos);
	ApplyImpulse(-impulse, relativePos);
}

void RigidBody::SetGravity(glm::vec2 gravity) {

	if (gravity != m_gravity) {
		glm::vec2 difference = gravity - m_gravity;

		m_gravity = gravity;

		Accelerate(difference);
	}
}

void RigidBody::Accelerate(glm::vec2 acceleration) {
	m_acceleration += acceleration;
}

float RigidBody::GetEffectiveMass(float radius) {
	return 1 / (1 / (m_mass) + (radius * radius) / GetMomentOfInertia());
}

float RigidBody::GetKineticEnergy() {

	return (m_mass * (glm::dot(m_velocity, m_velocity))) / 2.f;
}

float RigidBody::GetPotentialEnergy() {
	return m_mass * glm::dot(m_position, -m_gravity);
}

float RigidBody::GetEnergy() {
	return GetKineticEnergy() + GetPotentialEnergy();
}


