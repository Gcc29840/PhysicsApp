#pragma once
#include "PhysicsObject.h"
#include "glm/vec2.hpp"
class StaticBody : public PhysicsObject {
public:
	StaticBody(ShapeType shape);
	~StaticBody();

	virtual glm::vec2 GetNormal(glm::vec2 otherVelocity) = 0;
	virtual float GetNormalForce(float otherMass, float gravity) = 0;
};

