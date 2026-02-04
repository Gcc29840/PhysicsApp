#include "RigidBody.h"

RigidBody::RigidBody(ShapeType shapeID, glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float orientation, float mass) : PhysicsObject(shapeID) {
	m_position = position;
	m_velocity = velocity;
	m_acceleration = acceleration;
	m_orientation = orientation;
	m_mass = mass;
}

RigidBody::~RigidBody() {

}

void RigidBody::FixedUpdate(float timeStep) {
	m_position += m_velocity * timeStep;
	m_velocity += m_acceleration * timeStep;
}

void RigidBody::ApplyImpulse(glm::vec2 impulse) {
	m_velocity += (impulse / m_mass);
}

void RigidBody::ApplyImpulseToActor(RigidBody* otherActor, glm::vec2 impulse) {
	otherActor->ApplyImpulse(impulse);
	ApplyImpulse(-impulse);
}

void RigidBody::Accelerate(glm::vec2 acceleration) {
	m_acceleration += acceleration;
}


