#include "StaticBody.h"

StaticBody::StaticBody(ShapeType shape) : PhysicsObject(shape, STATIC) {

}

StaticBody::~StaticBody() {
}
