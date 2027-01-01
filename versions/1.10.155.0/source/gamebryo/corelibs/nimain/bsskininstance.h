#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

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
    NiBound Bound;  // 0x0
    NiTransform Transform;  // 0x10
};

class BoneData : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BoneData(unsigned int auiSize);
    BoneData();
    unsigned int QSize() const;
protected:
    BSSkin::BoundTransform & operator[](unsigned int auiIndex);
public:
    const BSSkin::BoundTransform & operator[](unsigned int auiIndex) const;
    void Set(unsigned int auiIndex, const NiBound & arBound, const NiTransform & arTrans);
protected:
    void SetSize(unsigned int auiSize);
    BSTArrayIterator<BSSkin::BoundTransform> begin();
public:
    static const NiRTTI ms_RTTI;
protected:
    BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> DataA;  // 0x10
};

class Instance : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & arProcess);
    void CopyMembers(BSSkin::Instance * apDest, NiCloningProcess & arProcess);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    Instance();
    virtual ~Instance();
    virtual void PostLinkObject(NiStream &);
    void UpdateModelBound(NiBound & arBound);
    BSSkin::Instance * MakeClone(NiCloningProcess & arProcess);
    void SetRootParent(const NiAVObject * apParent);
    const NiAVObject * QRootParent() const;
    unsigned int QNumBones() const;
    const BSTArray<const NiAVObject *, BSTArrayHeapAllocator> & QBones() const;
    const BSSkin::BoneData & QBoneData() const;
    const BSTArray<const NiTransform *, BSTArrayHeapAllocator> & QBoneTransforms() const;
    void SetBoneWorldTransform(unsigned int auiIndex, const NiTransform * apTransform);
    void SetBone(unsigned int auiIndex, const NiAVObject * apBone);
    bool GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef & arOutBoneRef) const;
    void MakeBonesReal();
    unsigned int GetFrameID() const;
    void SetFrameID(unsigned int auiID);
    const NiAVObject * ReplaceBone(unsigned int auiIndex, const NiAVObject * apBone);
    void SetBoneMatrixCache(void * apvMatrices, unsigned int auiAllocatedSize);
    void SetPreviousBoneMatrixCache(void * apvMatrices);
    void SetBoneMatrixInfo(unsigned int auiNumMatrices, unsigned int auiNumRegisters);
    unsigned int QNumBoneMatrices() const;
    unsigned int QBoneMatrixRegisters() const;
    void * QBoneMatrixCache() const;
    void * QPreviousBoneMatrixCache() const;
    unsigned int QBoneMatrixAllocatedSize() const;
    void GetWorldToSkinTransform(NiTransform & arWorldToSkin) const;
    void SetScales(const NiPoint3A * apScaleA, unsigned int auiSize);
    const NiPoint3A * QScales() const;
    void SetPivotOriginOffset(const NiTransform & arTransform);
    void GetPivotOriginOffset(NiTransform & arWorldToSkin) const;
    BSSpinLock & QProcessingBonesLock();
protected:
    void SetNumBones(unsigned int auiBones);
    void PostCopy(BSSkin::Instance * apDest, NiCloningProcess & arProcess);
    bool NeedClone(NiCloningProcess & arProcess) const;
    void AllocBoneData();
    void CalcBoneTransforms();
public:
    static const NiRTTI ms_RTTI;
protected:
    BSTArray<const NiAVObject *, BSTArrayHeapAllocator> BoneA;  // 0x10
    BSTArray<const NiTransform *, BSTArrayHeapAllocator> BoneTransA;  // 0x28
    NiPointer<BSSkin::BoneData> spBoneData;  // 0x40
    const NiAVObject * pRootParent;  // 0x48
    NiPoint3A * pScaleA;  // 0x50
    BSSpinLock ProcessingBonesLock;  // 0x58
    NiTransform kPivotOriginOffset;  // 0x60
    void * pvBoneMatrices;  // 0xa0
    void * pvPrevBoneMatrices;  // 0xa8
    unsigned int uiNumMatrices;  // 0xb0
    unsigned int uiNumRegisters;  // 0xb4
    unsigned int uiAllocatedSize;  // 0xb8
    unsigned int uiFrameID;  // 0xbc
};

}  // namespace BSSkin
