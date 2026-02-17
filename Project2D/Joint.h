#pragma once
#include "Circle.h"
class Joint : public Circle {
public:
	Joint();
	~Joint();



protected:
	bool m_collisionEnabled;

};

