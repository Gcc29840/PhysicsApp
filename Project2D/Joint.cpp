#include "Joint.h"


Joint::Joint(glm::vec2 position, float staticFriction, float dynamicFriction, float mass, float elasticity, bool isExternal, glm::vec4 colour) : Circle(position, glm::vec2(0,0), glm::vec2(0,0), mass, elasticity, staticFriction, dynamicFriction, false, 1, colour) {
	m_collisionEnabled = true;
	m_isExternal = isExternal;
}

Joint::~Joint() {
}

void Joint::SetCollisionEnabled(bool enabled) {
	m_collisionEnabled = enabled;
}

void Joint::SetIsExternal(bool external) {
	m_isExternal = external;
}

void Joint::FixedUpdate(float timeStep) {
	m_angularVelocity = 0;

	RigidBody::FixedUpdate(timeStep);
}
