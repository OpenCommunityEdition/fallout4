#include "shared/misc/gridarray.h"

GridArray::GridArray() {}

GridArray::~GridArray() {}

void GridArray::Init() {
    iCenterY = -10000;
    iCenterX = -10000;
}

void GridArray::KillAll() {
    DetachAll();
}
