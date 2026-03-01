#include "PhysicsObject.h"
#include "glm/ext.hpp"

void PhysicsObject::ResetPosition() {

}

PhysicsObject::PhysicsObject(ShapeType shapeID, PhysicsPreset physicsPreset) {
	m_shapeID = shapeID;
	m_physicsPreset = physicsPreset;
	m_isTrigger = false;
	m_orientation = 0;
	m_localX = { 1, 0 };
	m_localY = { 0, 1 };
}

void PhysicsObject::FixedUpdate(float timeStep) {

	if (m_isTrigger) {

		for (std::list<PhysicsObject*>::iterator iterator = m_objectsInside.begin(); iterator != m_objectsInside.end(); iterator++) {
			if (std::find(m_objectsInsideThisFrame.begin(), m_objectsInsideThisFrame.end(), *iterator) == m_objectsInsideThisFrame.end()) {

				if (triggerOnExit != nullptr) {
					triggerOnExit(*iterator);
				}

				iterator = m_objectsInside.erase(iterator);
				if (iterator == m_objectsInside.end()) {
					break;
				}
			}
		}
	}
}

void PhysicsObject::GenerateLocalAxes() {

	float cos = std::cosf(m_orientation);
	float sin = std::sinf(m_orientation);

	m_localX = glm::vec2(cos, sin);
	m_localY = glm::vec2(-sin, cos);
}

void PhysicsObject::SetIsTrigger(bool isTrigger) {
	m_isTrigger = isTrigger;
}

void PhysicsObject::SetTriggerEnter(std::function<void(PhysicsObject*)> functionToTrigger) {
	triggerOnEnter = functionToTrigger;
}

void PhysicsObject::SetTriggerExit(std::function<void(PhysicsObject*)> functionToTrigger) {
	triggerOnExit = functionToTrigger;
}

void PhysicsObject::AddObjectToTrigger(PhysicsObject* object) {

	if (m_isTrigger) {

		m_objectsInsideThisFrame.push_back(object);

		if (std::find(m_objectsInside.begin(), m_objectsInside.end(), object) == m_objectsInside.end()) {

			m_objectsInside.push_back(object);

			if (triggerOnEnter != nullptr) {
				triggerOnEnter(object);
			}
		}
	}
}
