#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1401420e0
// BGSMenuDisplayObject::BGSMenuDisplayObject   bgsmenudisplayobject.cpp:29
namespace f4m_1401420f0 {
extern void* DAT_142c582e8[];

void** BGSMenuDisplayObject_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c582e8;
	return apThis;
}
}   // namespace f4m_1401420f0

// @f4 0x140142100
// BGSMenuDisplayObject::~BGSMenuDisplayObject   bgsmenudisplayobject.cpp:37
namespace f4m_140142110 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_140142110(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_140142110

// @f4 0x140142120
// BGSMenuDisplayObject::InitializeDataComponent   bgsmenudisplayobject.cpp:45
namespace f4m_140142130 {
struct Self140142130 {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void BGSMenuDisplayObject_InitializeDataComponent(Self140142130* self)
{
    self->field08 = 0;
}
}   // namespace f4m_140142130

// @f4 0x140142130
// BGSMenuDisplayObject::ClearDataComponent   bgsmenudisplayobject.cpp:53
namespace f4m_140142140 {
// Does nothing (an empty override or callback).
void BGSMenuDisplayObject_ClearDataComponent()
{
}
}   // namespace f4m_140142140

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

// @f4 0x1401422d0
// <lambda_919e7761bac09fbbdce65be95ba6d06c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401422e0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_919e7761_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401422e0

// @f4 0x140142350
// <lambda_3864a1828226b3940824106487f431cb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140142360 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3864a182_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140142360

// @f4 0x1401423e0
// <lambda_6ab2d6637ecd9bd725f8d6a63baff2d7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401423f0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_6ab2d663_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401423f0

// @f4 0x140142400
// <lambda_6ab2d6637ecd9bd725f8d6a63baff2d7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140142410 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_6ab2d663(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140142410

// @f4 0x140142430
// <lambda_17c98b576fc44a070a1c5bb1a4241485>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140142440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_17c98b57_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140142440

// @f4 0x140142480
// <lambda_17c98b576fc44a070a1c5bb1a4241485>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140142490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_17c98b57(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140142490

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

// @f4 0x1429aade0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429aadf0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429aadf0

// @f4 0x1429aadf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429aae00 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429aae00

// @f4 0x142b57380
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b57390

// @f4 0x142b57390
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b573a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b573a0
