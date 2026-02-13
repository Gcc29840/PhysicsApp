#pragma once
#include "RigidBody.h"
#include "glm/vec4.hpp"
class Box : public RigidBody {
public:
	Box(glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float orientation, glm::vec2 extents, float mass, float elasticity, float staticFriction, float dynamciFriction, glm::vec4 colour);

	~Box();
	
	virtual void FixedUpdate(float timestep) override;
	virtual void Draw() override;

	void GenerateLocalAxes();

	glm::vec2 GetExtents() { return m_extents; }
	float GetWidth() const;
	float GetHeight() const;

	glm::vec2 GetLocalX() { return m_localX; }
	glm::vec2 GetLocalY() { return m_localY; }

	virtual float GetMomentOfInertia() const override;

	bool CheckBoxCorners(const Box& otherBox, glm::vec2& contact, int& numberOfContacts, int& penetrationVector, glm::vec2& edgeNormal);

protected:
	glm::vec2 m_extents;
	glm::vec4 m_colour;

	glm::vec2 m_localX;
	glm::vec2 m_localY;
};

