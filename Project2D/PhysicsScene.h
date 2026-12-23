#pragma once
#include "glm/vec2.hpp"
#include <vector>

class PhysicsObject;
class RigidBody;
class StaticBody;

class PhysicsScene {
public:
	PhysicsScene();
	~PhysicsScene();

	void AddActor(PhysicsObject* actorToAdd);
	void RemoveActor(PhysicsObject* actorToRemove);

	void Update(float frameTime);
	void Draw();

	void SetGravity(const glm::vec2& gravity);
	glm::vec2 GetGravity() const { return m_gravity; }

	void SetAirResistance(float airResistance);
	float GetAirResistance() const { return m_airResistance; }

	float GetTotalEnergy();

	void SetTimeStep(const float timeStep) { m_timeStep = timeStep; }
	float GetTimeStep() { return m_timeStep; }

	static bool CircleToCircle(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool CircleToPlane(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool CircleToBox(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool CircleToAABB(PhysicsObject* firstObject, PhysicsObject* secondObject);

	static bool PlaneToCircle(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool PlaneToPlane(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool PlaneToBox(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool PlaneToAABB(PhysicsObject* firstObject, PhysicsObject* secondObject);

	static bool BoxToCircle(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool BoxToPlane(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool BoxToBox(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool BoxToAABB(PhysicsObject* firstObject, PhysicsObject* secondObject);

	static bool AABBToCircle(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool AABBToPlane(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool AABBToBox(PhysicsObject* firstObject, PhysicsObject* secondObject);
	static bool AABBToAABB(PhysicsObject* firstObject, PhysicsObject* secondObject);


	static void ApplyTwoWayContactForces(RigidBody* firstObject, RigidBody* secondObject, glm::vec2 collisionNormal, float penetrationDepth);
	static void ApplyOneWayContactForces(PhysicsObject* staticObject, RigidBody* dynamicObject, glm::vec2 collisionNormal, float penetrationDepth);

	static void ResolveTwoWayCollision(RigidBody* firstObject, RigidBody* secondObject, glm::vec2 collisionNormal, glm::vec2 collisionLocation);
	static void ResolveOneWayCollision(StaticBody* staticObject, RigidBody* dynamicObject, glm::vec2 collisionNormal, glm::vec2 collisionLocation);

protected:
	glm::vec2 m_gravity;
	float m_timeStep;
	std::vector<PhysicsObject*> m_actors;
	float m_accumulatedTime;

	float m_airResistance;

	const float minLinearThreshold = 0.01f;
	const float minAngularThreshold = 0.01;
};

