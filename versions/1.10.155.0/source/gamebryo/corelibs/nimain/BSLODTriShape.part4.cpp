#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141bd8a00
// BSLODTriShape::CreateObject   bslodtrishape.cpp:43
namespace f4m_141bd8a10 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The object's base part; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bca4a0 {
    void** vtable;
    char unknown008[0x158];
};

void NiTriShape_ctor(ObjectBase141bca4a0* base) throw();

// src: RTTI BSLODTriShape
extern void* DAT_142e1b428[];

// src: RTTI BSLODTriShape
struct BSLODTriShape : ObjectBase141bca4a0 {
    BSLODTriShape()
    {
        NiTriShape_ctor(this);
        vtable = DAT_142e1b428;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a BSLODTriShape (16-byte aligned) with the thread context set to 0x3b.
BSLODTriShape* BSLODTriShape_CreateObject()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BSLODTriShape), 0x10, true);
    if (memory)
        return new (memory) BSLODTriShape();
    return nullptr;
}
}   // namespace f4m_141bd8a10

// @f4 0x141bd8ab0
// BSLODTriShape::BSLODTriShape   bslodtrishape.cpp:98
namespace f4m_141bd8ac0 {
extern "C" void NiTriShape_ctor_2(void* self);
extern "C" void* DAT_142e1b428;

struct BSLODTriShape_141bd8ac0 {
    void* vtable;
    uint8_t unk008[0x148];
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
};

extern "C" BSLODTriShape_141bd8ac0* BSLODTriShape_ctor(BSLODTriShape_141bd8ac0* self, uint32_t* unused, uint32_t* src)
{
    NiTriShape_ctor_2(self);
    self->vtable = &DAT_142e1b428;
    self->unk150 = src[0];
    self->unk154 = src[1];
    self->unk158 = src[2];
    return self;
}
}   // namespace f4m_141bd8ac0

// @f4 0x142af0270
// `dynamic initializer for 'BSLODTriShape::ms_RTTI''   bslodtrishape.cpp:24
namespace f4m_142af0280 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLODTriShape_ms_RTTI;
extern TypeInfo NiTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLODTriShape type by name.  src: STRING "BSLODTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLODTriShape_ms_RTTI, "BSLODTriShape", &NiTriShape_ms_RTTI);
}
}   // namespace f4m_142af0280
