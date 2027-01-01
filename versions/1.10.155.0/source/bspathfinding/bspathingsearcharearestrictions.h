#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
struct BSPathingSearchAreaRestrictions;

struct BSPathingSearchAreaRestrictions {
    BSPathingSearchAreaRestrictions(const BSPathingSearchAreaRestrictions &);
    BSPathingSearchAreaRestrictions(const NiPoint3 & arCenter, float afRadius) {
        Center.x = arCenter.x;
        Center.y = arCenter.y;
        Center.z = arCenter.z;
        fRadius = afRadius;
    }
    BSPathingSearchAreaRestrictions() : Center(NiPoint3::INFINITY_POINT3), fRadius(FLT_MAX) {}
    const BSPathingSearchAreaRestrictions & operator=(const BSPathingSearchAreaRestrictions & arArea) {
        Center.x = arArea.Center.x;
        Center.y = arArea.Center.y;
        Center.z = arArea.Center.z;
        fRadius = arArea.fRadius;
        return *this;
    }
    bool QNoRestrictions() const { return FLT_MAX == fRadius; }
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    NiPoint3 Center;  // 0x0
    float fRadius;  // 0xc
};
