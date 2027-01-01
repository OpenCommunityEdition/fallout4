#pragma once
#include "gamebryo/corelibs/nimain/nipoint2.h"

class NiPoint3;
class TESRegionPoint;

class TESRegionPoint {
public:
    TESRegionPoint(float afX, float afY);
    TESRegionPoint(const NiPoint3 & aRP);
    TESRegionPoint(const NiPoint2 & aRP);
    TESRegionPoint(const TESRegionPoint & aRP);
    TESRegionPoint();
    float GetX() const { return Point.x; }
    float GetY() const { return Point.y; }
    void SetX(const float afX) { Point.x = afX; }
    void SetY(const float afY) { Point.y = afY; }
    const NiPoint2 & GetAsNiPoint2() const;
    NiPoint3 GetAsNiPoint3() const;
    TESRegionPoint & operator=(const NiPoint3 & aRP);
    TESRegionPoint & operator=(const NiPoint2 & aRP);
    TESRegionPoint & operator=(const TESRegionPoint & aRP);
    bool operator==(const NiPoint3 & aRP) const;
    bool operator==(const NiPoint2 & aRP) const;
    bool operator==(const TESRegionPoint & aRP) const;
    bool operator!=(const NiPoint3 & aRP) const;
    bool operator!=(const NiPoint2 & aRP) const;
    bool operator!=(const TESRegionPoint & aRP) const;
    TESRegionPoint * Copy(TESRegionPoint * apCopyInto) const;
    float GetDistance(const TESRegionPoint * apOther) const;
    float GetDistanceSquared(const TESRegionPoint * apOther) const;
    bool Collide(const TESRegionPoint * apOther, unsigned int aiRadius) const;
    static float XIntercept(const TESRegionPoint * apVertex1, const TESRegionPoint * apVertex2, float afTestY);
    static bool LineSegmentsIntersect(const TESRegionPoint * apP1, const TESRegionPoint * apP2, const TESRegionPoint * apR1, const TESRegionPoint * apR2);
    static bool PointLiesOnLine(const TESRegionPoint * apVertex1, const TESRegionPoint * apVertex2, const TESRegionPoint * apTest, float afDelta);
private:
    NiPoint2 Point;  // 0x0
};
