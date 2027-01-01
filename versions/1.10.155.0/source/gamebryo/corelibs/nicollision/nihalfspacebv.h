#pragma once
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiHalfSpaceBV;
class NiStream;
class NiTransform;

class NiHalfSpaceBV : public NiBoundingVolume {
public:
    static NiBoundingVolume * CreateFromStream(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    NiHalfSpaceBV(const NiHalfSpaceBV & kABV);
    NiHalfSpaceBV(const NiPoint3 & kPoint, const NiPoint3 & kNormal);
    void SetCenter(NiPoint3 &);
    const NiPoint3 & GetCenter() const;
    void SetNormal(NiPoint3 &);
    const NiPoint3 & GetNormal() const;
    virtual int Type() const;
    void SetPlane(const NiPlane & kPlane);
    const NiPlane & GetPlane() const;
    virtual void UpdateWorldData(const NiBoundingVolume & kModelABV, const NiTransform & kWorld);
    virtual NiBoundingVolume * Create() const;
    virtual void Copy(const NiBoundingVolume & kABV);
    virtual NiBoundingVolume * Clone() const;
    virtual bool operator==(const NiBoundingVolume & kABV) const;
    virtual bool operator!=(const NiBoundingVolume & kABV) const;
    static bool HalfSpaceSphereTestIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1);
    static bool HalfSpaceBoxTestIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1);
    static bool HalfSpaceCapsuleTestIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1);
    static bool HalfSpaceHalfSpaceTestIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1);
    static bool HalfSpaceTriTestIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiPoint3 & kVert0, const NiPoint3 & kVert1, const NiPoint3 & kVert2, const NiPoint3 & kV1);
    static bool HalfSpaceSphereFindIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
    static bool HalfSpaceBoxFindIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
    static bool HalfSpaceCapsuleFindIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
    static bool HalfSpaceHalfSpaceFindIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiBoundingVolume & kABV1, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
    static bool HalfSpaceTriFindIntersect(float fTime, const NiBoundingVolume & kABV0, const NiPoint3 & kV0, const NiPoint3 & kVert0, const NiPoint3 & kVert1, const NiPoint3 & kVert2, const NiPoint3 & kV1, float & fIntrTime, NiPoint3 & kIntrPt, bool bCalcNormals, NiPoint3 & kNormal0, NiPoint3 & kNormal1);
protected:
    NiPlane m_kPlane;  // 0x8
    NiPoint3 m_kCenter;  // 0x18
};
