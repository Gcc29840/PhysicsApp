#include "Spring.h"
#include "glm/ext.hpp"
#include "Gizmos.h"
#include "RigidBody.h"

Spring::Spring(RigidBody* body1, RigidBody* body2, float springCoefficient, float restLength, float damping, glm::vec4 colour, glm::vec2 contact1, glm::vec2 contact2) : PhysicsObject(SPRING, OVERLAPPING) {
	m_body1 = body1;
	m_body2 = body2;

	m_springCoefficient = springCoefficient;
	m_restLength = restLength;
	m_damping = damping;
	
	m_colour = colour;

	m_contact1 = contact1;
	m_contact2 = contact2;
}

Spring::~Spring() {

}

glm::vec2 Spring::GetContact1() {

	glm::vec2 position = m_body1->GetPosition();

	glm::vec2 localX = m_body1->GetLocalX();
	glm::vec2 localY = m_body1->GetLocalY();


	return position + (localX * m_contact1.x) + (localY * m_contact1.y);
}

glm::vec2 Spring::GetContact2() {
	glm::vec2 position = m_body2->GetPosition();

	glm::vec2 localX = m_body2->GetLocalX();
	glm::vec2 localY = m_body2->GetLocalY();

	return position + (localX * m_contact2.x) + (localY * m_contact2.y);
}

//update spring physics
void Spring::FixedUpdate(float timeStep) {
	glm::vec2 point1 = GetContact1();
	glm::vec2 point2 = GetContact2();

	//calculate vector between points
	float length = glm::distance(point1, point2);
	glm::vec2 direction = glm::normalize(point2 - point1);

	//determine relative velocity of points
	glm::vec2 relativeVelocity = m_body2->GetVelocity() - m_body1->GetVelocity();

	glm::vec2 impulse = direction * m_springCoefficient * (m_restLength - length) - m_damping * relativeVelocity;

	//apply impulses to points
	m_body1->ApplyImpulse(-impulse * timeStep, point1 - m_body1->GetPosition());
	m_body2->ApplyImpulse(impulse * timeStep, point2 - m_body2->GetPosition());
}

void Spring::Draw() {
	glm::vec2 contact1 = GetContact1();
	glm::vec2 contact2 = GetContact2();

	aie::Gizmos::add2DLine(GetContact1(), GetContact2(), m_colour);
}
