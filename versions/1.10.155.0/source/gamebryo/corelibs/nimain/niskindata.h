#pragma once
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
        static int Compare(const void * pv0, const void * pv1);
        unsigned short m_usVert;  // 0x0
        float m_fWeight;  // 0x4
    };
    class BoneData {
    public:
        BoneData();
        void SortAndMerge();
        NiTransform m_kSkinToBone;  // 0x0
        NiBound m_kBound;  // 0x40
        NiSkinData::BoneVertData * m_pkBoneVertData;  // 0x50
        unsigned short m_usVerts;  // 0x58
    };
    virtual const NiRTTI * GetRTTI() const;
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
    virtual ~NiSkinData();
    unsigned int GetBoneCount() const;
    NiSkinData::BoneData * GetBoneData() const;
    void SetBoneCount(unsigned int);
    void SetBoneData(NiSkinData::BoneData *);
    const NiTransform & GetRootParentToSkin() const;
    NiSkinData();
    bool RemoveUnusedVertices(const int * piOldToNew);
    void SortAndMergeBoneData();
    void FreeBoneVertData();
protected:
    void ComputeBoneBounds(const NiPoint3 * pkVerts);
private:
    NiSkinData & operator=(const NiSkinData &);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTransform m_kRootParentToSkin;  // 0x10
    NiSkinData::BoneData * m_pkBoneData;  // 0x50
    unsigned int m_uiBones;  // 0x58
};
