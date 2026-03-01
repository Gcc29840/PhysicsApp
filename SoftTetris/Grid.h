#pragma once
#include "AABB.h"

class Grid {
public:
	Grid(int rows, int columns, glm::vec2 topLeft, glm::vec2 cellSize, glm::vec4 borderColour);
	~Grid();

	void CellEnter(PhysicsObject* occupant);
	void CellExit(PhysicsObject* occupant);


protected:
	AABB** m_cells;
	int m_currentSize;
	int m_maxSize;

	PhysicsObject** m_occupants;

	int m_rows;
	int m_columns;

	glm::vec2 m_cellSize;

	glm::vec4 m_borderColour;
};

