#pragma once
#include "PhysicsObject.h"
#include <string>
#include <vector>
#include "Joint.h"
#include "Spring.h"


class SoftBody : public PhysicsObject {
public:
	SoftBody(std::vector<std::string>& asciiMap, float jointDist, glm::vec2 topLeft, float staticFriction, float dynamicFriction, float collisionElasticity, float jointMass, float coefficient, float damping, glm::vec4 colour);

	~SoftBody();

	virtual void FixedUpdate(float timeStep) override;
	virtual void Draw() override;

	void SetGravity(glm::vec2 gravity);
	void SetAirResistance(float airResistance, float minLinearThreshold, float minAngularThreshold);

	virtual bool PointIntersects(glm::vec2 point) override;

	void CheckForCollisions(PhysicsObject* otherObject);

	Joint* GetJoint(int index) { return m_joints[index]; }

	void SetPosition(glm::vec2 topLeft);

protected:
	Joint** m_joints;
	Spring** m_springs;

	int m_currentJoints;
	int m_currentSprings;

	int m_maxJoints;
	int m_maxSprings;

	int m_rowLength;
	int m_columnLength;

	float m_staticFriction;
	float m_dynamicFriction;
	float m_jointMass;
	float m_collisionElasticity;

	float m_springCoefficient;
	float m_springRestLength;
	float m_diagonalSpringRestLength;
	float m_damping;
	glm::vec4 m_colour;
};

