#include "Circle.h"
#include "Gizmos.h"
#include "glm/ext.hpp"
#include <iostream>

Circle::Circle(glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float mass, float elasticity, float staticFriction, float dynamicFriction, bool isKinematic, float radius, glm::vec4 colour) : RigidBody(CIRCLE, position, velocity, acceleration, 0.f, mass, elasticity, staticFriction, dynamicFriction, isKinematic) {
	m_radius = radius;
	m_colour = colour;
}

Circle::~Circle() {

}

void Circle::Draw() {

	glm::vec2 end = glm::vec2(std::cosf(m_orientation), std::sinf(m_orientation)) * m_radius; 

	aie::Gizmos::add2DCircle(m_position, m_radius, 20, m_colour);
	aie::Gizmos::add2DLine(m_position, m_position + end, glm::vec4(0, 1, 0, 1));
}

float Circle::GetMomentOfInertia() const {
	return (m_mass * (m_radius * m_radius)) / 2.f;
}

bool Circle::PointIntersects(glm::vec2 point) {
	return (glm::distance(point, m_position) < m_radius);
}
