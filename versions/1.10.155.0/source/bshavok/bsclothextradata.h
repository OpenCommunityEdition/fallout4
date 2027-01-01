#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "bshavok/bsclothutils.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "havok/common/base/types/hkrefptr.h"

class BSClothExtraData;
class BSFixedString;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;
class hclBSWorld;
class hclClothData;
class hclClothInstance;
class hkQsTransformf;
class hkaSkeleton;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTScrapSet;
template <class T> struct BSTScatterTableDefaultHashPolicy;

class BSClothExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloning);
    void CopyMembers(BSClothExtraData *apDest, NiCloningProcess &arCloning);
    BSClothExtraData(const BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32> &arClothDataA, const BSTScrapSet<hkRefPtr<hkaSkeleton> > &arSkeletonSet);
    BSClothExtraData();
    virtual ~BSClothExtraData();
    virtual bool KeepForExport() const;
    static const BSFixedString &QExtraDataStr() { return ExtraDataStr; }
    bool CreateInstance(NiAVObject &arCloth3d, const NiTransform &arRootTransf, NiAVObject *apRoot3d);
    bool ReleaseInstances();
    void SetWorld(hclBSWorld *apWorld);
    bool HasWorld() const;
    void Teleport(const hkQsTransformf &arTransf);
    void TeleportToMatchBoneTransform(const BSFixedString &arBoneName);
    void ScaleSkinBones(const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> &arBoneScaleMap);
    float GetTimingData() const;
    void SetTargetLODLevel(BSClothUtils::BSClothLODLevel aeClothLodLevel);
    void SetSettleOnTransitionToSim(bool abSettle);
    void GatherDeformationBones(BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32> &arClothDeformedBones);
    static const NiRTTI ms_RTTI;
private:
    static const BSFixedString ExtraDataStr;
protected:
    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator> ClothDataA;
    BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy> SkeletonSet;
    BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> ClothInstanceA;
    hkRefPtr<hclBSWorld> spClothWorld;
};
