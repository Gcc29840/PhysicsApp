#include "RigidBody.h"

RigidBody::RigidBody(ShapeType shapeID, glm::vec2 position, glm::vec2 velocity, glm::vec2 acceleration, float orientation, float mass) : PhysicsObject(shapeID) {

}

RigidBody::~RigidBody() {

}

void RigidBody::FixedUpdate(float timeStep)
{
}

void RigidBody::ApplyImpulse(glm::vec2 impulse)
{
}

void RigidBody::ApplyImpulseToActor(RigidBody* otherActor, glm::vec2 impulse)
{
}
