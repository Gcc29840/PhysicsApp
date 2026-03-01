#pragma once
#include "glm/vec2.hpp"
#include <list>
#include <functional>

class PhysicsObject {
public:
	enum ShapeType {
		SPRING = -3,
		SOFTBODY = -2,
		ROPE = -1,
		CIRCLE = 0,
		PLANE,
		BOX,
		AXIS_ALIGNED_BOX,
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
	virtual void FixedUpdate(float timeStep);
	virtual void Draw() = 0;
	virtual void ResetPosition();

	ShapeType GetShape() { return m_shapeID; }
	PhysicsPreset GetPhysicsPreset() { return m_physicsPreset; }
	bool GetIsTrigger() { return m_isTrigger; }

	void GenerateLocalAxes();

	virtual bool PointIntersects(glm::vec2 point) { return false; }

	glm::vec2 GetLocalX() { return m_localX; }
	glm::vec2 GetLocalY() { return m_localY; }

	virtual void SetIsTrigger(bool isTrigger);

	void SetTriggerEnter(std::function<void(PhysicsObject*)> functionToTrigger);
	void SetTriggerExit(std::function<void(PhysicsObject*)> functionToTrigger);

	virtual void AddObjectToTrigger(PhysicsObject* object);

protected:
	ShapeType m_shapeID;
	PhysicsPreset m_physicsPreset;

	glm::vec2 m_localX;
	glm::vec2 m_localY;

	float m_orientation;

	bool m_isTrigger;

	std::list<PhysicsObject*> m_objectsInside;
	std::list<PhysicsObject*> m_objectsInsideThisFrame;

	std::function<void(PhysicsObject*)> triggerOnEnter;

	std::function<void(PhysicsObject*)> triggerOnExit;
};

