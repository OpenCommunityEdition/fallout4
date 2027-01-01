#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"

// @f4 0x1428c54a0
// BSLightingShaderPropertyColorController::CreateClone   bslightingshaderpropertycolorcontroller.cpp:23
namespace f4m_1428c54b0 {
extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const DAT_14309ce18[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSLightingShaderPropertyColorController;
extern void NiPoint3InterpController_ctor(BSLightingShaderPropertyColorController* controller) throw();
extern void NiPoint3InterpController_CopyMembers(BSLightingShaderPropertyColorController* source, BSLightingShaderPropertyColorController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSLightingShaderPropertyColorController {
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
    BSLightingShaderPropertyColorController()
    {
        NiPoint3InterpController_ctor(this);
        controlledVariable = 0;
        vtable = DAT_14309ce18;
    }
    BSLightingShaderPropertyColorController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSLightingShaderPropertyColorController, NiObject clone)
BSLightingShaderPropertyColorController* BSLightingShaderPropertyColorController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSLightingShaderPropertyColorController* clone = new BSLightingShaderPropertyColorController;
    NiPoint3InterpController_CopyMembers(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace f4m_1428c54b0

// @f4 0x1428c55b0
// BSLightingShaderPropertyColorController::LoadBinary   bslightingshaderpropertycolorcontroller.cpp:44
namespace f4m_1428c55c0 {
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

    void BSLightingShaderPropertyColorController_LoadBinary(File* file);
};

void NiPoint3InterpController_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSLightingShaderPropertyColorController_LoadBinary(File* file)
{
    NiPoint3InterpController_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c55c0

// @f4 0x1428c5620
// BSLightingShaderPropertyColorController::SaveBinary   bslightingshaderpropertycolorcontroller.cpp:78
namespace f4m_1428c5630 {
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

    void BSLightingShaderPropertyColorController_SaveBinary(File* file);
};

void NiPoint3InterpController_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSLightingShaderPropertyColorController_SaveBinary(File* file)
{
    NiPoint3InterpController_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c5630

// @f4 0x1428c5680
// BSLightingShaderPropertyColorController::CreateObject   bslightingshaderpropertycolorcontroller.cpp:24
namespace f4m_1428c5690 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase141c56350 {
    void** vtable;
    char unknown008[0x48];
};

void NiPoint3InterpController_ctor(ObjectBase141c56350* base) throw();

// src: RTTI BSLightingShaderPropertyColorController
extern void* DAT_14309ce18[];

// src: RTTI BSLightingShaderPropertyColorController
struct BSLightingShaderPropertyColorController : ObjectBase141c56350 {
    BSLightingShaderPropertyColorController()
    {
        NiPoint3InterpController_ctor(this);
        vtable = DAT_14309ce18;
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

// Creates a BSLightingShaderPropertyColorController with the thread context set to 0x3b.
BSLightingShaderPropertyColorController* BSLightingShaderPropertyColorController_CreateObject()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BSLightingShaderPropertyColorController), 0, false);
    if (memory)
        return new (memory) BSLightingShaderPropertyColorController();
    return nullptr;
}
}   // namespace f4m_1428c5690

// @f4 0x1428c5770
// BSLightingShaderPropertyColorController::Update   bslightingshaderpropertycolorcontroller.cpp:141
namespace f4m_1428c5780 {
// src: RTTI (BSLightingShaderPropertyColorController, virtual slot 42 = Update).
// Samples the color interpolator and writes the color either to the property's
// emit color or into the lighting shader material at the variable's offset.

struct NiColor
{
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
};

struct NiInterpolator;
struct BSLightingShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[42];
    bool (*Update)(NiInterpolator* self, float time, BSLightingShaderProperty* target, NiColor* value); // +0x150
    void* slots43[14];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSLightingShaderMaterial
{
    uint8_t bytes[1];
};

struct BSLightingShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSLightingShaderMaterial* material;   // +0x58
    uint8_t pad60[0x58];
    NiColor* emitColor;                   // +0xb8
};

struct NiUpdateData
{
    float time;
};

struct BSLightingShaderPropertyColorController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSLightingShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float NiInterpController_INVALID_TIME;
extern uint32_t BSLightingShaderPropertyColorController_uiOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSLightingShaderPropertyColorController* self, float time);

void BSLightingShaderPropertyColorController::Update(NiUpdateData& data)
{
    if ((bool)((flags >> 5) & 1))
    {
        scaledTime = NiInterpController_INVALID_TIME;
    }
    else if (NiTimeController_DontDoUpdate(this, data.time))
    {
        if (!interp || !interp->vtbl->AlwaysUpdate(interp))
            return;
    }
    if (!interp)
        return;
    NiColor color;
    if (interp->vtbl->Update(interp, scaledTime, target, &color))
    {
        uint32_t var = variable;
        if (var == 1)
        {
            *target->emitColor = color;
        }
        else
        {
            uint32_t offset = BSLightingShaderPropertyColorController_uiOffsetTableA[var];
            *(NiColor*)&target->material->bytes[offset] = color;
        }
    }
}
}   // namespace f4m_1428c5780

// @f4 0x1428c58e0
// BSLightingShaderPropertyColorController::GetTargetPoint3Value   bslightingshaderpropertycolorcontroller.cpp:132
namespace f4m_1428c58f0 {
struct ShaderColor_1428c58f0 {
    float red;
    float green;
    float blue;
};

extern const uint32_t BSLightingShaderPropertyColorController_uiOffsetTableA[];

struct LightingShaderProperty_1428c58f0 {
    char unknown[0x58];
    const unsigned char* material;
};

struct BSLightingShaderPropertyColorController {
    char unknown0[0x38];
    const LightingShaderProperty_1428c58f0* property;
    char unknown1[0x10];
    uint32_t colorIndex;

    void BSLightingShaderPropertyColorController_GetTargetPoint3Value(ShaderColor_1428c58f0& color) const;
};

void BSLightingShaderPropertyColorController::BSLightingShaderPropertyColorController_GetTargetPoint3Value(ShaderColor_1428c58f0& color) const
{
    const uint32_t offset = BSLightingShaderPropertyColorController_uiOffsetTableA[colorIndex];
    const ShaderColor_1428c58f0& source = *reinterpret_cast<const ShaderColor_1428c58f0*>(property->material + offset);
    color.red = source.red;
    color.green = source.green;
    color.blue = source.blue;
}
}   // namespace f4m_1428c58f0

// @f4 0x1428c5ab0
// BSLightingShaderPropertyColorController::GetCtlrID   bslightingshaderpropertycolorcontroller.h:63
namespace f4m_1428c5ac0 {
extern void* DAT_1438cb1a0[];
struct Object_1428c5ac0 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb1a0.
void* BSLightingShaderPropertyColorController_GetCtlrID(Object_1428c5ac0* object)
{
    return DAT_1438cb1a0[object->kind];
}
}   // namespace f4m_1428c5ac0

// @f4 0x1428c5ad0
// BSLightingShaderPropertyColorController::QTarget   bslightingshaderpropertycolorcontroller.h:106
namespace f4m_1428c5ae0 {
extern uint32_t BSLightingShaderPropertyColorController_uiOffsetTableA[];
struct Inner_1428c5ae0 {
    char pad00[0x58];
    char* base;  // 58
};
struct Object_1428c5ae0 {
    char pad00[0x38];
    Inner_1428c5ae0* inner;  // 38
    char pad40[0x10];
    uint32_t kind;           // 50
};

// The inner object's base (+0x58) plus the offset the table at 0x146733288 gives for the kind.
char* BSLightingShaderPropertyColorController_QTarget(Object_1428c5ae0* object)
{
    return object->inner->base + BSLightingShaderPropertyColorController_uiOffsetTableA[object->kind];
}
}   // namespace f4m_1428c5ae0

// @f4 0x142b4fbb0
// `dynamic initializer for 'BSLightingShaderPropertyColorController::ms_RTTI''   bslightingshaderpropertycolorcontroller.cpp:22
namespace f4m_142b4fbc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderPropertyColorController_ms_RTTI;
extern TypeInfo NiPoint3InterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyColorController type by name.  src: STRING "BSLightingShaderPropertyColorController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderPropertyColorController_ms_RTTI, "BSLightingShaderPropertyColorController", &NiPoint3InterpController_ms_RTTI);
}
}   // namespace f4m_142b4fbc0
