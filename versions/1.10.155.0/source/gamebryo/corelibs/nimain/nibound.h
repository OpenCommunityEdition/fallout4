#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiBound;
class NiPlane;
class NiPoint3A;
class NiStream;
class NiTransform;
template <class T> class NiTPrimitiveArray;

class NiBound {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 apPtr);
    static void operator delete(void *, void *);
    static void operator delete(void *);
    NiBound();
    void SetCenter(float, float, float);
    void SetCenter(const NiPoint3 & kCenter);
    const NiPoint3 & GetCenter() const;
    void SetRadius(float fRadius);
    float GetRadius() const;
    void SetCenterAndRadius(const NiPoint3 & kCenter, float fRadius);
    bool operator==(const NiBound & bound);
    bool operator!=(const NiBound & kBound);
    void ComputeFromData(int iQuantity, const NiPoint3A * pkData);
    void ComputeFromData(int iQuantity, const NiPoint3 * pkData);
    void Update(const NiTransform & xform);
    void Update(const NiBound & bound, const NiTransform & xform);
    void ComputeMinimalBound(NiTPrimitiveArray<const NiBound *> & kBounds);
    void Merge(const NiBound * pBound);
    int WhichSide(const NiPlane & kPlane) const;
    static bool TestIntersect(float fTime, const NiBound & kB0, const NiPoint3 & kV0, const NiBound & kB1, const NiPoint3 & kV1);
    static bool FindIntersect(float fTime, const NiBound & kB0, const NiPoint3 & kV0, const NiBound & kB1, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
    void LoadBinary(NiStream & kStream);
    void SaveBinary(NiStream & kStream);
    const NiBound & operator=(const NiBound & aRhs);
private:
    static float ms_fFuzzFactor;
    static float ms_fTolerance;
public:
    NiPoint3 m_kCenter;  // 0x0
    union {
        float m_fRadius;  // 0xc
        int m_iRadiusAsInt;  // 0xc
    };
};
