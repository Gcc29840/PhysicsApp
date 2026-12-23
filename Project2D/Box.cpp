#include "Box.h"
#include <cmath>
#include <iostream>
#include "Gizmos.h"
#include "glm/ext.hpp"

Box::Box(glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float orientation, glm::vec2 extents, float mass, float elasticity, float staticFriction, float dynamicFriction, bool isKinematic, glm::vec4 colour) : RigidBody(BOX, position, velocity, acceleration, orientation, mass, elasticity, staticFriction, dynamicFriction, isKinematic) {
	m_colour = colour;
	m_extents = extents;
}

Box::~Box() {
}

void Box::Draw() {

	glm::vec2 p1 = m_position - (m_localX * m_extents.x) - (m_localY * m_extents.y);
	
	glm::vec2 p2 = m_position + (m_localX * m_extents.x) - (m_localY * m_extents.y);
	
	glm::vec2 p3 = m_position - (m_localX * m_extents.x) + (m_localY * m_extents.y);
	
	glm::vec2 p4 = m_position + (m_localX * m_extents.x) + (m_localY * m_extents.y);

	aie::Gizmos::add2DTri(p1, p2, p4, m_colour);
	aie::Gizmos::add2DTri(p1, p4, p3, m_colour);
}

float Box::GetWidth() const{
	return m_extents.x * 2;
}

float Box::GetHeight() const{
	return m_extents.y * 2;
}

float Box::GetMomentOfInertia() const {
	return 1.f / 12.f * m_mass * ((2 * m_extents.x) * (2 * m_extents.y));
}

bool Box::PointIntersects(glm::vec2 point) {
	
	glm::vec2 pointRelPos = point - m_position;
	pointRelPos = glm::vec2(glm::dot(pointRelPos, m_localX), glm::dot(pointRelPos, m_localY));

	glm::vec2 p1 = m_position - (m_localX * m_extents.x) - (m_localY * m_extents.y);

	glm::vec2 p2 = m_position + (m_localX * m_extents.x) + (m_localY * m_extents.y);

	return (pointRelPos.x > p1.x && pointRelPos.y > p1.y) && (pointRelPos.x < p2.x && pointRelPos.y < p2.y);
}

//checks for collision with another box
bool Box::CheckBoxCorners(const Box& otherBox, glm::vec2& contact, int& numberOfContacts, int& penetration, glm::vec2& edgeNormal) {
	
	float minX, maxX, minY, maxY;
	float boxWidth = otherBox.GetWidth();
	float boxHeight = otherBox.GetHeight();

	int numLocalContacts = 0;
	glm::vec2 localContact(0, 0);
	bool first = true;
	glm::vec2 point;

	//transform other box into local axes
	for (float x = -otherBox.m_extents.x; x < boxWidth; x += boxWidth) {
		for (float y = -otherBox.m_extents.y; y < boxHeight; y += boxHeight) {

			point = otherBox.GetPosition() + x * otherBox.m_localX + y * otherBox.m_localY;

			glm::vec2 localPoint = glm::vec2(glm::dot(point - m_position, m_localX), glm::dot(point - m_position, m_localY));

			if (first || localPoint.x < minX) {
				minX = localPoint.x;
			}
			if (first || localPoint.x > maxX) {
				maxX = localPoint.x;
			}
			if (first || localPoint.y < minY) {
				minY = localPoint.y;
			}
			if (first || localPoint.y > maxY) {
				maxY = localPoint.y;
			}

			if (localPoint.x >= -m_extents.x && localPoint.x <= m_extents.x && localPoint.y >= -m_extents.y && localPoint.y <= m_extents.y) {
				numLocalContacts++;
				localContact += localPoint;
			}
			first = false;
		}
	}

	//if box entirely to the side on both axes, it's not intersecting
	if (maxX <= -m_extents.x || minX >= m_extents.x || maxY <= -m_extents.y || minY >= m_extents.y) {
		return false;
	}

	if (numLocalContacts == 0) {
		return false;
	}

	bool res = false;
	contact += m_position + (localContact.x * m_localX + localContact.y * m_localY) / (float)numLocalContacts;
	numberOfContacts++;

	float penetration0 = m_extents.x - minX;


	// determine axis of least penetration
	if (penetration0 > 0 && (penetration0 < penetration || penetration == 0)) {
		edgeNormal = m_localX;
		penetration = penetration0;
		res = true;
	}
	penetration0 = m_extents.x + maxX;

	if (penetration0 > 0 && (penetration0 < penetration || penetration == 0)) {
		edgeNormal = -m_localX;
		penetration = penetration0;
		res = true;
	}
	penetration0 = m_extents.y - minY;

	if (penetration0 > 0 && (penetration0 < penetration || penetration == 0)) {
		edgeNormal = m_localY;
		penetration = penetration0;
		res = true;
	}
	penetration0 = m_extents.y + maxY;

	if (penetration0 > 0 && (penetration0 < penetration || penetration == 0)) {
		edgeNormal = -m_localY;
		penetration = penetration0;
		res = true;
	}
	return res;
}
