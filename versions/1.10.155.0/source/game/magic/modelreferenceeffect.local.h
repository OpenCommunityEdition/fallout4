#pragma once
#include "gamebryo/gamebryoenums.h"

class NiAVObject;

namespace `anonymous-namespace' {

struct SetAlwaysDrawFunctor {
    BSVisit::BSVisitControl operator()(NiAVObject *);
};

}  // namespace `anonymous-namespace'
