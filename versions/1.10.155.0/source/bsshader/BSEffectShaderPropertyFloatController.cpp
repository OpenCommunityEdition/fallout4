#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include <stdint.h>

// @f4 0x1428c5b10
// BSEffectShaderPropertyFloatController::CreateClone   bseffectshaderpropertyfloatcontroller.cpp:23
namespace f4m_1428c5b20 {
extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const DAT_14309d048[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSEffectShaderPropertyFloatController;
extern void NiFloatInterpController_ctor(BSEffectShaderPropertyFloatController* controller) throw();
extern void NiFloatInterpController_CopyMembers(BSEffectShaderPropertyFloatController* source, BSEffectShaderPropertyFloatController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSEffectShaderPropertyFloatController {
public:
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
    BSEffectShaderPropertyFloatController()
    {
        NiFloatInterpController_ctor(this);
        controlledVariable = 0;
        vtable = DAT_14309d048;
    }
    BSEffectShaderPropertyFloatController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSEffectShaderPropertyFloatController, NiObject clone)
BSEffectShaderPropertyFloatController* BSEffectShaderPropertyFloatController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSEffectShaderPropertyFloatController* clone = new BSEffectShaderPropertyFloatController;
    NiFloatInterpController_CopyMembers(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace f4m_1428c5b20

// @f4 0x1428c5bf0
// BSEffectShaderPropertyFloatController::CopyMembers   bseffectshaderpropertyfloatcontroller.cpp:31
namespace f4m_1428c5c00 {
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

void BSEffectShaderPropertyFloatController_CopyMembers(TargetObject* self, TargetObject* target) {
    NiFloatInterpController_CopyMembers(self);
    target->unk_field_50 = self->unk_field_50;
}
}   // namespace f4m_1428c5c00

// @f4 0x1428c5c20
// BSEffectShaderPropertyFloatController::LoadBinary   bseffectshaderpropertyfloatcontroller.cpp:44
namespace f4m_1428c5c30 {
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

    void BSEffectShaderPropertyFloatController_LoadBinary(File* file);
};

void NiFloatInterpController_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSEffectShaderPropertyFloatController_LoadBinary(File* file)
{
    NiFloatInterpController_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c5c30

// @f4 0x1428c5c70
// BSEffectShaderPropertyFloatController::LinkObject   bseffectshaderpropertyfloatcontroller.cpp:56
namespace f4m_1428c5c80 {
struct BSEffectShaderPropertyFloatController;
struct NiStream;

extern __declspec(thread) unsigned int etMemContextS;
void NiFloatInterpController_LinkObject(BSEffectShaderPropertyFloatController* controller, NiStream* stream) throw();

void BSEffectShaderPropertyFloatController_LinkObject(BSEffectShaderPropertyFloatController* controller, NiStream* stream) {
    const unsigned int kShaderControllerContext = 0x1C;
    const unsigned int previousContext = etMemContextS;
    etMemContextS = kShaderControllerContext;
    NiFloatInterpController_LinkObject(controller, stream);
    etMemContextS = previousContext;
}
}   // namespace f4m_1428c5c80

// @f4 0x1428c5cc0
// BSEffectShaderPropertyFloatController::RegisterStreamables   bseffectshaderpropertyfloatcontroller.cpp:67
namespace f4m_1428c5cd0 {
void NiFloatInterpController_RegisterStreamables();

void BSEffectShaderPropertyFloatController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_1428c5cd0

// @f4 0x1428c5cd0
// BSEffectShaderPropertyFloatController::SaveBinary   bseffectshaderpropertyfloatcontroller.cpp:78
namespace f4m_1428c5ce0 {
class BinaryStream_1428c5ce0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual size_t Write(const void* data, uint32_t size);

    size_t position;                // 0x08
};

struct Stream_1428c5ce0
{
    char pad000[0x3a0];
    BinaryStream_1428c5ce0* binary; // 0x3a0
};

class Controller_FUN_141c56450
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void BSEffectShaderPropertyFloatController_SaveBinary(Stream_1428c5ce0* stream);

    void NiFloatInterpController_SaveBinary(Stream_1428c5ce0* stream);

    char pad08[0x50 - 0x8];
    float value;                    // 0x50
};

void Controller_FUN_141c56450::BSEffectShaderPropertyFloatController_SaveBinary(Stream_1428c5ce0* stream)
{
    NiFloatInterpController_SaveBinary(stream);
    BinaryStream_1428c5ce0* out = stream->binary;
    out->position += out->Write(&value, 4);
}
}   // namespace f4m_1428c5ce0

// @f4 0x1428c5d20
// BSEffectShaderPropertyFloatController::IsEqual   bseffectshaderpropertyfloatcontroller.cpp:90
namespace f4m_1428c5d30 {
class NiObject;
class BSEffectShaderPropertyFloatController;

extern bool NiFloatInterpController_IsEqual(BSEffectShaderPropertyFloatController* self, NiObject* pkObject);

class BSEffectShaderPropertyFloatController {
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: PC_PDB_2019 0x1428c5d30
bool BSEffectShaderPropertyFloatController::IsEqual(NiObject* pkObject) {
    return NiFloatInterpController_IsEqual(this, pkObject);
}
}   // namespace f4m_1428c5d30

// @f4 0x1428c5df0
// BSEffectShaderPropertyFloatController::BSEffectShaderPropertyFloatController   bseffectshaderpropertyfloatcontroller.cpp:112
namespace f4m_1428c5e00 {
// The constructor of BSEffectShaderPropertyFloatController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c565e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_1428c5e00 {
public:
    Base_1428c5e00() { NiFloatInterpController_ctor(); }
    virtual ~Base_1428c5e00();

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
class BSEffectShaderPropertyFloatController : public Base_1428c5e00 {
public:
    BSEffectShaderPropertyFloatController();
    virtual ~BSEffectShaderPropertyFloatController();

    uint32_t value;  // 50
};

BSEffectShaderPropertyFloatController::BSEffectShaderPropertyFloatController() : value(0)
{
}
}   // namespace f4m_1428c5e00

// @f4 0x1428c5e20
// BSEffectShaderPropertyFloatController::Update   bseffectshaderpropertyfloatcontroller.cpp:141
namespace f4m_1428c5e30 {
// src: RTTI (BSEffectShaderPropertyFloatController, virtual slot 42 = Update).
// Samples the float interpolator and writes the value into the effect shader
// material's float slot picked by the controlled variable.

struct NiInterpolator;
struct BSEffectShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[44];
    bool (*Update)(NiInterpolator* self, float time, BSEffectShaderProperty* target, float* value); // +0x160
    void* slots45[12];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSEffectShaderPropertyVtbl
{
    void* slots0[50];
    void (*SetAlpha)(BSEffectShaderProperty* self, float value); // +0x190
};

struct BSEffectShaderMaterial
{
    float values[1];    // float fields, indexed by dword
};

struct BSEffectShaderProperty
{
    BSEffectShaderPropertyVtbl* vtbl;
    uint8_t pad8[0x50];
    BSEffectShaderMaterial* material;   // +0x58
};

struct NiUpdateData
{
    float time;
};

struct BSEffectShaderPropertyFloatController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSEffectShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float NiInterpController_INVALID_TIME;
extern uint32_t DAT_146721cc4;
extern uint32_t DAT_146721cc8;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSEffectShaderPropertyFloatController* self, float time);

void BSEffectShaderPropertyFloatController::Update(NiUpdateData& data)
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
        if (var == 5)
        {
            target->vtbl->SetAlpha(target, value);
        }
        else
        {
            float v = value;
            size_t slot;
            if (var >= 6)
            {
                slot = (size_t)BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[var] + (size_t)((DAT_146721cc8 ^ DAT_146721cc4) * 2);
            }
            else
            {
                if (var == 1 || var == 2)
                    v = cosf(v * 0.017453292f);
                slot = BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[var];
            }
            target->material->values[slot] = v;
        }
    }
}
}   // namespace f4m_1428c5e30

// @f4 0x1428c5f30
// BSEffectShaderPropertyFloatController::InitSDM   bseffectshaderpropertyfloatcontroller.cpp:184
namespace f4m_1428c5f40 {
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA;
extern uint32_t DAT_1467332a4;
extern uint32_t DAT_1467332a8;
extern uint32_t DAT_1467332ac;
extern uint32_t DAT_1467332b0;
extern uint32_t DAT_1467332b4;
extern uint32_t DAT_1467332b8;
extern uint32_t DAT_1467332bc;
extern uint32_t DAT_1467332c0;
extern uint32_t DAT_1467332c4;

void BSEffectShaderPropertyFloatController_InitSDM()
{
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA = 33;
    DAT_1467332a4 = 14;
    DAT_1467332a8 = 15;
    DAT_1467332ac = 16;
    DAT_1467332b0 = 17;
    DAT_1467332b4 = 0x3fffffff;
    DAT_1467332b8 = 3;
    DAT_1467332bc = 7;
    DAT_1467332c0 = 4;
    DAT_1467332c4 = 8;
}
}   // namespace f4m_1428c5f40

// @f4 0x1428c5fa0
// BSEffectShaderPropertyFloatController::InterpTargetIsCorrectType   bseffectshaderpropertyfloatcontroller.cpp:122
namespace f4m_1428c5fb0 {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo BSEffectShaderProperty_ms_RTTI;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool BSEffectShaderPropertyFloatController_InterpTargetIsCorrectType(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::BSEffectShaderPropertyFloatController_InterpTargetIsCorrectType(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&BSEffectShaderProperty_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace f4m_1428c5fb0

// @f4 0x1428c5ff0
// BSEffectShaderPropertyFloatController::GetTargetFloatValue   bseffectshaderpropertyfloatcontroller.cpp:132
namespace f4m_1428c6000 {
extern unsigned char BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];

uint32_t BSEffectShaderPropertyFloatController_GetTargetFloatValue(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x50);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uintptr_t>(BSEffectShaderPropertyFloatController_uiFloatOffsetTableA) + (static_cast<uint64_t>(value1) * 4));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x58);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + (static_cast<uint64_t>(value2) * 4));
    *reinterpret_cast<uint32_t*>(arg2) = value5;
    return value5;
}
}   // namespace f4m_1428c6000

// @f4 0x1428c6020
// CreateNS_BSEffectShaderPropertyFloatController::Create   bseffectshaderpropertyfloatcontroller.cpp:24
namespace f4m_1428c6030 {
// src: PC_PDB_2019 0x1428c6030
class NiObject;

class BSEffectShaderPropertyFloatController
{
public:
    static NiObject* CreateObject();
};

namespace CreateNS_BSEffectShaderPropertyFloatController
{
    // src: PC_PDB_2019 0x1428c6030
    NiObject* Create()
    {
        return BSEffectShaderPropertyFloatController::CreateObject();
    }
}
}   // namespace f4m_1428c6030

// @f4 0x1428c6030
// BSEffectShaderPropertyFloatController::~BSEffectShaderPropertyFloatController
namespace f4m_1428c6040 {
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

void BSEffectShaderPropertyFloatController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace f4m_1428c6040

// @f4 0x1428c6060
// BSEffectShaderPropertyFloatController::`scalar deleting destructor'
namespace f4m_1428c6070 {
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

void* BSEffectShaderPropertyFloatController_scalar_deleting_destructor(void** self, uint32_t flags) {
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
}   // namespace f4m_1428c6070

// @f4 0x1428c60d0
// BSEffectShaderPropertyFloatController::GetCtlrID   bseffectshaderpropertyfloatcontroller.h:75
namespace f4m_1428c60e0 {
extern void* DAT_1438cb230[];
struct Object_1428c60e0 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb230.
void* BSEffectShaderPropertyFloatController_GetCtlrID(Object_1428c60e0* object)
{
    return DAT_1438cb230[object->kind];
}
}   // namespace f4m_1428c60e0

// @f4 0x1428c60e0
// BSEffectShaderPropertyFloatController::GetRTTI   bseffectshaderpropertyfloatcontroller.h:31
namespace f4m_1428c60f0 {
class NiRTTI;
class BSEffectShaderPropertyFloatController;
extern const NiRTTI BSEffectShaderPropertyFloatController_ms_RTTI;

// src: RTTI identifies the receiver of BSEffectShaderPropertyFloatController_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEffectShaderPropertyFloatController_GetRTTI(const BSEffectShaderPropertyFloatController*)
{
    return &BSEffectShaderPropertyFloatController_ms_RTTI;
}
}   // namespace f4m_1428c60f0

// @f4 0x1428c60f0
// BSEffectShaderPropertyFloatController::QTarget   bseffectshaderpropertyfloatcontroller.h:118
namespace f4m_1428c6100 {
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];
struct Inner_1428c6100 {
    char pad00[0x58];
    uint32_t* base;  // 58
};
struct Object_1428c6100 {
    char pad00[0x38];
    Inner_1428c6100* inner;  // 38
    char pad40[0x10];
    uint32_t kind;           // 50
};

// The inner object's 32-bit element the table at 0x1467332a0 gives for the kind.
uint32_t* BSEffectShaderPropertyFloatController_QTarget(Object_1428c6100* object)
{
    uint32_t index = BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[object->kind];
    return &object->inner->base[index];
}
}   // namespace f4m_1428c6100

// @f4 0x1428c6110
// BSEffectShaderPropertyFloatController::QType   bseffectshaderpropertyfloatcontroller.h:106
namespace f4m_1428c6120 {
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

int BSEffectShaderPropertyFloatController_QType(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1428c6120

// @f4 0x1428c6120
// BSEffectShaderPropertyFloatController::SetType   bseffectshaderpropertyfloatcontroller.h:112
namespace f4m_1428c6130 {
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

void BSEffectShaderPropertyFloatController_SetType(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace f4m_1428c6130

// @f4 0x142b4fbd0
// `dynamic initializer for 'BSEffectShaderPropertyFloatController::ms_RTTI''   bseffectshaderpropertyfloatcontroller.cpp:22
namespace f4m_142b4fbe0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEffectShaderPropertyFloatController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderPropertyFloatController type by name.  src: STRING "BSEffectShaderPropertyFloatController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSEffectShaderPropertyFloatController_ms_RTTI, "BSEffectShaderPropertyFloatController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142b4fbe0
