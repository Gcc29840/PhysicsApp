#include "RigidBody.h"
#include <iostream>
#include "glm/ext.hpp"

RigidBody::RigidBody(ShapeType shapeID, glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float orientation, float mass, float elasticity, float staticFriction, float dynamicFriction, bool isKinematic) : PhysicsObject(shapeID, DYNAMIC) {
	m_position = position;
	m_orientation = orientation;

	m_velocity = velocity;
	m_acceleration = acceleration;
	m_angularVelocity = 0;
	m_linearDrag = 0;
	m_angularDrag = 0;

	m_mass = mass;

	m_gravity = glm::vec2(0, 0);
	m_airResistance = 0;

	m_minAngularThreshold = 0;
	m_minLinearThreshold = 0;

	m_elasticity = elasticity;

	m_staticFriction = staticFriction;
	m_dynamicFriction = dynamicFriction;

	m_isKinematic = isKinematic;

	GenerateLocalAxes();
}

RigidBody::~RigidBody() {

}

void RigidBody::FixedUpdate(float timeStep) {
	if (!m_isKinematic) {
		if (glm::length(m_velocity) * (timeStep * 100) < m_minLinearThreshold * (timeStep * 100)) {
			m_velocity = glm::vec2(0, 0);
		}
		if (fabsf(m_angularVelocity) * (timeStep * 100) < m_minAngularThreshold * (timeStep * 100)) {
			m_angularVelocity = 0;
		}


		//update position using runge-kutta integration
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

		m_orientation += m_angularVelocity * timeStep;

		//update velocity
		m_velocity += m_acceleration * timeStep;

		m_velocity -= m_velocity * m_linearDrag * timeStep;

		m_angularVelocity -= m_angularVelocity * m_angularDrag * timeStep;


		GenerateLocalAxes();

	}
	else {
		m_velocity = { 0,0 };
		m_angularVelocity = 0;
		m_acceleration = { 0,0 };
	}
	PhysicsObject::FixedUpdate(timeStep);
}

void RigidBody::ApplyImpulse(glm::vec2 impulse, glm::vec2 radialVector) {
	if (!m_isKinematic) {
		m_velocity += (impulse / m_mass);
		m_angularVelocity += (impulse.y * radialVector.x - impulse.x * radialVector.y) /	GetMomentOfInertia();
	}
}

void RigidBody::ApplyImpulseToActor(RigidBody* otherActor, glm::vec2 impulse, glm::vec2 worldPos, glm::vec2 perp) {

	glm::vec2 selfRelPos = worldPos - m_position;
	glm::vec2 otherRelPos = worldPos - otherActor->m_position;

	otherActor->ApplyImpulse(impulse, otherRelPos);
	ApplyImpulse(-impulse, selfRelPos);
}

void RigidBody::SetPosition(glm::vec2 position) {
	m_position = position;
}

void RigidBody::SetGravity(glm::vec2 gravity) {

	if (gravity != m_gravity) {
		glm::vec2 difference = gravity - m_gravity;

		m_gravity = gravity;

		Accelerate(difference);
	}
}

void RigidBody::SetAirResistance(float airResistance, float minLinearThreshold, float minAngularThreshold) {
	if (airResistance != m_airResistance) {
		float difference = airResistance - m_airResistance;

		m_airResistance = airResistance;
		m_minLinearThreshold = minLinearThreshold;
		m_minAngularThreshold = minAngularThreshold;

		Drag(difference);
	}
}

void RigidBody::Accelerate(glm::vec2 acceleration) {
	if (!m_isKinematic) {
		m_acceleration += acceleration;
	}
}

void RigidBody::Drag(float drag) {
	m_linearDrag += drag;
	m_angularDrag += drag;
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


