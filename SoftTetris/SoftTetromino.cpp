#include "SoftTetromino.h"

SoftTetromino::SoftTetromino(Tetromino shape, int rotation, glm::vec2 location) {


	glm::vec2 colour;

	m_blocks = new SoftBody * [4];

	std::vector<std::string> map = {
		"1, 1",
		"1, 1"
	};

	switch (shape)
	{
	case Tetromino::I:

		glm::vec2 blockPos = location;

		for (int i = 0; i < 4; i++) {
			m_blocks[i] = new SoftBody(map, 2.f, blockPos, 1.f, 1.f, 0.5f, 1.f, 10000.f, 5.f, colour);
			blockPos.y += 4;
		}

		ConnectBlocks(m_blocks[0], m_blocks[1], { 0, -1 });
		ConnectBlocks(m_blocks[1], m_blocks[2], { 0, -1 });
		ConnectBlocks(m_blocks[2], m_blocks[3], { 0, -1 });

		break;
	case Tetromino::J:

		for (int i = 0; i < 4; i++) {
			m_blocks[i] = new SoftBody(map, 2.f, location, 1.f, 1.f, 0.5f, 1.f, 10000.f, 5.f, colour);
		}

		ConnectBlocks(m_blocks[0], m_blocks[1], { 0, -1 });
		ConnectBlocks(m_blocks[1], m_blocks[2], { 0, -1 });
		ConnectBlocks(m_blocks[2], m_blocks[3], { -1, 0 });

		break;
	case Tetromino::L:

		for (int i = 0; i < 4; i++) {
			m_blocks[i] = new SoftBody(map, 2.f, location, 1.f, 1.f, 0.5f, 1.f, 10000.f, 5.f, colour);
		}

		ConnectBlocks(m_blocks[0], m_blocks[1], { 0, -1 });
		ConnectBlocks(m_blocks[1], m_blocks[2], { 0, -1 });
		ConnectBlocks(m_blocks[2], m_blocks[3], { 1, 0 });

		break;
	case Tetromino::O:

		for (int i = 0; i < 4; i++) {
			m_blocks[i] = new SoftBody(map, 2.f, location, 1.f, 1.f, 0.5f, 1.f, 10000.f, 5.f, colour);
		}

		ConnectBlocks(m_blocks[0], m_blocks[1], { 1, 0 });
		ConnectBlocks(m_blocks[1], m_blocks[2], { 0, -1 });
		ConnectBlocks(m_blocks[2], m_blocks[3], { -1, 0 });
		ConnectBlocks(m_blocks[3], m_blocks[1], { 0, 1 });

		break;
	case Tetromino::S:

		for (int i = 0; i < 4; i++) {
			m_blocks[i] = new SoftBody(map, 2.f, location, 1.f, 1.f, 0.5f, 1.f, 10000.f, 5.f, colour);
		}

		ConnectBlocks(m_blocks[0], m_blocks[1], { 1, 0 });
		ConnectBlocks(m_blocks[2], m_blocks[3], { 1, 0 });
		ConnectBlocks(m_blocks[0], m_blocks[3], { 0, -1 });

		break;
	case Tetromino::T:

		for (int i = 0; i < 4; i++) {
			m_blocks[i] = new SoftBody(map, 2.f, location, 1.f, 1.f, 0.5f, 1.f, 10000.f, 5.f, colour);
		}

		ConnectBlocks(m_blocks[0], m_blocks[1], { 1, 0 });
		ConnectBlocks(m_blocks[1], m_blocks[2], { 1, 0 });
		ConnectBlocks(m_blocks[1], m_blocks[3], { 0, -1 });

		break;
	case Tetromino::Z:

		for (int i = 0; i < 4; i++) {
			m_blocks[i] = new SoftBody(map, 2.f, location, 1.f, 1.f, 0.5f, 1.f, 10000.f, 5.f, colour);
		}

		ConnectBlocks(m_blocks[0], m_blocks[1], { 1, 0 });
		ConnectBlocks(m_blocks[0], m_blocks[2], { 0, -1 });
		ConnectBlocks(m_blocks[2], m_blocks[3], { 1, 0 });

		break;
	default:

		for (int i = 0; i < 4; i++) {
			m_blocks[i] = new SoftBody(map, 2.f, location, 1.f, 1.f, 0.5f, 1.f, 10000.f, 5.f, colour);
		}

		ConnectBlocks(m_blocks[0], m_blocks[1], { 1, 0 });
		ConnectBlocks(m_blocks[1], m_blocks[2], { 0, -1 });
		ConnectBlocks(m_blocks[2], m_blocks[3], { -1, 0 });
		ConnectBlocks(m_blocks[3], m_blocks[1], { 0, 1 });

		break;
	}












	//switch (shape) {
	//	//-----------I-------------
	//case Tetromino::I:
	//	switch (rotation) {
	//	case 0:
	//		asciiMap = {
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11"
	//		};
	//		break;
	//	case 1:
	//		asciiMap = {
	//			"11111111",
	//			"11111111"
	//		};
	//		break;
	//	case 2:
	//		asciiMap = {
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11"
	//		};
	//		break;
	//	case 3:
	//		asciiMap = {
	//			"11111111",
	//			"11111111"
	//		};
	//		break;
	//	default:
	//		asciiMap = {
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11",
	//			"11"
	//		};
	//		break;
	//	}
	//	break;
	//	//------------J--------------
	//case Tetromino::J:
	//	switch (rotation) {
	//	case 0:
	//		asciiMap = {
	//			"0011",
	//			"0011",
	//			"0011",
	//			"0011",
	//			"1111",
	//			"1111"
	//		};
	//		break;
	//	case 1:
	//		asciiMap = {
	//			"110000",
	//			"110000",
	//			"111111",
	//			"111111"
	//		};
	//		break;
	//	case 2:
	//		asciiMap = {
	//			"1111",
	//			"1111",
	//			"1100",
	//			"1100",
	//			"1100",
	//			"1100",
	//			
	//		};
	//		break;
	//	case 3:
	//		asciiMap = {
	//			"111111",
	//			"111111",
	//			"000011",
	//			"000011",
	//		};
	//		break;
	//	default:
	//		asciiMap = {
	//			"0011",
	//			"0011",
	//			"0011",
	//			"0011",
	//			"1111",
	//			"1111"
	//		};
	//		break;
	//	}
	//	break;
	//	//-------------L------------
	//case Tetromino::L:
	//	switch (rotation) {
	//	case 0:
	//		asciiMap = {
	//			"1100",
	//			"1100",
	//			"1100",
	//			"1100",
	//			"1111",
	//			"1111"
	//		};
	//		break;
	//	case 1:
	//		asciiMap = {
	//			"111111",
	//			"111111",
	//			"110000",
	//			"110000"
	//		};
	//		break;
	//	case 2:
	//		asciiMap = {
	//			"1111",
	//			"1111",
	//			"0011",
	//			"0011",
	//			"0011",
	//			"0011",

	//		};
	//		break;
	//	case 3:
	//		asciiMap = {
	//			"000011",
	//			"000011",
	//			"111111",
	//			"111111",
	//		};
	//		break;
	//	default:
	//		asciiMap = {
	//			"1100",
	//			"1100",
	//			"1100",
	//			"1100",
	//			"1111",
	//			"1111"
	//		};
	//		break;
	//	}
	//	break;
	//	//-------------O-------------
	//case Tetromino::O:
	//	asciiMap = {
	//			"1111",
	//			"1111",
	//			"1111",
	//			"1111"
	//	};
	//	break;
	//	//------------S--------------
	//case Tetromino::S:
	//	switch (rotation) {
	//	case 0:
	//		asciiMap = {
	//			"111100",
	//			"111100",
	//			"001111",
	//			"001111"
	//		};
	//		break;
	//	case 1:
	//		asciiMap = {
	//			"0011",
	//			"0011",
	//			"1111",
	//			"1111",
	//			"1100",
	//			"1100"
	//		};
	//		break;
	//	case 2:
	//		asciiMap = {
	//			"111100",
	//			"111100",
	//			"001111",
	//			"001111"
	//		};
	//		break;
	//	case 3:
	//		asciiMap = {
	//			"0011",
	//			"0011",
	//			"1111",
	//			"1111",
	//			"1100",
	//			"1100"
	//		};
	//		break;
	//	default:
	//		asciiMap = {
	//			"111100",
	//			"111100",
	//			"001111",
	//			"001111"
	//		};
	//		break;
	//	}
	//	break;
	//	//-------------T--------------
	//case Tetromino::T:
	//	switch (rotation) {
	//	case 0:
	//		asciiMap = {
	//			"111111",
	//			"111111",
	//			"001100",
	//			"001100"
	//		};
	//		break;
	//	case 1:
	//		asciiMap = {
	//			"0011",
	//			"0011",
	//			"1111",
	//			"1111",
	//			"0011",
	//			"0011"
	//		};
	//		break;
	//	case 2:
	//		asciiMap = {
	//			"001100",
	//			"001100",
	//			"111111",
	//			"111111"
	//		};
	//		break;
	//	case 3:
	//		asciiMap = {
	//			"1100",
	//			"1100",
	//			"1111",
	//			"1111",
	//			"1100",
	//			"1100"
	//		};
	//		break;
	//	default:
	//		asciiMap = {
	//			"111111",
	//			"111111",
	//			"001100",
	//			"001100"
	//		};
	//		break;
	//	}
	//	break;
	//	//-------------Z-------------
	//case Tetromino::Z:
	//	switch (rotation) {
	//	case 0:
	//		asciiMap = {
	//			"111100",
	//			"111100",
	//			"001111",
	//			"001111"
	//		};
	//		break;
	//	case 1:
	//		asciiMap = {
	//			"0011",
	//			"0011",
	//			"1111",
	//			"1111",
	//			"1100",
	//			"1100"
	//		};
	//		break;
	//	case 2:
	//		asciiMap = {
	//			"111100",
	//			"111100",
	//			"001111",
	//			"001111"
	//		};
	//		break;
	//	case 3:
	//		asciiMap = {
	//			"0011",
	//			"0011",
	//			"1111",
	//			"1111",
	//			"1100",
	//			"1100"
	//		};
	//		break;
	//	default:
	//		asciiMap = {
	//			"111100",
	//			"111100",
	//			"001111",
	//			"001111"
	//		};
	//		break;
	//	}
	//	break;
	//	//---------DEFAULT----------
	//default:
	//	asciiMap = {
	//			"1111",
	//			"1111",
	//			"1111",
	//			"1111"
	//	};
	//	break;
	//}
}

SoftTetromino::~SoftTetromino() {
	for (int i = 0; i < 4; i++) {
		if (m_blocks[i]) {
			delete m_blocks[i];
			m_blocks[i] = nullptr;
		}
	}
}

void SoftTetromino::Regenerate(int rowIndexDestroyed) {
	
	//int newColumnLength = m_columnLength - 2;
	//
	//Joint** newJointArray = new Joint * [newColumnLength * m_rowLength];

	//int jointIndex = 0;

	//for (int i = 0; i < m_columnLength; i++) {
	//	for (int j = 0; j < m_rowLength; j++) {
	//		if (i != rowIndexDestroyed * 2 && i != rowIndexDestroyed * 2 + 1) {
	//			newJointArray[jointIndex] = m_joints[i * m_rowLength + j];
	//			jointIndex++;
	//		}
	//		else {
	//			if (m_joints[i * m_rowLength + j] != nullptr) {
	//				delete m_joints[i * m_rowLength + j];
	//				m_joints[i * m_rowLength + j] = nullptr;
	//			}
	//		}
	//	}
	//}

	//
	//for (int j = 0; j < m_rowLength; j++) {

	//	int previousRow = rowIndexDestroyed * 2 - 1;
	//	int nextRow = rowIndexDestroyed * 2;

	//	if (newJointArray[previousRow * m_rowLength + j] != nullptr) {

	//		if (nextRow == newColumnLength) {
	//			newJointArray[previousRow * m_rowLength + j]->SetIsExternal(true);
	//		}
	//		else if (newJointArray[nextRow * m_rowLength + j] == nullptr) {
	//			newJointArray[previousRow * m_rowLength + j]->SetIsExternal(true);
	//		}
	//	}

	//	if (newJointArray[nextRow * m_rowLength + j] != nullptr) {

	//		if (nextRow == 0) {
	//			newJointArray[nextRow * m_rowLength + j]->SetIsExternal(true);
	//		}
	//		else if (newJointArray[previousRow * m_rowLength + j] == nullptr) {
	//			newJointArray[nextRow * m_rowLength + j]->SetIsExternal(true);
	//		}
	//	}

	//}
	//
	//delete m_joints;
	//m_joints = newJointArray;
	//m_currentJoints = jointIndex;
	//m_columnLength = newColumnLength;


	////delete springs array
	//for (int i = 0; i < m_currentSprings; i++) {
	//	if (m_springs[i] != nullptr) {
	//		delete m_springs[m_currentSprings];
	//		m_springs[m_currentSprings] = nullptr;
	//	}
	//}
	//delete m_springs;

	////create new springs array of adjusted size
	//m_springs = new Spring * [(m_rowLength * m_columnLength) * 10];
	//m_maxSprings = (m_rowLength * m_columnLength) * 10;

	//int springIndex = 0;

	////loop through joints in blocks of four joints
	//for (int i = 1; i < m_columnLength; i++) {

	//	for (int j = 1; j < m_rowLength; j++) {


	//		Joint* j00 = m_joints[(i - 1) * m_rowLength + (j - 1)];
	//		Joint* j01 = m_joints[(i - 1) * m_rowLength + j];
	//		Joint* j10 = m_joints[i * m_rowLength + (j - 1)];
	//		Joint* j11 = m_joints[i * m_rowLength + j];



	//		//add springs in grid

	//		//if joints present, add spring
	//		if (j00 && j01) {
	//			m_springs[springIndex] = new Spring(j00, j01, m_springCoefficient, m_springRestLength, m_damping, { 0,0,0,1 });
	//		}
	//		//otherwise, add nullptr
	//		else {
	//			m_springs[springIndex] = nullptr;
	//		}
	//		//move to next spring
	//		springIndex++;

	//		if (j00 && j10) {
	//			m_springs[springIndex] = new Spring(j00, j10, m_springCoefficient, m_springRestLength, m_damping, { 0,0,0,1 });
	//		}
	//		else {
	//			m_springs[springIndex] = nullptr;
	//		}
	//		springIndex++;

	//		if (j01 && j11) {
	//			m_springs[springIndex] = new Spring(j01, j11, m_springCoefficient, m_springRestLength, m_damping, { 0,1,0,1 });
	//		}
	//		else {
	//			m_springs[springIndex] = nullptr;
	//		}
	//		springIndex++;

	//		if (j10 && j11) {
	//			m_springs[springIndex] = new Spring(j10, j11, m_springCoefficient, m_springRestLength, m_damping, { 0,0,0,1 });
	//		}
	//		else {
	//			m_springs[springIndex] = nullptr;
	//		}
	//		springIndex++;


	//		//add springs on the diagonals

	//		if (j00 && j11) {
	//			m_springs[springIndex] = new Spring(j00, j11, m_springCoefficient, m_diagonalSpringRestLength, m_damping, { 0,0,0,1 });
	//		}
	//		else {
	//			m_springs[springIndex] = nullptr;
	//		}
	//		springIndex++;

	//		if (j10 && j01) {
	//			m_springs[springIndex] = new Spring(j10, j01, m_springCoefficient, m_diagonalSpringRestLength, m_damping, { 0,0,0,1 });
	//		}
	//		else {
	//			m_springs[springIndex] = nullptr;
	//		}
	//		springIndex++;

	//		if (i + 1 < m_columnLength) {
	//			Joint* j20 = m_joints[(i + 1) * m_rowLength + (j - 1)];

	//			if (j20 && j00) {
	//				m_springs[springIndex] = new Spring(j20, j00, m_springCoefficient, m_springRestLength * 2, m_damping, { 0,0,0,1 });
	//			}
	//			else {
	//				m_springs[springIndex] = nullptr;
	//			}
	//			springIndex++;
	//		}

	//		if (j + 1 < m_rowLength) {
	//			Joint* j02 = m_joints[(i - 1) * m_rowLength + (j + 1)];

	//			if (j02 && j00) {
	//				m_springs[springIndex] = new Spring(j02, j00, m_springCoefficient, m_springRestLength * 2, m_damping, { 0,0,0,1 });
	//			}
	//			else {
	//				m_springs[springIndex] = nullptr;
	//			}
	//			springIndex;
	//		}

	//	}
	//}
	//m_currentSprings = springIndex;

}

void SoftTetromino::FixedUpdate(float timeStep) {

}

void SoftTetromino::ConnectBlocks(SoftBody* firstBlock, SoftBody* secondBlock, glm::vec2 direction) {

	//left to right
	if (direction.x > 0 && fabsf(direction.y < 0.01)) {
		Spring* spring1 = new Spring(firstBlock->GetJoint(1), secondBlock->GetJoint(0), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring1);

		Spring* spring2 = new Spring(firstBlock->GetJoint(3), secondBlock->GetJoint(2), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring2);

		Spring* spring3 = new Spring(firstBlock->GetJoint(1), secondBlock->GetJoint(2), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring3);

		Spring* spring4 = new Spring(firstBlock->GetJoint(3), secondBlock->GetJoint(0), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring4);
	}
	//right to left
	if (direction.x < 0 && fabsf(direction.y < 0.01)) {
		Spring* spring1 = new Spring(firstBlock->GetJoint(0), secondBlock->GetJoint(1), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring1);

		Spring* spring2 = new Spring(firstBlock->GetJoint(2), secondBlock->GetJoint(3), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring2);

		Spring* spring3 = new Spring(firstBlock->GetJoint(2), secondBlock->GetJoint(1), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring3);

		Spring* spring4 = new Spring(firstBlock->GetJoint(0), secondBlock->GetJoint(3), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring4);
	}
	//up
	if (direction.y > 0 && fabsf(direction.x < 0.01)) {
		Spring* spring1 = new Spring(firstBlock->GetJoint(0), secondBlock->GetJoint(2), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring1);

		Spring* spring2 = new Spring(firstBlock->GetJoint(1), secondBlock->GetJoint(3), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring2);

		Spring* spring3 = new Spring(firstBlock->GetJoint(0), secondBlock->GetJoint(3), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring3);

		Spring* spring4 = new Spring(firstBlock->GetJoint(1), secondBlock->GetJoint(2), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring4);
	}
	//down
	if (direction.y < 0 && fabsf(direction.x < 0.01)) {
		Spring* spring1 = new Spring(firstBlock->GetJoint(2), secondBlock->GetJoint(0), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring1);

		Spring* spring2 = new Spring(firstBlock->GetJoint(3), secondBlock->GetJoint(1), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring2);

		Spring* spring3 = new Spring(firstBlock->GetJoint(3), secondBlock->GetJoint(0), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring3);

		Spring* spring4 = new Spring(firstBlock->GetJoint(2), secondBlock->GetJoint(1), 10000, 2, 0.5, m_colour);
		m_springs.push_back(spring4);
	}
}
