#pragma once

class PhysicsObject {
public:
	enum ShapeType {
		CIRCLE,
		PLANE,
		//BOX,
		SHAPE_COUNT
	};
protected:
	PhysicsObject(ShapeType shapeID) { m_shapeID = shapeID; }

public:
	virtual void FixedUpdate(float timeStep) = 0;
	virtual void Draw() = 0;
	virtual void ResetPosition();

	ShapeType GetShape() { return m_shapeID; }

protected:
	ShapeType m_shapeID;
};

