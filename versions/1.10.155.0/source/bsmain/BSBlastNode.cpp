#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x141cc0330
// BSBlastNode::CreateClone   bsblastnode.cpp:33
namespace f4m_141cc0340 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void BSRangeNode_ctor(void* self);
extern "C" void BSRangeNode_CopyMembers(void* self, void* node, void* arg);
extern "C" void* DAT_142e2f688;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* BSBlastNode_CreateClone(void* self, void* arg)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* node = MemoryManager_Allocate(&DAT_1438cc980, 0x150, 0x10, 1);
    if (node != nullptr) {
        BSRangeNode_ctor(node);
        *reinterpret_cast<void**>(node) = &DAT_142e2f688;
    } else {
        node = nullptr;
    }
    BSRangeNode_CopyMembers(self, node, arg);
    return node;
}
}   // namespace f4m_141cc0340

// @f4 0x141cc03d0
// BSBlastNode::LoadBinary   bsblastnode.cpp:75
namespace f4m_141cc03e0 {
void BSRangeNode_LoadBinary();

void BSBlastNode_LoadBinary(void)
{
    BSRangeNode_LoadBinary();
    return;
}
}   // namespace f4m_141cc03e0

// @f4 0x141cc03e0
// BSBlastNode::LinkObject   bsblastnode.cpp:84
namespace f4m_141cc03f0 {
void BSRangeNode_LinkObject();

void BSBlastNode_LinkObject(void)
{
    BSRangeNode_LinkObject();
    return;
}
}   // namespace f4m_141cc03f0

// @f4 0x141cc03f0
// BSBlastNode::RegisterStreamables   bsblastnode.cpp:96
namespace f4m_141cc0400 {
class NiStream;

// Blast scene node.  src: RTTI (owner class)
struct BSBlastNode
{
    bool BSBlastNode_RegisterStreamables(NiStream& stream);
};

bool BSRangeNode_RegisterStreamables(BSBlastNode* node, NiStream& stream);

// Registers the node with the stream; it has no extra objects of its own.
bool BSBlastNode::BSBlastNode_RegisterStreamables(NiStream& stream)
{
    if (!BSRangeNode_RegisterStreamables(this, stream))
        return false;
    return true;
}
}   // namespace f4m_141cc0400

// @f4 0x141cc0410
// BSBlastNode::SaveBinary   bsblastnode.cpp:110
namespace f4m_141cc0420 {
void BSRangeNode_SaveBinary();

void BSBlastNode_SaveBinary(void)
{
    BSRangeNode_SaveBinary();
    return;
}
}   // namespace f4m_141cc0420

// @f4 0x141cc0420
// BSBlastNode::IsEqual   bsblastnode.cpp:120
namespace f4m_141cc0430 {
void BSRangeNode_IsEqual();

void BSBlastNode_IsEqual(void)
{
    BSRangeNode_IsEqual();
    return;
}
}   // namespace f4m_141cc0430

// @f4 0x141cc0430
// BSBlastNode::CreateObject   bsblastnode.cpp:131
namespace f4m_141cc0440 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2f688[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor(Result1*);

Result1* BSBlastNode_CreateObject()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	if (r1)
	{
	BSRangeNode_ctor(r1);
	r1->pVtable = DAT_142e2f688;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cc0440

// @f4 0x141cc04a0
// CreateNS_BSBlastNode::Create   bsblastnode.cpp:134
namespace f4m_141cc04b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBlastNode_CreateObject();

void CreateNS_BSBlastNode_Create(void)
{
    BSBlastNode_CreateObject();
    return;
}
}   // namespace f4m_141cc04b0

// @f4 0x141cc04b0
// BSBlastNode::BSBlastNode   bsblastnode.h:43
namespace f4m_141cc04c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2f688[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSBlastNode_ctor();
};
// Base class constructor.
void BSRangeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSBlastNode_ctor()
{
    BSRangeNode_ctor(this);
    vftable = DAT_142e2f688;
    return this;
}
}   // namespace f4m_141cc04c0

// @f4 0x141cc04f0
// BSBlastNode::`scalar deleting destructor'
namespace f4m_141cc0500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNiNode_dtor(void*, int);

void* BSBlastNode_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141cc0500

// @f4 0x141cc0550
// BSBlastNode::GetRTTI   bsblastnode.h:37
namespace f4m_141cc0560 {
struct NiRTTI;
extern const NiRTTI BSBlastNode_ms_RTTI;

class BSBlastNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBlastNode::GetRTTI() const
{
    return &BSBlastNode_ms_RTTI;
}
}   // namespace f4m_141cc0560

// @f4 0x142af4870
// `dynamic initializer for 'BSBlastNode::ms_RTTI''   bsblastnode.cpp:23
namespace f4m_142af4880 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBlastNode_ms_RTTI;
extern TypeInfo BSRangeNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBlastNode type by name.  src: STRING "BSBlastNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSBlastNode_ms_RTTI, "BSBlastNode", &BSRangeNode_ms_RTTI);
}
}   // namespace f4m_142af4880
