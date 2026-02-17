#include "Plane.h"
#include "Gizmos.h"
#include <cmath>

Plane::Plane(glm::vec2 normal, float distance) : StaticBody(PLANE) {
	m_normal = normal;
	m_distanceToOrigin = distance;
	m_colour = glm::vec4(1, 1, 1, 1);

	m_localY = m_normal;
	m_localX = glm::vec2(-m_normal.y, m_normal.x);
}

Plane::~Plane() {

}

void Plane::FixedUpdate(float timeStep) {

}

void Plane::Draw() {
	float lineSegmentLength = 300;
	glm::vec2 centrePoint = m_normal * m_distanceToOrigin;
	glm::vec2 parallel = glm::vec2(m_normal.y, -m_normal.x);
	glm::vec4 colourFade = m_colour;
	colourFade.a = 0;

	glm::vec2 start = centrePoint + (parallel * lineSegmentLength);
	glm::vec2 end = centrePoint - (parallel * lineSegmentLength);

	aie::Gizmos::add2DTri(start, end, start - m_normal * 10.f, m_colour, m_colour, colourFade);
	aie::Gizmos::add2DTri(end, end - m_normal * 10.f, start - m_normal * 10.f, m_colour, colourFade, colourFade);
}

void Plane::ResetPosition() {

}

float Plane::GetNormalForce(float mass, float gravity) {
	glm::vec2 perp = glm::vec2(-m_normal.y, m_normal.x);

	if (perp.y <= 1e-8) {
		return mass;
	}


	float hypoteneuse = std::sqrt((perp.x + perp.x) + (perp.y * perp.y));

	float cos = perp.x / hypoteneuse;

	return mass * gravity * cos;
}

