#pragma once
#include "gamebryo/gamebryoenums.h"

class NiAVObject;
class bhkNPCollisionObject;

namespace {

struct FindCollisionObjectFunctor {
    FindCollisionObjectFunctor();
    BSVisit::BSVisitControl operator()(NiAVObject *);
    bhkNPCollisionObject * pFound;  // 0x0
};

}  // namespace
