#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14015ac30
// TESHealthForm::InitializeDataComponent   teshealthform.cpp:41
namespace f4m_14015ac40 {
struct Object_14015ac40
{
    void TESHealthForm_InitializeDataComponent();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0x64.
void Object_14015ac40::TESHealthForm_InitializeDataComponent()
{
    value = 0x64;
}
}   // namespace f4m_14015ac40

// @f4 0x14015ac40
// TESHealthForm::ClearDataComponent   teshealthform.cpp:49
namespace f4m_14015ac50 {
// Does nothing (an empty override or callback).
void TESHealthForm_ClearDataComponent()
{
}
}   // namespace f4m_14015ac50

// @f4 0x14015ac50
// TESHealthForm::CopyComponent   teshealthform.cpp:56
namespace f4m_14015ac60 {
// Copies the health of another health component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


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

// src: RTTI (TESHealthForm), health after CommonLibF4 FormComponents.h
class TESHealthForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    uint32_t health;   // 08
};

void TESHealthForm::CopyComponent(BaseFormComponent* copy)
{
    TESHealthForm* other = dynamic_cast<TESHealthForm*>(copy);
    if (other)
        health = other->health;
}
}   // namespace f4m_14015ac60

// @f4 0x14015aca0
// TESHealthForm::GetFormHealth   teshealthform.cpp:92
namespace f4m_14015acb0 {
// src: RTTI
class TESForm {
public:
    virtual ~TESForm();

    uint8_t unk08[0x12];
    uint8_t formType;  // +0x1a

    uint32_t GetFormType() const { return formType; }
};

// src: RTTI
class TESHealthForm {
public:
    virtual ~TESHealthForm();

    uint32_t health;  // +0x08
};

// src: RTTI
class TESObjectARMO : public TESForm {
public:
    uint8_t unk020[0x29c - 0x20];
    uint32_t health;  // +0x29c
};

// src: RTTI
class TESAmmo : public TESForm {
public:
    uint8_t unk020[0x168 - 0x20];
    uint32_t health;  // +0x168
};

// src: RTTI
class TBO_InstanceData {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual uint32_t GetHealth();
};

uint32_t TESHealthForm_GetFormHealth(TESForm* form, TBO_InstanceData* instance) {
    uint32_t health = instance ? instance->GetHealth() : 0;
    if (!health && form) {
        switch (form->GetFormType()) {
        case 0x1d:  // ARMO
            health = static_cast<TESObjectARMO*>(form)->health;
            break;
        case 0x2c:  // AMMO
            health = static_cast<TESAmmo*>(form)->health;
            break;
        default: {
            TESHealthForm* healthForm = dynamic_cast<TESHealthForm*>(form);
            if (healthForm)
                health = healthForm->health;
        }
        }
    }
    return health;
}
}   // namespace f4m_14015acb0

// @f4 0x14015ad60
// <lambda_fdc9954727b4804f7ba087870ec2d7d1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14015ad70 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_fdc99547_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14015ad70

// @f4 0x14015adf0
// <lambda_3eceb5c63ce753b788141abe8bde6cf2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14015ae00 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_3eceb5c6_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14015ae00

// @f4 0x14015ae10
// <lambda_3eceb5c63ce753b788141abe8bde6cf2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14015ae20 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_3eceb5c6(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14015ae20

// @f4 0x14015ae40
// TESHealthForm::`scalar deleting destructor'
namespace f4m_14015ae50 {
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
void* TESHealthForm_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_14015ae50

// @f4 0x1429ac150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ac160 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429ac160

// @f4 0x142b57d70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57d80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b57d80
