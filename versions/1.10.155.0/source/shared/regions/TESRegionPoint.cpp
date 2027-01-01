#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/regions/tesregionpoint.h"

TESRegionPoint::TESRegionPoint(const NiPoint2 &aRP) : Point(aRP) {}

TESRegionPoint::TESRegionPoint(const NiPoint3 &aRP) {
    Point.x = aRP.x;
    Point.y = aRP.y;
}

TESRegionPoint::TESRegionPoint(float afX, float afY) {
    Point.x = afX;
    Point.y = afY;
}

NiPoint3 TESRegionPoint::GetAsNiPoint3() const {
    return NiPoint3(Point.x, Point.y, 0.0f);
}

TESRegionPoint &TESRegionPoint::operator=(const TESRegionPoint &aRP) {
    Point.x = aRP.Point.x;
    Point.y = aRP.Point.y;
    return *this;
}

TESRegionPoint &TESRegionPoint::operator=(const NiPoint2 &aRP) {
    Point = aRP;
    return *this;
}

TESRegionPoint &TESRegionPoint::operator=(const NiPoint3 &aRP) {
    Point.x = aRP.x;
    Point.y = aRP.y;
    return *this;
}

float TESRegionPoint::XIntercept(const TESRegionPoint *apVertex1, const TESRegionPoint *apVertex2, float afTestY) {
    if (apVertex1 && apVertex2)
        return apVertex2->Point.x - (apVertex1->Point.x - apVertex2->Point.x) / (apVertex1->Point.y - apVertex2->Point.y) * (apVertex2->Point.y - afTestY);
    return 0.0f;
}
