#include "Circle.h"
#include "Gizmos.h"
#include <iostream>

Circle::Circle(glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float mass, float radius, glm::vec4 colour) : RigidBody(CIRCLE, position, velocity, acceleration, 0.f, mass){
	m_radius = radius;
	m_colour = colour;
}

Circle::~Circle() {

}

void Circle::Draw() {

	aie::Gizmos::add2DCircle(m_position, m_radius, 20, m_colour);
}
