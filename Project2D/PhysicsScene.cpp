#include "PhysicsScene.h"
#include "PhysicsObject.h"
#include "Circle.h"
#include "Plane.h"
#include "Box.h"
#include "AABB.h"
#include "RigidBody.h"
#include "StaticBody.h"
#include "Rope.h"
#include "SoftBody.h"
#include "glm/glm.hpp"
#include <iostream>

typedef bool(*fn)(PhysicsObject*, PhysicsObject*);

static fn collisionFunctionArray[] = {
	PhysicsScene::CircleToCircle, PhysicsScene::CircleToPlane, PhysicsScene::CircleToBox, PhysicsScene::CircleToAABB, 
	PhysicsScene::PlaneToCircle, PhysicsScene::PlaneToPlane, PhysicsScene::PlaneToBox, PhysicsScene::PlaneToAABB,
	PhysicsScene::BoxToCircle, PhysicsScene::BoxToPlane, PhysicsScene::BoxToBox, PhysicsScene::BoxToAABB,
	PhysicsScene::AABBToCircle, PhysicsScene::AABBToPlane, PhysicsScene::AABBToBox, PhysicsScene::AABBToAABB,
};

PhysicsScene::PhysicsScene() {
	m_timeStep = 0.01f;
	m_accumulatedTime = 0.0f;
	m_gravity = { 0,0 };
	m_airResistance = 0;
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

		if (actorToAdd->GetPhysicsPreset() == PhysicsObject::DYNAMIC) {

			if (actorToAdd->GetShape() == PhysicsObject::ROPE) {
				Rope* rope = dynamic_cast<Rope*>(actorToAdd);

				if (rope != nullptr) {
					rope->SetGravity(m_gravity);
					rope->SetAirResistance(m_airResistance, minLinearThreshold, minAngularThreshold);
				}
			}
			if (actorToAdd->GetShape() == PhysicsObject::SOFTBODY) {
				SoftBody* softBody = dynamic_cast<SoftBody*>(actorToAdd);

				if (softBody != nullptr) {
					softBody->SetGravity(m_gravity);
					softBody->SetAirResistance(m_airResistance, minLinearThreshold, minAngularThreshold);
				}
			}
			else {
				RigidBody* dynamicObject = dynamic_cast<RigidBody*>(actorToAdd);

				if (dynamicObject != nullptr) {
					dynamicObject->SetGravity(m_gravity);
					dynamicObject->SetAirResistance(m_airResistance, minLinearThreshold, minAngularThreshold);
				}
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
				//check for collision using function pointers
				PhysicsObject* object1 = m_actors[outer];
				PhysicsObject* object2 = m_actors[inner];
				int shapeID1 = object1->GetShape();
				int shapeID2 = object2->GetShape();

				if (shapeID1 >= 0 && shapeID2 >= 0) {
					int functionIDX = (shapeID1 * PhysicsObject::SHAPE_COUNT) + shapeID2;

					fn collisionFunctionPtr = collisionFunctionArray[functionIDX];

					if (collisionFunctionPtr != nullptr) {
						collisionFunctionPtr(object1, object2);
					}
				}
				else if (shapeID1 == -1 || shapeID2 == -1) {
					if (shapeID1 == -1) {
						Rope* rope = static_cast<Rope*>(object1);

						rope->CheckForCollisions(object2);
					}
					if (shapeID2 == -1) {
						Rope* rope = static_cast<Rope*>(object2);

						rope->CheckForCollisions(object1);
					}
				}
				else if (shapeID1 == -2 || shapeID2 == -2) {
					if (shapeID1 == -2) {
						SoftBody* softBody = static_cast<SoftBody*>(object1);

						softBody->CheckForCollisions(object2);
					}
					if (shapeID2 == -2) {
						SoftBody* softBody = static_cast<SoftBody*>(object2);

						softBody->CheckForCollisions(object1);
					}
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

		if (m_actors[i]->GetPhysicsPreset() == PhysicsObject::DYNAMIC) {

			if (m_actors[i]->GetShape() == PhysicsObject::ROPE) {
				Rope* rope = dynamic_cast<Rope*>(m_actors[i]);

				if (rope != nullptr) {
					rope->SetGravity(m_gravity);
				}
			}
			if (m_actors[i]->GetShape() == PhysicsObject::SOFTBODY) {
				SoftBody* softBody = dynamic_cast<SoftBody*>(m_actors[i]);

				if (softBody != nullptr) {
					softBody->SetGravity(m_gravity);
				}
			}
			else {
				RigidBody* dynamicObject = dynamic_cast<RigidBody*>(m_actors[i]);

				if (dynamicObject != nullptr) {
					dynamicObject->SetGravity(m_gravity);
				}
			}

		}
	}
}

void PhysicsScene::SetAirResistance(float airResistance) {
	m_airResistance = airResistance;

	for (int i = 0; i < m_actors.size(); i++) {

		if (m_actors[i]->GetPhysicsPreset() == PhysicsObject::DYNAMIC) {

			if (m_actors[i]->GetShape() == PhysicsObject::ROPE) {
				Rope* rope = dynamic_cast<Rope*>(m_actors[i]);

				if (rope != nullptr) {
					rope->SetAirResistance(m_airResistance, minLinearThreshold, minAngularThreshold);
				}
			}
			if (m_actors[i]->GetShape() == PhysicsObject::SOFTBODY) {
				SoftBody* softBody = dynamic_cast<SoftBody*>(m_actors[i]);

				if (softBody != nullptr) {
					softBody->SetAirResistance(m_airResistance, minLinearThreshold, minAngularThreshold);
				}
			}
			else {
				RigidBody* dynamicObject = dynamic_cast<RigidBody*>(m_actors[i]);

				if (dynamicObject != nullptr) {
					dynamicObject->SetAirResistance(m_airResistance, minLinearThreshold, minAngularThreshold);
				}
			}

		}
	}
}

float PhysicsScene::GetTotalEnergy() {

	float totalEnergy = 0.f;

	for (int i = 0; i < m_actors.size(); i++) {
		if (m_actors[i]->GetPhysicsPreset() == PhysicsObject::DYNAMIC) {
			RigidBody* dynamicObject = dynamic_cast<RigidBody*>(m_actors[i]);

			totalEnergy += dynamicObject->GetEnergy();
		}
	}

	return totalEnergy;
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

			float magnitude = glm::dot(normal, normal);

			if (magnitude != 0) {
				normal = glm::normalize(normal);

				glm::vec2 collisionWorldLocation = firstCircle->GetPosition() + normal * firstCircle->GetRadius();

				ApplyTwoWayContactForces(firstCircle, secondCircle, normal, distance - (firstCircle->GetRadius() + secondCircle->GetRadius()));

				ResolveTwoWayCollision(firstCircle, secondCircle, normal, collisionWorldLocation);
			}
			return true;
		}
	}

	return false;
}

bool PhysicsScene::CircleToPlane(PhysicsObject* firstObject, PhysicsObject* secondObject) {

	Circle* circle = dynamic_cast<Circle*>(firstObject);
	Plane* plane = dynamic_cast<Plane*>(secondObject);

	if (circle != nullptr && plane != nullptr) {
		glm::vec2 normal = plane->GetNormal(circle->GetPosition());

		float circleToPlane = glm::dot(circle->GetPosition(), plane->GetNormal(circle->GetPosition())) - plane->GetDistance();

		float intersection = circle->GetRadius() - circleToPlane;
		float velocityOutOfPlane = glm::dot(circle->GetVelocity(), plane->GetNormal(circle->GetPosition()));

		if (intersection > 0 && velocityOutOfPlane < 0) {

			glm::vec2 collisionPos = circle->GetPosition() + (normal * -circle->GetRadius());

			ApplyOneWayContactForces(plane, circle, normal, intersection);
			ResolveOneWayCollision(plane, circle, normal, collisionPos);

			return true;
		}
	}
	return false;
}

bool PhysicsScene::CircleToBox(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	Circle* circle = dynamic_cast<Circle*>(firstObject);
	Box* box = dynamic_cast<Box*>(secondObject);

	if (box != nullptr && circle != nullptr) {
		//get closest point on circle to box relative to box position
		glm::vec2 circleRelPos = circle->GetPosition() - box->GetPosition();
		circleRelPos = glm::vec2(glm::dot(circleRelPos, box->GetLocalX()), glm::dot(circleRelPos, box->GetLocalY()));

		glm::vec2 closestPoint = circleRelPos;

		glm::vec2 extents = box->GetExtents();

		//determine if closest point intersects with box
		if (closestPoint.x < -extents.x) {
			closestPoint.x = -extents.x;
		}
		if (closestPoint.x > extents.x) {
			closestPoint.x = extents.x;
		}
		if (closestPoint.y < -extents.y) {
			closestPoint.y = -extents.y;
		}
		if (closestPoint.y > extents.y) {
			closestPoint.y = extents.y;
		}

		glm::vec2 closestPointWorldPos = box->GetPosition() + closestPoint.x * box->GetLocalX() + closestPoint.y * box->GetLocalY();

		glm::vec2 circleToBox = circle->GetPosition() - closestPointWorldPos;

		float distance = std::sqrtf(glm::dot(circleToBox, circleToBox)) - circle->GetRadius();
		float penetrationDepth = distance * -1;


		if (penetrationDepth > 0) {
			//resolve collision
			glm::vec2 direction = glm::normalize(circleToBox);
			glm::vec2 contact = closestPointWorldPos;

			ApplyTwoWayContactForces(circle, box, direction, penetrationDepth);
			ResolveTwoWayCollision(box, circle, direction, contact);
			return true;
		}
	}
	return false;
}

bool PhysicsScene::CircleToAABB(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	Circle* circle = dynamic_cast<Circle*>(firstObject);
	AABB* aabb = dynamic_cast<AABB*>(secondObject);

	if (aabb && circle) {

		glm::vec2 direction = glm::normalize(circle->GetPosition() - aabb->GetPos());

		glm::vec2 closestPoint = circle->GetPosition() - (direction * circle->GetRadius());


		if (closestPoint.x > aabb->GetMin().x && closestPoint.y > aabb->GetMin().y && closestPoint.x < aabb->GetMax().x && closestPoint.y < aabb->GetMax().y) {

			float pen;

			if (fabsf(closestPoint.x - aabb->GetPos().x) < fabsf(closestPoint.y - aabb->GetPos().y)) {
				pen = fabsf(closestPoint.x - aabb->GetPos().x);
			}
			else {
				pen = fabsf(closestPoint.y - aabb->GetPos().y);
			}


			ApplyOneWayContactForces(aabb, circle, aabb->GetNormal(circle->GetPosition()), pen);
			ResolveOneWayCollision(aabb, circle, aabb->GetNormal(circle->GetPosition()), closestPoint);
			return true;
		}
	}
	return false;
}

bool PhysicsScene::PlaneToCircle(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	Plane* plane = dynamic_cast<Plane*>(firstObject);
	Circle* circle = dynamic_cast<Circle*>(secondObject);

	if (circle != nullptr && plane != nullptr) {
		glm::vec2 normal = plane->GetNormal(circle->GetPosition());

		float circleToPlane = glm::dot(circle->GetPosition(), normal) - plane->GetDistance();

		float intersection = circle->GetRadius() - circleToPlane;
		float velocityOutOfPlane = glm::dot(circle->GetVelocity(), normal);

		if (intersection > 0 && velocityOutOfPlane < 0) {

			glm::vec2 collisionPos = circle->GetPosition() + (normal * -circle->GetRadius());

			ApplyOneWayContactForces(plane, circle, normal, intersection);
			ResolveOneWayCollision(plane, circle, normal, collisionPos);

			return true;
		}
	}
	return false;
}

bool PhysicsScene::PlaneToPlane(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	return false;
}

bool PhysicsScene::PlaneToBox(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	Plane* plane = dynamic_cast<Plane*>(firstObject);
	Box* box = dynamic_cast<Box*>(secondObject);

	if (box != nullptr && plane != nullptr) {
		int numberOfContacts = 0;
		glm::vec2 contact(0, 0);
		float contactVelocity = 0.f;
		float minPenetrationDepth = 0.f;

		glm::vec2 planeOrigin = plane->GetNormal(box->GetPosition()) * plane->GetDistance();

		//loop through all points on box
		for (float x = -box->GetExtents().x; x < box->GetWidth(); x += box->GetWidth()) {
			for (float y = -box->GetExtents().y; y < box->GetHeight(); y += box->GetHeight()) {

				//get world position of current point
				glm::vec2 worldPos = box->GetPosition() + x * box->GetLocalX() + y * box->GetLocalY();

				float distFromPlane = glm::dot(worldPos - planeOrigin, plane->GetNormal(box->GetPosition()));

				//calculate velocity of point based on box velocity and box angular velocity
				glm::vec2 displacement = x * box->GetLocalX() + y * box->GetLocalY();
				glm::vec2 pointVelocity = box->GetVelocity() + box->GetAngularVelocity() * glm::vec2(-displacement.y, displacement.x);

				//calculate point velocity in direction of normal
				float velocityOutOfPlane = glm::dot(pointVelocity, plane->GetNormal(box->GetPosition()));

				//if point is within the plane && point not moving out of plane, collision is occurring
				if (distFromPlane < 0 && velocityOutOfPlane <= 0) {
					numberOfContacts++;
					contact += worldPos;
					contactVelocity += velocityOutOfPlane;

					if (1 / distFromPlane < minPenetrationDepth) {
						minPenetrationDepth = distFromPlane * -1;
					}
				}
			}
		}

		//resolve collision if present
		if (numberOfContacts > 0) {

			ApplyOneWayContactForces(plane, box, plane->GetNormal(box->GetPosition()), minPenetrationDepth);
			ResolveOneWayCollision(plane, box, plane->GetNormal(box->GetPosition()), contact / (float)numberOfContacts);
			return true;
		}
	}
	return false;
}

bool PhysicsScene::PlaneToAABB(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	return false;
}

bool PhysicsScene::BoxToCircle(PhysicsObject* firstObject, PhysicsObject* secondObject) {

	Box* box = dynamic_cast<Box*>(firstObject);
	Circle* circle = dynamic_cast<Circle*>(secondObject);

	if (box != nullptr && circle != nullptr) {
		//get closest point on circle to box relative to box position
		glm::vec2 circleRelPos = circle->GetPosition() - box->GetPosition();
		circleRelPos = glm::vec2(glm::dot(circleRelPos, box->GetLocalX()), glm::dot(circleRelPos, box->GetLocalY()));

		glm::vec2 closestPoint = circleRelPos;

		glm::vec2 extents = box->GetExtents();

		//determine if closest point intersects with box
		if (closestPoint.x < -extents.x) {
			closestPoint.x = -extents.x;
		}
		if (closestPoint.x > extents.x) {
			closestPoint.x = extents.x;
		}
		if (closestPoint.y < -extents.y) {
			closestPoint.y = -extents.y;
		}
		if (closestPoint.y > extents.y) {
			closestPoint.y = extents.y;
		}

		glm::vec2 closestPointWorldPos = box->GetPosition() + closestPoint.x * box->GetLocalX() + closestPoint.y * box->GetLocalY();

		glm::vec2 circleToBox = circle->GetPosition() - closestPointWorldPos;

		float penetrationDepth = std::sqrtf(glm::dot(circleToBox, circleToBox)) - circle->GetRadius();

		if (penetrationDepth > 0) {
			//resolve collision
			glm::vec2 direction = glm::normalize(circleToBox);
			glm::vec2 contact = closestPointWorldPos;

			ApplyTwoWayContactForces(circle, box, direction, penetrationDepth);
			ResolveTwoWayCollision(box, circle, direction, contact);
			return true;
		}
	}
	return false;
}

bool PhysicsScene::BoxToPlane(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	Box* box = dynamic_cast<Box*>(firstObject);
	Plane* plane = dynamic_cast<Plane*>(secondObject);

	if (box != nullptr && plane != nullptr) {
		int numberOfContacts = 0;
		glm::vec2 contact(0, 0);
		float contactVelocity = 0.f;
		float minPenetrationDepth = 0.f;

		glm::vec2 planeOrigin = plane->GetNormal(box->GetPosition()) * plane->GetDistance();

		//loop through all points on box
		for (float x = -box->GetExtents().x; x < box->GetWidth(); x += box->GetWidth()) {
			for (float y = -box->GetExtents().y; y < box->GetHeight(); y += box->GetHeight()) {

				//get world position of current point
				glm::vec2 worldPos = box->GetPosition() + x * box->GetLocalX() + y * box->GetLocalY();

				float distFromPlane = glm::dot(worldPos - planeOrigin, plane->GetNormal(box->GetPosition()));

				//calculate velocity of point based on box velocity and box angular velocity
				glm::vec2 displacement = x * box->GetLocalX() + y * box->GetLocalY();
				glm::vec2 pointVelocity = box->GetVelocity() + box->GetAngularVelocity() * glm::vec2(-displacement.y, displacement.x);

				float velocityOutOfPlane = glm::dot(pointVelocity, plane->GetNormal(box->GetPosition()));

				if (distFromPlane < 0 && velocityOutOfPlane <= 0) {
					numberOfContacts++;
					contact += worldPos;
					contactVelocity += velocityOutOfPlane;

					if (1 / distFromPlane < minPenetrationDepth) {
						minPenetrationDepth = 1 / distFromPlane;
					}
				}
			}
		}

		if (numberOfContacts > 0) {
			ApplyOneWayContactForces(plane, box, plane->GetNormal(box->GetPosition()), minPenetrationDepth);
			ResolveOneWayCollision(plane, box, plane->GetNormal(box->GetPosition()), contact / (float)numberOfContacts);
			return true;
		}
	}
	return false;

}

bool PhysicsScene::BoxToBox(PhysicsObject* firstObject, PhysicsObject* secondObject) {

	Box* firstBox = dynamic_cast<Box*>(firstObject);
	Box* secondBox = dynamic_cast<Box*>(secondObject);

	if (firstBox != nullptr && secondBox != nullptr) {
		glm::vec2 boxPos = secondBox->GetPosition() - firstBox->GetPosition();
		glm::vec2 normal(0, 0);
		glm::vec2 contact(0, 0);
		int pen = 0;
		int numberOfContacts = 0;

		firstBox->CheckBoxCorners(*secondBox, contact, numberOfContacts, pen, normal);
		if (secondBox->CheckBoxCorners(*firstBox, contact, numberOfContacts, pen, normal)) {
			normal = -normal;
		}
		if (pen > 0) {
			ApplyTwoWayContactForces(firstBox, secondBox, normal, pen);
			ResolveTwoWayCollision(firstBox, secondBox, normal, contact);
			return true;
		}
	}
	return false;
}

bool PhysicsScene::BoxToAABB(PhysicsObject* firstObject, PhysicsObject* secondObject) {

	Box* box = dynamic_cast<Box*>(firstObject);
	AABB* aabb = dynamic_cast<AABB*>(secondObject);


	if (aabb && box) {

		float xExtents = aabb->GetMax().x - aabb->GetPos().x;
		float yExtents = aabb->GetMax().y - aabb->GetPos().y;


		Box alignedBox((aabb->GetPos()), { 0,0 }, { 0,0 }, 0, { xExtents, yExtents }, 1, 1, 0, 0, true, { 0, 0, 0, 0 });


		glm::vec2 boxPos = alignedBox.GetPosition() - box->GetPosition();
		glm::vec2 normal(0, 0);
		glm::vec2 contact(0, 0);
		int pen = 0;
		int numberOfContacts = 0;

		alignedBox.CheckBoxCorners(*box, contact, numberOfContacts, pen, normal);
		box->CheckBoxCorners(alignedBox, contact, numberOfContacts, pen, normal);

		if (pen > 0) {
			ApplyOneWayContactForces(aabb, box, aabb->GetNormal(box->GetPosition()), pen);
			ResolveOneWayCollision(aabb, box, aabb->GetNormal(box->GetPosition()), contact);
			return true;
		}

	}

	return false;
}

bool PhysicsScene::AABBToCircle(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	AABB* aabb = dynamic_cast<AABB*>(firstObject);
	Circle* circle = dynamic_cast<Circle*>(secondObject);

	if (aabb && circle) {

		glm::vec2 direction = glm::normalize(circle->GetPosition() - aabb->GetPos());

		glm::vec2 closestPoint = circle->GetPosition() - (direction * circle->GetRadius());


		if (closestPoint.x > aabb->GetMin().x && closestPoint.y > aabb->GetMin().y && closestPoint.x < aabb->GetMax().x && closestPoint.y < aabb->GetMax().y) {

			float pen;

			if (fabsf(closestPoint.x - aabb->GetPos().x) < fabsf(closestPoint.y - aabb->GetPos().y)) {
				pen = fabsf(closestPoint.x - aabb->GetPos().x);
			}
			else {
				pen = fabsf(closestPoint.y - aabb->GetPos().y);
			}


			ApplyOneWayContactForces(aabb, circle, aabb->GetNormal(circle->GetPosition()), pen);
			ResolveOneWayCollision(aabb, circle, aabb->GetNormal(circle->GetPosition()), closestPoint);
			return true;
		}
	}
	return false;
}

bool PhysicsScene::AABBToPlane(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	return false;
}

bool PhysicsScene::AABBToBox(PhysicsObject* firstObject, PhysicsObject* secondObject) {

	AABB* aabb = dynamic_cast<AABB*>(firstObject);
	Box* box = dynamic_cast<Box*>(secondObject);


	if (aabb && box) {

		float xExtents = aabb->GetMax().x - aabb->GetPos().x;
		float yExtents = aabb->GetMax().y - aabb->GetPos().y;


		Box alignedBox((aabb->GetPos()), { 0,0 }, { 0,0 }, 0, { xExtents, yExtents }, 1, 1, 0, 0, true, { 0, 0, 0, 0 });


		glm::vec2 boxPos = box->GetPosition() - alignedBox.GetPosition();
		glm::vec2 normal(0, 0);
		glm::vec2 contact(0, 0);
		int pen = 0;
		int numberOfContacts = 0;

		alignedBox.CheckBoxCorners(*box, contact, numberOfContacts, pen, normal);
		box->CheckBoxCorners(alignedBox, contact, numberOfContacts, pen, normal);
		
		if (pen > 0) {
			ApplyOneWayContactForces(aabb, box, aabb->GetNormal(box->GetPosition()), pen);
			ResolveOneWayCollision(aabb, box, aabb->GetNormal(box->GetPosition()), contact);
			return true;
		}

	}

	return false;
}

bool PhysicsScene::AABBToAABB(PhysicsObject* firstObject, PhysicsObject* secondObject) {
	return false;
}

void PhysicsScene::ApplyTwoWayContactForces(RigidBody* firstObject, RigidBody* secondObject, glm::vec2 collisionNormal, float penetrationDepth) {
	//collision resolution
	if (!firstObject->GetIsTrigger() && !secondObject->GetIsTrigger()) {
		if (!firstObject->GetIsKinematic() && !secondObject->GetIsKinematic()) {
			float firstMass = firstObject->GetMass();
			float secondMass = secondObject->GetMass();

			glm::vec2 firstMovementVector = (secondMass / (firstMass + secondMass)) * collisionNormal *		penetrationDepth;
			glm::vec2 secondMovementVector = (firstMass / (firstMass + secondMass)) * collisionNormal *		penetrationDepth;

			firstObject->SetPosition(firstObject->GetPosition() + firstMovementVector);
			secondObject->SetPosition(secondObject->GetPosition() - secondMovementVector);
		}
		else if (firstObject->GetIsKinematic()) {
			ApplyOneWayContactForces(firstObject, secondObject, collisionNormal, penetrationDepth);
		}
		else if (secondObject->GetIsKinematic()) {
			ApplyOneWayContactForces(secondObject, firstObject, collisionNormal, penetrationDepth);
		}

	}

}

void PhysicsScene::ApplyOneWayContactForces(PhysicsObject* staticObject, RigidBody* dynamicObject, glm::vec2 collisionNormal, float penetrationDepth) {
	if (!staticObject->GetIsTrigger() && !dynamicObject->GetIsTrigger()) {
		glm::vec2 movementVector = collisionNormal * penetrationDepth;

		dynamicObject->SetPosition(dynamicObject->GetPosition() + movementVector);
	}
}

void PhysicsScene::ResolveTwoWayCollision(RigidBody* firstObject, RigidBody* secondObject, glm::vec2 collisionNormal, glm::vec2 collisionLocation) {

	if (!firstObject->GetIsTrigger() && !secondObject->GetIsTrigger()) {

		//vector perpendicular to normal
		glm::vec2 perp(collisionNormal.y, -collisionNormal.x);

		float r1 = glm::dot(collisionLocation - firstObject->GetPosition(), -perp);
		float r2 = glm::dot(collisionLocation - secondObject->GetPosition(), perp);

		float v1 = glm::dot(firstObject->GetVelocity(), collisionNormal) - r1 * firstObject->GetAngularVelocity();
		float v2 = glm::dot(secondObject->GetVelocity(), collisionNormal) - r2 * secondObject->GetAngularVelocity();

		if (v1 > v2) {

			//calculating friction
			glm::vec2 relativeVelocity = (secondObject->GetVelocity() + secondObject->GetAngularVelocity	()) - (firstObject->GetVelocity() + firstObject->GetAngularVelocity());

			//calculate relative velocity in direction perpendicular to the normal
			glm::vec2 tangentVelocity = relativeVelocity - glm::dot(relativeVelocity, collisionNormal) *	collisionNormal;

			bool unSafe = (fabsf(tangentVelocity.x) < 1e-8 && fabsf(tangentVelocity.y) < 1e-8);

			//calculate safe normal
			if (!(unSafe)) {
				tangentVelocity = glm::normalize(tangentVelocity);
			}

			float jTangent = -glm::dot(relativeVelocity, tangentVelocity) / ((1 / firstObject->GetEffectiveMass(r1)) + (1 / secondObject->GetEffectiveMass(r2)));

			glm::vec2 frictionImpulse;

			float staticFriction = (firstObject->GetStaticFriction() + secondObject->GetStaticFriction  ())/2;
			float dynamicFriction = (firstObject->GetDynamicFriction() + secondObject->GetDynamicFriction   ()) / 2;

			float elasticity = (firstObject->GetElasticity() + secondObject->GetElasticity()) /2;

			float j = (- (1 + elasticity) * (v2 - v1)) / 
				((1 / firstObject->GetEffectiveMass(r1)) + (1 / secondObject->GetEffectiveMass(r2)));

			glm::vec2 impulse = collisionNormal * j;

			if (std::fabsf(jTangent) <= j * staticFriction) {
				frictionImpulse = jTangent * tangentVelocity;
			}
			else {
				frictionImpulse = -j * tangentVelocity * dynamicFriction;
			}

			firstObject->ApplyImpulseToActor(secondObject, impulse, collisionLocation, perp);
			firstObject->ApplyImpulseToActor(secondObject, frictionImpulse, collisionLocation,	collisionNormal);

			if (firstObject->collisionCallback != nullptr) {
				firstObject->collisionCallback(secondObject);
			}
			if (secondObject->collisionCallback != nullptr) {
				secondObject->collisionCallback(firstObject);
			}
		}
	}
	else {
		firstObject->AddObjectToTrigger(secondObject);
		secondObject->AddObjectToTrigger(firstObject);
	}
}

void PhysicsScene::ResolveOneWayCollision(StaticBody* staticObject, RigidBody* dynamicObject, glm::vec2 collisionNormal, glm::vec2 collisionLocation) {

	if (!staticObject->GetIsTrigger() && !dynamicObject->GetIsTrigger()) {

		if (glm::dot(collisionNormal, dynamicObject->GetVelocity()) >= 0) {
			return;
		}

		//define collision location in relation to dynamic object
		glm::vec2 localPointOfContact = collisionLocation - dynamicObject->GetPosition();

		//dynamic object velocity at point of contact (static object is static ergo velocity = 0)
		glm::vec2 relativeVelocity = dynamicObject->GetVelocity() + dynamicObject-> GetAngularVelocity() * glm::vec2(-localPointOfContact.y, localPointOfContact.x);

		//calculate relative velocity in direction perpendicular to the normal
		glm::vec2 tangentVelocity = relativeVelocity - glm::dot(relativeVelocity, collisionNormal) *	collisionNormal;

		bool unSafe = (fabsf(tangentVelocity.x) < 1e-8 && fabsf(tangentVelocity.y) < 1e-8);

		//calculate safe normal
		if (!(unSafe)) {
			tangentVelocity = glm::normalize(tangentVelocity);
		}

		float velocityOutOfStaticObject = glm::dot(relativeVelocity, collisionNormal);

		//collision radius (distance between point of contact and centre of mass in the direction	perpendicular to the normal)
		float r = glm::dot(localPointOfContact, glm::vec2(collisionNormal.y, -collisionNormal.x));
		float rTangent = glm::dot(localPointOfContact, glm::vec2(tangentVelocity.y, -tangentVelocity.x));
		

		float effectiveMass = dynamicObject->GetEffectiveMass(r);

		float elasticity = dynamicObject->GetElasticity();

		//j == the magnitude(strength) of the impulse
		float j = -(1 + elasticity) * velocityOutOfStaticObject * effectiveMass;

		float jTangent = -glm::dot(relativeVelocity, tangentVelocity) /  1/dynamicObject->GetMass();


		glm::vec2 frictionImpulse;

		float staticFriction = dynamicObject->GetStaticFriction();
		float dynamicFriction = dynamicObject->GetDynamicFriction();
		glm::vec2 impulse = collisionNormal * j;

		float normalForce = staticObject->GetNormalForce(effectiveMass, dynamicObject->GetAcceleration  ().y);

		if (std::fabsf(jTangent) <= staticObject->GetNormalForce(effectiveMass, dynamicObject->GetAcceleration().y)  * staticFriction) {
			frictionImpulse = jTangent * tangentVelocity;
		}
		else {
			frictionImpulse = normalForce * -tangentVelocity * dynamicFriction;
		}

		dynamicObject->ApplyImpulse(frictionImpulse, localPointOfContact);
		dynamicObject->ApplyImpulse(impulse, localPointOfContact);

		if (dynamicObject->collisionCallback != nullptr) {
			dynamicObject->collisionCallback(staticObject);
		}
	}
	else {
		staticObject->AddObjectToTrigger(dynamicObject);
		dynamicObject->AddObjectToTrigger(staticObject);
	}
}



