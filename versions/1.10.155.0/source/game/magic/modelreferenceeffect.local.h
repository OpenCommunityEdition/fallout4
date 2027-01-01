#pragma once
#include "gamebryo/gamebryoenums.h"

class NiAVObject;

namespace {

struct SetAlwaysDrawFunctor {
    BSVisit::BSVisitControl operator()(NiAVObject *);
};

}  // namespace
