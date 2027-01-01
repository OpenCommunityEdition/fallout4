#pragma once
#include "bscore/bsassert.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

#undef BS_FILE
#ifdef BS_ALT_BSSKININSTANCE   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\BSSkinInstance.h"
#else
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Gamebryo\\CoreLibs\\NiMain/BSSkinInstance.h"
#endif

class BSFlattenedBoneRef;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiBound;
class NiCloningProcess;
class NiPoint3A;
class NiRTTI;
class NiStream;
class NiTransform;
template <class T> class BSTArrayIterator;
namespace BSSkin { class BoneData; class Instance; struct BoundTransform; }

namespace BSSkin {

struct BoundTransform {
    NiBound Bound;
    NiTransform Transform;
};

class BoneData : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    BoneData(unsigned int auiSize) : DataA(auiSize, auiSize) {}
    BoneData() {}
    unsigned int QSize() const { return DataA.QSize(); }
protected:
    BoundTransform &operator[](unsigned int auiIndex) { return DataA[auiIndex]; }
public:
    const BoundTransform &operator[](unsigned int auiIndex) const { return DataA[auiIndex]; }
    void Set(unsigned int auiIndex, const NiBound &arBound, const NiTransform &arTrans) {
        DataA[auiIndex].Bound = arBound;
        DataA[auiIndex].Transform = arTrans;
    }
protected:
    void SetSize(unsigned int auiSize) { DataA.SetSize(auiSize); }
    BSTArrayIterator<BoundTransform> begin() { return DataA.begin(); }
    BSTArrayIterator<BoundTransform> end() { return DataA.end(); }

    template <class Functor>
    void ForEach(const Functor &aFunctor) {
        for (BoundTransform &rBone : DataA)
            aFunctor(rBone);
    }

public:
    static const NiRTTI ms_RTTI;
protected:
    BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> DataA;
};

class Instance : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arProcess);
    void CopyMembers(Instance *apDest, NiCloningProcess &arProcess);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    NiAlignedNewDelete
    Instance();
    virtual ~Instance();
    virtual void PostLinkObject(NiStream &);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void UpdateModelBound(NiBound &arBound);
    Instance *MakeClone(NiCloningProcess &arProcess);
    void SetRootParent(const NiAVObject *apParent) { pRootParent = apParent; }
    const NiAVObject *QRootParent() const { return pRootParent; }
    unsigned int QNumBones() const { return BoneTransA.QSize(); }
    const BSTArray<const NiAVObject *, BSTArrayHeapAllocator> &QBones() const { return BoneA; }
    const BoneData &QBoneData() const {
        BSASSERT(147, spBoneData != 0, "Null BoneData Ptr");
        return *spBoneData;
    }
    const BSTArray<const NiTransform *, BSTArrayHeapAllocator> &QBoneTransforms() const { return BoneTransA; }
    void SetBoneWorldTransform(unsigned int auiIndex, const NiTransform *apTransform) { BoneTransA[auiIndex] = apTransform; }
    void SetBone(unsigned int auiIndex, const NiAVObject *apBone) {
        BoneA[auiIndex] = apBone;
        BoneTransA[auiIndex] = apBone ? &apBone->GetWorldTransform() : nullptr;
    }
    bool GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef &arOutBoneRef) const;
    void MakeBonesReal();
    unsigned int GetFrameID() const { return uiFrameID; }
    void SetFrameID(unsigned int auiID) { uiFrameID = auiID; }

    template <class Functor>
    void ForEachBone(const Functor &aFunctor) const {
        BoneA.ForEach(aFunctor);
    }

    template <class Functor>
    void ForEachBoneTransform(Functor aFunctor) const {
        BoneTransA.ForEach(aFunctor);
    }

    const NiAVObject *ReplaceBone(unsigned int auiIndex, const NiAVObject *apBone);
    void SetBoneMatrixCache(void *apvMatrices, unsigned int auiAllocatedSize) {
        pvBoneMatrices = apvMatrices;
        uiAllocatedSize = auiAllocatedSize;
    }
    void SetPreviousBoneMatrixCache(void *apvMatrices) { pvPrevBoneMatrices = apvMatrices; }
    void SetBoneMatrixInfo(unsigned int auiNumMatrices, unsigned int auiNumRegisters) {
        uiNumMatrices = auiNumMatrices;
        uiNumRegisters = auiNumRegisters;
    }
    unsigned int QNumBoneMatrices() const;
    unsigned int QBoneMatrixRegisters() const;
    void *QBoneMatrixCache() const { return pvBoneMatrices; }
    void *QPreviousBoneMatrixCache() const { return pvPrevBoneMatrices; }
    unsigned int QBoneMatrixAllocatedSize() const { return uiAllocatedSize; }
    void GetWorldToSkinTransform(NiTransform &arWorldToSkin) const;
    void SetScales(const NiPoint3A *apScaleA, unsigned int auiSize);
    const NiPoint3A *QScales() const { return pScaleA; }
    void SetPivotOriginOffset(const NiTransform &arTransform) { kPivotOriginOffset = arTransform; }
    void GetPivotOriginOffset(NiTransform &arWorldToSkin) const { arWorldToSkin = kPivotOriginOffset; }
    BSSpinLock &QProcessingBonesLock() { return ProcessingBonesLock; }
protected:
    void SetNumBones(unsigned int auiBones);
    void PostCopy(Instance *apDest, NiCloningProcess &arProcess);
    bool NeedClone(NiCloningProcess &arProcess) const;
    void AllocBoneData();
    void CalcBoneTransforms();
public:
    static const NiRTTI ms_RTTI;
protected:
    BSTArray<const NiAVObject *, BSTArrayHeapAllocator> BoneA;
    BSTArray<const NiTransform *, BSTArrayHeapAllocator> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject *pRootParent;
    NiPoint3A *pScaleA;
    BSSpinLock ProcessingBonesLock;
    NiTransform kPivotOriginOffset;
    void *pvBoneMatrices;
    void *pvPrevBoneMatrices;
    unsigned int uiNumMatrices;
    unsigned int uiNumRegisters;
    unsigned int uiAllocatedSize;
    unsigned int uiFrameID;
};

}
