#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>

// @f4 0x140049fc0
// BGSInstanceNamingRulesForm::BGSInstanceNamingRulesForm   bgsinstancenamingrulesform.cpp:27
namespace f4m_140049fc0 {
extern "C" char DAT_142c4c0a8[];
extern "C" void (*DAT_142c4c0c0)(void* self);
struct S { void* vtbl; };
S* BGSInstanceNamingRulesForm_ctor(S* self) {
    self->vtbl = DAT_142c4c0a8;
    DAT_142c4c0c0(self);
    return self;
}
}   // namespace f4m_140049fc0

// @f4 0x140049ff0
// BGSInstanceNamingRulesForm::InitializeDataComponent   bgsinstancenamingrulesform.cpp:34
namespace f4m_140049ff0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void BGSInstanceNamingRulesForm_InitializeDataComponent(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace f4m_140049ff0

// @f4 0x14004a000
// BGSInstanceNamingRulesForm::ClearDataComponent   bgsinstancenamingrulesform.cpp:42
namespace f4m_14004a000 {
void BGSInstanceNamingRulesForm_ClearDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_14004a000

// @f4 0x14004a010
// BGSInstanceNamingRulesForm::InitComponent   bgsinstancenamingrulesform.cpp:49
namespace f4m_14004a010 {
struct FormFile;
struct PluginFile;
struct ResolvedForm
{
    void* vtable;
    void* loadState;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct NamingRuleLink
{
    void* vtable;
    union
    {
        uintptr_t unresolvedForm;
        uint32_t formId;
        ResolvedForm* rules;
    };
};

PluginFile* TESForm_GetFile(FormFile* file, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* plugin);
ResolvedForm* TESForm_GetFormByNumericID(uint32_t formId);

void BGSInstanceNamingRulesForm_InitComponent(NamingRuleLink* link, FormFile* file)
{
    if (link->unresolvedForm && file)
    {
        uint32_t formId = link->formId;
        TESForm_AddCompileIndex(&formId, TESForm_GetFile(file, -1));
        ResolvedForm* form = TESForm_GetFormByNumericID(formId);
        if (form && form->type == 0x93)
            link->rules = form;
        else
            link->rules = 0;
    }
}
}   // namespace f4m_14004a010

// @f4 0x14004a080
// BGSInstanceNamingRulesForm::CopyComponent   bgsinstancenamingrulesform.cpp:75
namespace f4m_14004a080 {
extern "C" char DAT_1436cdee8[];
extern "C" char DAT_1436ce0c0[];
struct S { void* f0; void* f8; };
void BGSInstanceNamingRulesForm_CopyComponent(S* self, void* p) {
    void* r = __RTDynamicCast(p, 0, DAT_1436cdee8, DAT_1436ce0c0, 0);
    if (r) self->f8 = *(void**)((char*)r + 8);
}
}   // namespace f4m_14004a080

// @f4 0x14004a0d0
// BGSInstanceNamingRulesForm::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_14004a0d0 {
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

BaseFormComponent* BGSInstanceNamingRulesForm_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace f4m_14004a0d0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x14004a120
// BGSInstanceNamingRulesForm::GetFormComponentType   bgsinstancenamingrulesform.h:31
namespace f4m_14004a120 {
class BGSInstanceNamingRulesForm;

unsigned int BGSInstanceNamingRulesForm_GetFormComponentType(const BGSInstanceNamingRulesForm*)
{
    return 0x524e4943u;
}
}   // namespace f4m_14004a120
