#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x140064bc0
// HeightFieldCaster::HeightFieldCaster   heightfieldcaster.cpp:82
namespace f4m_140064bc0 {
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
    BSTObjectArenaScrapAllocBase();
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {public:void* Allocate(unsigned int bytes) const;};
class WarnedReferenceSet : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        void* Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };
    unsigned int uiActiveEntry,uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
public:
    WarnedReferenceSet() : uiActiveEntry(0),uiAllocatedSize(6),pRoot(0),pAvailNodes(0)
    {
        Node* root=static_cast<Node*>(Allocate(128));
        root->uiUsedEntries=0;
        root->pNodes[0]=0;
        pRoot=root;
    }
};
class TESObjectCELL;
struct hknpBSMaterialProperties;
class hknpSphereShape : public hkReferencedObject {public:static hknpSphereShape* createSphereShape(const hkVector4f&,float);};
class TES {public:TESObjectCELL* GetSkyCell() const;};
extern "C" TES* tes_f;   // the TES singleton
extern const float fHk2BSScaleSC_f;                         // fHk2BSScaleSC (this file's copy)
static const float fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC_f;  // fBS2HkScaleSC (this file's copy, dynamically initialized)
extern "C" const hkVector4f DAT_143828470;   // the zero vector (sphere centre)
class HeightFieldCaster
{
    WarnedReferenceSet WarnedRef;
    TESObjectCELL* pCell;
    TESObjectCELL* pSkyCell;
    hknpBSMaterialProperties* pMaterialProperties;
    hkRefPtr<hknpSphereShape> spShape;
    float fCastLen,fRadius,fMaxHeight;
public:
    HeightFieldCaster(TESObjectCELL* apCell,hknpBSMaterialProperties* apMaterialProperties,float afRadius,float afLen,float afMaxHeight);
};

// src: PC_PDB_2019 0x140064bc0
HeightFieldCaster::HeightFieldCaster(TESObjectCELL* apCell,hknpBSMaterialProperties* apMaterialProperties,float afRadius,float afLen,float afMaxHeight)
    : pCell(apCell),pSkyCell(0),pMaterialProperties(apMaterialProperties),fCastLen(afLen)
{
    const float scale=fBS2HkScaleSC_f;
    const float radius=scale*afRadius;
    fRadius=afRadius;
    fMaxHeight=scale*afMaxHeight;
    spShape.setAndDontIncrementRefCount(hknpSphereShape::createSphereShape(DAT_143828470,radius));
    pSkyCell=tes_f->GetSkyCell();
}
}   // namespace f4m_140064bc0

// @f4 0x1400654f0
// HeightFieldCaster::~HeightFieldCaster
namespace f4m_1400654f0 {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};
class TESObjectREFR;
struct BSTObjectArenaScrapAlloc {};
template <class T> class BSTScrapSet { public: struct Entry {}; };
template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy {
public:
    ~BSTBTreePolicy();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
class hkpHeightFieldCasterShape : public hkReferencedObject {};
class HeightFieldCaster {
public:
    ~HeightFieldCaster();
    BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> m_refs;   // 00
    hkRefPtr<hkpHeightFieldCasterShape> m_shape;   // 38
};

// src: PC_PDB_2019 0x1400654f0
HeightFieldCaster::~HeightFieldCaster() {
}
}   // namespace f4m_1400654f0
