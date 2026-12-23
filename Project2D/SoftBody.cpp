#include "SoftBody.h"
#include "PhysicsScene.h"
#include <cmath>
#include "glm/ext.hpp"
#include  <iostream>
#include "Gizmos.h"

typedef bool(*fn)(PhysicsObject*, PhysicsObject*);

static fn softBodyCollisionFunctionArray[] = {
	PhysicsScene::CircleToCircle, PhysicsScene::CircleToPlane, PhysicsScene::CircleToBox, PhysicsScene::CircleToAABB
};

SoftBody::SoftBody(std::vector<std::string>& asciiMap, float jointDist, glm::vec2 topLeft, float staticFriction, float dynamicFriction, float collisionElasticity, float jointMass, float coefficient, float damping, glm::vec4 colour) : PhysicsObject(SOFTBODY, DYNAMIC) {
		//initialise member variables
		m_springCoefficient = coefficient;
		m_springRestLength = jointDist;
		m_diagonalSpringRestLength = std::sqrtf((jointDist * jointDist) + (jointDist * jointDist));
		m_damping = damping;

		m_staticFriction = staticFriction;
		m_dynamicFriction = dynamicFriction;
		m_jointMass = jointMass;
		m_collisionElasticity = collisionElasticity;

		m_colour = colour;

	if (asciiMap.size() > 0) {


		//initialise joint array
		m_rowLength = asciiMap[0].length();
		m_columnLength = asciiMap.size();

		m_joints = new Joint* [m_rowLength * m_columnLength * 2];
		m_currentJoints = m_rowLength * m_columnLength;
		m_maxJoints = m_rowLength * m_columnLength * 2;

		//set first joint position
		glm::vec2 jointPos = topLeft;

		//determines whether or not joint is first in row
		bool isExternal;

		//loop through rows and columns of ascii map
		for (int i = 0; i < m_columnLength; i++) {
			for (int j = 0; j < m_rowLength; j++) {
				//add joint if indicated on ascii map
				if (asciiMap[i][j] == '1') {

					if (j + 1 == m_rowLength || j == 0 || i + 1 == m_columnLength || i == 0) {
						isExternal = true;
					}
					else if (asciiMap[i][j + 1] == '0' || asciiMap[i][j - 1] == '0' || asciiMap[i - 1][j] == '0' || asciiMap[i + 1][j] == '0') {
						isExternal = true;
					}
					else {
						isExternal = false;
					}

					m_joints[i * m_rowLength + j] = new Joint(jointPos, m_staticFriction, m_dynamicFriction, m_jointMass, m_collisionElasticity, isExternal, {1, 0, 0, 1});
				}
				else {
					m_joints[i * m_rowLength + j] = nullptr;
				}
				//move one joint down row
				jointPos.x += m_springRestLength;
			}
			//move to beginning of next row
			jointPos.x = topLeft.x;
			jointPos.y -= m_springRestLength;
		}

		// initialise spring array
		int springRows = m_rowLength - 1;
		int springColumns = m_columnLength - 1;

		//determine size of spring array based on joints

		m_springs = new Spring * [(m_rowLength * m_columnLength) * 10];
		m_maxSprings = (m_rowLength * m_columnLength) * 10;

		int springIndex = 0;

		//loop through joints in blocks of four joints
		for (int i = 1; i < m_columnLength; i++) {

			for (int j = 1; j < m_rowLength; j++) {


				Joint* j00 = m_joints[(i - 1) * m_rowLength + (j - 1)];
				Joint* j01 = m_joints[(i - 1) * m_rowLength + j];
				Joint* j10 = m_joints[i * m_rowLength + (j - 1)];
				Joint* j11 = m_joints[i * m_rowLength + j];



				//add springs in grid

				//if joints present, add spring
				if (j00 && j01) {
					m_springs[springIndex] = new Spring(j00, j01, m_springCoefficient, m_springRestLength, m_damping, {0,0,0,1});
				}
				//otherwise, add nullptr
				else {
					m_springs[springIndex] = nullptr;
				}
				//move to next spring
				springIndex++;

				if (j00 && j10) {
					m_springs[springIndex] = new Spring(j00, j10, m_springCoefficient, m_springRestLength, m_damping, { 0,0,0,1 });
				}
				else {
					m_springs[springIndex] = nullptr;
				}
				springIndex++;

				if (j01 && j11) {
					m_springs[springIndex] = new Spring(j01, j11, m_springCoefficient, m_springRestLength, m_damping, { 0,1,0,1 });
				}
				else {
					m_springs[springIndex] = nullptr;
				}
				springIndex++;

				if (j10 && j11) {
					m_springs[springIndex] = new Spring(j10, j11, m_springCoefficient, m_springRestLength, m_damping, { 0,0,0,1 });
				}
				else {
					m_springs[springIndex] = nullptr;
				}
				springIndex++;


				//add springs on the diagonals

				if (j00 && j11) {
					m_springs[springIndex] = new Spring(j00, j11, m_springCoefficient, m_diagonalSpringRestLength, m_damping, { 0,0,0,1 });
				}
				else {
					m_springs[springIndex] = nullptr;
				}
				springIndex++;

				if (j10 && j01) {
					m_springs[springIndex] = new Spring(j10, j01, m_springCoefficient, m_diagonalSpringRestLength, m_damping, { 0,0,0,1 });
				}
				else {
					m_springs[springIndex] = nullptr;
				}
				springIndex++;

				if (i + 1 < m_columnLength) {
					Joint* j20 = m_joints[(i + 1) * m_rowLength + (j - 1)];

					if (j20 && j00) {
						m_springs[springIndex] = new Spring(j20, j00, m_springCoefficient, m_springRestLength * 2, m_damping, { 0,0,0,1 });
					}
					else {
						m_springs[springIndex] = nullptr;
					}
					springIndex++;
				}

				if (j + 1 < m_rowLength) {
					Joint* j02 = m_joints[(i - 1) * m_rowLength + (j + 1)];

					if (j02 && j00) {
						m_springs[springIndex] = new Spring(j02, j00, m_springCoefficient, m_springRestLength * 2, m_damping, { 0,0,0,1 });
					}
					else {
						m_springs[springIndex] = nullptr;
					}
					springIndex;
				}

			}
		}
		m_currentSprings = springIndex;
	}
}

SoftBody::~SoftBody() {
	for (int i = 0; i < m_currentJoints; i++) {
		if (m_joints[i] != nullptr) {
			delete m_joints[i];
			m_joints[i] = nullptr;
		}
	}
		delete m_joints;

	for (int i = 0; i < m_currentSprings; i++) {
		if (m_springs[i] != nullptr) {
			delete m_springs[i];
			m_springs[i] = nullptr;
		}
	}
		delete m_springs;
}

void SoftBody::FixedUpdate(float timeStep) {
	for (int i = 0; i < m_currentSprings; i++) {
		if (m_springs[i] != nullptr) {
			m_springs[i]->FixedUpdate(timeStep);
		}
	}

	for (int i = 0; i < m_currentJoints; i++) {
		if (m_joints[i] != nullptr) {
			m_joints[i]->FixedUpdate(timeStep);
		}
	}

	for (int i = 0; i < m_currentJoints - 1; i++) {
		for (int j = i + 1; j < m_currentJoints; j++) {
			if (m_joints[i] && m_joints[j]) {
				PhysicsScene::CircleToCircle(m_joints[i], m_joints[j]);
			}
		}
	}
}

void SoftBody::Draw() {
	for (int i = 1; i < m_columnLength; i++) {
		for (int j = 1; j < m_rowLength; j++) {

			Joint* j00 = m_joints[(i - 1) * m_rowLength + (j - 1)];
			Joint* j01 = m_joints[(i - 1) * m_rowLength + j];
			Joint* j10 = m_joints[i * m_rowLength + (j - 1)];
			Joint* j11 = m_joints[i * m_rowLength + j];



			if (j00 != nullptr && j01 != nullptr && j10 != nullptr && j11 != nullptr) {

				/*glm::vec2 localY = (j00->GetPosition() - j10->GetPosition()) + (j01->GetPosition() - j11->GetPosition());
				localY = glm::normalize(localY);

				glm::vec2 localX = (j01->GetPosition() - j00->GetPosition()) + (j11->GetPosition() - j10->GetPosition());
				localX = glm::normalize(localX);

				float radius = j00->GetRadius();*/


				glm::vec2 p1 = j00->GetPosition();
												 ;
				glm::vec2 p2 = j01->GetPosition();
												 ;
				glm::vec2 p3 = j10->GetPosition();
												 ;
				glm::vec2 p4 = j11->GetPosition();

				aie::Gizmos::add2DTri(p2, p1, p3, m_colour);
				aie::Gizmos::add2DTri(p3, p4, p2, m_colour);

			}
		}
	}

	/*for (int i = 0; i < m_currentSprings; i++) {
		if (m_springs[i]) {
			m_springs[i]->Draw();
		}
	}*/

	//std::vector<Joint*> externalJoints;

	//for (int i = 1; i < m_currentJoints; i++) {
	//	if (m_joints[i]) {
	//		if (m_joints[i]->GetIsExternal()) {
	//			externalJoints.push_back(m_joints[i]);
	//		}
	//	}
	//}

	//for (int i = 1; i < externalJoints.size(); i++) {
	//	aie::Gizmos::add2DLine(externalJoints[i - 1]->GetPosition(), externalJoints[i]->GetPosition(), m_colour);
	//}

}

void SoftBody::SetGravity(glm::vec2 gravity) {
	for (int i = 0; i < m_currentJoints; i ++) {
		if (m_joints[i]) {
			m_joints[i]->SetGravity(gravity);
		}
	}
}

void SoftBody::SetAirResistance(float airResistance, float minLinearThreshold, float minAngularThreshold) {
	for (int i = 0; i < m_currentJoints; i ++) {
		if (m_joints[i]) {
			m_joints[i]->SetAirResistance(airResistance, minLinearThreshold, minAngularThreshold);
		}
	}
}

bool SoftBody::PointIntersects(glm::vec2 point) {
	
	for (int i = 0; i < m_currentJoints; i++) {
		if (m_joints[i]) {
			if (m_joints[i]->PointIntersects(point)) {
				return true;
			}
		}
	}

	return false;
}

void SoftBody::CheckForCollisions(PhysicsObject* otherObject) {

	int shapeIndex = otherObject->GetShape();
	int functionIDX = shapeIndex;

	if (shapeIndex >= 0) {

		fn collisionFunctionPtr = softBodyCollisionFunctionArray[functionIDX];

		for (int i = 0; i < m_currentJoints; i++) {
			if (m_joints[i] != nullptr) {
				if (m_joints[i]->GetIsExternal() == true) {
					if (collisionFunctionPtr) {
						collisionFunctionPtr(m_joints[i], otherObject);
					}
				}
			}
		}
	}
	if (shapeIndex == -2) {

		SoftBody* softBody = static_cast<SoftBody*>(otherObject);

		for (int i = 0; i < m_currentJoints; i++) {
			if (m_joints[i] != nullptr) {
				if (m_joints[i]->GetIsExternal() == true) {
					softBody->CheckForCollisions(m_joints[i]);
				}
			}
		}
	}
}

void SoftBody::SetPosition(glm::vec2 topLeft) {

	glm::vec2 jointPos = topLeft;

	for (int i = 0; i < m_columnLength; i++) {
		for (int j = 0; j < m_rowLength; j++) {

			if (m_joints[i * m_rowLength + j]) {
				m_joints[i * m_rowLength + j]->SetPosition(jointPos);
			}
			//move one joint down row
			jointPos.x += m_springRestLength;
		}
		//move to beginning of next row
		jointPos.x = topLeft.x;
		jointPos.y -= m_springRestLength;
	}
}
	
