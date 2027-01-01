#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428c4700
// BSLightingShaderPropertyFloatController::CreateClone   bslightingshaderpropertyfloatcontroller.cpp:23
namespace f4m_1428c4710 {
extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const DAT_14309c9a8[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSLightingShaderPropertyFloatController;
extern void NiFloatInterpController_ctor(BSLightingShaderPropertyFloatController* controller) throw();
extern void NiFloatInterpController_CopyMembers(BSLightingShaderPropertyFloatController* source, BSLightingShaderPropertyFloatController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSLightingShaderPropertyFloatController {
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
    BSLightingShaderPropertyFloatController()
    {
        NiFloatInterpController_ctor(this);
        controlledVariable = 0;
        vtable = DAT_14309c9a8;
    }
    BSLightingShaderPropertyFloatController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSLightingShaderPropertyFloatController, NiObject clone)
BSLightingShaderPropertyFloatController* BSLightingShaderPropertyFloatController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSLightingShaderPropertyFloatController* clone = new BSLightingShaderPropertyFloatController;
    NiFloatInterpController_CopyMembers(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace f4m_1428c4710

// @f4 0x1428c47e0
// BSLightingShaderPropertyFloatController::CopyMembers   bslightingshaderpropertyfloatcontroller.cpp:31
namespace f4m_1428c47f0 {
extern "C" {
    void NiFloatInterpController_CopyMembers(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint32_t unk_field_50;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42; 
};

void BSLightingShaderPropertyFloatController_CopyMembers(TargetObject* self, TargetObject* target) {
    NiFloatInterpController_CopyMembers(self);
    target->unk_field_50 = self->unk_field_50;
}
}   // namespace f4m_1428c47f0

// @f4 0x1428c4810
// BSLightingShaderPropertyFloatController::LoadBinary   bslightingshaderpropertyfloatcontroller.cpp:44
namespace f4m_1428c4820 {
struct Source {
    uint8_t unknown000[0x50];
    uint8_t unknown050;
};

struct VirtualObjectBase {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(void* source, int count);
};

struct VirtualObject : VirtualObjectBase {
    uint64_t unknown008;
};

struct Container {
    uint8_t unknown000[0x398];
    VirtualObject* unknown398;
};

void NiFloatInterpController_LoadBinary(void* source, void* container);

void BSLightingShaderPropertyFloatController_LoadBinary(Source* source, Container* container)
{
    NiFloatInterpController_LoadBinary(source, container);
    VirtualObject* object = container->unknown398;
    object->unknown008 += object->unknown028(&source->unknown050, 4);
}
}   // namespace f4m_1428c4820

// @f4 0x1428c4860
// BSLightingShaderPropertyFloatController::LinkObject   bslightingshaderpropertyfloatcontroller.cpp:56
namespace f4m_1428c4870 {
struct BSLightingShaderPropertyFloatController;
struct NiStream;

extern __declspec(thread) unsigned int etMemContextS;
void NiFloatInterpController_LinkObject(BSLightingShaderPropertyFloatController* controller, NiStream* stream) throw();

void BSLightingShaderPropertyFloatController_LinkObject(BSLightingShaderPropertyFloatController* controller, NiStream* stream) {
    const unsigned int kShaderControllerContext = 0x1C;
    const unsigned int previousContext = etMemContextS;
    etMemContextS = kShaderControllerContext;
    NiFloatInterpController_LinkObject(controller, stream);
    etMemContextS = previousContext;
}
}   // namespace f4m_1428c4870

// @f4 0x1428c48b0
// BSLightingShaderPropertyFloatController::RegisterStreamables   bslightingshaderpropertyfloatcontroller.cpp:67
namespace f4m_1428c48c0 {
void NiFloatInterpController_RegisterStreamables();

void BSLightingShaderPropertyFloatController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_1428c48c0

// @f4 0x1428c48c0
// BSLightingShaderPropertyFloatController::SaveBinary   bslightingshaderpropertyfloatcontroller.cpp:78
namespace f4m_1428c48d0 {
struct AccumulatorBase {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* buffer, int count);
};

struct Accumulator : AccumulatorBase {
    uint64_t unknown008;
};

struct Source {
    uint8_t unknown000[0x50];
    uint8_t unknown050;
};

struct Holder {
    uint8_t unknown000[0x3a0];
    Accumulator* unknown3a0;
};

void NiFloatInterpController_SaveBinary(Source* object, Holder* holder);

void BSLightingShaderPropertyFloatController_SaveBinary(Source* object, Holder* holder)
{
    NiFloatInterpController_SaveBinary(object, holder);
    Accumulator* accumulator = holder->unknown3a0;
    void* buffer = &object->unknown050;
    uint64_t amount = accumulator->unknown030(buffer, 4);
    accumulator->unknown008 += amount;
}
}   // namespace f4m_1428c48d0

// @f4 0x1428c4910
// BSLightingShaderPropertyFloatController::IsEqual   bslightingshaderpropertyfloatcontroller.cpp:90
namespace f4m_1428c4920 {
void NiFloatInterpController_IsEqual();

void BSLightingShaderPropertyFloatController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}
}   // namespace f4m_1428c4920

// @f4 0x1428c4920
// BSLightingShaderPropertyFloatController::CreateObject   bslightingshaderpropertyfloatcontroller.cpp:24
namespace f4m_1428c4930 {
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

// src: RTTI BSLightingShaderPropertyFloatController
extern void* DAT_14309c9a8[];

// src: RTTI BSLightingShaderPropertyFloatController
struct BSLightingShaderPropertyFloatController : ObjectBase141c565e0 {
    BSLightingShaderPropertyFloatController()
    {
        NiFloatInterpController_ctor(this);
        vtable = DAT_14309c9a8;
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

// Creates a BSLightingShaderPropertyFloatController with the thread context set to 0x3b.
BSLightingShaderPropertyFloatController* BSLightingShaderPropertyFloatController_CreateObject()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BSLightingShaderPropertyFloatController), 0, false);
    if (memory)
        return new (memory) BSLightingShaderPropertyFloatController();
    return nullptr;
}
}   // namespace f4m_1428c4930

// @f4 0x1428c49e0
// BSLightingShaderPropertyFloatController::BSLightingShaderPropertyFloatController   bslightingshaderpropertyfloatcontroller.cpp:112
namespace f4m_1428c49f0 {
// The constructor of BSLightingShaderPropertyFloatController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c565e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_1428c49f0 {
public:
    Base_1428c49f0() { NiFloatInterpController_ctor(); }
    virtual ~Base_1428c49f0();

    void NiFloatInterpController_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
};

// src: RTTI
class BSLightingShaderPropertyFloatController : public Base_1428c49f0 {
public:
    BSLightingShaderPropertyFloatController();
    virtual ~BSLightingShaderPropertyFloatController();

    uint32_t value;  // 50
};

BSLightingShaderPropertyFloatController::BSLightingShaderPropertyFloatController() : value(0)
{
}
}   // namespace f4m_1428c49f0

// @f4 0x1428c4a10
// BSLightingShaderPropertyFloatController::Update   bslightingshaderpropertyfloatcontroller.cpp:141
namespace f4m_1428c4a20 {
// src: RTTI (BSLightingShaderPropertyFloatController, virtual slot 42 = Update).
// Samples the float interpolator and writes the value into the lighting shader
// material's float slot picked by the controlled variable. Some variables only
// apply to one material feature type.

struct NiInterpolator;
struct BSLightingShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[44];
    bool (*Update)(NiInterpolator* self, float time, BSLightingShaderProperty* target, float* value); // +0x160
    void* slots45[12];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSLightingShaderMaterial;

struct BSLightingShaderMaterialVtbl
{
    void* slots0[5];
    uint32_t (*GetFeature)(BSLightingShaderMaterial* self); // +0x28
};

struct BSLightingShaderMaterial
{
    BSLightingShaderMaterialVtbl* vtbl;
};

struct BSLightingShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSLightingShaderMaterial* material;   // +0x58
    uint8_t pad60[0x68];
    float alpha;                          // +0xc8
};

struct NiUpdateData
{
    float time;
};

struct BSLightingShaderPropertyFloatController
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
extern uint32_t DAT_146721cc4;
extern uint32_t DAT_146721cc8;
extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSLightingShaderPropertyFloatController* self, float time);

void BSLightingShaderPropertyFloatController::Update(NiUpdateData& data)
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
    float value;
    if (interp && interp->vtbl->Update(interp, scaledTime, target, &value))
    {
        uint32_t var = variable;
        if (var == 11)
        {
            target->alpha = value;
            return;
        }
        size_t slot;
        if (var >= 20)
        {
            slot = (size_t)BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[var] + (size_t)((DAT_146721cc8 ^ DAT_146721cc4) * 2);
        }
        else
        {
            uint32_t feature = target->material->vtbl->GetFeature(target->material);
            if (variable == 3 && feature != 7)
                return;
            if (variable - 4 <= 3 && feature != 11)
                return;
            if (variable == 8 && feature != 1)
                return;
            if (variable - 16 <= 3 && feature != 10)
                return;
            slot = BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[variable];
        }
        ((float*)target->material)[slot] = value;
    }
}
}   // namespace f4m_1428c4a20

// @f4 0x1428c4b40
// BSLightingShaderPropertyFloatController::InitSDM   bslightingshaderpropertyfloatcontroller.cpp:189
namespace f4m_1428c4b50 {
// Static table of field offsets, set up at start-up then turned from byte
// offsets into dword indices.
extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[24];

void BSLightingShaderPropertyFloatController_InitSDM()
{
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[0] = 0x84;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[1] = 0xac;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[2] = 0xb0;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[3] = 0xcc;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[4] = 0xd8;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[5] = 0xdc;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[6] = 0xe0;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[7] = 0xe4;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[8] = 0xd0;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[9] = 0x88;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[10] = 0x8c;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[11] = 0xffffffff;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[12] = 0x80;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[13] = 0xffffffff;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[14] = 0xffffffff;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[15] = 0xffffffff;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[16] = 0xc0;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[17] = 0xc4;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[18] = 0xc8;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[19] = 0xcc;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[20] = 0xc;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[21] = 0x1c;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[22] = 0x10;
    BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[23] = 0x20;
    uint32_t* p = BSLightingShaderPropertyFloatController_uiFloatOffsetTableA;
    for (size_t n = 24; n; --n)
        *p++ >>= 2;
}
}   // namespace f4m_1428c4b50

// @f4 0x1428c4c50
// BSLightingShaderPropertyFloatController::InterpTargetIsCorrectType   bslightingshaderpropertyfloatcontroller.cpp:122
namespace f4m_1428c4c60 {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo BSLightingShaderProperty_ms_RTTI;
struct Object
{
    virtual void slot0();
    virtual void slot1();
    virtual TypeInfo* GetType();
};
struct Controller
{
    bool BSLightingShaderPropertyFloatController_InterpTargetIsCorrectType(Object* target) const;
};
bool Controller::BSLightingShaderPropertyFloatController_InterpTargetIsCorrectType(Object* target) const
{
    if (target)
    {
        const TypeInfo* type = target->GetType();
        if (type)
        {
            do
            {
                if (type == &BSLightingShaderProperty_ms_RTTI)
                    return true;
                type = type->base;
            } while (type);
        }
    }
    return false;
}
}   // namespace f4m_1428c4c60

// @f4 0x1428c4ca0
// BSLightingShaderPropertyFloatController::GetTargetFloatValue   bslightingshaderpropertyfloatcontroller.cpp:132
namespace f4m_1428c4cb0 {
// Reads the value a lighting shader property's float controller drives: the controlled variable's float in the
// target property's material, found through the table of each variable's place there.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[];   // the index of each controlled float variable among a lighting material's floats

// Private stand-ins until include/ has the types; target after CommonLibF4 NiTimeController.h, the controlled
// variable as the NIF format names it (NifTools nif.xml).
class BSShaderMaterial;

// src: RTTI (BSShaderProperty)
class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();

    unsigned char unknown008[0x50];
    BSShaderMaterial* material;
};

// src: RTTI (BSLightingShaderPropertyFloatController)
class BSLightingShaderPropertyFloatController
{
public:
    virtual ~BSLightingShaderPropertyFloatController();
    void BSLightingShaderPropertyFloatController_GetTargetFloatValue(float& value) const;

    unsigned char unknown008[0x30];
    BSShaderProperty* target;
    unsigned char unknown040[0x10];
    uint32_t controlledVariable;
};

void BSLightingShaderPropertyFloatController::BSLightingShaderPropertyFloatController_GetTargetFloatValue(float& value) const
{
    uint32_t index = BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[controlledVariable];
    const float* floats = reinterpret_cast<const float*>(target->material);
    value = floats[index];
}
}   // namespace f4m_1428c4cb0

// @f4 0x1428c4cd0
// CreateNS_BSLightingShaderPropertyFloatController::Create   bslightingshaderpropertyfloatcontroller.cpp:24
namespace f4m_1428c4ce0 {
void BSLightingShaderPropertyFloatController_CreateObject();

void CreateNS_BSLightingShaderPropertyFloatController_Create(void)
{
    BSLightingShaderPropertyFloatController_CreateObject();
    return;
}
}   // namespace f4m_1428c4ce0

// @f4 0x1428c4ce0
// <lambda_fb905be0d0a571ac414180d9f4367a87>::<lambda_fb905be0d0a571ac414180d9f4367a87>   bsqueuedresourcecollection.h:216
namespace f4m_1428c4cf0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_fb905be0_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428c4cf0

// @f4 0x1428c4cf0
// <lambda_fb905be0d0a571ac414180d9f4367a87>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428c4d00 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fb905be0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428c4d00

// @f4 0x1428c4d80
// <lambda_63340f6ca5dab02e0f10cf0a92b63a2b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428c4d90 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_63340f6c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428c4d90

// @f4 0x1428c4da0
// <lambda_63340f6ca5dab02e0f10cf0a92b63a2b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428c4db0 {
struct ResourceRegistry;
struct ResourceEntry;

extern ResourceRegistry* DAT_1458d0800;
void BSResource_EntryDB_Force(ResourceRegistry*, ResourceEntry* const&);

bool lambda_63340f6c(ResourceEntry* const& entry)
{
    BSResource_EntryDB_Force(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1428c4db0

// @f4 0x1428c4dd0
// BSLightingShaderPropertyFloatController::~BSLightingShaderPropertyFloatController
namespace f4m_1428c4de0 {
struct RefCounted
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct Container
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t unk_field_8;
	uint64_t unk_field_9;
	RefCounted* refCountedPtr;
};

extern "C" void NiTimeController_dtor(void* param);

void BSLightingShaderPropertyFloatController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace f4m_1428c4de0

// @f4 0x1428c4e00
// BSLightingShaderPropertyFloatController::`scalar deleting destructor'
namespace f4m_1428c4e10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void NiTimeController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSLightingShaderPropertyFloatController_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[9]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiTimeController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428c4e10

// @f4 0x1428c4e70
// BSLightingShaderPropertyFloatController::GetCtlrID   bslightingshaderpropertyfloatcontroller.h:88
namespace f4m_1428c4e80 {
// The controller ID of a lighting shader property's float controller: the name of the variable it controls.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern const char* DAT_1438cb000[];   // the controller ID of each controlled float variable

// Private stand-in until include/ has the type; the field as the NIF format names it (NifTools nif.xml).
// src: RTTI (BSLightingShaderPropertyFloatController)
class BSLightingShaderPropertyFloatController
{
public:
    virtual ~BSLightingShaderPropertyFloatController();
    const char* BSLightingShaderPropertyFloatController_GetCtlrID();

    unsigned char unknown008[0x48];
    uint32_t controlledVariable;
};

const char* BSLightingShaderPropertyFloatController::BSLightingShaderPropertyFloatController_GetCtlrID()
{
    return DAT_1438cb000[controlledVariable];
}
}   // namespace f4m_1428c4e80

// @f4 0x1428c4e80
// BSLightingShaderPropertyFloatController::GetRTTI   bslightingshaderpropertyfloatcontroller.h:31
namespace f4m_1428c4e90 {
class NiRTTI;
class BSLightingShaderPropertyFloatController;
extern const NiRTTI BSLightingShaderPropertyFloatController_ms_RTTI;

// src: RTTI identifies the receiver of BSLightingShaderPropertyFloatController_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderPropertyFloatController_GetRTTI(const BSLightingShaderPropertyFloatController*)
{
    return &BSLightingShaderPropertyFloatController_ms_RTTI;
}
}   // namespace f4m_1428c4e90

// @f4 0x1428c4e90
// BSLightingShaderPropertyFloatController::QTarget   bslightingshaderpropertyfloatcontroller.h:147
namespace f4m_1428c4ea0 {
// A block of float values; the values start at offset 0x58.
struct FloatBlock {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    float* values;
};

// The controller that names a block and a value type inside it.
struct FloatController {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    FloatBlock* target;
    void* unk40;
    void* unk48;
    uint32_t type;
};

extern uint32_t BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[];

// The value of this controller's type inside its target's value block.
float* BSLightingShaderPropertyFloatController_QTarget(FloatController* self)
{
    return self->target->values + BSLightingShaderPropertyFloatController_uiFloatOffsetTableA[self->type];
}
}   // namespace f4m_1428c4ea0

// @f4 0x1428c4eb0
// BSShaderManager::QTextureTransformFlipMode   bsshadermanager.h:584
namespace f4m_1428c4ec0 {
// mov eax, dword ptr [rip -> DAT_146721cc8]. // src: reasoned name

extern "C" { extern int DAT_146721cc8; }

int BSShaderManager_QTextureTransformFlipMode(void)
{
    return DAT_146721cc8;
}
}   // namespace f4m_1428c4ec0

// @f4 0x1428c4ec0
// BSLightingShaderPropertyFloatController::QType   bslightingshaderpropertyfloatcontroller.h:135
namespace f4m_1428c4ed0 {
struct Holder
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
};

// Returns the integer held at offset 0x50.
int BSLightingShaderPropertyFloatController_QType(Holder* self)
{
    return self->unk50;
}
}   // namespace f4m_1428c4ed0

// @f4 0x1428c4ed0
// BSLightingShaderPropertyFloatController::SetType   bslightingshaderpropertyfloatcontroller.h:141
namespace f4m_1428c4ee0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int unk50;
};

void BSLightingShaderPropertyFloatController_SetType(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace f4m_1428c4ee0

// @f4 0x142b4fb50
// `dynamic initializer for 'BSLightingShaderPropertyFloatController::ms_RTTI''   bslightingshaderpropertyfloatcontroller.cpp:22
namespace f4m_142b4fb60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderPropertyFloatController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyFloatController type by name.  src: STRING "BSLightingShaderPropertyFloatController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderPropertyFloatController_ms_RTTI, "BSLightingShaderPropertyFloatController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142b4fb60
