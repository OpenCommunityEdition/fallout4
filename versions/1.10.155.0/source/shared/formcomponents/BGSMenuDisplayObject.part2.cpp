#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140142140
// BGSMenuDisplayObject::CopyComponent   bgsmenudisplayobject.cpp:103
namespace f4m_140142150 {
// Copies the menu display object of another menu-display component, when the other component is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class TESBoundObject;

// src: RTTI (BGSMenuDisplayObject); its field after CommonLibF4 FormComponents.h.
class BGSMenuDisplayObject : public BaseFormComponent
{
public:
    void BGSMenuDisplayObject_CopyComponent(BaseFormComponent* copy);

    TESBoundObject* menuDispObject;
};

void BGSMenuDisplayObject::BGSMenuDisplayObject_CopyComponent(BaseFormComponent* copy)
{
    BGSMenuDisplayObject* object = dynamic_cast<BGSMenuDisplayObject*>(copy);
    if (object)
        menuDispObject = object->menuDispObject;
}
}   // namespace f4m_140142150

// @f4 0x140142190
// BGSMenuDisplayObject::InitComponent   bgsmenudisplayobject.cpp:73
namespace f4m_1401421a0 {
extern "C" void* TESForm_GetFile(void* self, int index);
extern "C" void TESForm_AddCompileIndex(uint32_t* index, void* file);
extern "C" void* TESForm_GetFormByNumericID(uint32_t index);

struct Cls_1401421a0 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BGSMenuDisplayObject_InitComponent(Cls_1401421a0* self, void* form)
{
    uint32_t index = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    if (index != 0) {
        void* file = TESForm_GetFile(form, -1);
        TESForm_AddCompileIndex(&index, file);
        void* obj = TESForm_GetFormByNumericID(index);
        if (obj != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            if (reinterpret_cast<bool(*)(void*)>(vtbl[0x2e])(obj)) {
                self->unk08 = obj;
                return;
            }
        }
        self->unk08 = nullptr;
    }
}
}   // namespace f4m_1401421a0

// @f4 0x140142210
// BGSMenuDisplayObject::GetMenuDisplayObjectForForm   bgsmenudisplayobject.cpp:154
namespace f4m_140142220 {
// Interface whose slot 7 reports a value.
class ValueSource
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void Function05();
    virtual void Function06();
    virtual uint32_t GetValue();
};

// A game form; its type byte is at 0x1a.
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
    uint8_t pad1b[0x30 - 0x1b];
    ValueSource listSource;  // 0x30
    uint8_t pad38[0xe0 - 0x38];
    ValueSource objectSource;  // 0xe0
};

bool TESFormUtils_IsSpellForm(TESForm* form);

// Reads the value from the form's source: the one at 0x30 for types 0x15 and 0x7b, the one at 0xe0 for other
// forms that qualify.
uint32_t BGSMenuDisplayObject_GetMenuDisplayObjectForForm(TESForm* form)
{
    ValueSource* source = 0;
    if (form)
    {
        uint32_t type = form->formType;
        if (type == 0x15 || type == 0x7b)
        {
            source = &form->listSource;
        }
        else if (TESFormUtils_IsSpellForm(form))
        {
            source = &form->objectSource;
        }
    }
    if (source)
    {
        return source->GetValue();
    }
    return 0;
}
}   // namespace f4m_140142220

// @f4 0x140142270
// BGSMenuDisplayObject::GetFormAsMenuDisplayObject   bgsmenudisplayobject.cpp:168
namespace f4m_140142280 {
// A form-like object whose type byte selects an attachment.  src: reasoned name
struct FormObject {
    char pad00[0x1a];
    uint8_t type;   // +0x1a
};

extern "C" bool TESFormUtils_IsSpellForm(FormObject* self);

// Returns the attachment selected by the object's type.
void* BGSMenuDisplayObject_GetFormAsMenuDisplayObject(FormObject* self)
{
    if (self != NULL) {
        uint32_t type = self->type;
        if (type == 0x15 || type == 0x7b)
            return (char*)self + 0x30;

        if (TESFormUtils_IsSpellForm(self))
            return (char*)self + 0xe0;
    }

    return NULL;
}
}   // namespace f4m_140142280

// @f4 0x1401424e0
// BGSMenuDisplayObject::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_1401424f0 {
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

BaseFormComponent* BGSMenuDisplayObject_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace f4m_1401424f0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
