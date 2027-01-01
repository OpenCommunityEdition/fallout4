#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>

// @f4 0x140049d80
// BGSForcedLocRefType::BGSForcedLocRefType   bgsforcedlocreftype.cpp:33
namespace f4m_140049d80 {
class BGSForcedLocRefType {
public:
    virtual ~BGSForcedLocRefType() {}
    uint64_t unk08;
    BGSForcedLocRefType();
};

BGSForcedLocRefType::BGSForcedLocRefType() : unk08(0) {}

BGSForcedLocRefType* BGSForcedLocRefType_ctor(BGSForcedLocRefType* self)
{
    self->BGSForcedLocRefType::BGSForcedLocRefType();
    return self;
}
}   // namespace f4m_140049d80

// @f4 0x140049da0
// BGSForcedLocRefType::InitializeDataComponent   bgsforcedlocreftype.cpp:40
namespace f4m_140049da0 {
void BGSForcedLocRefType_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140049da0

// @f4 0x140049db0
// BGSForcedLocRefType::ClearDataComponent   bgsforcedlocreftype.cpp:48
namespace f4m_140049db0 {
// Does nothing (an empty override or callback).
void BGSForcedLocRefType_ClearDataComponent()
{
}
}   // namespace f4m_140049db0

// @f4 0x140049dc0
// BGSForcedLocRefType::InitComponent   bgsforcedlocreftype.cpp:68
namespace f4m_140049dc0 {
extern "C" uint64_t TESForm_GetFile(void*, int32_t);
extern "C" void TESForm_AddCompileIndex(uint32_t*, uint64_t);
class BGSLocationRefType : public TESForm { public: virtual ~BGSLocationRefType() {} };
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
struct S { char pad[8]; void* f8; };
void BGSForcedLocRefType_InitComponent(S* self, void* p)
{
    uint32_t v = *(uint32_t*)((uint8_t*)self + 8);
    if (!v || !p)
        return;
    uint64_t a = TESForm_GetFile(p, -1);
    TESForm_AddCompileIndex(&v, a);
    TESForm* f = TESForm_GetFormByNumericID(v);
    self->f8 = dynamic_cast<BGSLocationRefType*>(f);
}
}   // namespace f4m_140049dc0

// @f4 0x140049e30
// BGSForcedLocRefType::CopyComponent   bgsforcedlocreftype.cpp:79
namespace f4m_140049e30 {
void BGSForcedLocRefType_CopyComponent(void* self, void* arg)
{
    void** vt = *(void***)arg;
    uint32_t r = ((uint32_t (*)(void*))vt[1])(arg);
    if (r == 0x524c4643) {
        *(void**)((char*)self + 8) = *(void**)((char*)arg + 8);
    }
}
}   // namespace f4m_140049e30

// @f4 0x140049e90
// TESForm::InitItemTT<BGSLocationRefType,TESForm::DefaultFormIDResolver<BGSLocationRefType> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLocationRefType_DEFINED")
namespace f4m_140049e90 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLocationRefType_DEFINED
#define F4_FORM_REFERENCE_BGSLocationRefType_DEFINED
class BGSLocationRefType : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSLocationRefType>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSLocationRefType*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140049e90
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLocationRefType_DEFINED")

// @f4 0x140049f20
// TESForm::DefaultFormIDResolver<BGSLocationRefType>::operator()   tesform.h:1147
namespace f4m_140049f20 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" char DAT_1436cb140[];
extern "C" char DAT_1436ce060[];
void* TESForm_DefaultFormIDResolver_op_call(void* a, uint32_t* b) {
    void* p = TESForm_GetFormByNumericID(*b);
    return __RTDynamicCast(p, 0, DAT_1436cb140, DAT_1436ce060, 0);
}
}   // namespace f4m_140049f20

// @f4 0x140049f50
// BGSForcedLocRefType::`scalar deleting destructor'
namespace f4m_140049f50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() {}
    virtual void InitializeData();
    virtual void ClearData();
    virtual void CopyFrom(const BaseFormComponent* source);
};

BaseFormComponent* BGSForcedLocRefType_scalar_deleting_destructor(BaseFormComponent* component, uint32_t flags)
{
    component->BaseFormComponent::~BaseFormComponent();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, component, false);
    }
    return component;
}
}   // namespace f4m_140049f50

// @f4 0x140049fa0
// BGSForcedLocRefType::CopyComponent   bgsforcedlocreftype.h:45
namespace f4m_140049fa0 {
// Does nothing (an empty override or callback).
void BGSForcedLocRefType_CopyComponent_2()
{
}
}   // namespace f4m_140049fa0

// @f4 0x140049fb0
// BGSForcedLocRefType::GetFormComponentType   bgsforcedlocreftype.h:32
namespace f4m_140049fb0 {
class BGSForcedLocRefType;

unsigned int BGSForcedLocRefType_GetFormComponentType(const BGSForcedLocRefType*)
{
    return 0x524c4643u;
}
}   // namespace f4m_140049fb0
