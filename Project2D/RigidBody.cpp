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

	float ya = m_velocity.y;
	float yb = m_velocity.y + (m_acceleration.y * (timeStep / 2));
	float yc = m_velocity.y + (m_acceleration.y * (timeStep / 2));
	float yd = m_velocity.y + (m_acceleration.y * timeStep);

	float xa = m_velocity.x;
	float xb = m_velocity.x + (m_acceleration.x * (timeStep / 2));
	float xc = m_velocity.x + (m_acceleration.x * (timeStep / 2));
	float xd = m_velocity.x + (m_acceleration.x * timeStep);

	m_position.y = m_position.y + (timeStep / 6) * (ya + (2 * yb) + (2 * yc) + yd);
	m_position.x = m_position.x + (timeStep / 6) * (xa + (2 * xb) + (2 * xc) + xd);

	m_velocity += m_acceleration * timeStep;

	m_orientation += m_angularVelocity * timeStep;
}

void RigidBody::ApplyImpulse(glm::vec2 impulse, glm::vec2 radialVector, glm::vec2 perp) {

	m_velocity += (impulse / m_mass);
	m_angularVelocity += (impulse.y * radialVector.x - impulse.x * radialVector.y) / GetMomentOfInertia();
}

void RigidBody::ApplyImpulseToActor(RigidBody* otherActor, glm::vec2 impulse, glm::vec2 worldPos, glm::vec2 perp) {

	glm::vec2 selfRelPos = worldPos - m_position;
	glm::vec2 otherRelPos = worldPos - otherActor->m_position;

	otherActor->ApplyImpulse(impulse, otherRelPos, perp);
	ApplyImpulse(-impulse, selfRelPos, perp);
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

float RigidBody::GetEffectiveMass(float radius) const {
	return 1 / (1 / m_mass + (radius * radius) / GetMomentOfInertia());
}

float RigidBody::GetKineticEnergy() {


	float linearKinematicEnergy = (m_mass * (glm::dot(m_velocity, m_velocity))) / 2.f;
	float rotationalKinematicEnergy = (GetMomentOfInertia() * (m_angularVelocity * m_angularVelocity)) / 2.f;


	return linearKinematicEnergy + rotationalKinematicEnergy;
}

float RigidBody::GetPotentialEnergy() {
	return m_mass * glm::dot(m_position, -m_gravity);
}

float RigidBody::GetEnergy() {
	return GetKineticEnergy() + GetPotentialEnergy();
}


