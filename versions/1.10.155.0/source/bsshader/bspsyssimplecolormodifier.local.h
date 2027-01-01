#pragma once
#include "gamebryo/gamebryoenums.h"

class BSGeometry;

namespace `anonymous-namespace' {

class CreateUniqueMaterialFunctor {
public:
    BSVisit::BSVisitControl operator()(BSGeometry *);
};

}  // namespace `anonymous-namespace'
