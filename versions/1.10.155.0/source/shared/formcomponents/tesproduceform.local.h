#pragma once
#include "gamebryo/gamebryoenums.h"

class BSGeometry;

namespace `anonymous-namespace' {

struct FloraAlphaTestSetter {
private:
    FloraAlphaTestSetter();
public:
    FloraAlphaTestSetter(bool);
    BSVisit::BSVisitControl operator()(BSGeometry *);
private:
    bool bEmpty;  // 0x0
};

}  // namespace `anonymous-namespace'
