#include "PhysicsObject.h"
#include "glm/ext.hpp"

void PhysicsObject::ResetPosition() {

}

PhysicsObject::PhysicsObject(ShapeType shapeID, PhysicsPreset physicsPreset) {
	m_shapeID = shapeID;
	m_physicsPreset = physicsPreset;
}

void PhysicsObject::GenerateLocalAxes() {

	float cos = std::cosf(m_orientation);
	float sin = std::sinf(m_orientation);

	m_localX = glm::vec2(cos, sin);
	m_localY = glm::vec2(-sin, cos);
}