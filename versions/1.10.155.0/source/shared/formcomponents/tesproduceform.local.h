#pragma once
#include "gamebryo/gamebryoenums.h"

class BSGeometry;

namespace {

struct FloraAlphaTestSetter {
private:
    FloraAlphaTestSetter();
public:
    FloraAlphaTestSetter(bool);
    BSVisit::BSVisitControl operator()(BSGeometry *);
private:
    bool bEmpty;
};

}
