#pragma once
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingsearcharearestrictions.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSPathingRestrictions;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSPathingRestrictions {
public:
    BSPathingRestrictions(const BSPathingRestrictions &);
    BSPathingRestrictions() {}
    ~BSPathingRestrictions() {}
    BSPathingRestrictions & operator=(const BSPathingRestrictions & arRestrictions);
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;  // 0x0
    BSPathingSearchAreaRestrictions AreaRestrictions;  // 0x8
};
