#pragma once
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFlattenedBoneRef;
class NiAVObject;
class NiBound;
class NiCloningProcess;
class NiRTTI;
class NiSkinData;
class NiSkinInstance;
class NiSkinPartition;
class NiStream;
class NiTransform;

class NiSkinInstance : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiSkinInstance * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    NiSkinInstance();
    NiSkinInstance(NiSkinInstance & arInstance, NiCloningProcess & kCloning);
    NiSkinInstance(NiSkinData *, NiAVObject *, NiAVObject **);
    virtual ~NiSkinInstance();
    NiSkinData * GetSkinData() const;
    NiAVObject * GetRootParent() const;
    NiAVObject * const * GetBones() const;
    const NiTransform ** GetBoneWorldTransforms() const;
    bool GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef & arOutBoneRef) const;
    void UseGlobalVB(bool abTF);
    NiSkinPartition * GetSkinPartition() const;
    bool GetGlobalVB() const;
    void UpdateModelBound(NiBound & kBound);
    void GetWorldToSkinTransform(NiTransform &) const;
    void ConcatWorldToSkinTransform(const NiTransform &, NiTransform &) const;
    void GetBoneWorldTransform(unsigned int, NiTransform &) const;
    void ConcatBoneWorldTransform(unsigned int, const NiTransform &, NiTransform &) const;
    void GetSkinToBoneTransform(unsigned int, NiTransform &) const;
    void ConcatSkinToBoneTransform(unsigned int, const NiTransform &, NiTransform &) const;
    void ConcatBoneWorldTransformAndSkinToBoneTransform(unsigned int, NiTransform &) const;
    void GetBoneToRootParentTransform(NiTransform & kTransform, unsigned int uiBone) const;
    void GetBoneToRPHelper(NiAVObject * pkBone, NiAVObject * pkAncestor, NiTransform & kTransform) const;
    NiAVObject * GetLowestCommonAncestor(NiAVObject * pkBone, NiAVObject * pkRoot) const;
    void SetSkinData(NiSkinData *);
    void SetRootParent(NiAVObject *);
    void SetBone(unsigned int, NiAVObject *);
    void SetBoneWorldTransform(unsigned int, const NiTransform *);
    void SetSkinPartition(NiSkinPartition *);
    unsigned int GetFrameID() const;
    void SetFrameID(unsigned int);
    void SetBoneMatrices(void *, unsigned int);
    void SetBoneMatrixInfo(unsigned int, unsigned int);
    unsigned int GetNumBoneMatrices() const;
    unsigned int GetBoneMatrixRegisters() const;
    void * GetBoneMatrices() const;
    unsigned int GetBoneMatrixAllocatedSize() const;
    virtual void PostLinkObject(NiStream &);
    BSGeometrySegmentFlagData & QSegmentVisibility();
    void SetSegmentVisibility(const BSGeometrySegmentFlagData &);
protected:
    bool NeedClone(NiCloningProcess & kCloning) const;
    void PostCopy(NiSkinInstance * pkSkinInstance, NiCloningProcess & kCloning);
    void BuildBoneWorldTranformArray();
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPointer<NiSkinData> m_spSkinData;  // 0x10
    NiPointer<NiSkinPartition> m_spSkinPartition;  // 0x18
    NiAVObject * m_pkRootParent;  // 0x20
    NiAVObject ** m_ppkBones;  // 0x28
    const NiTransform ** m_ppkBoneWorldTransforms;  // 0x30
    unsigned int m_uiFrameID;  // 0x38
    unsigned int m_uiNumMatrices;  // 0x3c
    unsigned int m_uiNumRegisters;  // 0x40
    unsigned int m_uiAllocatedSize;  // 0x44
    void * m_pvBoneMatrices;  // 0x48
    void * m_pvPrevBoneMatrices;  // 0x50
    void * m_pvSkinToWorldWorldToSkinMatrix;  // 0x58
    BSGeometrySegmentFlagData visdata;  // 0x60
};
