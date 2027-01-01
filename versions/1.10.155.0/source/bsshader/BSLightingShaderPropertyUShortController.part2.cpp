#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"

// @f4 0x1428c4ee0
// BSLightingShaderPropertyUShortController::CreateClone   bslightingshaderpropertyushortcontroller.cpp:23
namespace f4m_1428c4ef0 {
extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const DAT_14309cbf8[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSLightingShaderPropertyUShortController;
extern void NiFloatInterpController_ctor(BSLightingShaderPropertyUShortController* controller) throw();
extern void NiFloatInterpController_CopyMembers(BSLightingShaderPropertyUShortController* source, BSLightingShaderPropertyUShortController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSLightingShaderPropertyUShortController {
public: // members
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, block, 0);
    }
    BSLightingShaderPropertyUShortController()
    {
        NiFloatInterpController_ctor(this);
        controlledVariable = 0;
        vtable = DAT_14309cbf8;
    }
    BSLightingShaderPropertyUShortController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSLightingShaderPropertyUShortController, NiObject clone)
BSLightingShaderPropertyUShortController* BSLightingShaderPropertyUShortController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSLightingShaderPropertyUShortController* clone = new BSLightingShaderPropertyUShortController;
    NiFloatInterpController_CopyMembers(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace f4m_1428c4ef0

// @f4 0x1428c4ff0
// BSLightingShaderPropertyUShortController::LoadBinary   bslightingshaderpropertyushortcontroller.cpp:44
namespace f4m_1428c5000 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void BSLightingShaderPropertyUShortController_LoadBinary(File* file);
};

void NiFloatInterpController_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSLightingShaderPropertyUShortController_LoadBinary(File* file)
{
    NiFloatInterpController_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c5000

// @f4 0x1428c50a0
// BSLightingShaderPropertyUShortController::SaveBinary   bslightingshaderpropertyushortcontroller.cpp:78
namespace f4m_1428c50b0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void BSLightingShaderPropertyUShortController_SaveBinary(File* file);
};

void NiFloatInterpController_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSLightingShaderPropertyUShortController_SaveBinary(File* file)
{
    NiFloatInterpController_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c50b0

// @f4 0x1428c5100
// BSLightingShaderPropertyUShortController::CreateObject   bslightingshaderpropertyushortcontroller.cpp:24
namespace f4m_1428c5110 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase141c565e0 {
    void** vtable;
    char unknown008[0x48];
};

void NiFloatInterpController_ctor(ObjectBase141c565e0* base) throw();

// src: RTTI BSLightingShaderPropertyUShortController
extern void* DAT_14309cbf8[];

// src: RTTI BSLightingShaderPropertyUShortController
struct BSLightingShaderPropertyUShortController : ObjectBase141c565e0 {
    BSLightingShaderPropertyUShortController()
    {
        NiFloatInterpController_ctor(this);
        vtable = DAT_14309cbf8;
        value = 0;
    }

    uint32_t value;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a BSLightingShaderPropertyUShortController with the thread context set to 0x3b.
BSLightingShaderPropertyUShortController* BSLightingShaderPropertyUShortController_CreateObject()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BSLightingShaderPropertyUShortController), 0, false);
    if (memory)
        return new (memory) BSLightingShaderPropertyUShortController();
    return nullptr;
}
}   // namespace f4m_1428c5110

// @f4 0x1428c5270
// BSLightingShaderPropertyUShortController::GetTargetFloatValue   bslightingshaderpropertyushortcontroller.cpp:132
namespace f4m_1428c5280 {
struct Inner { uint8_t unknown0[0x58]; uint16_t* f58; };
struct Obj { uint8_t unknown0[0x38]; Inner* f38; uint8_t unknown40[0x10]; uint32_t f50; };
extern uint32_t BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[];
// Looks up the indexed word and writes it to out as a float.
void BSLightingShaderPropertyUShortController_GetTargetFloatValue(Obj* a, float* out)
{
    uint32_t idx = BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[a->f50];
    uint16_t v = a->f38->f58[idx];
    *out = (float)v;
}
}   // namespace f4m_1428c5280

// @f4 0x1428c5440
// BSLightingShaderPropertyUShortController::GetCtlrID   bslightingshaderpropertyushortcontroller.h:63
namespace f4m_1428c5450 {
extern void* DAT_1438cb110[];
struct Object_1428c5450 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb110.
void* BSLightingShaderPropertyUShortController_GetCtlrID(Object_1428c5450* object)
{
    return DAT_1438cb110[object->kind];
}
}   // namespace f4m_1428c5450

// @f4 0x1428c5460
// BSLightingShaderPropertyUShortController::QTarget   bslightingshaderpropertyushortcontroller.h:106
namespace f4m_1428c5470 {
extern uint32_t BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[];
struct Inner_1428c5470 {
    char pad00[0x58];
    uint16_t* base;  // 58
};
struct Object_1428c5470 {
    char pad00[0x38];
    Inner_1428c5470* inner;  // 38
    char pad40[0x10];
    uint32_t kind;           // 50
};

// The inner object's 16-bit element the table at 0x146733270 gives for the kind.
uint16_t* BSLightingShaderPropertyUShortController_QTarget(Object_1428c5470* object)
{
    uint32_t index = BSLightingShaderPropertyUShortController_uiUShortOffsetTableA[object->kind];
    return &object->inner->base[index];
}
}   // namespace f4m_1428c5470

// @f4 0x142b4fb80
// `dynamic initializer for 'BSLightingShaderPropertyUShortController::ms_RTTI''   bslightingshaderpropertyushortcontroller.cpp:22
namespace f4m_142b4fb90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderPropertyUShortController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyUShortController type by name.  src: STRING "BSLightingShaderPropertyUShortController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderPropertyUShortController_ms_RTTI, "BSLightingShaderPropertyUShortController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142b4fb90
