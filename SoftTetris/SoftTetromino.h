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

class SoftTetromino : public SoftBody {
public:
	SoftTetromino(Tetromino shape);
	~SoftTetromino();

private:

};

