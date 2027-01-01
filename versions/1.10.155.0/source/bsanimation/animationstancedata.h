#pragma once
#ifdef BETAVERSION
#include <windows.h>
#endif
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiBinaryStream;
class NiPoint3;
class hkQsTransformf;
struct AnimationBoneTransformData;
template <class T, class U> class BSTArray;
template <class T, class U> class BSTPoint2;
template <class T, class U> struct BSTTuple;
template <class T> class AnimationStanceFireLocationData;
template <class T> class AnimationStanceNodeLocationData;
template <class T> class BSTPointDefaultOps;

struct AnimationBoneTransformData {
    AnimationBoneTransformData();
    BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator> TransformArray;  // 0x0
    BSFixedString BoneName;  // 0x18
};

struct AnimationBoneTransform {
    NiQuaternion Rotation;  // 0x0
    NiPoint3 Translation;  // 0x10
};

class IAnimationStanceData : public BSIntrusiveRefCounted {
public:
    enum NODE_LOCATIONS {
        HEAD,
        TORSO,
        DIRECT_AT,
        NODE_LOCATION_COUNT,
    };
    virtual ~IAnimationStanceData();
    virtual void AddNodeLocationData(unsigned int, const AnimationBoneTransformData *) = 0;
    virtual unsigned int AddFireLocationData(unsigned int, const AnimationBoneTransformData &, const BSTPoint2<char, BSTPointDefaultOps<char> > &, const BSTPoint2<float, BSTPointDefaultOps<float> > &, const BSTPoint2<float, BSTPointDefaultOps<float> > &) = 0;
    virtual void AddFireLocationData(unsigned int, const BSTPoint2<char, BSTPointDefaultOps<char> > &, const AnimationBoneTransformData &) = 0;
    virtual void GenerateNodeLocationDataArray(const NiAVObject *, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator> &) = 0;
    virtual void GenerateFireLocationDataArray(unsigned int, const NiAVObject *, const NiPoint3 &, BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator> &) = 0;
    virtual const BSFixedString & GetType() const = 0;
    virtual bool LoadBinary(NiBinaryStream &) = 0;
#ifdef BETAVERSION
    virtual bool VerifyData() const = 0;
    virtual void SaveBinary(NiBinaryStream &) const = 0;
    virtual void SetModifyTime(const _FILETIME &) = 0;
    virtual const _FILETIME &GetModifyTime() const = 0;
#endif
    IAnimationStanceData();
};

template <class T>
class AnimationStanceData : public IAnimationStanceData {
public:
    AnimationStanceData();
    virtual ~AnimationStanceData();
    virtual void AddNodeLocationData(unsigned int auiStanceKey, const AnimationBoneTransformData * aTransformDataArray);
    virtual void AddFireLocationData(unsigned int auiFireLocationIndex, const BSTPoint2<char, BSTPointDefaultOps<char> > & arGridLocation, const AnimationBoneTransformData & arFireLocationTransformData);
    virtual unsigned int AddFireLocationData(unsigned int auiFireLocationKey, const AnimationBoneTransformData & arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> > & arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> > & arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> > & arGridSize);
    virtual void GenerateNodeLocationDataArray(const NiAVObject * apSkeleton, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator> & arNodeLocationArray);
    virtual void GenerateFireLocationDataArray(unsigned int auiFireLocationKey, const NiAVObject * apSkeleton, const NiPoint3 & arFireLocationOffset, BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator> & arFireLocationArray);
    virtual const BSFixedString & GetType() const;
    virtual bool LoadBinary(NiBinaryStream & arStream);
#ifdef BETAVERSION
    virtual void SaveBinary(NiBinaryStream &) const;
    virtual bool VerifyData() const;
    virtual void SetModifyTime(const _FILETIME &arTime);
    virtual const _FILETIME &GetModifyTime() const;
#endif
    static const BSFixedString & GetClassType();
private:
    BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
    BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<T> >, BSTArrayHeapAllocator> FireLocationDataArray;
#ifdef BETAVERSION
    _FILETIME ModifyTime;
#endif
};

template <class T>
class AnimationStanceNodeLocationData {
public:
    AnimationStanceNodeLocationData();
    ~AnimationStanceNodeLocationData();
    void Init(const AnimationBoneTransformData * aTransformDataArray);
    const T & QStanceLocation(unsigned int auiIndex) const { return NodeLocationArray[auiIndex]; }
    void GenerateData(const NiAVObject * apSkeleton, AnimationStanceNodeLocationData<NiPoint3> & arNodeLocationData) const;
    void LoadBinary(NiBinaryStream & arStream);
protected:
    T NodeLocationArray[3];
};

template <class T>
class AnimationStanceFireLocationData {
public:
    AnimationStanceFireLocationData();
    ~AnimationStanceFireLocationData();
    void Init(const AnimationBoneTransformData & arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> > & arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> > & arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> > & arGridSize);
    void AddFireLocationData(const BSTPoint2<char, BSTPointDefaultOps<char> > & arGridLocation, const AnimationBoneTransformData & arFireLocationTransformData);
    void GenerateData(const NiAVObject * apSkeleton, const NiPoint3 & arFireLocationOffset, AnimationStanceFireLocationData<NiPoint3> & arFireLocationData) const;
    const T & QFireLocation(const BSTPoint2<char, BSTPointDefaultOps<char> > & arGridLocation) const { return pFireLocationGridArray[QGridOffset(arGridLocation)]; }
    const T & QFireLocation() const { return FireLocation; }
    bool QHasGrid() const { return GridExtents.x > 0 && GridExtents.y > 0; }
    const BSTPoint2<char, BSTPointDefaultOps<char> > & QGridExtents() const { return GridExtents; }
    const BSTPoint2<float, BSTPointDefaultOps<float> > & QGridStart() const { return GridStart; }
    const BSTPoint2<float, BSTPointDefaultOps<float> > & QGridSize() const { return GridSize; }
    void LoadBinary(NiBinaryStream & arStream);
protected:
    unsigned int QGridOffset(const BSTPoint2<char, BSTPointDefaultOps<char> > & arGridLocation) const { return GridExtents.y * arGridLocation.x + arGridLocation.y; }
    T FireLocation;
    BSTPoint2<char, BSTPointDefaultOps<char> > GridExtents;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridStart;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridSize;
    T * pFireLocationGridArray;
};
