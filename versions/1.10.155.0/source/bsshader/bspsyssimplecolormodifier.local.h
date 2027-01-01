#pragma once
#include "gamebryo/gamebryoenums.h"

class BSGeometry;

namespace {

class CreateUniqueMaterialFunctor {
public:
    BSVisit::BSVisitControl operator()(BSGeometry *);
};

}  // namespace
