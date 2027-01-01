#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14283a3b0
// BSDismember::BSShaderDismembermentExtraData::BSShaderDismembermentExtraData   bsshaderdismembermentdata.cpp:24
namespace f4m_14283a3c0 {
class NiExtraData
{
    unsigned int m_uiRefCount, m_flags;
    BSFixedString m_kName;
public:
    NiExtraData();
    virtual ~NiExtraData();
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void NiExtraData_SetName(NiExtraData*, const BSFixedString&);
extern BSFixedString BSDismember_BSShaderDismembermentExtraData_sTag;
namespace BSDismember
{
struct Blade;
struct ConstructedHeapAllocator : BSTArrayHeapAllocator
{
    ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); }
};
struct ConstructedArrayBase : BSTArrayBase
{
    ConstructedArrayBase() { BSTArrayBase_ctor(this); }
};
struct HitDataArray : ConstructedHeapAllocator, ConstructedArrayBase {};
class BSShaderDismembermentExtraData : public NiExtraData
{
    HitDataArray kHitData;
    bool bSeveredLimb;
public:
    BSShaderDismembermentExtraData(bool abSeveredLimb);
    virtual ~BSShaderDismembermentExtraData();
};
// src: PC_PDB_2019 0x14283a3c0
BSShaderDismembermentExtraData::BSShaderDismembermentExtraData(bool abSeveredLimb) : bSeveredLimb(abSeveredLimb)
{
    NiExtraData_SetName(this, BSDismember_BSShaderDismembermentExtraData_sTag);
}
}
}   // namespace f4m_14283a3c0
