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

// @f4 0x1428c5580
// BSLightingShaderPropertyColorController::CopyMembers   bslightingshaderpropertycolorcontroller.cpp:31
namespace f4m_1428c5590 {
struct Obj_1428c5590
{
    char pad[0x50];
    uint32_t value;
};

void NiPoint3InterpController_CopyMembers(Obj_1428c5590* from, Obj_1428c5590* to);

void BSLightingShaderPropertyColorController_CopyMembers(Obj_1428c5590* from, Obj_1428c5590* to)
{
    NiPoint3InterpController_CopyMembers(from, to);
    to->value = from->value;
}
}   // namespace f4m_1428c5590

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

// @f4 0x1428c5600
// BSLightingShaderPropertyColorController::LinkObject   bslightingshaderpropertycolorcontroller.cpp:57
namespace f4m_1428c5610 {
void NiPoint3InterpController_LinkObject();

void BSLightingShaderPropertyColorController_LinkObject(void)
{
    NiPoint3InterpController_LinkObject();
    return;
}
}   // namespace f4m_1428c5610

// @f4 0x1428c5610
// BSLightingShaderPropertyColorController::RegisterStreamables   bslightingshaderpropertycolorcontroller.cpp:67
namespace f4m_1428c5620 {
void NiPoint3InterpController_RegisterStreamables();

void BSLightingShaderPropertyColorController_RegisterStreamables(void)
{
    NiPoint3InterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_1428c5620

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

// @f4 0x1428c5670
// BSLightingShaderPropertyColorController::IsEqual   bslightingshaderpropertycolorcontroller.cpp:90
namespace f4m_1428c5680 {
// src: PC_PDB_2019 0x1428c5680
class NiObject;

class BSLightingShaderPropertyColorController;

extern bool NiPoint3InterpController_IsEqual(BSLightingShaderPropertyColorController* controller, NiObject* pkObject);

class BSLightingShaderPropertyColorController
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: PC_PDB_2019 0x1428c5680
bool BSLightingShaderPropertyColorController::IsEqual(NiObject* pkObject)
{
    return NiPoint3InterpController_IsEqual(this, pkObject);
}
}   // namespace f4m_1428c5680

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

// @f4 0x1428c5740
// BSLightingShaderPropertyColorController::BSLightingShaderPropertyColorController   bslightingshaderpropertycolorcontroller.cpp:112
namespace f4m_1428c5750 {
// The constructor of BSLightingShaderPropertyColorController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c56350, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_1428c5750 {
public:
    Base_1428c5750() { NiPoint3InterpController_ctor(); }
    virtual ~Base_1428c5750();

    void NiPoint3InterpController_ctor();  // the base part's constructor body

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
class BSLightingShaderPropertyColorController : public Base_1428c5750 {
public:
    BSLightingShaderPropertyColorController();
    virtual ~BSLightingShaderPropertyColorController();

    uint32_t value;  // 50
};

BSLightingShaderPropertyColorController::BSLightingShaderPropertyColorController() : value(0)
{
}
}   // namespace f4m_1428c5750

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

// @f4 0x1428c5870
// BSLightingShaderPropertyColorController::InitSDM   bslightingshaderpropertycolorcontroller.cpp:177
namespace f4m_1428c5880 {
extern int BSLightingShaderPropertyColorController_uiOffsetTableA;
extern unsigned int DAT_14673328c;

void BSLightingShaderPropertyColorController_InitSDM()
{
    BSLightingShaderPropertyColorController_uiOffsetTableA = 0x38;
    DAT_14673328c = 0xffffffff;
}
}   // namespace f4m_1428c5880

// @f4 0x1428c5890
// BSLightingShaderPropertyColorController::InterpTargetIsCorrectType   bslightingshaderpropertycolorcontroller.cpp:122
namespace f4m_1428c58a0 {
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
    bool BSLightingShaderPropertyColorController_InterpTargetIsCorrectType(Object* target) const;
};
bool Controller::BSLightingShaderPropertyColorController_InterpTargetIsCorrectType(Object* target) const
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
}   // namespace f4m_1428c58a0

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

// @f4 0x1428c5910
// CreateNS_BSLightingShaderPropertyColorController::Create   bslightingshaderpropertycolorcontroller.cpp:24
namespace f4m_1428c5920 {
void BSLightingShaderPropertyColorController_CreateObject();

void CreateNS_BSLightingShaderPropertyColorController_Create(void)
{
    BSLightingShaderPropertyColorController_CreateObject();
    return;
}
}   // namespace f4m_1428c5920

// @f4 0x1428c5920
// <lambda_147a0f581f005f009aa080723b9b94a4>::<lambda_147a0f581f005f009aa080723b9b94a4>   bsqueuedresourcecollection.h:216
namespace f4m_1428c5930 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_147a0f58_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428c5930

// @f4 0x1428c5930
// <lambda_147a0f581f005f009aa080723b9b94a4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428c5940 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_147a0f58_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428c5940

// @f4 0x1428c59c0
// <lambda_8a7757549f09ef519a4b6439fdde91c2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428c59d0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8a775754_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428c59d0

// @f4 0x1428c59e0
// <lambda_8a7757549f09ef519a4b6439fdde91c2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428c59f0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_8a775754(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428c59f0

// @f4 0x1428c5a10
// BSLightingShaderPropertyColorController::~BSLightingShaderPropertyColorController
namespace f4m_1428c5a20 {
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

void BSLightingShaderPropertyColorController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace f4m_1428c5a20

// @f4 0x1428c5a40
// BSLightingShaderPropertyColorController::`scalar deleting destructor'
namespace f4m_1428c5a50 {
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

void* BSLightingShaderPropertyColorController_scalar_deleting_destructor(void** self, uint32_t flags) {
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
}   // namespace f4m_1428c5a50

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

// @f4 0x1428c5ac0
// BSLightingShaderPropertyColorController::GetRTTI   bslightingshaderpropertycolorcontroller.h:31
namespace f4m_1428c5ad0 {
class NiRTTI;
class BSLightingShaderPropertyColorController;
extern const NiRTTI BSLightingShaderPropertyColorController_ms_RTTI;

// src: RTTI identifies the receiver of BSLightingShaderPropertyColorController_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderPropertyColorController_GetRTTI(const BSLightingShaderPropertyColorController*)
{
    return &BSLightingShaderPropertyColorController_ms_RTTI;
}
}   // namespace f4m_1428c5ad0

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

// @f4 0x1428c5af0
// BSLightingShaderPropertyColorController::QType   bslightingshaderpropertycolorcontroller.h:94
namespace f4m_1428c5b00 {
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

int BSLightingShaderPropertyColorController_QType(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1428c5b00

// @f4 0x1428c5b00
// BSLightingShaderPropertyColorController::SetType   bslightingshaderpropertycolorcontroller.h:100
namespace f4m_1428c5b10 {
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

void BSLightingShaderPropertyColorController_SetType(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace f4m_1428c5b10

// @f4 0x142b4fba0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4fbb0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142b4fbb0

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

// @f4 0x142c0b860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0b870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c0b870
