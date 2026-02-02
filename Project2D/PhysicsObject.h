#pragma once

class PhysicsObject {
public:
	enum ShapeType {
		PLANE,
		CIRCLE,
		BOX,
		MAX_SIZE
	};
protected:
	PhysicsObject(ShapeType shapeID) { m_shapeID = shapeID; }

public:
	virtual void FixedUpdate(float timeStep) = 0;
	virtual void Draw() = 0;
	virtual void ResetPosition();

protected:
	ShapeType m_shapeID;
};

