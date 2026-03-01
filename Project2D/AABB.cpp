#include "AABB.h"
#include "glm/ext.hpp"
#include "Gizmos.h"

AABB::AABB(glm::vec2 min, glm::vec2 max, glm::vec4 colour) : StaticBody(AXIS_ALIGNED_BOX) {
    minX = min.x;
    minY = min.y;
    maxX = max.x;
    maxY = max.y;

    float xExtents = (maxX - minX)/2;
    float yExtents = (maxY - minY)/2;

    m_position = { minX + xExtents, minY + yExtents };

    m_colour = colour;
} 

AABB::~AABB() {

}

glm::vec2 AABB::GetNormal(glm::vec2 otherPos) {

    glm::vec2 localPos = otherPos - m_position;
    
    float xExtents = maxX - m_position.x;
    float yExtents = maxY - m_position.y;

    if (localPos.x > 0 && localPos.x > fabsf(localPos.y)) {
        return { 1, 0 };
    }
    if (localPos.x < 0 && localPos.x < fabsf(localPos.y)) {
        return { -1, 0 };
    }
    if (localPos.y > 0 && localPos.y > fabsf(localPos.x)) {
        return { 0, 1 };
    }
    if (localPos.y < 0 && localPos.y < fabsf(localPos.x)) {
        return { 0, -1 };
    }
    else {
        return glm::normalize(localPos);
    }

}

float AABB::GetNormalForce(float otherMass, float gravity) {
    return otherMass;
}

void AABB::Draw() {

    float xExtents = (maxX - minX) / 2;
    float yExtents = (maxY - minY) / 2;

    aie::Gizmos::add2DAABBFilled(m_position, { xExtents, yExtents }, m_colour);
}

glm::vec2 AABB::GetMin() {
    return glm::vec2(minX, minY);
}

glm::vec2 AABB::GetMax() {
    return glm::vec2(maxX, maxY);
}

glm::vec2 AABB::GetPos() {
    return m_position;
}
