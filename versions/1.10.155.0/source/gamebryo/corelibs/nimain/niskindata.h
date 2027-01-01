#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class NiPoint3;
class NiRTTI;
class NiSkinData;
class NiStream;

class NiSkinData : public NiObject {
public:
    class BoneVertData {
    public:
        BoneVertData();
        static int Compare(const void *pv0, const void *pv1);
        unsigned short m_usVert;
        float m_fWeight;
    };
    class BoneData {
    public:
        BoneData();
        void SortAndMerge();
        NiTransform m_kSkinToBone;
        NiBound m_kBound;
        BoneVertData *m_pkBoneVertData;
        unsigned short m_usVerts;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiAlignedNewDelete
    virtual ~NiSkinData();
    unsigned int GetBoneCount() const { return m_uiBones; }
    BoneData *GetBoneData() const { return m_pkBoneData; }
    void SetBoneCount(unsigned int);
    void SetBoneData(BoneData *);
    const NiTransform &GetRootParentToSkin() const { return m_kRootParentToSkin; }
    NiSkinData();
    bool RemoveUnusedVertices(const int *piOldToNew);
    void SortAndMergeBoneData();
    void FreeBoneVertData();
protected:
    void ComputeBoneBounds(const NiPoint3 *pkVerts);
private:
    NiSkinData &operator=(const NiSkinData &);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTransform m_kRootParentToSkin;
    BoneData *m_pkBoneData;
    unsigned int m_uiBones;
};

#include "gamebryo/corelibs/nimain/niskindata.inl"
