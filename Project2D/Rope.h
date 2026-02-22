#pragma once
#include "PhysicsObject.h"
#include <vector>
#include "Spring.h"

class Rope : public PhysicsObject {
public:
	Rope(int length, glm::vec2 startPos, float jointDist, glm::vec2 spawnDirection, float staticFriction, float dynamicFriction, float collisionElasticity, float jointMass, float coefficient, float damping, glm::vec4 colour);
	~Rope();

	virtual void FixedUpdate(float timeStep) override;
	virtual void Draw() override;

	void CheckForCollisions(PhysicsObject* otherObject);

	bool AddJoint(glm::vec2 direction);
	void RemoveJoint();

	bool SetJointPos(int jointIndex, glm::vec2 pos, bool lockInPlace);

	void SetGravity(glm::vec2 gravity);
	void SetAirResistance(float airResistance, float minLinearThreshold, float minAngularThreshold);

protected:
	PhysicsObject** m_components;

	int m_currentSize;
	int m_maxSize;

	float m_staticFriction;
	float m_dynamicFriction;
	float m_jointMass;
	float m_collisionElasticity;

	float m_springCoefficient;
	float m_segmentRestLength;
	float m_damping;
	glm::vec4 m_colour;
};

