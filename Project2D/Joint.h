#pragma once
#include "Circle.h"
class Joint : public Circle {
public:
	Joint(glm::vec2 position, float staticFriction, float dynamicFriction, float mass, float elasticity, bool isExternal, glm::vec4 colour);
	~Joint();

	void SetCollisionEnabled(bool enabled);
	void SetIsExternal(bool external);

	virtual void FixedUpdate(float timeStep) override;

	bool GetCollisionEnabled() { return m_collisionEnabled; }
	bool GetIsExternal() { return m_isExternal; }

protected:
	bool m_collisionEnabled;
	bool m_isExternal;
};

