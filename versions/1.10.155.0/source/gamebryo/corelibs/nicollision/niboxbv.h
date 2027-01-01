#pragma once
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nibox.h"

class NiBoxBV;
class NiPoint3;
class NiStream;
class NiTransform;

class NiBoxBV : public NiBoundingVolume {
public:
    static NiBoundingVolume *CreateFromStream(NiStream &kStream);
    virtual void LoadBinary(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    NiBoxBV(const NiBoxBV &kABV);
    NiBoxBV(const NiPoint3 &kExtent, const NiPoint3 &kCenter, const NiPoint3 &kXAvis, const NiPoint3 &kYAvis, const NiPoint3 &kZAxis);
    void SetCenter(const NiPoint3 &kCenter) {
        m_kBox.m_kCenter.x = kCenter.x;
        m_kBox.m_kCenter.y = kCenter.y;
        m_kBox.m_kCenter.z = kCenter.z;
    }
    const NiPoint3 &GetCenter() const;
    void SetAxis(int iWhich, const NiPoint3 &kAxis);
    const NiPoint3 &GetAxis(int iWhich) const;
    const NiPoint3 *GetAxes() const { return m_kBox.m_akAxis; }
    void SetExtent(int iWhich, float fExtent);
    float GetExtent(int iWhich) const;
    const float *GetExtents() const { return m_kBox.m_afExtent; }
    virtual int Type() const { return 1; }
    void SetBox(const NiBox &kBox);
    const NiBox &GetBox() const { return m_kBox; }
    virtual void UpdateWorldData(const NiBoundingVolume &kModelABV, const NiTransform &kWorld);
    virtual NiBoundingVolume *Create() const;
    virtual void Copy(const NiBoundingVolume &kABV);
    virtual NiBoundingVolume *Clone() const;
    virtual bool operator==(const NiBoundingVolume &kABV) const;
    virtual bool operator!=(const NiBoundingVolume &kABV) const;
#ifdef BETAVERSION
    virtual void AddViewerStrings(const char *, NiTPrimitiveArray<const char *> *pkStrings) const;
#endif
    static bool BoxSphereTestIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kV0, const NiBoundingVolume &kBV1, const NiPoint3 &kV1);
    static bool BoxBoxTestIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kV0, const NiBoundingVolume &kBV1, const NiPoint3 &kV1);
    static bool BoxCapsuleTestIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kV0, const NiBoundingVolume &kBV1, const NiPoint3 &kV1);
    static bool BoxTriTestIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kV0, const NiPoint3 &kVert0, const NiPoint3 &kVert1, const NiPoint3 &kVert2, const NiPoint3 &kV1);
    static bool BoxSphereFindIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kV0, const NiBoundingVolume &kBV1, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static bool BoxBoxFindIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kV0, const NiBoundingVolume &kBV1, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static bool BoxCapsuleFindIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kV0, const NiBoundingVolume &kBV1, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static bool BoxTriFindIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kV0, const NiPoint3 &kVert0, const NiPoint3 &kVert1, const NiPoint3 &kVert2, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    NiPoint3 GetNormal(int iSign0, int iSign1, int iSign2, const NiPoint3 kVelocity) const;
protected:
    static void RefinePoint(float fTime, const NiBoxBV *pkBBV0, const NiPoint3 *pkV0, const NiBoxBV *pkBBV1, const NiPoint3 *pkV1, float &fIntrTime, NiPoint3 &kIntrPt0);
    NiBox m_kBox;
};

#include "gamebryo/corelibs/nicollision/niboxbv.inl"
