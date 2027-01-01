#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
struct BSPathingSearchAreaRestrictions;

struct BSPathingSearchAreaRestrictions {
    BSPathingSearchAreaRestrictions(const BSPathingSearchAreaRestrictions &);
    BSPathingSearchAreaRestrictions(const NiPoint3 & arCenter, float afRadius);
    BSPathingSearchAreaRestrictions();
    const BSPathingSearchAreaRestrictions & operator=(const BSPathingSearchAreaRestrictions & arArea);
    bool QNoRestrictions() const;
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    NiPoint3 Center;  // 0x0
    float fRadius;  // 0xc
};
