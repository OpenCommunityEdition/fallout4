#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct Segment {
    Segment(const NiPoint3 & arStart, const NiPoint3 & arEnd) {
        Start.x = arStart.x;
        Start.y = arStart.y;
        Start.z = arStart.z;
        End.x = arEnd.x;
        End.y = arEnd.y;
        End.z = arEnd.z;
    }
    Segment() {}
    void Offset(const NiPoint3 & arOffset) {
        Start += arOffset;
        End += arOffset;
    }
    NiPoint3 Delta() const { return NiPoint3(End.x - Start.x, End.y - Start.y, End.z - Start.z); }
    NiPoint3 Start;  // 0x0
    NiPoint3 End;  // 0xc
};

struct Sphere {
    Sphere(const NiPoint3 & arCenter, float afRadius) {
        Center.x = arCenter.x;
        Center.y = arCenter.y;
        Center.z = arCenter.z;
        fRadius = afRadius;
    }
    Sphere() {}
    void Offset(const NiPoint3 &);
    NiPoint3 Center;  // 0x0
    float fRadius;  // 0xc
};
