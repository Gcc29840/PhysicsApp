#pragma once

class PhysicsObject {
public:
	enum ShapeType {
		CIRCLE,
		PLANE,
		//BOX,
		SHAPE_COUNT
	};

	enum PhysicsPreset {
		STATIC,
		DYNAMIC,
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

protected:
	ShapeType m_shapeID;
	PhysicsPreset m_physicsPreset;
};

