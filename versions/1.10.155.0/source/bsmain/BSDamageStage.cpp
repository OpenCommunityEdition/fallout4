#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x141cc0790
// BSDamageStage::CreateClone   bsdamagestage.cpp:32
namespace f4m_141cc07a0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2fb08[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor(Result1*);
void BSRangeNode_CopyMembers(unsigned __int64, Result1*, unsigned __int64);

Result1* BSDamageStage_CreateClone(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	Result1* v0;
	if (r1)
	{
	BSRangeNode_ctor(r1);
	r1->pVtable = DAT_142e2fb08;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	BSRangeNode_CopyMembers(auiArg0, v0, auiArg1);
	return v0;
}
}   // namespace f4m_141cc07a0

// @f4 0x141cc0830
// BSDamageStage::LoadBinary   bsdamagestage.cpp:76
namespace f4m_141cc0840 {
void BSRangeNode_LoadBinary();

void BSDamageStage_LoadBinary(void)
{
    BSRangeNode_LoadBinary();
    return;
}
}   // namespace f4m_141cc0840

// @f4 0x141cc0840
// BSDamageStage::LinkObject   bsdamagestage.cpp:85
namespace f4m_141cc0850 {
void BSRangeNode_LinkObject();

void BSDamageStage_LinkObject(void)
{
    BSRangeNode_LinkObject();
    return;
}
}   // namespace f4m_141cc0850

// @f4 0x141cc0850
// BSDamageStage::RegisterStreamables   bsdamagestage.cpp:97
namespace f4m_141cc0860 {
unsigned char BSRangeNode_RegisterStreamables();

bool BSDamageStage_RegisterStreamables()
{
    unsigned char result = BSRangeNode_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141cc0860

// @f4 0x141cc0870
// BSDamageStage::SaveBinary   bsdamagestage.cpp:111
namespace f4m_141cc0880 {
void BSRangeNode_SaveBinary();

void BSDamageStage_SaveBinary(void)
{
    BSRangeNode_SaveBinary();
    return;
}
}   // namespace f4m_141cc0880

// @f4 0x141cc0880
// BSDamageStage::IsEqual   bsdamagestage.cpp:121
namespace f4m_141cc0890 {
void BSRangeNode_IsEqual();

void BSDamageStage_IsEqual(void)
{
    BSRangeNode_IsEqual();
    return;
}
}   // namespace f4m_141cc0890

// @f4 0x141cc0890
// BSDamageStage::CreateObject   bsdamagestage.cpp:132
namespace f4m_141cc08a0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2fb08[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor(Result1*);

Result1* BSDamageStage_CreateObject()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	if (r1)
	{
	BSRangeNode_ctor(r1);
	r1->pVtable = DAT_142e2fb08;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cc08a0

// @f4 0x141cc0900
// BSDamageStage::UpdateDownwardPass   bsdamagestage.cpp:142
namespace f4m_141cc0910 {
void NiNode_UpdateDownwardPass(void* object);

struct Object_141cc0910 {
    char unk000[0x108];
    unsigned char flags;  // 108
};

// src: reasoned; NiNode_UpdateDownwardPass unless bit 0 of the flags is set. Name unknown.
void BSDamageStage_UpdateDownwardPass(Object_141cc0910* object)
{
    if (!(object->flags & 1)) {
        NiNode_UpdateDownwardPass(object);
    }
}
}   // namespace f4m_141cc0910

// @f4 0x141cc0920
// BSDamageStage::UpdateSelectedDownwardPass   bsdamagestage.cpp:151
namespace f4m_141cc0930 {
struct Record_141cc0930
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8, fieldc0, fieldc8, fieldd0, fieldd8, fielde0, fielde8, fieldf0, fieldf8, field100;
    unsigned char flags;
};
extern void NiNode_UpdateSelectedDownwardPass(Record_141cc0930* record, void* context, unsigned int mode);

// src: reasoned - forwards the update when flag bit zero is clear.
void UpdateWhenFirstFlagClear(Record_141cc0930* record, void* context, unsigned int mode)
{
    if (!(record->flags & 1))
        NiNode_UpdateSelectedDownwardPass(record, context, mode);
}
}   // namespace f4m_141cc0930

// @f4 0x141cc0940
// BSDamageStage::UpdateRigidDownwardPass   bsdamagestage.cpp:160
namespace f4m_141cc0950 {
void NiNode_UpdateRigidDownwardPass(void* object);

struct Object_141cc0950 {
    char unk000[0x108];
    unsigned char flags;  // 108
};

// src: reasoned; NiNode_UpdateRigidDownwardPass unless bit 0 of the flags is set. Name unknown.
void BSDamageStage_UpdateRigidDownwardPass(Object_141cc0950* object)
{
    if (!(object->flags & 1)) {
        NiNode_UpdateRigidDownwardPass(object);
    }
}
}   // namespace f4m_141cc0950

// @f4 0x141cc0960
// CreateNS_BSDamageStage::Create   bsdamagestage.cpp:135
namespace f4m_141cc0970 {
void BSDamageStage_CreateObject();

void CreateNS_BSDamageStage_Create(void)
{
    BSDamageStage_CreateObject();
    return;
}
}   // namespace f4m_141cc0970

// @f4 0x141cc0970
// BSDamageStage::BSDamageStage   bsdamagestage.h:44
namespace f4m_141cc0980 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2fb08[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSDamageStage_ctor();
};
// Base class constructor.
void BSRangeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSDamageStage_ctor()
{
    BSRangeNode_ctor(this);
    vftable = DAT_142e2fb08;
    return this;
}
}   // namespace f4m_141cc0980

// @f4 0x141cc09b0
// BSDamageStage::`scalar deleting destructor'
namespace f4m_141cc09c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNiNode_dtor(void*, int);

void* BSDamageStage_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSNiNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cc09c0

// @f4 0x141cc0a10
// BSDamageStage::GetRTTI   bsdamagestage.h:38
namespace f4m_141cc0a20 {
struct NiRTTI;
extern const NiRTTI BSDamageStage_ms_RTTI;

class BSDamageStage {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDamageStage::GetRTTI() const
{
    return &BSDamageStage_ms_RTTI;
}
}   // namespace f4m_141cc0a20

// @f4 0x142af48b0
// `dynamic initializer for 'BSDamageStage::ms_RTTI''   bsdamagestage.cpp:22
namespace f4m_142af48c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDamageStage_ms_RTTI;
extern TypeInfo BSRangeNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDamageStage type by name.  src: STRING "BSDamageStage"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSDamageStage_ms_RTTI, "BSDamageStage", &BSRangeNode_ms_RTTI);
}
}   // namespace f4m_142af48c0
