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

// @f4 0x1428c4fc0
// BSLightingShaderPropertyUShortController::CopyMembers   bslightingshaderpropertyushortcontroller.cpp:31
namespace f4m_1428c4fd0 {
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

void BSLightingShaderPropertyUShortController_CopyMembers(TargetObject* self, TargetObject* target) {
    NiFloatInterpController_CopyMembers(self);
    target->unk_field_50 = self->unk_field_50;
}
}   // namespace f4m_1428c4fd0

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

// @f4 0x1428c5040
// BSLightingShaderPropertyUShortController::LinkObject   bslightingshaderpropertyushortcontroller.cpp:56
namespace f4m_1428c5050 {
struct BSLightingShaderPropertyUShortController;
struct NiStream;

extern __declspec(thread) unsigned int etMemContextS;
void NiFloatInterpController_LinkObject(BSLightingShaderPropertyUShortController* controller, NiStream* stream) throw();

void BSLightingShaderPropertyUShortController_LinkObject(BSLightingShaderPropertyUShortController* controller, NiStream* stream) {
    const unsigned int kShaderControllerContext = 0x1C;
    const unsigned int previousContext = etMemContextS;
    etMemContextS = kShaderControllerContext;
    NiFloatInterpController_LinkObject(controller, stream);
    etMemContextS = previousContext;
}
}   // namespace f4m_1428c5050

// @f4 0x1428c5090
// BSLightingShaderPropertyUShortController::RegisterStreamables   bslightingshaderpropertyushortcontroller.cpp:67
namespace f4m_1428c50a0 {
void NiFloatInterpController_RegisterStreamables();

void BSLightingShaderPropertyUShortController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_1428c50a0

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

// @f4 0x1428c50f0
// BSLightingShaderPropertyUShortController::IsEqual   bslightingshaderpropertyushortcontroller.cpp:90
namespace f4m_1428c5100 {
void NiFloatInterpController_IsEqual();

void BSLightingShaderPropertyUShortController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}
}   // namespace f4m_1428c5100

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

// @f4 0x1428c51c0
// BSLightingShaderPropertyUShortController::BSLightingShaderPropertyUShortController   bslightingshaderpropertyushortcontroller.cpp:112
namespace f4m_1428c51d0 {
// The constructor of BSLightingShaderPropertyUShortController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c565e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_1428c51d0 {
public:
    Base_1428c51d0() { NiFloatInterpController_ctor(); }
    virtual ~Base_1428c51d0();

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
class BSLightingShaderPropertyUShortController : public Base_1428c51d0 {
public:
    BSLightingShaderPropertyUShortController();
    virtual ~BSLightingShaderPropertyUShortController();

    uint32_t value;  // 50
};

BSLightingShaderPropertyUShortController::BSLightingShaderPropertyUShortController() : value(0)
{
}
}   // namespace f4m_1428c51d0

// @f4 0x1428c51f0
// BSLightingShaderPropertyUShortController::Update   bslightingshaderpropertyushortcontroller.cpp:141
namespace f4m_1428c5200 {
class BSLightingShaderPropertyUShortController;

void BSLightingShaderPropertyUShortController_Update(BSLightingShaderPropertyUShortController*)
{
}
}   // namespace f4m_1428c5200

// @f4 0x1428c5200
// BSLightingShaderPropertyUShortController::InitSDM   bslightingshaderpropertyushortcontroller.cpp:150
namespace f4m_1428c5210 {
extern uint32_t BSLightingShaderPropertyUShortController_uiUShortOffsetTableA;
extern uint32_t DAT_146733274;

void BSLightingShaderPropertyUShortController_InitSDM()
{
    BSLightingShaderPropertyUShortController_uiUShortOffsetTableA >>= 1;
    DAT_146733274 = 0x7fffffff;
}
}   // namespace f4m_1428c5210

// @f4 0x1428c5220
// BSLightingShaderPropertyUShortController::InterpTargetIsCorrectType   bslightingshaderpropertyushortcontroller.cpp:122
namespace f4m_1428c5230 {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo BSLightingShaderProperty_ms_RTTI;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool BSLightingShaderPropertyUShortController_InterpTargetIsCorrectType(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::BSLightingShaderPropertyUShortController_InterpTargetIsCorrectType(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&BSLightingShaderProperty_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace f4m_1428c5230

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

// @f4 0x1428c52a0
// CreateNS_BSLightingShaderPropertyUShortController::Create   bslightingshaderpropertyushortcontroller.cpp:24
namespace f4m_1428c52b0 {
void BSLightingShaderPropertyUShortController_CreateObject();

void CreateNS_BSLightingShaderPropertyUShortController_Create(void)
{
    BSLightingShaderPropertyUShortController_CreateObject();
    return;
}
}   // namespace f4m_1428c52b0

// @f4 0x1428c52b0
// <lambda_37ed298a2be898408361fca2abdf6f64>::<lambda_37ed298a2be898408361fca2abdf6f64>   bsqueuedresourcecollection.h:216
namespace f4m_1428c52c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_37ed298a_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428c52c0

// @f4 0x1428c52c0
// <lambda_37ed298a2be898408361fca2abdf6f64>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428c52d0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_37ed298a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428c52d0

// @f4 0x1428c5350
// <lambda_60c118ecfb63712756efaf10dce96d9d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428c5360 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_60c118ec_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428c5360

// @f4 0x1428c5370
// <lambda_60c118ecfb63712756efaf10dce96d9d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428c5380 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_60c118ec(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428c5380

// @f4 0x1428c53a0
// BSLightingShaderPropertyUShortController::~BSLightingShaderPropertyUShortController
namespace f4m_1428c53b0 {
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

void BSLightingShaderPropertyUShortController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace f4m_1428c53b0

// @f4 0x1428c53d0
// BSLightingShaderPropertyUShortController::`scalar deleting destructor'
namespace f4m_1428c53e0 {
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

void* BSLightingShaderPropertyUShortController_scalar_deleting_destructor(void** self, uint32_t flags) {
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
}   // namespace f4m_1428c53e0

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

// @f4 0x1428c5450
// BSLightingShaderPropertyUShortController::GetRTTI   bslightingshaderpropertyushortcontroller.h:32
namespace f4m_1428c5460 {
class NiRTTI;
class BSLightingShaderPropertyUShortController;
extern const NiRTTI BSLightingShaderPropertyUShortController_ms_RTTI;

// src: RTTI identifies the receiver of BSLightingShaderPropertyUShortController_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderPropertyUShortController_GetRTTI(const BSLightingShaderPropertyUShortController*)
{
    return &BSLightingShaderPropertyUShortController_ms_RTTI;
}
}   // namespace f4m_1428c5460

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

// @f4 0x1428c5480
// BSLightingShaderPropertyUShortController::QType   bslightingshaderpropertyushortcontroller.h:94
namespace f4m_1428c5490 {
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

int BSLightingShaderPropertyUShortController_QType(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1428c5490

// @f4 0x1428c5490
// BSLightingShaderPropertyUShortController::SetType   bslightingshaderpropertyushortcontroller.h:100
namespace f4m_1428c54a0 {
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

void BSLightingShaderPropertyUShortController_SetType(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace f4m_1428c54a0

// @f4 0x142b4fb70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4fb80 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142b4fb80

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

// @f4 0x142c0b850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0b860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c0b860
