#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>

// @f4 0x140049b10
// BGSFeaturedItemMessage::BGSFeaturedItemMessage   bgsfeatureditemmessage.cpp:25
namespace f4m_140049b10 {
class BGSFeaturedItemMessage {
public:
    virtual ~BGSFeaturedItemMessage() {}
    uint64_t unk08;
    BGSFeaturedItemMessage();
};

BGSFeaturedItemMessage::BGSFeaturedItemMessage() : unk08(0) {}

BGSFeaturedItemMessage* BGSFeaturedItemMessage_ctor(BGSFeaturedItemMessage* self)
{
    self->BGSFeaturedItemMessage::BGSFeaturedItemMessage();
    return self;
}
}   // namespace f4m_140049b10

// @f4 0x140049b30
// BGSFeaturedItemMessage::~BGSFeaturedItemMessage   bgsfeatureditemmessage.cpp:31
namespace f4m_140049b30 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
    uint64_t unk08;
    BaseFormComponent();
};

BaseFormComponent::BaseFormComponent() : unk08(0) {}

void BGSFeaturedItemMessage_dtor(BaseFormComponent* self)
{
    self->BaseFormComponent::BaseFormComponent();
}
}   // namespace f4m_140049b30

// @f4 0x140049b50
// BGSFeaturedItemMessage::InitializeDataComponent   bgsfeatureditemmessage.cpp:37
namespace f4m_140049b50 {
void BGSFeaturedItemMessage_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140049b50

// @f4 0x140049b60
// BGSFeaturedItemMessage::ClearDataComponent   bgsfeatureditemmessage.cpp:43
namespace f4m_140049b60 {
void BGSFeaturedItemMessage_ClearDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140049b60

// @f4 0x140049b70
// BGSFeaturedItemMessage::CopyComponent   bgsfeatureditemmessage.cpp:51
namespace f4m_140049b70 {
struct BSTArrayBase_140049b70 {
    uint32_t size;
    uint64_t unk08;
};

void BGSFeaturedItemMessage_CopyComponent(BSTArrayBase_140049b70* dest, BSTArrayBase_140049b70* src)
{
    if (src != 0)
        dest->unk08 = src->unk08;
}
}   // namespace f4m_140049b70

// @f4 0x140049b90
// BGSFeaturedItemMessage::InitComponent   bgsfeatureditemmessage.cpp:60
namespace f4m_140049b90 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce038[];
extern unsigned char DAT_1436cb140[];

void BGSFeaturedItemMessage_InitComponent(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = TESForm_GetFormByNumericID(value521);
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce038), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
        }
    }
}
}   // namespace f4m_140049b90

// @f4 0x140049c00
// BGSFeaturedItemMessage::GetFeaturedItemMessage   bgsfeatureditemmessage.cpp:73
namespace f4m_140049c00 {
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436ce008;
extern "C" char DAT_1436cb140;

void* BGSFeaturedItemMessage_GetFeaturedItemMessage(void* p)
{
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436ce008, 0);
    if (r) return *(void**)((char*)r + 8);
    return nullptr;
}
}   // namespace f4m_140049c00

// @f4 0x140049c60
// TESForm::InitItemTT<BGSMessage,TESForm::DefaultFormIDResolver<BGSMessage> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMessage_DEFINED")
namespace f4m_140049c60 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMessage_DEFINED
#define F4_FORM_REFERENCE_BGSMessage_DEFINED
class BGSMessage : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSMessage>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSMessage*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140049c60
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMessage_DEFINED")

// @f4 0x140049ce0
// TESForm::DefaultFormIDResolver<BGSMessage>::operator()   tesform.h:1147
namespace f4m_140049ce0 {
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436ce038;
extern "C" char DAT_1436cb140;

void* TESForm_DefaultFormIDResolver_op_call(void* dummy, int* x)
{
    void* p = TESForm_GetFormByNumericID(*x);
    return __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436ce038, 0);
}
}   // namespace f4m_140049ce0

// @f4 0x140049d10
// BGSFeaturedItemMessage::`scalar deleting destructor'
namespace f4m_140049d10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bf38[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSFeaturedItemMessage_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142c4bf38;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140049d10
