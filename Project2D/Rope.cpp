#include "Rope.h"
#include "PhysicsScene.h"

typedef bool(*fn)(PhysicsObject*, PhysicsObject*);

static fn collisionFunctionArray[] = {
	PhysicsScene::CircleToCircle, PhysicsScene::CircleToPlane, PhysicsScene::CircleToBox,
};

Rope::Rope(int length) : PhysicsObject(ROPE, DYNAMIC) {
	
	m_maxSize = length + 50;

	m_currentSize = (length * 2) - 1;

	m_components = new PhysicsObject * [m_currentSize];

	int index = 0;

	for (int i = 0; i < m_currentSize; i+= 2) {
		m_components[i] = new Joint();
	}

	for (int i = 1; i < m_currentSize; i += 2) {

		Joint* previous = static_cast<Joint*>(m_components[i - 1]);
		Joint* next = static_cast<Joint*>(m_components[i + 1]);

		m_components[i] = new Spring(previous, next, m_springCoefficient, m_segmentRestLength, m_damping, m_colour);
	}
}

Rope::~Rope() {
	for (int i = 0; i < m_currentSize; i++) {
		if (m_components[i] != nullptr) {
			delete m_components[i];
			m_components[i] = nullptr;
		}
	}
}

void Rope::FixedUpdate(float timeStep) {
	for (int i = 0; i < m_currentSize; i++) {
		m_components[i]->FixedUpdate(timeStep);
	}
}

void Rope::Draw() {
}

void Rope::CheckForCollisions(PhysicsObject* otherObject) {

	if (m_currentSize > 0) {

		int shapeIndex = otherObject->GetShape();

		for (int i = 0; i < m_currentSize; i++) {
			int functionIDX = shapeIndex;

			fn collisionFunctionPtr = collisionFunctionArray[functionIDX];

			if (collisionFunctionPtr != nullptr) {
				collisionFunctionPtr(m_components[i], otherObject);
			}
		}
	}
}

void Rope::AddJoint() {

}
