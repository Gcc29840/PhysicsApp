#include "Grid.h"

Grid::Grid(int rows, int columns, glm::vec2 topLeft, glm::vec2 cellSize, glm::vec4 borderColour) {
	m_rows = rows;
	m_columns = columns;
	m_borderColour = borderColour;

	m_currentSize = rows * columns;
	m_maxSize = (rows * 2) * (columns * 2);

	m_occupants = new PhysicsObject*[m_currentSize];

	m_cells = new AABB * [m_maxSize];

	glm::vec2 min = topLeft;
	glm::vec2 max = { topLeft.x + cellSize.x, topLeft.y + cellSize.y };
	

	for (int i = 0; i < m_rows; i++) {
		for (int j = 0; j < m_columns; j++) {
			m_cells[i * m_columns + j] = new AABB(min, max, m_borderColour);

			m_cells[i * m_columns + j]->SetIsTrigger(true);
			m_cells[i * m_columns + j]->SetTriggerEnter();


			min.x += cellSize.x;
			max.x += cellSize.x;
		}

		min = topLeft;
		min.y += cellSize.y;
		glm::vec2 max = { min.x + cellSize.x, min.y + cellSize.y };
	}
}

void Grid::CellEnter(PhysicsObject* occupant) {
	glm::vec2 distance;

	for (int i = 0; i < m_currentSize; i++) {
		if (m_cells[i]);
	}
}
