#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x141cc0560
// BSDebrisNode::CreateClone   bsdebrisnode.cpp:33
namespace f4m_141cc0570 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t align, bool flag);
extern "C" void BSRangeNode_ctor(void* self);
extern "C" void BSRangeNode_CopyMembers(void* self, void* node, void* arg);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142e2f8c8;

struct BSDebrisNode_141cc0570 {
    void* vtable;
};

extern "C" void* BSDebrisNode_CreateClone(void* self, void* arg)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x150, 0x10, true);
    BSDebrisNode_141cc0570* node;
    if (mem != nullptr) {
        BSRangeNode_ctor(mem);
        *reinterpret_cast<void**>(mem) = &DAT_142e2f8c8;
        node = static_cast<BSDebrisNode_141cc0570*>(mem);
    } else {
        node = nullptr;
    }
    BSRangeNode_CopyMembers(self, node, arg);
    return node;
}
}   // namespace f4m_141cc0570

// @f4 0x141cc0600
// BSDebrisNode::LoadBinary   bsdebrisnode.cpp:75
namespace f4m_141cc0610 {
void BSRangeNode_LoadBinary();

void BSDebrisNode_LoadBinary(void)
{
    BSRangeNode_LoadBinary();
    return;
}
}   // namespace f4m_141cc0610

// @f4 0x141cc0610
// BSDebrisNode::LinkObject   bsdebrisnode.cpp:84
namespace f4m_141cc0620 {
void BSRangeNode_LinkObject();

void BSDebrisNode_LinkObject(void)
{
    BSRangeNode_LinkObject();
    return;
}
}   // namespace f4m_141cc0620

// @f4 0x141cc0620
// BSDebrisNode::RegisterStreamables   bsdebrisnode.cpp:96
namespace f4m_141cc0630 {
unsigned char BSRangeNode_RegisterStreamables();

bool BSDebrisNode_RegisterStreamables()
{
    unsigned char result = BSRangeNode_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141cc0630

// @f4 0x141cc0640
// BSDebrisNode::SaveBinary   bsdebrisnode.cpp:110
namespace f4m_141cc0650 {
void BSRangeNode_SaveBinary();

void BSDebrisNode_SaveBinary(void)
{
    BSRangeNode_SaveBinary();
    return;
}
}   // namespace f4m_141cc0650

// @f4 0x141cc0650
// BSDebrisNode::IsEqual   bsdebrisnode.cpp:120
namespace f4m_141cc0660 {
void BSRangeNode_IsEqual();

void BSDebrisNode_IsEqual(void)
{
    BSRangeNode_IsEqual();
    return;
}
}   // namespace f4m_141cc0660

// @f4 0x141cc0660
// BSDebrisNode::CreateObject   bsdebrisnode.cpp:131
namespace f4m_141cc0670 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2f8c8[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor(Result1*);

Result1* BSDebrisNode_CreateObject()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	if (r1)
	{
	BSRangeNode_ctor(r1);
	r1->pVtable = DAT_142e2f8c8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cc0670

// @f4 0x141cc06d0
// CreateNS_BSDebrisNode::Create   bsdebrisnode.cpp:134
namespace f4m_141cc06e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSDebrisNode_CreateObject();

void CreateNS_BSDebrisNode_Create(void)
{
    BSDebrisNode_CreateObject();
    return;
}
}   // namespace f4m_141cc06e0

// @f4 0x141cc06e0
// BSDebrisNode::BSDebrisNode   bsdebrisnode.h:42
namespace f4m_141cc06f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2f8c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSDebrisNode_ctor();
};
// Base class constructor.
void BSRangeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSDebrisNode_ctor()
{
    BSRangeNode_ctor(this);
    vftable = DAT_142e2f8c8;
    return this;
}
}   // namespace f4m_141cc06f0

// @f4 0x141cc0720
// BSDebrisNode::`scalar deleting destructor'
namespace f4m_141cc0730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNiNode_dtor(void*, int);

void* BSDebrisNode_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141cc0730

// @f4 0x141cc0780
// BSDebrisNode::GetRTTI   bsdebrisnode.h:36
namespace f4m_141cc0790 {
struct NiRTTI;
extern const NiRTTI BSDebrisNode_ms_RTTI;

class BSDebrisNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDebrisNode::GetRTTI() const
{
    return &BSDebrisNode_ms_RTTI;
}
}   // namespace f4m_141cc0790

// @f4 0x142af4890
// `dynamic initializer for 'BSDebrisNode::ms_RTTI''   bsdebrisnode.cpp:23
namespace f4m_142af48a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDebrisNode_ms_RTTI;
extern TypeInfo BSRangeNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDebrisNode type by name.  src: STRING "BSDebrisNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSDebrisNode_ms_RTTI, "BSDebrisNode", &BSRangeNode_ms_RTTI);
}
}   // namespace f4m_142af48a0
