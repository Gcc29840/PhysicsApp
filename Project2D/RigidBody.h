#pragma once
#include "PhysicsObject.h"
#include "glm/vec2.hpp"
#include <functional>

class RigidBody : public PhysicsObject {
public:
	RigidBody(ShapeType shapeID, glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float orientation, float mass, float elasticity, float staticFriction, float dynamicFriction, bool isKinematic);

	~RigidBody();

	virtual void FixedUpdate(float timeStep) override;

	void ApplyImpulse(glm::vec2 impulse, glm::vec2 radialVector);
	void ApplyImpulseToActor(RigidBody* otherActor, glm::vec2 impulse, glm::vec2 worldPos, glm::vec2 perp);

	glm::vec2 GetPosition() const { return m_position; }
	float GetOrientation() const { return m_orientation; }

	void SetPosition(glm::vec2 position);
	void SetKinematic(bool kinematic) { m_isKinematic = kinematic; }
	void SetGravity(glm::vec2 gravity);
	void SetAirResistance(float airResistance, float minLinearThreshold, float minAngularThreshold);

	void Accelerate(glm::vec2 acceleration);
	void Drag(float drag);

	glm::vec2 GetVelocity() { return m_velocity; }
	float GetAngularVelocity() { return m_angularVelocity; }
	glm::vec2 GetAcceleration() { return m_acceleration; }
	float GetMass() { return m_mass; }
	float GetLinearDrag() { return m_linearDrag; }
	float GetAngularDrag() { return m_angularDrag; }
	float GetElasticity() { return m_elasticity; }
	float GetStaticFriction() { return m_staticFriction; }
	float GetDynamicFriction() { return m_dynamicFriction; }
	bool GetIsKinematic() { return m_isKinematic; }

	float GetEffectiveMass(float radius) const;

	virtual float GetMomentOfInertia() const = 0;
	virtual glm::vec2 GetMassCentre() { return m_position; }

	float GetKineticEnergy();
	float GetPotentialEnergy();
	float GetEnergy();

	std::function<void(PhysicsObject*)> collisionCallback;


protected:

	bool m_isKinematic;

	glm::vec2 m_position;

	glm::vec2 m_gravity;
	float m_airResistance;

	glm::vec2 m_velocity;
	float m_angularVelocity;

	float m_linearDrag;
	float m_angularDrag;

	glm::vec2 m_acceleration;
	float m_mass;

	float m_minLinearThreshold;
	float m_minAngularThreshold;

	float m_staticFriction;
	float m_dynamicFriction;

	float m_elasticity;
};

