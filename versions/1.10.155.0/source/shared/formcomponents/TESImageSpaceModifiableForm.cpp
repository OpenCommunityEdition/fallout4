#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x14015af60
// TESImageSpaceModifiableForm::TESImageSpaceModifiableForm   tesimagespacemodifiableform.cpp:31
namespace f4m_14015af70 {
extern void* DAT_142c59bc8[];

void** TESImageSpaceModifiableForm_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c59bc8;
	return apThis;
}
}   // namespace f4m_14015af70

// @f4 0x14015af80
// TESImageSpaceModifiableForm::InitializeDataComponent   tesimagespacemodifiableform.cpp:37
namespace f4m_14015af90 {
void TESImageSpaceModifiableForm_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_14015af90

// @f4 0x14015af90
// TESImageSpaceModifiableForm::ClearDataComponent   tesimagespacemodifiableform.cpp:43
namespace f4m_14015afa0 {
// Does nothing (an empty override or callback).
void TESImageSpaceModifiableForm_ClearDataComponent()
{
}
}   // namespace f4m_14015afa0

// @f4 0x14015afa0
// TESImageSpaceModifiableForm::InitComponent   tesimagespacemodifiableform.cpp:60
namespace f4m_14015afb0 {
struct File_14015afb0;

struct Form_14015afb0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual void unkD0() = 0;
    virtual void unkD8() = 0;
    virtual void unkE0() = 0;
    virtual void unkE8() = 0;
    virtual void unkF0() = 0;
    virtual void unkF8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1A0() = 0;
    virtual void unk1A8() = 0;
    virtual void unk1B0() = 0;
    virtual void unk1B8() = 0;
    virtual void unk1C0() = 0;
    virtual void unk1C8() = 0;
};

struct Object_14015afb0 {
    uint64_t unk00;    
    uint64_t formRef;  
};

extern "C" uint8_t DAT_1436cb140;
extern "C" uint8_t DAT_1436cfb18;

File_14015afb0* TESForm_GetFile(Form_14015afb0* form, int index);
void TESForm_AddCompileIndex(uint32_t& formId, File_14015afb0* file);
void* TESForm_GetFormByNumericID(uint32_t formId);

void TESImageSpaceModifiableForm_InitComponent(Object_14015afb0* obj, Form_14015afb0* form)
{
    if (obj->formRef != 0)
    {
        uint32_t formId = (uint32_t)obj->formRef;
        if (form != 0)
        {
            TESForm_AddCompileIndex(formId, TESForm_GetFile(form, -1));
        }
        void* cast = __RTDynamicCast(TESForm_GetFormByNumericID(formId), 0, &DAT_1436cb140, &DAT_1436cfb18, 0);
        obj->formRef = (uint64_t)cast;
        if (cast == 0 && form != 0)
            form->unk1C8();
    }
}
}   // namespace f4m_14015afb0

// @f4 0x14015b030
// TESImageSpaceModifiableForm::CopyComponent   tesimagespacemodifiableform.cpp:95
namespace f4m_14015b040 {
// src: FO4 RTTI identifies BaseFormComponent and TESImageSpaceModifiableForm.
class BaseFormComponent{public:virtual ~BaseFormComponent();};class TESImageSpaceModifiableForm:public BaseFormComponent{public:void* imageSpace;void TESImageSpaceModifiableForm_CopyComponent(BaseFormComponent*);};void TESImageSpaceModifiableForm::TESImageSpaceModifiableForm_CopyComponent(BaseFormComponent* value){TESImageSpaceModifiableForm* other=dynamic_cast<TESImageSpaceModifiableForm*>(value);if(other)imageSpace=other->imageSpace;}
}   // namespace f4m_14015b040

// @f4 0x14015b080
// TESImageSpaceModifiableForm::`scalar deleting destructor'
namespace f4m_14015b090 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bf38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESImageSpaceModifiableForm_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bf38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14015b090
