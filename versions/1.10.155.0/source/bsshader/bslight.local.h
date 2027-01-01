#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSGeometry;

class NoRefGeometryPtr : public NiPointer<BSGeometry> {
public:
    void SetObj(BSGeometry *);
};
