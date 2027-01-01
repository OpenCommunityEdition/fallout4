#pragma once
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nisphere.h"

class NiPoint3;
class NiSphereBV;
class NiStream;
class NiTransform;

class NiSphereBV : public NiBoundingVolume {
public:
    static NiBoundingVolume * CreateFromStream(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    NiSphereBV(const NiSphereBV & kABV);
    NiSphereBV(const float fRadius, const NiPoint3 & kCenter);
    void SetSphere(const NiSphere & kSphere);
    const NiSphere & GetSphere() const;
    void SetCenter(const NiPoint3 & kCenter);
    const NiPoint3 & GetCenter() const;
    void SetRadius(float fRadius);
    float GetRadius() const;
    virtual int Type() const;
    static NiBoundingVolume * ConvertLozengeToSphereBoundingVolume(NiStream & kStream);
    virtual void UpdateWorldData(const NiBoundingVolume & kModelABV, const NiTransform & kWorld);
    virtual NiBoundingVolume * Create() const;
    virtual void Copy(const NiBoundingVolume & kABV);
    virtual NiBoundingVolume * Clone() const;
    virtual bool operator==(const NiBoundingVolume & kABV) const;
    virtual bool operator!=(const NiBoundingVolume & kABV) const;
    static bool SphereSphereTestIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1);
    static bool SphereTriTestIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiPoint3 & kVert0, const NiPoint3 & kVert1, const NiPoint3 & kVert2, const NiPoint3 & kV1);
    static bool SphereSphereFindIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
    static bool SphereTriFindIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiPoint3 & kVert0, const NiPoint3 & kVert1, const NiPoint3 & kVert2, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
protected:
    NiSphere m_kSphere;  // 0x8
};
