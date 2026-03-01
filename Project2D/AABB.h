#pragma once
#include "StaticBody.h"
#include "glm/vec4.hpp"
class AABB : public StaticBody {
public:
	AABB(glm::vec2 min, glm::vec2 max, glm::vec4 colour);
	~AABB();

	virtual glm::vec2 GetNormal(glm::vec2 otherPos) override;
	virtual float GetNormalForce(float otherMass, float gravity) override;

	virtual void Draw() override;

	glm::vec2 GetMin();
	glm::vec2 GetMax();

	glm::vec2 GetPos();

protected:

	float minX;
	float maxX;
	float minY;
	float maxY;

	glm::vec2 m_position;

	glm::vec4 m_colour;
};

