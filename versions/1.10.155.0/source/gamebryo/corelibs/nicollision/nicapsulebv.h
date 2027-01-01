#pragma once
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nicapsule.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiCapsuleBV;
class NiSegment;
class NiStream;
class NiTransform;

class NiCapsuleBV : public NiBoundingVolume {
public:
    static NiBoundingVolume * CreateFromStream(NiStream & stream);
    virtual void LoadBinary(NiStream & stream);
    virtual void SaveBinary(NiStream & stream);
    NiCapsuleBV(const NiCapsuleBV & kABV);
    NiCapsuleBV(float fRadius, float fExtent, NiPoint3 kCenter, NiPoint3 kAxis);
    void SetCenter(const NiPoint3 &);
    const NiPoint3 & GetCenter() const;
    void SetAxis(const NiPoint3 &);
    const NiPoint3 & GetAxis() const;
    void SetExtent(const float);
    float GetExtent() const;
    void SetRadius(const float);
    float GetRadius() const;
    virtual int Type() const;
    const NiCapsule & GetCapsule() const;
    const NiSegment & GetSegment() const;
    const NiPoint3 & GetOrigin() const;
    const NiPoint3 & GetDirection() const;
    virtual void UpdateWorldData(const NiBoundingVolume & kModelABV, const NiTransform & kWorld);
    virtual NiBoundingVolume * Create() const;
    virtual void Copy(const NiBoundingVolume & kABV);
    virtual NiBoundingVolume * Clone() const;
    virtual bool operator==(const NiBoundingVolume & kABV) const;
    virtual bool operator!=(const NiBoundingVolume & kABV) const;
    static bool CapsuleSphereTestIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1);
    static bool CapsuleCapsuleTestIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1);
    static bool CapsuleTriTestIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiPoint3 & kVert0, const NiPoint3 & kVert1, const NiPoint3 & kVert2, const NiPoint3 & kV1);
    static bool CapsuleSphereFindIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
    static bool CapsuleCapsuleFindIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
    static bool CapsuleTriFindIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiPoint3 & kVert0, const NiPoint3 & kVert1, const NiPoint3 & kVert2, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
protected:
    void CalculateCapsule();
    NiPoint3 m_kCenter;  // 0x8
    NiPoint3 m_kAxis;  // 0x14
    float m_fExtent;  // 0x20
    NiCapsule m_kCapsule;  // 0x24
};
