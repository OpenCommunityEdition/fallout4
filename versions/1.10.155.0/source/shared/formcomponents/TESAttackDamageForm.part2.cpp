#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x14014d280
// TESAttackDamageForm::InitializeDataComponent   tesattackdamageform.cpp:35
namespace f4m_14014d290 {
struct Self14014d290 {
    void* f000;
    unsigned short value;
};

// src: reasoned - clears the word at 0x8
void TESAttackDamageForm_InitializeDataComponent(Self14014d290* self)
{
    self->value = 0;
}
}   // namespace f4m_14014d290

// @f4 0x14014d290
// TESAttackDamageForm::ClearDataComponent   tesattackdamageform.cpp:43
namespace f4m_14014d2a0 {
// Does nothing (an empty override or callback).
void TESAttackDamageForm_ClearDataComponent()
{
}
}   // namespace f4m_14014d2a0

// @f4 0x14014d2a0
// TESAttackDamageForm::CopyComponent   tesattackdamageform.cpp:50
namespace f4m_14014d2b0 {
// Copies the attack damage value of another attack damage component.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class TESForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESAttackDamageForm); its field is named by its offset
class TESAttackDamageForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    uint16_t unknown008;   // 08
};

void TESAttackDamageForm::CopyComponent(BaseFormComponent* copy)
{
    TESAttackDamageForm* other = dynamic_cast<TESAttackDamageForm*>(copy);
    if (other)
        unknown008 = other->unknown008;
}
}   // namespace f4m_14014d2b0

// @f4 0x14014d2e0
// TESAttackDamageForm::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_14014d2f0 {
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

BaseFormComponent* TESAttackDamageForm_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace f4m_14014d2f0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
