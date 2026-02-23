#pragma once
#include "glm/vec2.hpp"

class PhysicsObject {
public:
	enum ShapeType {
		SPRING = -3,
		SOFTBODY = -2,
		ROPE = -1,
		CIRCLE = 0,
		PLANE,
		BOX,
		SHAPE_COUNT
	};

	enum PhysicsPreset {
		STATIC,
		DYNAMIC,
		OVERLAPPING,
		PRESET_COUNT
	};

protected:
	PhysicsObject(ShapeType shapeID, PhysicsPreset physicsPreset);

public:
	virtual void FixedUpdate(float timeStep) = 0;
	virtual void Draw() = 0;
	virtual void ResetPosition();

	ShapeType GetShape() { return m_shapeID; }
	PhysicsPreset GetPhysicsPreset() { return m_physicsPreset; }

	void GenerateLocalAxes();

	glm::vec2 GetLocalX() { return m_localX; }
	glm::vec2 GetLocalY() { return m_localY; }

protected:
	ShapeType m_shapeID;
	PhysicsPreset m_physicsPreset;

	glm::vec2 m_localX;
	glm::vec2 m_localY;

	float m_orientation;
};

