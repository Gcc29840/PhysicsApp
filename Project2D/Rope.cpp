#include "Rope.h"
#include "Joint.h"
#include "PhysicsScene.h"
#include <iostream>

typedef bool(*fn)(PhysicsObject*, PhysicsObject*);

static fn ropeCollisionFunctionArray[] = {
	PhysicsScene::CircleToCircle, PhysicsScene::CircleToPlane, PhysicsScene::CircleToBox,
};

Rope::Rope(int length, glm::vec2 startPos, float jointDist, glm::vec2 spawnDirection, float staticFriction, float dynamicFriction, float collisionElasticity, float jointMass, float coefficient, float damping, glm::vec4 colour) : PhysicsObject(ROPE, DYNAMIC) {
	
	m_springCoefficient = coefficient; 
	m_segmentRestLength = jointDist;
	m_damping = damping;

	m_staticFriction = staticFriction;
	m_dynamicFriction = dynamicFriction;
	m_jointMass = jointMass;
	m_collisionElasticity = collisionElasticity;

	m_colour = colour;


	m_maxSize = length + 50;

	m_currentSize = (length * 2) - 1;

	m_components = new PhysicsObject * [m_currentSize];

	int index = 0;

	glm::vec2 jointPos = startPos;

	for (int i = 0; i < m_currentSize; i+= 2) {
		m_components[i] = new Joint(jointPos, m_staticFriction, m_dynamicFriction, m_jointMass, m_collisionElasticity, true, colour);

		jointPos += spawnDirection * jointDist;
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
	delete m_components;
}

void Rope::FixedUpdate(float timeStep) {
	for (int i = 0; i < m_currentSize; i++) {
		m_components[i]->FixedUpdate(timeStep);
	}
}

void Rope::Draw() {
	for (int i = 1; i < m_currentSize - 1; i+= 2) {
		m_components[i]->Draw();
	}
}

void Rope::CheckForCollisions(PhysicsObject* otherObject) {

	if (m_currentSize > 0) {

		int shapeIndex = otherObject->GetShape();

		for (int i = 0; i < m_currentSize; i++) {
			int functionIDX = shapeIndex;

			fn collisionFunctionPtr = ropeCollisionFunctionArray[functionIDX];

			if (collisionFunctionPtr != nullptr) {
				collisionFunctionPtr(m_components[i], otherObject);
			}
		}
	}
}

bool Rope::AddJoint(glm::vec2 direction) {
	//check if allocated space can accommodate an extra joint + spring
	if (m_currentSize + 2 <= m_maxSize) {

		//get pointer to last joint in rope
		Joint* previous = static_cast<Joint*>(m_components[m_currentSize - 1]);

		//calculate position of new joint
		glm::vec2 jointPos = previous->GetPosition() + (direction * m_segmentRestLength);

		//create new joint at position
		Joint* newJoint = new Joint(jointPos, m_staticFriction, m_dynamicFriction, m_jointMass, m_collisionElasticity, true, m_colour);;

		//add joint to array
		m_components[m_currentSize + 1] = newJoint;

		//add new spring between joints
		m_components[m_currentSize] = new Spring(previous, newJoint, m_springCoefficient, m_segmentRestLength, m_damping, m_colour);

		//adjust size accordingly
		m_currentSize += 2;

		return true;
	}
	else {
		return false;
	}
}

void Rope::RemoveJoint() {
	if (m_currentSize > 1) {
		for (int i = 0; i < 2; i++) {
			if (m_components[m_currentSize - 1] != nullptr) {
				delete m_components[m_currentSize - 1];
				m_components[m_currentSize - 1] = nullptr;
			}
			m_currentSize -= 1;
		}
	}
}

bool Rope::SetJointPos(int jointIndex, glm::vec2 pos, bool lockInPlace) {
	if (jointIndex * 2 < m_currentSize) {
		Joint* joint = static_cast<Joint*>(m_components[jointIndex * 2]);

		joint->SetPosition(pos);

		if (lockInPlace) {
			joint->SetKinematic(true);
			joint->SetCollisionEnabled(false);
		}
		else {
			joint->SetKinematic(false);
			joint->SetCollisionEnabled(true);
		}

		return true;
	}
	else {
		return false;
	}
}

void Rope::SetGravity(glm::vec2 gravity) {
	for (int i = 0; i < m_currentSize; i += 2) {
		Joint* joint = static_cast<Joint*>(m_components[i]);

		joint->SetGravity(gravity);
	}
}

void Rope::SetAirResistance(float airResistance, float minLinearThreshold, float minAngularThreshold) {
	for (int i = 0; i < m_currentSize; i += 2) {
		Joint* joint = static_cast<Joint*>(m_components[i]);

		joint->SetAirResistance(airResistance, minLinearThreshold, minAngularThreshold);
	}
}
