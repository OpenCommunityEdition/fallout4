#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct BSPathingSplineKey;

struct BSPathingSplineKey {
    BSPathingSplineKey(const NiPoint3 & aLocation, const NiPoint3 & aTangent) {
        Location.x = aLocation.x;
        Location.y = aLocation.y;
        Location.z = aLocation.z;
        Tangent.x = aTangent.x;
        Tangent.y = aTangent.y;
        Tangent.z = aTangent.z;
    }
    BSPathingSplineKey(const BSPathingSplineKey &);
    BSPathingSplineKey();
    BSPathingSplineKey & operator=(const BSPathingSplineKey &);
    NiPoint3 Location;  // 0x0
    NiPoint3 Tangent;  // 0xc
};

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
        SqrLengthFromPointFunctor(const BSPathingSpline::SqrLengthFromPointFunctor & arPoint);
    public:
        SqrLengthFromPointFunctor(const NiPoint3 & arPoint) : rPoint(arPoint) {}
        float SqrLength(const NiPoint3 & arLocation) const { return (arLocation - rPoint).SqrLength(); }
    private:
        const BSPathingSpline::SqrLengthFromPointFunctor & operator=(const BSPathingSpline::SqrLengthFromPointFunctor &);
        const NiPoint3 & rPoint;  // 0x0
    };
    BSPathingSpline();
    ~BSPathingSpline() {}
    void SetKeys(const NiPoint3 & arLocation1, const NiPoint3 & arTangent1, const NiPoint3 & arLocation2, const NiPoint3 & arTangent2, bool ab3DSpace);
    void SetKeys(const BSPathingSplineKey & arKey1, const BSPathingSplineKey & arKey2, bool ab3DSpace) {
        SetKeys(arKey1.Location, arKey1.Tangent, arKey2.Location, arKey2.Tangent, ab3DSpace);
    }
    void Interpolate(float afParameter, NiPoint3 & arOutPoint);
    bool FindPointOnSpline(float afStartParameter, float afDistance, bool abForward, float & arfReturnParameter, NiPoint3 & arReturnPoint, float afEpsilon);
    void FindTangentOnSpline(float afParameter, NiPoint3 & arReturnTangent) const;
    void FindTangentAndAccelerationOnSpline(float afParameter, NiPoint3 & arReturnTangent, NiPoint3 & arReturnAcc) const;
    float FindCurvatureOnSpline(float afParameter) const;
    float ApproxLength(float afStartParam, float afEndParam, unsigned int aiSubdivisions);
    float ApproxXYLength(float afStartParam, float afEndParam, unsigned int aiSubdivisions);
private:
    static const float fPickFirstParameterDistanceMultiplierSC;
    static const float fCoarseParameterEpsilonMultiplierSC;
    static const float fFineParameterEpsilonMultiplierSC;
    static const float fMinParameterEpsilonSC;
    static const float fMaxParameterEpsilonSC;
    NiPoint3 c3;  // 0x0
    NiPoint3 c2;  // 0xc
    NiPoint3 c1;  // 0x18
    NiPoint3 c0;  // 0x24
    NiPoint3 SplineDelta;  // 0x30
    float fOneOverDeltaSqrXYLength;  // 0x3c
};
