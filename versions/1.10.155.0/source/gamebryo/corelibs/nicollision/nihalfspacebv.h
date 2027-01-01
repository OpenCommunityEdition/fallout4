#pragma once
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiHalfSpaceBV;
class NiStream;
class NiTransform;

class NiHalfSpaceBV : public NiBoundingVolume {
public:
    static NiBoundingVolume *CreateFromStream(NiStream &kStream);
    virtual void LoadBinary(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    NiHalfSpaceBV(const NiHalfSpaceBV &kABV);
    NiHalfSpaceBV(const NiPoint3 &kPoint, const NiPoint3 &kNormal);
    void SetCenter(NiPoint3 &);
    const NiPoint3 &GetCenter() const { return m_kCenter; }
    void SetNormal(NiPoint3 &);
    const NiPoint3 &GetNormal() const;
    virtual int Type() const { return 5; }
    void SetPlane(const NiPlane &kPlane);
    const NiPlane &GetPlane() const { return m_kPlane; }
    virtual void UpdateWorldData(const NiBoundingVolume &kModelABV, const NiTransform &kWorld);
    virtual NiBoundingVolume *Create() const;
    virtual void Copy(const NiBoundingVolume &kABV);
    virtual NiBoundingVolume *Clone() const;
    virtual bool operator==(const NiBoundingVolume &kABV) const;
    virtual bool operator!=(const NiBoundingVolume &kABV) const;
#ifdef BETAVERSION
    virtual void AddViewerStrings(const char *, NiTPrimitiveArray<const char *> *pkStrings) const;
#endif
    static bool HalfSpaceSphereTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1);
    static bool HalfSpaceBoxTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1);
    static bool HalfSpaceCapsuleTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1);
    static bool HalfSpaceHalfSpaceTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1);
    static bool HalfSpaceTriTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiPoint3 &kVert0, const NiPoint3 &kVert1, const NiPoint3 &kVert2, const NiPoint3 &kV1);
    static bool HalfSpaceSphereFindIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static bool HalfSpaceBoxFindIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static bool HalfSpaceCapsuleFindIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static bool HalfSpaceHalfSpaceFindIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static bool HalfSpaceTriFindIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiPoint3 &kVert0, const NiPoint3 &kVert1, const NiPoint3 &kVert2, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
protected:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

#include "gamebryo/corelibs/nicollision/nihalfspacebv.inl"
