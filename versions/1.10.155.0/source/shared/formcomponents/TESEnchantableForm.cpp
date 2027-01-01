#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140150410
// TESEnchantableForm::TESEnchantableForm   tesenchantableform.cpp:28
namespace f4m_140150420 {
extern void* DAT_142c59048[]; // ??_7TESEnchantableForm@@6B@

class TESEnchantableForm {
public:
    TESEnchantableForm* TESEnchantableForm_ctor();

    void**   vtable;      // 0x00
    void*    enchantment; // 0x08
    uint32_t castingType; // 0x10
};

TESEnchantableForm* TESEnchantableForm::TESEnchantableForm_ctor()
{
    castingType = 3;
    vtable = DAT_142c59048;
    memset(&enchantment, 0, 8);
    return this;
}
}   // namespace f4m_140150420

// @f4 0x140150440
// TESEnchantableForm::InitializeDataComponent   tesenchantableform.cpp:36
namespace f4m_140150450 {
// Sets an enchantable-form component's data to its defaults: no enchantment, casting type 3, no amount.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class EnchantmentItem;

// src: RTTI (TESEnchantableForm)
class TESEnchantableForm
{
public:
    virtual ~TESEnchantableForm();

    void TESEnchantableForm_InitializeDataComponent();

    EnchantmentItem* formEnchanting;
    uint16_t castingType;
    uint16_t amountOfEnchantment;
};

void TESEnchantableForm::TESEnchantableForm_InitializeDataComponent()
{
    castingType = 3;
    amountOfEnchantment = 0;
    formEnchanting = 0;
}
}   // namespace f4m_140150450

// @f4 0x140150460
// TESEnchantableForm::ClearDataComponent   tesenchantableform.cpp:45
namespace f4m_140150470 {
// Does nothing (an empty override or callback).
void TESEnchantableForm_ClearDataComponent()
{
}
}   // namespace f4m_140150470

// @f4 0x140150470
// TESEnchantableForm::InitComponent   tesenchantableform.cpp:126
namespace f4m_140150480 {
class EnchantmentItem : public TESForm
{
};
struct FormOperations
{
    void* baseOperations[57];
    void (*ResolveMissingEnchantment)(TESForm* form);
};
struct PluginFile;
struct EnchantmentSlot
{
    void* vtable;
    union
    {
        uintptr_t serializedFormId;
        EnchantmentItem* enchantment;
    };
};

PluginFile* TESForm_GetFile(TESForm* form, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
bool EnchantmentItem_IsValidEnchantForObject(EnchantmentItem* enchantment, TESForm* form);

void TESEnchantableForm_InitComponent(EnchantmentSlot* slot, TESForm* form)
{
    if (slot->serializedFormId)
    {
        uint32_t formId = static_cast<uint32_t>(slot->serializedFormId);
        if (form)
        {
            PluginFile* file = TESForm_GetFile(form, -1);
            TESForm_AddCompileIndex(&formId, file);
        }
        slot->enchantment = dynamic_cast<EnchantmentItem*>(TESForm_GetFormByNumericID(formId));
        if (!slot->enchantment && form)
        {
            const FormOperations* operations = *reinterpret_cast<const FormOperations* const*>(form);
            operations->ResolveMissingEnchantment(form);
        }
        if (slot->enchantment && form && !EnchantmentItem_IsValidEnchantForObject(slot->enchantment, form))
            slot->enchantment = 0;
    }
}
}   // namespace f4m_140150480

// @f4 0x140150530
// TESEnchantableForm::CopyComponent   tesenchantableform.cpp:70
namespace f4m_140150540 {
// Copies the enchantment, its amount and the casting type of another enchantable-form component, when the other
// component is one.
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

class EnchantmentItem;

// src: RTTI (TESEnchantableForm); its slot and fields after CommonLibF4 FormComponents.h.
class TESEnchantableForm : public BaseFormComponent
{
public:
    virtual int GetCastingType() const;   // slot 07

    void TESEnchantableForm_CopyComponent(BaseFormComponent* copy);

    EnchantmentItem* formEnchanting;
    uint16_t castingType;
    uint16_t amountOfEnchantment;
};

void TESEnchantableForm::TESEnchantableForm_CopyComponent(BaseFormComponent* copy)
{
    TESEnchantableForm* form = dynamic_cast<TESEnchantableForm*>(copy);
    if (form)
    {
        formEnchanting = form->formEnchanting;
        amountOfEnchantment = form->amountOfEnchantment;
        castingType = static_cast<uint16_t>(form->GetCastingType());
    }
}
}   // namespace f4m_140150540

// @f4 0x140150590
// TESEnchantableForm::GetFormEnchanting   tesenchantableform.cpp:173
namespace f4m_1401505a0 {
extern "C" void* DAT_1436d61f8;
extern "C" void* DAT_1436cb140;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* ExtraDataList_GetEnchantment(void* self);

extern "C" void* TESEnchantableForm_GetFormEnchanting(void* self, void* arg)
{
    void* rbx = nullptr;
    void* rax = RTDynamicCast(self, nullptr, &DAT_1436cb140, &DAT_1436d61f8, 0);
    if (rax != nullptr) {
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 8);
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (arg != nullptr) {
        return ExtraDataList_GetEnchantment(arg);
    }
    return rbx;
}
}   // namespace f4m_1401505a0

// @f4 0x140150600
// TESEnchantableForm::GetFormBaseCharge   tesenchantableform.cpp:188
namespace f4m_140150610 {
// addr: 0x140150610
// src: RTTI

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d61f8[];

struct EnchantableFormData_140150610 {
    uint8_t unk00[0x12];
    uint16_t enchantmentId;
};

uint16_t ExtraDataList_GetBaseCharge(void* form);

uint16_t TESEnchantableForm_GetFormBaseCharge(void* form, void* fallback)
{
    uint16_t enchantmentId = 0;
    EnchantableFormData_140150610* enchantable =
        (EnchantableFormData_140150610*)__RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436d61f8, 0);
    if (enchantable != 0) {
        enchantmentId = enchantable->enchantmentId;
    }
    if (enchantmentId == 0 && fallback != 0) {
        return ExtraDataList_GetBaseCharge(fallback);
    }
    return enchantmentId;
}
}   // namespace f4m_140150610

// @f4 0x140150680
// <lambda_4ec823768e9018cddaf08a1a7fd6e6f2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140150690 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4ec82376_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140150690

// @f4 0x140150700
// <lambda_2421dda63355685c47f201af73ad1c73>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140150710 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_2421dda6_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140150710

// @f4 0x140150790
// <lambda_c20a0e6eec799f70696849139f8d81f0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401507a0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_c20a0e6e_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401507a0

// @f4 0x1401507b0
// <lambda_c20a0e6eec799f70696849139f8d81f0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401507c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_c20a0e6e(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401507c0

// @f4 0x1401507e0
// <lambda_6e8c59af36bb483e6ba744e1a053929a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401507f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e8c59af_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401507f0

// @f4 0x140150830
// <lambda_6e8c59af36bb483e6ba744e1a053929a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140150840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e8c59af(ManagedObject* const& object)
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
}   // namespace f4m_140150840

// @f4 0x1401508a0
// TESEnchantableForm::`scalar deleting destructor'
namespace f4m_1401508b0 {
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
void* TESEnchantableForm_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1401508b0

// @f4 0x1401508f0
// TESEnchantableForm::GetCastingType   tesenchantableform.h:46
namespace f4m_140150900 {
class TESEnchantableForm {
public:
    uint32_t TESEnchantableForm_GetCastingType() const;
};

uint32_t TESEnchantableForm::TESEnchantableForm_GetCastingType() const
{
    return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const unsigned char*>(this) + 0x10);
}
}   // namespace f4m_140150900

// @f4 0x140150900
// TESEnchantableForm::QBaseCharge   tesenchantableform.h:67
namespace f4m_140150910 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int TESEnchantableForm_QBaseCharge(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_140150910

// @f4 0x140150910
// TESEnchantableForm::QBaseEnchanting   tesenchantableform.h:62
namespace f4m_140150920 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* TESEnchantableForm_QBaseEnchanting(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140150920

// @f4 0x140150920
// TESEnchantableForm::SetBaseCharge   tesenchantableform.h:70
namespace f4m_140150930 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

void TESEnchantableForm_SetBaseCharge(UnkObject* self, uint16_t value) {
    self->unk12 = value;
}
}   // namespace f4m_140150930

// @f4 0x140150930
// TESEnchantableForm::SetBaseEnchanting   tesenchantableform.h:64
namespace f4m_140150940 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void TESEnchantableForm_SetBaseEnchanting(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_140150940

// @f4 0x140150940
// TESEnchantableForm::SetCastingType   tesenchantableform.h:43
namespace f4m_140150950 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

void TESEnchantableForm_SetCastingType(UnkObject* self, uint16_t value) {
    self->unk10 = value;
}
}   // namespace f4m_140150950

// @f4 0x1429abda0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429abdb0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429abdb0

// @f4 0x1429abdb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429abdc0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429abdc0

// @f4 0x142b57b80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b57b90

// @f4 0x142b57b90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b57ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b57ba0
