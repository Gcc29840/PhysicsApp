#include "PhysicsScene.h"
#include "PhysicsObject.h"
#include "Circle.h"
#include "Plane.h"
#include "glm/glm.hpp"
#include "glm/ext.hpp"
#include "RigidBody.h"

typedef bool(*fn)(PhysicsObject*, PhysicsObject*);

static fn collisionFunctionArray[] = {
	PhysicsScene::CircleToCircle, PhysicsScene::CircleToPlane, 
	PhysicsScene::PlaneToCircle, PhysicsScene::PlaneToPlane 
};

PhysicsScene::PhysicsScene() {
	m_timeStep = 0.01f;
	m_accumulatedTime = 0.0f;
	m_gravity = { 0,0 };
}

PhysicsScene::~PhysicsScene() {
	for (int i = 0; i < m_actors.size(); i++) {
		if (m_actors[i]) {
			delete m_actors[i];
			m_actors[i] = nullptr;
		}
	}

	m_actors.clear();
}

void PhysicsScene::AddActor(PhysicsObject* actorToAdd) {

	if ((std::find(m_actors.begin(), m_actors.end(), actorToAdd) == m_actors.end())) {
		m_actors.push_back(actorToAdd);

		if (actorToAdd->GetShape() != PhysicsObject::PLANE) {

			RigidBody* dynamicObject = dynamic_cast<RigidBody*>(actorToAdd);

			if (dynamicObject != nullptr) {
				dynamicObject->Accelerate(m_gravity);
			}
		}
	}
}

void PhysicsScene::RemoveActor(PhysicsObject* actorToRemove) {
	m_actors.erase(std::find(m_actors.begin(), m_actors.end(), actorToRemove));
}

void PhysicsScene::Update(float frameTime) {

	m_accumulatedTime += frameTime;

	while (m_accumulatedTime >= m_timeStep) {
		for (int i = 0; i < m_actors.size(); i++) {
			m_actors[i]->FixedUpdate(m_timeStep);
		}
		m_accumulatedTime -= m_timeStep;

		for (int outer = 0; outer < m_actors.size() - 1; outer++) {
			for (int inner = outer + 1; inner < m_actors.size(); inner++) {
				PhysicsObject* object1 = m_actors[outer];
				PhysicsObject* object2 = m_actors[inner];
				int shapeID1 = object1->GetShape();
				int shapeID2 = object2->GetShape();

				int functionIDX = (shapeID1 * PhysicsObject::SHAPE_COUNT) + shapeID2;

				fn collisionFunctionPtr = collisionFunctionArray[functionIDX];

				if (collisionFunctionPtr != nullptr) {
					collisionFunctionPtr(object1, object2);
				}
			}
		}
	}
}


void PhysicsScene::Draw() {

	for (int i = 0; i < m_actors.size(); i++) {
		m_actors[i]->Draw();
	}
}

void PhysicsScene::SetGravity(const glm::vec2& gravity) {
	m_gravity = gravity;

	for (int i = 0; i < m_actors.size(); i++) {

		if (m_actors[i]->GetShape() != PhysicsObject::PLANE) {

			RigidBody* dynamicObject = dynamic_cast<RigidBody*>(m_actors[i]);

			if (dynamicObject != nullptr) {
				dynamicObject->Accelerate(m_gravity);
			}
		}
	}
}

bool PhysicsScene::CircleToCircle(PhysicsObject* firstObject, PhysicsObject* secondObject){
	Circle* firstCircle = dynamic_cast<Circle*>(firstObject);
	Circle* secondCircle = dynamic_cast<Circle*>(secondObject);

	if (firstCircle != nullptr && secondCircle != nullptr) {

		glm::vec2 pos1 = firstCircle->GetPosition();
		glm::vec2 pos2 = secondCircle->GetPosition();

		glm::vec2 relativeVector = pos2 - pos1;

		float dot = glm::dot(relativeVector, relativeVector);

		float distance = std::sqrtf(dot);

		if (distance < firstCircle->GetRadius() + secondCircle->GetRadius()) {

			glm::vec2 normal = secondCircle->GetPosition() - firstCircle->GetPosition();

			normal = glm::normalize(normal);

			ResolveTwoWayCollision(firstCircle, secondCircle, normal);

			return true;
		}
	}

	return false;
}

bool PhysicsScene::CircleToPlane(PhysicsObject* firstObject, PhysicsObject* secondObject) {

	Circle* circle = dynamic_cast<Circle*>(firstObject);
	Plane* plane = dynamic_cast<Plane*>(secondObject);

	if (circle != nullptr && plane != nullptr) {
		glm::vec2 normal = plane->GetNormal();

		float circleToPlane = glm::dot(circle->GetPosition(), plane->GetNormal()) - plane->GetDistance();

		float intersection = circle->GetRadius() - circleToPlane;
		float velocityOutOfPlane = glm::dot(circle->GetVelocity(), plane->GetNormal());

		if (intersection > 0 && velocityOutOfPlane < 0) {

			//circle->ApplyImpulse(-circle->GetVelocity() * circle->GetMass());
			ResolveOneWayCollision(plane, circle, normal);

			return true;
		}
	}
	return false;
}

bool PhysicsScene::PlaneToCircle(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	Plane* plane = dynamic_cast<Plane*>(firstObject);
	Circle* circle = dynamic_cast<Circle*>(secondObject);

	if (circle != nullptr && plane != nullptr) {
		glm::vec2 normal = plane->GetNormal();

		float circleToPlane = glm::dot(circle->GetPosition(), plane->GetNormal()) - plane->GetDistance();

		float intersection = circle->GetRadius() - circleToPlane;
		float velocityOutOfPlane = glm::dot(circle->GetVelocity(), plane->GetNormal());

		if (intersection > 0 && velocityOutOfPlane < 0) {

			//circle->ApplyImpulse(-circle->GetVelocity() * circle->GetMass());
			ResolveOneWayCollision(plane, circle, normal);

			return true;
		}
	}
	return false;
}

bool PhysicsScene::PlaneToPlane(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	return false;
}

void PhysicsScene::ResolveTwoWayCollision(RigidBody* firstObject, RigidBody* secondObject, glm::vec2 collisionNormal) {

	glm::vec2 relativeVelocity = secondObject->GetVelocity() - firstObject->GetVelocity();

	if (glm::dot(collisionNormal, relativeVelocity) >= 0) {
		return;
	}

	float elasticity = 1;

	float j = glm::dot(-(1 + elasticity) * (relativeVelocity), collisionNormal) / ((1 / firstObject->GetMass()) + (1 / secondObject->GetMass()));

	glm::vec2 impulse = collisionNormal * j;

	firstObject->ApplyImpulseToActor(secondObject, impulse);
}

void PhysicsScene::ResolveOneWayCollision(PhysicsObject* staticObject, RigidBody* dynamicObject, glm::vec2 collisionNormal) {

	if (glm::dot(collisionNormal, dynamicObject->GetVelocity()) >= 0) {
		return;
	}

	float elasticity = 1;

	float j = glm::dot(-(1 + elasticity) * (dynamicObject->GetVelocity()), collisionNormal) / (1 / dynamicObject->GetMass());

	glm::vec2 impulse = collisionNormal * j;

	dynamicObject->ApplyImpulse(impulse);
}



