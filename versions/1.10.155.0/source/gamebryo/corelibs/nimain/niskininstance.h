#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiSkinInstance *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiAlignedNewDelete
    NiSkinInstance();
    NiSkinInstance(NiSkinInstance &arInstance, NiCloningProcess &kCloning);
    NiSkinInstance(NiSkinData *, NiAVObject *, NiAVObject **);
    virtual ~NiSkinInstance();
    NiSkinData *GetSkinData() const { return m_spSkinData; }
    NiAVObject *GetRootParent() const { return m_pkRootParent; }
    NiAVObject *const *GetBones() const { return reinterpret_cast<NiAVObject *const *>(m_ppkBones); }
    const NiTransform **GetBoneWorldTransforms() const { return m_ppkBoneWorldTransforms; }
    bool GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef &arOutBoneRef) const;
    void UseGlobalVB(bool abTF);
    NiSkinPartition *GetSkinPartition() const { return m_spSkinPartition; }
    bool GetGlobalVB() const;
    void UpdateModelBound(NiBound &kBound);
    void GetWorldToSkinTransform(NiTransform &) const;
    void ConcatWorldToSkinTransform(const NiTransform &, NiTransform &) const;
    void GetBoneWorldTransform(unsigned int, NiTransform &) const;
    void ConcatBoneWorldTransform(unsigned int, const NiTransform &, NiTransform &) const;
    void GetSkinToBoneTransform(unsigned int, NiTransform &) const;
    void ConcatSkinToBoneTransform(unsigned int, const NiTransform &, NiTransform &) const;
    void ConcatBoneWorldTransformAndSkinToBoneTransform(unsigned int, NiTransform &) const;
    void GetBoneToRootParentTransform(NiTransform &kTransform, unsigned int uiBone) const;
    void GetBoneToRPHelper(NiAVObject *pkBone, NiAVObject *pkAncestor, NiTransform &kTransform) const;
    NiAVObject *GetLowestCommonAncestor(NiAVObject *pkBone, NiAVObject *pkRoot) const;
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
    void *GetBoneMatrices() const;
    unsigned int GetBoneMatrixAllocatedSize() const;
    virtual void PostLinkObject(NiStream &);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    BSGeometrySegmentFlagData &QSegmentVisibility();
    void SetSegmentVisibility(const BSGeometrySegmentFlagData &);
protected:
    bool NeedClone(NiCloningProcess &kCloning) const;
    void PostCopy(NiSkinInstance *pkSkinInstance, NiCloningProcess &kCloning);
    void BuildBoneWorldTranformArray();
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPointer<NiSkinData> m_spSkinData;
    NiPointer<NiSkinPartition> m_spSkinPartition;
    NiAVObject *m_pkRootParent;
    NiAVObject **m_ppkBones;
    const NiTransform **m_ppkBoneWorldTransforms;
    unsigned int m_uiFrameID;
    unsigned int m_uiNumMatrices;
    unsigned int m_uiNumRegisters;
    unsigned int m_uiAllocatedSize;
    void *m_pvBoneMatrices;
    void *m_pvPrevBoneMatrices;
    void *m_pvSkinToWorldWorldToSkinMatrix;
    BSGeometrySegmentFlagData visdata;
};
