#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x1400544c0
// BGSNativeTerminalForm::BGSNativeTerminalForm   bgsnativeterminalform.cpp:27
namespace f4m_1400544c0 {
class BGSNativeTerminalForm;
extern void (*DAT_142c4c400)(BGSNativeTerminalForm*);
class BGSNativeTerminalForm {
public:
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();

};

// src: RTTI for BGSNativeTerminalForm; initializes the component state.
BGSNativeTerminalForm::BGSNativeTerminalForm()
{
    DAT_142c4c400(this);
}
}   // namespace f4m_1400544c0

// @f4 0x1400544f0
// BGSNativeTerminalForm::InitializeDataComponent   bgsnativeterminalform.cpp:34
namespace f4m_1400544f0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void BGSNativeTerminalForm_InitializeDataComponent(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace f4m_1400544f0

// @f4 0x140054500
// BGSNativeTerminalForm::ClearDataComponent   bgsnativeterminalform.cpp:42
namespace f4m_140054500 {
void BGSNativeTerminalForm_ClearDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140054500

// @f4 0x140054510
// BGSNativeTerminalForm::InitComponent   bgsnativeterminalform.cpp:49
namespace f4m_140054510 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce3b0[];
extern unsigned char DAT_1436cb140[];

void BGSNativeTerminalForm_InitComponent(uint64_t arg1, uint64_t arg2)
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
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce3b0), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
            if (!(callResult881 != 0)) {
                *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
            }
        }
    }
}
}   // namespace f4m_140054510

// @f4 0x140054590
// BGSNativeTerminalForm::CopyComponent   bgsnativeterminalform.cpp:61
namespace f4m_140054590 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce380[];
extern unsigned char DAT_1436cdee8[];

void BGSNativeTerminalForm_CopyComponent(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg2, 0, reinterpret_cast<uintptr_t>(DAT_1436cdee8), reinterpret_cast<uintptr_t>(DAT_1436ce380), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value2;
    return;
}
}   // namespace f4m_140054590

// @f4 0x1400545e0
// BGSNativeTerminalForm::CopyComponent   bgsnativeterminalform.cpp:71
namespace f4m_1400545e0 {
struct FormComponent {
    virtual void Initialize();
    virtual uint32_t GetComponentType() const;
};

struct NativeTerminalForm : FormComponent {
    void* terminal;
    void BGSNativeTerminalForm_CopyComponent_2(const FormComponent* source);
};

void NativeTerminalForm::BGSNativeTerminalForm_CopyComponent_2(const FormComponent* source)
{
    if (source) {
        const uint32_t sourceType = source->GetComponentType();
        if (sourceType == GetComponentType())
            terminal = static_cast<const NativeTerminalForm*>(source)->terminal;
    }
}
}   // namespace f4m_1400545e0

// @f4 0x140054650
// <lambda_af47a19afae4a10a7d7cf8efe975c751>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140054650 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_af47a19a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140054650

// @f4 0x1400546d0
// <lambda_d640e40fda8b8e52c252765df004c1c2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400546d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d640e40f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400546d0

// @f4 0x140054780
// <lambda_9cc23f7b333c31d67bf52f0a96b9e546>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140054780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9cc23f7b_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140054780

// @f4 0x1400547d0
// <lambda_9cc23f7b333c31d67bf52f0a96b9e546>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400547d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9cc23f7b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400547d0

// @f4 0x140054850
// <lambda_351b1729fcd04fd09e5ca783fd9e479f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140054850 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_351b1729_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140054850

// @f4 0x140054870
// <lambda_351b1729fcd04fd09e5ca783fd9e479f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140054870 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_351b1729(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140054870

// @f4 0x1400548c0
// TESForm::InitItemTT<BGSTerminal,TESForm::DefaultFormIDResolver<BGSTerminal> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSTerminal_DEFINED")
namespace f4m_1400548c0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSTerminal_DEFINED
#define F4_FORM_REFERENCE_BGSTerminal_DEFINED
class BGSTerminal : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSTerminal>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSTerminal*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400548c0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSTerminal_DEFINED")

// @f4 0x140054950
// TESForm::DefaultFormIDResolver<BGSTerminal>::operator()   tesform.h:1147
namespace f4m_140054950 {
class BGSTerminal : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks up the form by ID and returns it when it is a terminal.
BGSTerminal* TESForm_DefaultFormIDResolver_op_call(void* self, const uint32_t* formID)
{
    return dynamic_cast<BGSTerminal*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140054950

// @f4 0x140054980
// BGSNativeTerminalForm::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140054980 {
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

BaseFormComponent* BGSNativeTerminalForm_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace f4m_140054980
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1400549d0
// BGSNativeTerminalForm::GetFormComponentType   bgsnativeterminalform.h:31
namespace f4m_1400549d0 {
class BGSNativeTerminalForm;

unsigned int BGSNativeTerminalForm_GetFormComponentType(const BGSNativeTerminalForm*)
{
    return 0x52544e43u;
}
}   // namespace f4m_1400549d0

// @f4 0x1429a29e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a29f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a29f0

// @f4 0x142b528c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b528d0 {
class BSHandleRefObject142b528d0 {
public:
    virtual ~BSHandleRefObject142b528d0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b528d0 {
    BSHandleRefObject142b528d0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b528d0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b528d0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b528d0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b528d0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b528d0
