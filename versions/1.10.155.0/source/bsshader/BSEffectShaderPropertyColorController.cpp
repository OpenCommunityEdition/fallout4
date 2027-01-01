#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428c6130
// BSEffectShaderPropertyColorController::CreateClone   bseffectshaderpropertycolorcontroller.cpp:23
namespace f4m_1428c6140 {
extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const DAT_14309d268[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSEffectShaderPropertyColorController;
extern void NiPoint3InterpController_ctor(BSEffectShaderPropertyColorController* controller) throw();
extern void NiPoint3InterpController_CopyMembers(BSEffectShaderPropertyColorController* source, BSEffectShaderPropertyColorController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSEffectShaderPropertyColorController {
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
    BSEffectShaderPropertyColorController()
    {
        NiPoint3InterpController_ctor(this);
        controlledVariable = 0;
        vtable = DAT_14309d268;
    }
    BSEffectShaderPropertyColorController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSEffectShaderPropertyColorController, NiObject clone)
BSEffectShaderPropertyColorController* BSEffectShaderPropertyColorController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSEffectShaderPropertyColorController* clone = new BSEffectShaderPropertyColorController;
    NiPoint3InterpController_CopyMembers(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace f4m_1428c6140

// @f4 0x1428c6210
// BSEffectShaderPropertyColorController::CopyMembers   bseffectshaderpropertycolorcontroller.cpp:31
namespace f4m_1428c6220 {
extern "C" {
    void NiPoint3InterpController_CopyMembers(void* param);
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

void BSEffectShaderPropertyColorController_CopyMembers(TargetObject* self, TargetObject* target) {
    NiPoint3InterpController_CopyMembers(self);
    target->unk_field_50 = self->unk_field_50;
}
}   // namespace f4m_1428c6220

// @f4 0x1428c6240
// BSEffectShaderPropertyColorController::LoadBinary   bseffectshaderpropertycolorcontroller.cpp:44
namespace f4m_1428c6250 {
extern "C" void NiPoint3InterpController_LoadBinary(void* self, void* arg);

// The output stream: a virtual write at vtable +0x28 and a byte counter at +0x08.
// src: reasoned name
struct OutputStream
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual uint64_t Write(void* data, uint32_t size);  // 0x28

    uint64_t m_uiOffset;  // 0x08
};

// The argument: the stream pointer sits at 0x398.  src: reasoned name
struct WriteArg
{
    uint8_t m_auGap00[0x398];
    OutputStream* m_pStream;  // 0x398
};

// The writer: the bytes at 0x50 are appended to the stream.  src: reasoned name
struct WrittenObject
{
    uint8_t m_auGap00[0x50];
    uint32_t m_uiField50;  // 0x50
};

// src: reasoned name — writes the object's 4-byte field to the argument's stream.
void BSEffectShaderPropertyColorController_LoadBinary(WrittenObject* self, WriteArg* arg)
{
    NiPoint3InterpController_LoadBinary(self, arg);

    OutputStream* stream = arg->m_pStream;
    stream->m_uiOffset += stream->Write(&self->m_uiField50, 4);
}
}   // namespace f4m_1428c6250

// @f4 0x1428c6290
// BSEffectShaderPropertyColorController::LinkObject   bseffectshaderpropertycolorcontroller.cpp:57
namespace f4m_1428c62a0 {
void NiPoint3InterpController_LinkObject();

void BSEffectShaderPropertyColorController_LinkObject(void)
{
    NiPoint3InterpController_LinkObject();
    return;
}
}   // namespace f4m_1428c62a0

// @f4 0x1428c62a0
// BSEffectShaderPropertyColorController::RegisterStreamables   bseffectshaderpropertycolorcontroller.cpp:67
namespace f4m_1428c62b0 {
void NiPoint3InterpController_RegisterStreamables();

void BSEffectShaderPropertyColorController_RegisterStreamables(void)
{
    NiPoint3InterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_1428c62b0

// @f4 0x1428c62b0
// BSEffectShaderPropertyColorController::SaveBinary   bseffectshaderpropertycolorcontroller.cpp:78
namespace f4m_1428c62c0 {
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

    void BSEffectShaderPropertyColorController_SaveBinary(File* file);
};

void NiPoint3InterpController_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSEffectShaderPropertyColorController_SaveBinary(File* file)
{
    NiPoint3InterpController_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c62c0

// @f4 0x1428c6300
// BSEffectShaderPropertyColorController::IsEqual   bseffectshaderpropertycolorcontroller.cpp:90
namespace f4m_1428c6310 {
void NiPoint3InterpController_IsEqual();

void BSEffectShaderPropertyColorController_IsEqual(void)
{
    NiPoint3InterpController_IsEqual();
    return;
}
}   // namespace f4m_1428c6310

// @f4 0x1428c6310
// BSEffectShaderPropertyColorController::CreateObject   bseffectshaderpropertycolorcontroller.cpp:24
namespace f4m_1428c6320 {
// BSEffectShaderPropertyColorController::CreateObject  // src: PDB 1.10.155
// Creates a color controller through the game's memory manager.

extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;    // thread-local memory-manager marker  // src: PDB 1.10.155

extern const unsigned char DAT_14309d268[];     // BSEffectShaderPropertyColorController vftable  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];           // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;                  // MemoryManager init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);              // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned alignment, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
void NiPoint3InterpController_ctor(void* object);                                        // NiPoint3InterpController constructor  // src: PDB 1.10.155

struct BSEffectShaderPropertyColorController // src: PDB 1.10.155
{
    const void* vftable;        // 0x00
    char pad[0x48];             // 0x08
    unsigned int uiType;        // 0x50
};

// Saves the thread-local memory-manager marker on construction.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x3b; }
};

void* BSEffectShaderPropertyColorController_CreateObject()
{
    Marker marker;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    BSEffectShaderPropertyColorController* object = (BSEffectShaderPropertyColorController*)MemoryManager_Allocate(DAT_1438cc980, 0x58, 0, false);
    if (object != nullptr)
    {
        NiPoint3InterpController_ctor(object);
        object->uiType = 0;
        object->vftable = DAT_14309d268;
        etMemContextS = marker.saved;
        return object;
    }

    etMemContextS = marker.saved;
    return object;
}
}   // namespace f4m_1428c6320

// @f4 0x1428c63d0
// BSEffectShaderPropertyColorController::BSEffectShaderPropertyColorController   bseffectshaderpropertycolorcontroller.cpp:112
namespace f4m_1428c63e0 {
// The constructor of BSEffectShaderPropertyColorController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c56350, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_1428c63e0 {
public:
    Base_1428c63e0() { NiPoint3InterpController_ctor(); }
    virtual ~Base_1428c63e0();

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
class BSEffectShaderPropertyColorController : public Base_1428c63e0 {
public:
    BSEffectShaderPropertyColorController();
    virtual ~BSEffectShaderPropertyColorController();

    uint32_t value;  // 50
};

BSEffectShaderPropertyColorController::BSEffectShaderPropertyColorController() : value(0)
{
}
}   // namespace f4m_1428c63e0

// @f4 0x1428c6400
// BSEffectShaderPropertyColorController::Update   bseffectshaderpropertycolorcontroller.cpp:141
namespace f4m_1428c6410 {
// src: RTTI (BSEffectShaderPropertyColorController, virtual slot 42 = Update).
// Samples the color interpolator, clamps negative channels to zero and writes
// the color to the effect material's base color or to the property at the
// variable's offset.

struct NiColor
{
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
};

struct NiInterpolator;
struct BSEffectShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[42];
    bool (*Update)(NiInterpolator* self, float time, BSEffectShaderProperty* target, NiColor* value); // +0x150
    void* slots43[14];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSEffectShaderMaterial
{
    uint8_t pad0[0x48];
    float baseColorR;   // +0x48
    float baseColorG;   // +0x4c
    float baseColorB;   // +0x50
};

struct BSEffectShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSEffectShaderMaterial* material;   // +0x58
};

struct NiUpdateData
{
    float time;
};

struct BSEffectShaderPropertyColorController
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
extern uint32_t BSEffectShaderPropertyColorController_uiOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSEffectShaderPropertyColorController* self, float time);

void BSEffectShaderPropertyColorController::Update(NiUpdateData& data)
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
        if (!(color.r >= 0.0f))
            color.r = 0.0f;
        if (!(color.g >= 0.0f))
            color.g = 0.0f;
        if (!(color.b >= 0.0f))
            color.b = 0.0f;
        uint32_t var = variable;
        if (var == 0)
        {
            BSEffectShaderProperty* prop = target;
            prop->material->baseColorR = color.r;
            prop->material->baseColorG = color.g;
            prop->material->baseColorB = color.b;
        }
        else
        {
            uint32_t offset = BSEffectShaderPropertyColorController_uiOffsetTableA[var];
            *(NiColor*)((uint8_t*)target + offset) = color;
        }
    }
}
}   // namespace f4m_1428c6410

// @f4 0x1428c6550
// BSEffectShaderPropertyColorController::InitSDM   bseffectshaderpropertycolorcontroller.cpp:184
namespace f4m_1428c6560 {
extern unsigned int BSEffectShaderPropertyColorController_uiOffsetTableA;

void BSEffectShaderPropertyColorController_InitSDM()
{
    BSEffectShaderPropertyColorController_uiOffsetTableA = 0xffffffff;
}
}   // namespace f4m_1428c6560

// @f4 0x1428c6570
// BSEffectShaderPropertyColorController::InterpTargetIsCorrectType   bseffectshaderpropertycolorcontroller.cpp:122
namespace f4m_1428c6580 {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo BSEffectShaderProperty_ms_RTTI;
struct Object
{
    virtual void slot0();
    virtual void slot1();
    virtual TypeInfo* GetType();
};
struct Controller
{
    bool BSEffectShaderPropertyColorController_InterpTargetIsCorrectType(Object* target) const;
};
bool Controller::BSEffectShaderPropertyColorController_InterpTargetIsCorrectType(Object* target) const
{
    if (target)
    {
        const TypeInfo* type = target->GetType();
        if (type)
        {
            do
            {
                if (type == &BSEffectShaderProperty_ms_RTTI)
                    return true;
                type = type->base;
            } while (type);
        }
    }
    return false;
}
}   // namespace f4m_1428c6580

// @f4 0x1428c65c0
// BSEffectShaderPropertyColorController::GetTargetPoint3Value   bseffectshaderpropertycolorcontroller.cpp:132
namespace f4m_1428c65d0 {
struct ShaderColor_1428c65d0 {
    float red;
    float green;
    float blue;
};

extern const uint32_t BSEffectShaderPropertyColorController_uiOffsetTableA[];

struct BSEffectShaderPropertyColorController {
    char unknown0[0x38];
    const unsigned char* property;
    char unknown1[0x10];
    uint32_t colorIndex;

    void BSEffectShaderPropertyColorController_GetTargetPoint3Value(ShaderColor_1428c65d0& color) const;
};

void BSEffectShaderPropertyColorController::BSEffectShaderPropertyColorController_GetTargetPoint3Value(ShaderColor_1428c65d0& color) const
{
    const uint32_t offset = BSEffectShaderPropertyColorController_uiOffsetTableA[colorIndex];
    const ShaderColor_1428c65d0& source = *reinterpret_cast<const ShaderColor_1428c65d0*>(property + offset);
    color.red = source.red;
    color.green = source.green;
    color.blue = source.blue;
}
}   // namespace f4m_1428c65d0

// @f4 0x1428c65f0
// CreateNS_BSEffectShaderPropertyColorController::Create   bseffectshaderpropertycolorcontroller.cpp:24
namespace f4m_1428c6600 {
void BSEffectShaderPropertyColorController_CreateObject();

void CreateNS_BSEffectShaderPropertyColorController_Create(void)
{
    BSEffectShaderPropertyColorController_CreateObject();
    return;
}
}   // namespace f4m_1428c6600

// @f4 0x1428c6600
// BSEffectShaderPropertyColorController::~BSEffectShaderPropertyColorController
namespace f4m_1428c6610 {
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

void BSEffectShaderPropertyColorController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace f4m_1428c6610

// @f4 0x1428c6630
// BSEffectShaderPropertyColorController::`scalar deleting destructor'
namespace f4m_1428c6640 {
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

void* BSEffectShaderPropertyColorController_scalar_deleting_destructor(void** self, uint32_t flags) {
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
}   // namespace f4m_1428c6640

// @f4 0x1428c66a0
// BSEffectShaderPropertyColorController::GetCtlrID   bseffectshaderpropertycolorcontroller.h:59
namespace f4m_1428c66b0 {
extern void* DAT_1438cb2c0[];
struct Object_1428c66b0 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb2c0.
void* BSEffectShaderPropertyColorController_GetCtlrID(Object_1428c66b0* object)
{
    return DAT_1438cb2c0[object->kind];
}
}   // namespace f4m_1428c66b0

// @f4 0x1428c66b0
// BSEffectShaderPropertyColorController::GetRTTI   bseffectshaderpropertycolorcontroller.h:28
namespace f4m_1428c66c0 {
class NiRTTI;
class BSEffectShaderPropertyColorController;
extern const NiRTTI BSEffectShaderPropertyColorController_ms_RTTI;

// src: RTTI identifies the receiver of BSEffectShaderPropertyColorController_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEffectShaderPropertyColorController_GetRTTI(const BSEffectShaderPropertyColorController*)
{
    return &BSEffectShaderPropertyColorController_ms_RTTI;
}
}   // namespace f4m_1428c66c0

// @f4 0x1428c66c0
// BSEffectShaderPropertyColorController::QTarget   bseffectshaderpropertycolorcontroller.h:102
namespace f4m_1428c66d0 {
extern uint32_t BSEffectShaderPropertyColorController_uiOffsetTableA[];
struct Object_1428c66d0 {
    char pad00[0x38];
    char* base;     // 38
    char pad40[0x10];
    uint32_t kind;  // 50
};

// base (+0x38) plus the offset the table at 0x1467332d8 gives for the kind (+0x50).
char* BSEffectShaderPropertyColorController_QTarget(Object_1428c66d0* object)
{
    return object->base + BSEffectShaderPropertyColorController_uiOffsetTableA[object->kind];
}
}   // namespace f4m_1428c66d0

// @f4 0x1428c66e0
// BSEffectShaderPropertyColorController::QType   bseffectshaderpropertycolorcontroller.h:90
namespace f4m_1428c66f0 {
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

int BSEffectShaderPropertyColorController_QType(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1428c66f0

// @f4 0x1428c66f0
// BSEffectShaderPropertyColorController::SetType   bseffectshaderpropertycolorcontroller.h:96
namespace f4m_1428c6700 {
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

void BSEffectShaderPropertyColorController_SetType(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace f4m_1428c6700

// @f4 0x142b4fbf0
// `dynamic initializer for 'BSEffectShaderPropertyColorController::ms_RTTI''   bseffectshaderpropertycolorcontroller.cpp:22
namespace f4m_142b4fc00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEffectShaderPropertyColorController_ms_RTTI;
extern TypeInfo NiPoint3InterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderPropertyColorController type by name.  src: STRING "BSEffectShaderPropertyColorController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSEffectShaderPropertyColorController_ms_RTTI, "BSEffectShaderPropertyColorController", &NiPoint3InterpController_ms_RTTI);
}
}   // namespace f4m_142b4fc00
