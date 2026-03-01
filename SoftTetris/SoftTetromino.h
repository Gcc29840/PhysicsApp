#pragma once
#include "SoftBody.h"

enum class Tetromino {
	I,
	J,
	L,
	O,
	S,
	T,
	Z
};

class SoftTetromino : public PhysicsObject {
public:
	SoftTetromino(Tetromino shape, int rotation, glm::vec2 location);
	~SoftTetromino();

	void Regenerate(int rowDestroyed);

	virtual void FixedUpdate(float timeStep) override;

	void ConnectBlocks(SoftBody* firstBlock, SoftBody* secondBlock, glm::vec2 direction);

private:
	SoftBody** m_blocks;
	std::vector<Spring*> m_springs;

	glm::vec4 m_colour;
};

