#include "PhysicsScene.h"
#include "PhysicsObject.h"

PhysicsScene::PhysicsScene() {
	m_timeStep = 0.01f;
	m_accumulatedTime = 0.0f;
	m_gravity = { 0,0 };
}

PhysicsScene::~PhysicsScene() {

}

void PhysicsScene::AddActor(PhysicsObject* actorToAdd) {
	if ((std::find(m_actors.begin(), m_actors.end(), actorToAdd) == m_actors.end())) {
		m_actors.push_back(actorToAdd);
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
	}
}

void PhysicsScene::Draw() {

	for (int i = 0; i < m_actors.size(); i++) {
		m_actors[i]->Draw();
	}
}

