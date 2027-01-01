#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct Segment {
    Segment(const NiPoint3 & arStart, const NiPoint3 & arEnd);
    Segment();
    void Offset(const NiPoint3 & arOffset);
    NiPoint3 Delta() const;
    NiPoint3 Start;  // 0x0
    NiPoint3 End;  // 0xc
};

struct Sphere {
    Sphere(const NiPoint3 & arCenter, float afRadius);
    Sphere();
    void Offset(const NiPoint3 &);
    NiPoint3 Center;  // 0x0
    float fRadius;  // 0xc
};
