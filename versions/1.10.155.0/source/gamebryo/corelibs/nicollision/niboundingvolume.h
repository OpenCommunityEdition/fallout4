#pragma once

class NiBound;
class NiBoundingVolume;
class NiPoint3;
class NiStream;
class NiTransform;
#ifdef BETAVERSION
template <class T> class NiTPrimitiveArray;
#endif

class NiBoundingVolume {
public:
    enum BoundType {
        BASE_BV = -1,
        SPHERE_BV,
        BOX_BV,
        CAPSULE_BV,
        LOZENGE_BV,
        UNION_BV,
        HALFSPACE_BV,
        MAXTYPE_BV,
    };
    typedef NiBoundingVolume *(*CreateFunction)(NiStream &);
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &kStream);
    virtual ~NiBoundingVolume() {}
    virtual int Type() const { return -1; }
    virtual unsigned int WhichObjectIntersect() const { return 0; }
    virtual void UpdateWorldData(const NiBoundingVolume &, const NiTransform &) = 0;
    virtual NiBoundingVolume *Create() const = 0;
    virtual NiBoundingVolume *Clone() const = 0;
    virtual void Copy(const NiBoundingVolume &) = 0;
    virtual bool operator==(const NiBoundingVolume &) const = 0;
    virtual bool operator!=(const NiBoundingVolume &) const = 0;
#ifdef BETAVERSION
    virtual void AddViewerStrings(const char *, NiTPrimitiveArray<const char *> *pkStrings) const = 0;
#endif
    static NiBoundingVolume *CreateFromStream(NiStream &kStream);
    static NiBoundingVolume *(*GetCreateFunction(unsigned int))(NiStream &);
    static bool TestIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kVel0, const NiBoundingVolume &kBV1, const NiPoint3 &kVel1);
    static bool FindIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kVel0, const NiBoundingVolume &kBV1, const NiPoint3 &kVel1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static bool TestTriIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kVel0, const NiPoint3 &kVert0, const NiPoint3 &kVert1, const NiPoint3 &kVert2, const NiPoint3 &kVel1);
    static bool FindTriIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kVel0, const NiPoint3 &kVert0, const NiPoint3 &kVert1, const NiPoint3 &kVert2, const NiPoint3 &kVel1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
    static NiBoundingVolume *ConvertToSphereBV_Fast(const NiBound &kBound);
    static NiBoundingVolume *ConvertToSphereBV_Safe(const NiBound &kBound);
    static NiBoundingVolume *ConvertToBoxBV(unsigned short usQuantity, const NiPoint3 *pkVertex);
protected:
    static bool (** ms_pfnTestFuncTable)(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool (** ms_pfnFindFuncTable)(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    static bool (** ms_pfnTriTestFuncTable)(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool (** ms_pfnTriFindFuncTable)(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    static NiBoundingVolume *(*ms_pfnConvertToSphereBV_Fast)(float, const NiPoint3 &);
    static NiBoundingVolume *(*ms_pfnConvertToSphereBV_Safe)(float, const NiPoint3 &);
    static NiBoundingVolume *(*ms_pfnConvertToBoxBV)(unsigned short, const NiPoint3 *);
    static NiBoundingVolume *(*ms_apfnLoaders[6])(NiStream &);
};
