#pragma once
#include "PhysicsObject.h"
#include <vector>
#include "Joint.h"
#include "Spring.h"

class Rope : public PhysicsObject {
public:
	Rope(int length);
	~Rope();

	virtual void FixedUpdate(float timeStep) override;
	virtual void Draw() override;

	void CheckForCollisions(PhysicsObject* otherObject);

	void AddJoint();

protected:
	PhysicsObject** m_components;

	int m_currentSize;
	int m_maxSize;

	float m_springCoefficient;
	float m_segmentRestLength;
	float m_damping;
	glm::vec4 m_colour;
};

