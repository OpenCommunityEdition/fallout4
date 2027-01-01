#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x141cc7350
// BSMultiBoundSphere::LoadBinary   bsmultiboundsphere.cpp:74
namespace f4m_141cc7360 {
extern "C" void BSMultiBoundShape_LoadBinary(void* self);
extern "C" void NiPoint3_LoadBinary(void* self, void* arg);

struct VTable_141cc7360 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint64_t (*unk28)(void* self, void* out, uint32_t size);
};

struct Obj_141cc7360 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void BSMultiBoundSphere_LoadBinary(Obj_141cc7360* self, void* arg)
{
    BSMultiBoundShape_LoadBinary(self);
    NiPoint3_LoadBinary(reinterpret_cast<uint8_t*>(self) + 0x18, arg);
    void* stream = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x398);
    VTable_141cc7360* vtbl = *reinterpret_cast<VTable_141cc7360**>(stream);
    uint64_t written = vtbl->unk28(stream, reinterpret_cast<uint8_t*>(self) + 0x24, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(stream) + 8) += written;
}
}   // namespace f4m_141cc7360

// @f4 0x141cc73b0
// BSMultiBoundSphere::RegisterStreamables   bsmultiboundsphere.cpp:98
namespace f4m_141cc73c0 {
unsigned char BSMultiBoundShape_RegisterStreamables();

bool BSMultiBoundSphere_RegisterStreamables()
{
    unsigned char result = BSMultiBoundShape_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141cc73c0

// @f4 0x141cc73d0
// BSMultiBoundSphere::SaveBinary   bsmultiboundsphere.cpp:112
namespace f4m_141cc73e0 {
// Real name: BSMultiBoundSphere::SaveBinary  // src: PDB 1.10.155

struct NiBinaryStream;

struct NiBinaryStreamVtbl
{
    char pad0[0x30];
    uint64_t (*DoWrite)(NiBinaryStream* this_, void* buffer, uint32_t byteCount);
};

struct NiBinaryStream
{
    NiBinaryStreamVtbl* vtbl;
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    char pad0[0x3a0];
    NiBinaryStream* m_pkOstr;
};

struct BSMultiBoundSphere
{
    char pad0[0x18];
    NiPoint3 Center;
    float Radius;
};

void BSMultiBoundShape_SaveBinary(BSMultiBoundSphere* this_, NiStream* stream);
void NiPoint3_SaveBinary(NiPoint3* this_, NiStream* stream);

void BSMultiBoundSphere_SaveBinary(BSMultiBoundSphere* this_, NiStream* stream)
{
    BSMultiBoundShape_SaveBinary(this_, stream);
    NiPoint3_SaveBinary(&this_->Center, stream);
    NiBinaryStream* output = stream->m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->vtbl->DoWrite(output, &this_->Radius, 4u);
}
}   // namespace f4m_141cc73e0

// @f4 0x141cc74a0
// BSMultiBoundSphere::CreateObject   bsmultiboundsphere.cpp:143
namespace f4m_141cc74b0 {
// src: RTTI (??_7BSMultiBoundSphere@@6B@ in the executable) and the
// BSMultiBoundSphere/BSMultiBoundShape class pair exposed by the shared symbols.
//
// Create a BSMultiBoundSphere from the engine's small-object heap. The heap is
// lazily initialised on first use, then a 0x28-byte block is allocated, the
// BSMultiBoundShape base is constructed in place, and the derived vtable is
// installed by the placement construction.

extern "C" {
    void MemoryManager_UpdateInitState(void* heap, void* state);       // lazy heap initialiser
    void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, uint32_t flags); // heap allocate
    void BSMultiBoundShape_ctor(void* object);                  // BSMultiBoundShape ctor
}

extern int32_t DAT_1438cce00;      // heap initialisation state
extern uint8_t DAT_1438cc980[];    // the heap descriptor

struct BSMultiBoundSphere {
    virtual void GetRTTI() const;  // declared in the game; only the vtable is needed here
    BSMultiBoundSphere() {}        // installs the BSMultiBoundSphere vtable
};

// src: RTTI / reasoned name - factory that allocates and constructs a BSMultiBoundSphere
BSMultiBoundSphere* CreateBSMultiBoundSphere()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* block = MemoryManager_Allocate(&DAT_1438cc980, 0x28u, 0u, 0u);
    if (block) {
        BSMultiBoundShape_ctor(block);
        new (block) BSMultiBoundSphere();
        return static_cast<BSMultiBoundSphere*>(block);
    }
    return nullptr;
}
}   // namespace f4m_141cc74b0

// @f4 0x141cc7a50
// CreateNS_BSMultiBoundSphere::Create   bsmultiboundsphere.cpp:146
namespace f4m_141cc7a60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of the behaviour-tree node class.
extern char DAT_142c5d3c8;

// A behaviour-tree node; only its vtable pointer is touched here.
struct BehaviorTreeNode {
    const void* vtable;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void BSMultiBoundShape_ctor(BehaviorTreeNode* node);

// Allocates a 0x28-byte node, runs the base initialiser on it and installs the node's vtable.
BehaviorTreeNode* CreateNS_BSMultiBoundSphere_Create()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    BehaviorTreeNode* node = static_cast<BehaviorTreeNode*>(MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, false));
    if (node != 0)
    {
        BSMultiBoundShape_ctor(node);
        node->vtable = &DAT_142c5d3c8;
        return node;
    }

    return 0;
}
}   // namespace f4m_141cc7a60

// @f4 0x142af4a90
// `dynamic initializer for 'BSMultiBoundSphere::ms_RTTI''   bsmultiboundsphere.cpp:25
namespace f4m_142af4aa0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundSphere_ms_RTTI;
extern TypeInfo BSMultiBoundShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundSphere type by name.  src: STRING "BSMultiBoundSphere"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundSphere_ms_RTTI, "BSMultiBoundSphere", &BSMultiBoundShape_ms_RTTI);
}
}   // namespace f4m_142af4aa0
