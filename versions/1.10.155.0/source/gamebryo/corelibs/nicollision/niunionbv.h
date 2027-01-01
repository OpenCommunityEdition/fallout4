#pragma once
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class NiPoint3;
class NiStream;
class NiTransform;
class NiUnionBV;

class NiUnionBV : public NiBoundingVolume {
public:
    static NiBoundingVolume *CreateFromStream(NiStream &stream);
    virtual void LoadBinary(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    NiUnionBV(const NiUnionBV &kABV);
    NiUnionBV();
    virtual ~NiUnionBV();
    void AddBoundingVolume(NiBoundingVolume *pkABV);
    void RemoveBoundingVolume(NiBoundingVolume *pkABV);
    void RemoveAllBoundingVolumes();
    unsigned int GetSize() const { return m_kBoundingVolume.GetSize(); }
    const NiBoundingVolume *GetBoundingVolume(unsigned int i) const { return i < m_kBoundingVolume.GetSize() ? m_kBoundingVolume.GetAt(i) : nullptr; }
    virtual unsigned int WhichObjectIntersect() const { return m_uiWhichObjectIntersect; }
    virtual int Type() const { return 4; }
    virtual void UpdateWorldData(const NiBoundingVolume &kModelABV, const NiTransform &kWorld);
    virtual NiBoundingVolume *Create() const;
    virtual void Copy(const NiBoundingVolume &kABV);
    virtual NiBoundingVolume *Clone() const;
    virtual bool operator==(const NiBoundingVolume &kABV) const;
    virtual bool operator!=(const NiBoundingVolume &kABV) const;
#ifdef BETAVERSION
    virtual void AddViewerStrings(const char *, NiTPrimitiveArray<const char *> *pkStrings) const;
#endif
    static bool UnionOtherTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1);
    static bool UnionUnionTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1);
    static bool UnionTriTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiPoint3 &kVert0, const NiPoint3 &kVert1, const NiPoint3 &kVert2, const NiPoint3 &kV1);
    static bool UnionOtherFindIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static bool UnionUnionFindIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiBoundingVolume &kABV1, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static bool UnionTriFindIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0, const NiPoint3 &kVert0, const NiPoint3 &kVert1, const NiPoint3 &kVert2, const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
protected:
    NiTPrimitiveArray<NiBoundingVolume *> m_kBoundingVolume;
    unsigned int m_uiWhichObjectIntersect;
};
