#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x1400549e0
// BGSPreviewTransform::BGSPreviewTransform   bgspreviewtransform.cpp:35
namespace f4m_1400549e0 {
class BGSPreviewTransform;

class BGSPreviewTransform {
public:
    BGSPreviewTransform();
    virtual ~BGSPreviewTransform();
    void* transformData;
};

// src: RTTI for BGSPreviewTransform; initializes the component state.
BGSPreviewTransform::BGSPreviewTransform()
{
    transformData = 0;
}
}   // namespace f4m_1400549e0

// @f4 0x140054a00
// BGSPreviewTransform::InitializeDataComponent   bgspreviewtransform.cpp:42
namespace f4m_140054a00 {
void BGSPreviewTransform_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140054a00

// @f4 0x140054a10
// BGSPreviewTransform::ClearDataComponent   bgspreviewtransform.cpp:50
namespace f4m_140054a10 {
// Does nothing (an empty override or callback).
void BGSPreviewTransform_ClearDataComponent()
{
}
}   // namespace f4m_140054a10

// @f4 0x140054a20
// BGSPreviewTransform::Load   bgspreviewtransform.cpp:70
namespace f4m_140054a20 {
extern "C" void TESFile_GetChunkData(void* a, uint32_t* out, uint32_t n);

void BGSPreviewTransform_Load(char* self, void* p)
{
    if (p) {
        uint32_t out = 0;
        TESFile_GetChunkData(p, &out, 4);
        *(uint64_t*)(self + 8) = out;
    }
}
}   // namespace f4m_140054a20

// @f4 0x140054a60
// BGSPreviewTransform::InitComponent   bgspreviewtransform.cpp:84
namespace f4m_140054a60 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce3d8[];
extern unsigned char DAT_1436cb140[];

void BGSPreviewTransform_InitComponent(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint32_t value241 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
            outputValue1 = value241;
            if (!(value241 == 0)) {
                const uint64_t callResult411 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
                TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult411);
                const uint32_t value591 = outputValue1;
                const uint64_t callResult631 = TESForm_GetFormByNumericID(value591);
                const uint64_t callResult951 = RTDynamicCast(callResult631, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce3d8), 0);
                *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult951;
            }
        }
    }
}
}   // namespace f4m_140054a60

// @f4 0x140054ae0
// BGSPreviewTransform::CopyComponent   bgspreviewtransform.cpp:99
namespace f4m_140054ae0 {
struct FormComponent {
    virtual void Initialize();
    virtual uint32_t GetComponentType() const;
};

struct PreviewTransform : FormComponent {
    void* transform;
    void BGSPreviewTransform_CopyComponent(const FormComponent* source);
};

void PreviewTransform::BGSPreviewTransform_CopyComponent(const FormComponent* source)
{
    if (source) {
        const uint32_t sourceType = source->GetComponentType();
        if (sourceType == GetComponentType())
            transform = static_cast<const PreviewTransform*>(source)->transform;
    }
}
}   // namespace f4m_140054ae0

// @f4 0x140054b40
// BGSPreviewTransform::GetPreviewTransform   bgspreviewtransform.cpp:112
namespace f4m_140054b40 {
extern "C" extern void* DAT_1458cf0b0;

struct VT { char pad[0x228]; void* (*fn)(void* self); };
struct Obj { VT* vt; };

void* BGSPreviewTransform_GetPreviewTransform(Obj* self)
{
    if (self) {
        void* r = self->vt->fn(self);
        if (r) {
            void* p = *(void**)((char*)r + 8);
            if (p)
                return p;
        }
    }
    return DAT_1458cf0b0;
}
}   // namespace f4m_140054b40

// @f4 0x140054b80
// BGSPreviewTransform::ApplyPreviewTransform   bgspreviewtransform.cpp:133
namespace f4m_140054b80 {
struct Listener;
struct Event;
struct EventSource;

typedef EventSource* (*GetEventSource)(void* owner);

struct EventOwner
{
    const GetEventSource* vtable;
};

struct EventSource
{
    void* vtable;
    Listener* listener;
};

extern Listener* DAT_1458cf0b0;

void BGSTransform_ApplyTo3D(Listener* listener, Event* event);

void BGSPreviewTransform_ApplyPreviewTransform(EventOwner* owner, Event* event)
{
    if (owner && event)
    {
        EventSource* source = owner->vtable[69](owner);
        Listener* listener = source ? source->listener : 0;
        if (!listener)
        {
            listener = DAT_1458cf0b0;
        }
        if (listener)
        {
            BGSTransform_ApplyTo3D(listener, event);
        }
    }
}
}   // namespace f4m_140054b80

// @f4 0x140054bf0
// TESForm::InitItemTT<BGSTransform,TESForm::DefaultFormIDResolver<BGSTransform> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSTransform_DEFINED")
namespace f4m_140054bf0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSTransform_DEFINED
#define F4_FORM_REFERENCE_BGSTransform_DEFINED
class BGSTransform : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSTransform>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSTransform*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140054bf0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSTransform_DEFINED")

// @f4 0x140054c80
// TESForm::DefaultFormIDResolver<BGSTransform>::operator()   tesform.h:1147
namespace f4m_140054c80 {
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char DAT_1436ce3d8;
extern char DAT_1436cb140;

void* TESForm_DefaultFormIDResolver_op_call(void* a, uint32_t* p)
{
    void* obj = TESForm_GetFormByNumericID(*p);
    return __RTDynamicCast(obj, 0, &DAT_1436cb140, &DAT_1436ce3d8, 0);
}
}   // namespace f4m_140054c80

// @f4 0x140054cb0
// BGSPreviewTransform::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140054cb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* BGSPreviewTransform_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140054cb0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140054d00
// BGSPreviewTransform::CopyComponent   bgspreviewtransform.h:43
namespace f4m_140054d00 {
// Does nothing (an empty override or callback).
void BGSPreviewTransform_CopyComponent_2()
{
}
}   // namespace f4m_140054d00

// @f4 0x140054d10
// BGSPreviewTransform::GetFormComponentType   bgspreviewtransform.h:32
namespace f4m_140054d10 {
class BGSPreviewTransform;

unsigned int BGSPreviewTransform_GetFormComponentType(const BGSPreviewTransform*)
{
    return 0x4e525450u;
}
}   // namespace f4m_140054d10

// @f4 0x140054d20
// BGSPreviewTransform::QTransform   bgspreviewtransform.h:51
namespace f4m_140054d20 {
struct Object_140054d20
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t BGSPreviewTransform_QTransform(const Object_140054d20* object)
{
    return object->value;
}
}   // namespace f4m_140054d20

// @f4 0x1429a29f0
// `dynamic initializer for 'DefaultPreviewTransform''   bgspreviewtransform.cpp:28
namespace f4m_1429a2a00 {
extern unsigned char DefaultPreviewTransform_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DefaultPreviewTransform();

void init_DefaultPreviewTransform()
{
    BGSDefaultObject_ctor(DefaultPreviewTransform_f, "DefaultPreviewTransform_DO", 7, "This transform is the one used for preview on all forms which do not have a hand tagged transform.");
    atexit_f(destroy_DefaultPreviewTransform);
}
}   // namespace f4m_1429a2a00

// @f4 0x142b52950
// `dynamic atexit destructor for 'DefaultPreviewTransform''
namespace f4m_142b52960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultPreviewTransform_f;
void BGSDefaultObject_dtor(void *object);

void destroy_DefaultPreviewTransform() { BGSDefaultObject_dtor(&DefaultPreviewTransform_f); }
}   // namespace f4m_142b52960
