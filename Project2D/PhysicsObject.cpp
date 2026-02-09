#include "PhysicsObject.h"
#include "glm/ext.hpp"

void PhysicsObject::ResetPosition() {

}

PhysicsObject::PhysicsObject(ShapeType shapeID, PhysicsPreset physicsPreset) {
	m_shapeID = shapeID;
	m_physicsPreset = physicsPreset;
}