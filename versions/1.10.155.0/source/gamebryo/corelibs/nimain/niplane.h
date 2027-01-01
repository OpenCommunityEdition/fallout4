#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiPlane;
class NiStream;

class NiPlane {
public:
    NiPlane(const NiPoint3 & kP0, const NiPoint3 & kP1, const NiPoint3 & kP2);
    NiPlane(const NiPoint3 & kNormal, const NiPoint3 & fConstant);
    NiPlane(const NiPoint3 & kNormal, float fConstant);
    NiPlane();
    bool operator==(const NiPlane & kPlane);
    bool operator!=(const NiPlane & kPlane);
    NiPlane operator-() const;
    static int WhichSideDistance(float afDistance);
    void SetNormal(const NiPoint3 & kNormal);
    const NiPoint3 & GetNormal() const;
    void SetConstant(float fConstant);
    float GetConstant() const;
    float Distance(const NiPoint3 & kPoint) const;
    int WhichSide(const NiPoint3 &, float) const;
    int WhichSide(const NiPoint3 & kPoint) const;
    void LoadBinary(NiStream & stream);
    void SaveBinary(NiStream & stream);
    NiPoint3 m_kNormal;  // 0x0
    float m_fConstant;  // 0xc
};
