#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140161db0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140161dc0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140161dc0

// @f4 0x140161e00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140161e10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140161e10

// @f4 0x140161e70
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140161e80 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140161e80

// @f4 0x140161ed0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140161ee0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140161ee0

// @f4 0x140161f10
// TESHarvestEvent::RegisterSink   tesproduceform.cpp:52
namespace f4m_140161f20 {
struct Object;
struct Owner;
Owner* TESHarvestEvent_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESHarvestEvent_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(TESHarvestEvent_QEventSource(object), object);
}
}   // namespace f4m_140161f20

// @f4 0x140161f40
// TESHarvestEvent::UnregisterSink   tesproduceform.cpp:57
namespace f4m_140161f50 {
struct Object;
struct Owner;
Owner* TESHarvestEvent_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESHarvestEvent_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(TESHarvestEvent_QEventSource(object), object);
}
}   // namespace f4m_140161f50

// @f4 0x140161f70
// TESProduceForm::TESProduceForm   tesproduceform.cpp:72
namespace f4m_140161f80 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};
extern void* DAT_142c5a198[];

Object* TESProduceForm_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142c5a198;
	apThis->u10 = 0;
	apThis->u8 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140161f80

// @f4 0x140161fa0
// TESProduceForm::InitializeDataComponent   tesproduceform.cpp:80
namespace f4m_140161fb0 {
// Sets a produce-form component's data to its defaults: no produce item, no harvest sound, no chances.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class BGSSoundDescriptorForm;
class TESBoundObject;

// src: RTTI (TESProduceForm)
class TESProduceForm
{
public:
    virtual ~TESProduceForm();

    void TESProduceForm_InitializeDataComponent();

    BGSSoundDescriptorForm* harvestSound;
    TESBoundObject* produceItem;
    int8_t produceChance[4];
};

void TESProduceForm::TESProduceForm_InitializeDataComponent()
{
    produceItem = 0;
    harvestSound = 0;
    produceChance[0] = 0;
    produceChance[1] = 0;
    produceChance[2] = 0;
    produceChance[3] = 0;
}
}   // namespace f4m_140161fb0

// @f4 0x140161fc0
// TESProduceForm::ClearDataComponent   tesproduceform.cpp:90
namespace f4m_140161fd0 {
// Does nothing (an empty override or callback).
void TESProduceForm_ClearDataComponent()
{
}
}   // namespace f4m_140161fd0

// @f4 0x140161fd0
// TESProduceForm::CopyComponent   tesproduceform.cpp:112
namespace f4m_140161fe0 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d6278[];
extern unsigned char DAT_1436cdee8[];

void TESProduceForm_CopyComponent(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg2, 0, reinterpret_cast<uintptr_t>(DAT_1436cdee8), reinterpret_cast<uintptr_t>(DAT_1436d6278), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
    if ((callResult1 + 0x18) == 0) {
        return;
    }
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>((callResult1 + 0x18));
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value6;
    return;
}
}   // namespace f4m_140161fe0

// @f4 0x140162030
// TESProduceForm::InitComponent   tesproduceform.cpp:173
namespace f4m_140162040 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
};

class TESBoundObject : public TESForm
{
};

void* BGSAudio_GetSoundDescriptor(uint32_t formId);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);

union FormRef_140162040
{
    uint32_t id;
    void* form;
};

class TESProduceForm
{
public:
    char pad00[8];
    FormRef_140162040 harvest;      // 0x08
    FormRef_140162040 bound;        // 0x10

    void TESProduceForm_InitComponent(TESForm* owner);
};

void TESProduceForm::TESProduceForm_InitComponent(TESForm* owner)
{
    uint32_t first = harvest.id;
    if (first) {
        uint32_t id = first;
        if (owner) {
            TESForm::AddCompileIndex(id, owner->GetFile(-1));
            harvest.form = BGSAudio_GetSoundDescriptor(id);
        }
    }
    uint32_t second = bound.id;
    if (second) {
        uint32_t id = second;
        if (owner) {
            TESForm::AddCompileIndex(id, owner->GetFile(-1));
            bound.form = dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(id));
        }
    }
}
}   // namespace f4m_140162040

// @f4 0x1401626c0
// TESProduceForm::UpdateProduce3D   tesproduceform.cpp:381
namespace f4m_1401626d0 {
class NiRTTI;
class NiNode;
class NiAVObject;
class NiSwitchNode;
class TESObjectREFR;

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI *GetRTTI() const;
    virtual const NiNode *IsNodeConst() const;
    virtual NiNode *IsNode();
};

class NiUpdateData {
public:
    float fTime;
    void *pCamera;
    void *pCallback;
    unsigned int uiFlags;
    NiUpdateData() : fTime(0.0f), pCamera(0), pCallback(0), uiFlags(0) {}
};

class NiAVObject : public NiObject {
public:
    void Update(NiUpdateData &arData);
};

class NiNode : public NiAVObject {
public:
    char pad08[0x128 - 8];
    NiAVObject **ppChildren;
    unsigned short usCapacity;
    unsigned short usSize;
    unsigned short usESize;
    unsigned short usGrowBy;
};

class NiSwitchNode : public NiNode {
public:
    NiAVObject *GetActiveChild() const;
    void SetIndex(int aIndex);
};

class TaskQueueInterface {
public:
    void QueueSetSwitchnodeIndex(TESObjectREFR *apRef, unsigned int aIndex);
};

enum ENUM_FORM_ID { kFORM_FLOR = 0x28, kFORM_TREE = 0x29 };
class TESForm {
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)formType; }
    char pad00[0x10];
    unsigned int formFlags;
    char pad14[0x1a - 0x14];
    unsigned char formType;
    char pad1b[0x20 - 0x1b];
};

class TESObjectREFR : public TESForm {
public:
    char pad20[0xe0 - 0x20];
    TESForm *pObjectReference;
};

namespace {
struct FloraAlphaTestSetter {
    bool bAlphaTest;
};
struct VisitorA {
    bool bFlag;
};
struct VisitorB {
    bool bFlag;
};
}

extern const NiRTTI NiSwitchNode_ms_RTTI;          // NiSwitchNode::ms_RTTI
extern TaskQueueInterface *TaskQueueInterface_pInstance;   // TaskQueueInterface singleton
extern void *BSShaderManager_St;
extern int BSVisit_TraverseScenegraphGeometries(NiAVObject *apAVObject, FloraAlphaTestSetter &arVisitor);
extern int BSVisit_TraverseScenegraphAVObjects(NiAVObject *apAVObject, VisitorA &arVisitor);
extern int BSVisit_TraverseScenegraphAVObjects_2(NiAVObject *apAVObject, VisitorB &arVisitor);

class TESProduceForm {
public:
    static void UpdateProduce3D(TESObjectREFR &arRef, NiAVObject *apRef3D, bool aDeferUpdate3D);
};

// src: PC_PDB_2019 0x1401626d0
void TESProduceForm::UpdateProduce3D(TESObjectREFR &arRef, NiAVObject *apRef3D, bool aDeferUpdate3D)
{
    FloraAlphaTestSetter alphaset;
    if (!apRef3D)
        return;
    ENUM_FORM_ID eType = arRef.pObjectReference->GetFormType();
    if (eType != kFORM_FLOR && eType != kFORM_TREE)
        return;
    NiNode *pNode = apRef3D->IsNode();
    if (!pNode)
        return;
    NiSwitchNode *pSwitch = 0;
    if (pNode->usSize > 0) {
        NiAVObject *pChild = pNode->ppChildren[0];
        if (pChild && pChild->GetRTTI() == &NiSwitchNode_ms_RTTI)
            pSwitch = static_cast<NiSwitchNode *>(pChild);
    }
    if (pSwitch) {
        if (pSwitch->usESize == 2) {
            unsigned int uiIndex = (arRef.formFlags >> 13) & 1;
            if (aDeferUpdate3D) {
                TaskQueueInterface_pInstance->QueueSetSwitchnodeIndex(&arRef, uiIndex);
            } else {
                VisitorA kVisitorA;
                VisitorB kVisitorB;
                void *pManager = BSShaderManager_St;
                NiAVObject *pActive = pSwitch->GetActiveChild();
                if (pManager && pActive) {
                    kVisitorA = VisitorA();
                    BSVisit_TraverseScenegraphAVObjects(pActive, kVisitorA);
                }
                pSwitch->SetIndex(uiIndex);
                pActive = pSwitch->GetActiveChild();
                if (pManager && pActive) {
                    kVisitorB = VisitorB();
                    BSVisit_TraverseScenegraphAVObjects_2(pActive, kVisitorB);
                }
                NiUpdateData upd;
                pSwitch->Update(upd);
            }
        }
    } else {
        alphaset.bAlphaTest = (arRef.formFlags >> 13) & 1;
        BSVisit_TraverseScenegraphGeometries(pNode, alphaset);
    }
}
}   // namespace f4m_1401626d0

// @f4 0x140162860
// TESProduceForm::SetHarvested   tesproduceform.cpp:318
namespace f4m_140162870 {
class ExtraDataList;
void* TESForm_GetFormComponent(ExtraDataList* list, uint32_t type);

class TESObjectREFR;
void TESForm_SetEmpty(TESObjectREFR* ref, bool flag);
void TESProduceForm_UpdateProduce3D(TESObjectREFR* ref, void* data, bool flag);
void* TESObjectREFR_GetOriginalObjectReference(TESObjectREFR* ref);

struct ResetEvent {
    __forceinline ResetEvent(void* cell, TESObjectREFR* ref) : cell(cell), ref(ref), extra(0) {}

    void* cell;
    TESObjectREFR* ref;
    void* extra;
};

struct EventSource;
EventSource* TESHarvestEvent_QEventSource();
void BSTEventSource_Notify(EventSource* source, const ResetEvent& event);

class TESObjectREFR {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void ClearFlags(uint32_t flags);
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void* GetLinked();

    uint8_t unk08[0xd8];
    ExtraDataList* extraList;
};

// Resets the reference when it has the reset data; returns whether it did.
bool TESProduceForm_SetHarvested(TESObjectREFR* ref, bool flag) {
    if (ref && TESForm_GetFormComponent(ref->extraList, 0x44525043)) {
        ref->ClearFlags(0x200000);
        TESForm_SetEmpty(ref, flag);
        if (ref->GetLinked()) {
            TESProduceForm_UpdateProduce3D(ref, ref->GetLinked(), true);
        }
        ResetEvent event(TESObjectREFR_GetOriginalObjectReference(ref), ref);
        BSTEventSource_Notify(TESHarvestEvent_QEventSource(), event);
        return true;
    }
    return false;
}
}   // namespace f4m_140162870

// @f4 0x140162960
// TESHarvestEvent::`anonymous namespace'::QEventSource   tesproduceform.cpp:45
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140162970 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_f;
extern uint32_t DAT_1458d42b8;
extern void QEventSource_2_destroy_evtSource();
extern int atexit_f(void (*cleanup)());

EventSourceState* TESHarvestEvent_QEventSource()
{
    const uint32_t initialized = 1;
    if ((DAT_1458d42b8 & initialized) == 0) {
        DAT_1458d42b8 |= initialized;
        evtSource_f.Initialize();
        atexit_f(&QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_140162970
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140162a00
// TESHarvestEvent::NotifyOfHarvest   tesproduceform.cpp:62
namespace f4m_140162a10 {
uint64_t TESHarvestEvent_QEventSource();
void BSTEventSource_Notify(uint64_t object, uint64_t* values);

void TESHarvestEvent_NotifyOfHarvest(uint64_t first, uint64_t second, uint64_t third)
{
    uint64_t values[3] = { first, second, third };
    uint64_t object = TESHarvestEvent_QEventSource();
    BSTEventSource_Notify(object, values);
}
}   // namespace f4m_140162a10

// @f4 0x140162a30
// <lambda_1649b116a161923bccb8df30a2dc0f96>::operator()   tesproduceform.cpp:414
namespace f4m_140162a40 {
// src: reasoned callback enabling an object with a nonempty virtual query.
uint32_t EnableQueriedObject(void *, void *object) {
  typedef void *(*Query)(void *);
  if (reinterpret_cast<Query>((*static_cast<void ***>(object))[20])(object)) {
    typedef void (*SetEnabled)(void *, bool);
    reinterpret_cast<SetEnabled>((*static_cast<void ***>(object))[45])(object,
                                                                    true);
  }
  return 0;
}
}   // namespace f4m_140162a40

// @f4 0x140162a70
// <lambda_1649b116a161923bccb8df30a2dc0f96>::<helper_func_cdecl>   tesproduceform.cpp:419
namespace f4m_140162a80 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void* unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint8_t flag);
};

int lambda_1649b116(Object* object)
{
    if (object->unknown0a0())
        object->unknown168(1);
    return 0;
}
}   // namespace f4m_140162a80

// @f4 0x140162ac0
// <lambda_71105d9a81a4bec011da8c51df4b0afe>::operator()   tesproduceform.cpp:431
namespace f4m_140162ad0 {
// src: reasoned callback disabling an object with a nonempty virtual query.
uint32_t DisableQueriedObject(void *, void *object) {
  typedef void *(*Query)(void *);
  if (reinterpret_cast<Query>((*static_cast<void ***>(object))[20])(object)) {
    typedef void (*SetEnabled)(void *, bool);
    reinterpret_cast<SetEnabled>((*static_cast<void ***>(object))[45])(object,
                                                                    false);
  }
  return 0;
}
}   // namespace f4m_140162ad0

// @f4 0x140162b00
// <lambda_71105d9a81a4bec011da8c51df4b0afe>::<helper_func_cdecl>   tesproduceform.cpp:436
namespace f4m_140162b10 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void* unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(void* context);
};

int lambda_71105d9a(Object* object)
{
    if (object->unknown0a0())
        object->unknown168(0);
    return 0;
}
}   // namespace f4m_140162b10

// @f4 0x140162b60
// <lambda_e25c1e7b94b68a629e42becfa88bca75>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140162b70 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e25c1e7b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140162b70

// @f4 0x140162be0
// <lambda_5663f41e659b1b8449f1e1adfadd95d3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140162bf0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5663f41e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140162bf0

// @f4 0x140162c70
// <lambda_e7f54d151fdd71608722fcab56b967a3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140162c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e7f54d15_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140162c80

// @f4 0x140162cc0
// <lambda_e7f54d151fdd71608722fcab56b967a3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140162cd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e7f54d15(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140162cd0

// @f4 0x140162d40
// <lambda_24aa363e99e302df9b120ed765ebabf5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140162d50 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_24aa363e_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140162d50

// @f4 0x140162d60
// <lambda_24aa363e99e302df9b120ed765ebabf5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140162d70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_24aa363e(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140162d70

// @f4 0x140162e00
// Find<BSTEventSink<TESHarvestEvent::ItemHarvested> *,ArrayEqualFunctor<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTEventSink<TESHarvestEvent::ItemHarvested> *>,BSTArrayHeapAllocator,BSTEventSink<   bstarrayalg.h:197
namespace f4m_140162e10 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140162e10

// @f4 0x140162e50
// Find<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator,BSTEventSink<TESHarvestEvent::ItemHarvested> *>   bstarrayalg.h:220
namespace f4m_140162e60 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray& array, BSTEventSinkTESHarvestEvent_ItemHarvested*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHarvestEvent_ItemHarvested**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140162e60

// @f4 0x140162ea0
// Find<BSTEventSink<PickRefStateChangedEvent> *,ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent> *,BSTEventSink<PickRefStateChangedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PickRefStateChange   bstarrayalg.h:197
namespace f4m_140162eb0 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent>*, BSTEventSink<PickRefStateChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefStateChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefStateChangedEvent* a, const BSTEventSinkPickRefStateChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_3(BSTEventSinkPickRefStateChangedEventPtrArray& array, BSTEventSinkPickRefStateChangedEvent*& key, uint32_t start, BSTEventSinkPickRefStateChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPickRefStateChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140162eb0

// @f4 0x140162ef0
// Find<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<PickRefStateChangedEvent> *>   bstarrayalg.h:220
namespace f4m_140162f00 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_4(BSTEventSinkPickRefStateChangedEventPtrArray& array, BSTEventSinkPickRefStateChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefStateChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140162f00

// @f4 0x140162f60
// TESForm::InitItemTT<TESBoundObject,TESForm::DefaultFormIDResolver<TESBoundObject> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESBoundObject_DEFINED")
namespace f4m_140162f70 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESBoundObject_DEFINED
#define F4_FORM_REFERENCE_TESBoundObject_DEFINED
class TESBoundObject : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESBoundObject>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESBoundObject*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140162f70
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESBoundObject_DEFINED")

// @f4 0x140162fe0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140162ff0 {
extern unsigned char DAT_1458d42d0[];
extern void* DAT_1458d42c0;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_1458d42c0 == 0)
    {
        DAT_1458d42c0 = BSTGlobalEvent_EventSource_ctor(DAT_1458d42d0, apArg1);
    }
}
}   // namespace f4m_140162ff0

// @f4 0x140163010
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent> > > >::InitSDM<BSTGlobalEvent   bstsingleton.h:111
namespace f4m_140163020 {
extern unsigned char DAT_1458d42d0[];
extern void* DAT_1458d42c0;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_1458d42c0 == 0)
    {
        DAT_1458d42c0 = BSTGlobalEvent_EventSource_ctor(DAT_1458d42d0, apArg1);
    }
}
}   // namespace f4m_140163020

// @f4 0x140163040
// IsInArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,ArrayEqualFunctor<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTEventSink<TESHarvestEvent::ItemHarvested> *>,BSTArrayHeapAllocator,BSTEvent   bstarrayalg.h:305
namespace f4m_140163050 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTEventSink<TESHarvestEvent::ItemHarvested>*>: tells whether two items are the same.
struct BSTEventSinkTESHarvestEvent_ItemHarvestedEqualFunctor {
    bool operator()(const BSTEventSinkTESHarvestEvent_ItemHarvested* a, const BSTEventSinkTESHarvestEvent_ItemHarvested* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray& array, BSTEventSinkTESHarvestEvent_ItemHarvested*& key, BSTEventSinkTESHarvestEvent_ItemHarvestedEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESHarvestEvent_ItemHarvested**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140163050

// @f4 0x1401630a0
// IsInArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator,BSTEventSink<TESHarvestEvent::ItemHarvested> *>   bstarrayalg.h:310
namespace f4m_1401630b0 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray& array, BSTEventSinkTESHarvestEvent_ItemHarvested*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHarvestEvent_ItemHarvested**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401630b0

// @f4 0x140163100
// IsInArray<BSTEventSink<PickRefStateChangedEvent> *,ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent> *,BSTEventSink<PickRefStateChangedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PickRefStateC   bstarrayalg.h:305
namespace f4m_140163110 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent>*, BSTEventSink<PickRefStateChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefStateChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefStateChangedEvent* a, const BSTEventSinkPickRefStateChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_3(BSTEventSinkPickRefStateChangedEventPtrArray& array, BSTEventSinkPickRefStateChangedEvent*& key, BSTEventSinkPickRefStateChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPickRefStateChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140163110

// @f4 0x140163160
// IsInArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<PickRefStateChangedEvent> *>   bstarrayalg.h:310
namespace f4m_140163170 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_4(BSTEventSinkPickRefStateChangedEventPtrArray& array, BSTEventSinkPickRefStateChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefStateChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140163170

// @f4 0x1401631c0
// BSTGlobalEvent::Notify<PickRefStateChangedEvent>   bstglobalevent.h:86
namespace f4m_1401631d0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_1458d42c0;
extern Owner* DAT_1458cec18;
extern Pool DAT_1458d42d0;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_1458d42c0)
        DAT_1458d42c0 = BSTGlobalEvent_EventSource_ctor(&DAT_1458d42d0, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_1458d42c0->part, item);
}
}   // namespace f4m_1401631d0

// @f4 0x140163210
// BSVisit::TraverseScenegraphAVObjects<<lambda_1649b116a161923bccb8df30a2dc0f96> >   bsnodevisitation.h:431
namespace f4m_140163220 {
class NiNode;

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();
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
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void* Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D(bool a_flag);
};

class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    NiAVObject* GetAt(uint32_t a_index) const { return data[a_index]; }
    uint16_t GetSize() const { return size; }

    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiTObjectArray children;
};

int BSVisit_TraverseScenegraphAVObjects(NiAVObject* a_object, void* a_arg)
{
    int result = 0;
    if (a_object) {
        if (a_object->Unk14()) {
            a_object->Unk2D(true);
        }
        NiNode* node = a_object->GetAsNiNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                result = BSVisit_TraverseScenegraphAVObjects(node->children.GetAt(i), a_arg);
            }
        }
    }
    return result;
}
}   // namespace f4m_140163220

// @f4 0x1401632e0
// BSVisit::TraverseScenegraphAVObjects<<lambda_71105d9a81a4bec011da8c51df4b0afe> >   bsnodevisitation.h:431
namespace f4m_1401632f0 {
struct Obj;

struct NiPointer {
    Obj* ptr;
    operator Obj*() const { return ptr; }
};

struct NiTArray {
    void* vtbl;
    NiPointer* data;
    uint16_t size;
    uint16_t esize;
};

struct Node {
    uint64_t pad[0x24];
    NiTArray children;
};

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Node* v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void* v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45(void* arg);
};

int BSVisit_TraverseScenegraphAVObjects_2(Obj* obj, void* arg)
{
    int result = 0;
    if (obj) {
        if (obj->v20()) {
            obj->v45(nullptr);
        }
        Node* node = obj->v4();
        if (node) {
            uint32_t count = node->children.esize;
            for (uint32_t i = 0; i < count && result != 1; ++i) {
                result = BSVisit_TraverseScenegraphAVObjects_2(node->children.data[i], arg);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401632f0

// @f4 0x1401633b0
// BSVisit::TraverseScenegraphGeometries<`anonymous namespace'::FloraAlphaTestSetter>   bsnodevisitation.h:130
namespace f4m_1401633c0 {
class NiNode;
class BSShaderProperty;
class BSGeometry;
class BSTriShape;

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void vf09();
    virtual BSTriShape* IsTriShape();  // slot 10
};

class BSGeometry : public NiAVObject
{
public:
    char pad008[0x130 - 0x8];
    BSShaderProperty* pShaderProperty;   // +0x130
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};

class BSShaderProperty
{
public:
    char pad00[0x2a];
    unsigned char ucAlphaTestRef;
};

extern uint32_t DAT_1436d7af0;   // alpha-test reference used when the flora flag is clear
extern uint32_t DAT_1436d7ad8;   // alpha-test reference used when it is set

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

namespace
{
    // Swaps each geometry's alpha-test reference between the two flora values.
    struct FloraAlphaTestSetter
    {
        bool bEnable;
        BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
        {
            BSShaderProperty* pProperty = apGeometry->pShaderProperty;
            if (pProperty)
            {
                unsigned int uiRef = pProperty->ucAlphaTestRef;
                if (bEnable)
                {
                    if (uiRef == DAT_1436d7af0)
                        pProperty->ucAlphaTestRef = (unsigned char)DAT_1436d7ad8;
                }
                else if (uiRef == DAT_1436d7ad8)
                    pProperty->ucAlphaTestRef = (unsigned char)DAT_1436d7af0;
            }
            return BSVisit::kContinue;
        }
    };
}

// src: PC_PDB_2019 0x1401633c0
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<FloraAlphaTestSetter>(NiAVObject*, FloraAlphaTestSetter&);
}   // namespace f4m_1401633c0

// @f4 0x1401634b0
// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401634c0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1401634c0

// @f4 0x1401634d0
// BSTArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401634e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1401634e0

// @f4 0x140163530
// BSTEventSource<TESHarvestEvent::ItemHarvested>::BSTEventSource<TESHarvestEvent::ItemHarvested>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140163540 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140163540
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401635a0
// BSTEventSource<PickRefStateChangedEvent>::BSTEventSource<PickRefStateChangedEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1401635b0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor_2(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1401635b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401637c0
// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401637d0 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1401637d0

// @f4 0x140163800
// BSTArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140163810 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPickRefStateChangedEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140163810

// @f4 0x140163880
// BSTEventSource<TESHarvestEvent::ItemHarvested>::~BSTEventSource<TESHarvestEvent::ItemHarvested>
namespace f4m_140163890 {
struct TESHarvestEvent_ItemHarvestedSink;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct TESHarvestEvent_ItemHarvestedSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESHarvestEvent::ItemHarvested>
struct TESHarvestEvent_ItemHarvestedSource {
    BSSpinLock lock;
    TESHarvestEvent_ItemHarvestedSinkPtrArray sinks;
    TESHarvestEvent_ItemHarvestedSinkPtrArray pendingRegisters;
    TESHarvestEvent_ItemHarvestedSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESHarvestEvent_ItemHarvestedSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140163890

// @f4 0x140163920
// BSTEventSource<PickRefStateChangedEvent>::~BSTEventSource<PickRefStateChangedEvent>
namespace f4m_140163930 {
struct PickRefStateChangedEventSink;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct PickRefStateChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<PickRefStateChangedEvent>
struct PickRefStateChangedEventSource {
    BSSpinLock lock;
    PickRefStateChangedEventSinkPtrArray sinks;
    PickRefStateChangedEventSinkPtrArray pendingRegisters;
    PickRefStateChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_2();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void PickRefStateChangedEventSource::BSTEventSource_dtor_2()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140163930

// @f4 0x140163a10
// BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::~EventSource<PickRefStateChangedEvent>
namespace f4m_140163a20 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_1458d42c0;

struct EventSource140163a20 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140163a20::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_1458d42c0 = NULL;
}
}   // namespace f4m_140163a20

// @f4 0x140163b00
// TESForm::DefaultFormIDResolver<TESBoundObject>::operator()   tesform.h:1147
namespace f4m_140163b10 {
// src: RTTI
class TESBoundObject : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESBoundObject.
TESBoundObject* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140163b10

// @f4 0x140163b80
// BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::`scalar deleting destructor'
namespace f4m_140163b90 {
extern void* DAT_1458d42c0;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPickRefStateChangedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPickRefStateChangedEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_1458d42c0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140163b90

// @f4 0x140163bf0
// TESProduceForm::`scalar deleting destructor'
namespace f4m_140163c00 {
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
void* TESProduceForm_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140163c00

// @f4 0x140163c40
// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140163c50 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140163c50

// @f4 0x140163ca0
// BSTArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140163cb0 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(BSTEventSinkPickRefStateChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPickRefStateChangedEventPtrArray::BSTArray_Add_2(BSTEventSinkPickRefStateChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPickRefStateChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPickRefStateChangedEvent**>(data)[index]) BSTEventSinkPickRefStateChangedEvent*(item);
    }
    return index;
}
}   // namespace f4m_140163cb0

// @f4 0x140163d00
// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140163d10 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESHarvestEvent_ItemHarvested*));
}
}   // namespace f4m_140163d10

// @f4 0x140163d40
// BSTArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140163d50 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPickRefStateChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPickRefStateChangedEvent*));
}
}   // namespace f4m_140163d50

// @f4 0x140163db0
// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140163dc0 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140163dc0

// @f4 0x140163de0
// BSTArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140163df0 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPickRefStateChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140163df0

// @f4 0x140163e40
// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140163e50 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140163e50

// @f4 0x140163e50
// BSTArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140163e60 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140163e60

// @f4 0x140163e60
// BSTOptional<bool>::DestructValue   bstoptional.h:368
namespace f4m_140163e70 {
struct UnkObject {
    uint8_t unk00;
    uint8_t unk01;
};

void BSTOptional_DestructValue(UnkObject* self) {
    self->unk01 = 0;
}
}   // namespace f4m_140163e70

// @f4 0x140163f50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140163f60 {
// BSTGlobalEvent::EventSource<PickRefStateChangedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePickRefStateChangedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
};

extern BSTGlobalEvent_EventSourcePickRefStateChangedEvent* g_1458d42c0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePickRefStateChangedEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePickRefStateChangedEventSingleton::KillSDM()
{
    if (g_1458d42c0) {
        g_1458d42c0->~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
        g_1458d42c0 = nullptr;
    }
}
}   // namespace f4m_140163f60

// @f4 0x140163f80
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140163f90 {
// BSTGlobalEvent::EventSource<PickRefStateChangedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePickRefStateChangedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
};

extern BSTGlobalEvent_EventSourcePickRefStateChangedEvent* g_1458d42c0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>>>
struct BSTGlobalEvent_EventSourcePickRefStateChangedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePickRefStateChangedEventSDMBase::KillSDM()
{
    if (g_1458d42c0) {
        g_1458d42c0->~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
        g_1458d42c0 = nullptr;
    }
}
}   // namespace f4m_140163f90

// @f4 0x140163fb0
// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140163fc0 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkTESHarvestEvent_ItemHarvested*));
}
}   // namespace f4m_140163fc0

// @f4 0x140163fe0
// BSTArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140163ff0 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPickRefStateChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPickRefStateChangedEvent*));
}
}   // namespace f4m_140163ff0

// @f4 0x140164010
// BSTEventSource<TESHarvestEvent::ItemHarvested>::Notify   bstevent.h:207
namespace f4m_140164020 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140164020Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140164020Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140164020;
class Unknown140164020;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140164020 {
public:
    virtual ~UnknownSink140164020();
    virtual int ProcessEvent(const UnknownEvent140164020* event, Unknown140164020* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140164020 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140164020*> sinks;
    BSTArray<UnknownSink140164020*> pendingRegisters;
    BSTArray<UnknownSink140164020*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140164020* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140164020::BSTEventSource_Notify(const UnknownEvent140164020* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140164020

// @f4 0x140164310
// BSTEventSource<PickRefStateChangedEvent>::Notify   bstevent.h:207
namespace f4m_140164320 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140164320Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140164320Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140164320;
class Unknown140164320;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140164320 {
public:
    virtual ~UnknownSink140164320();
    virtual int ProcessEvent(const UnknownEvent140164320* event, Unknown140164320* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140164320 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140164320*> sinks;
    BSTArray<UnknownSink140164320*> pendingRegisters;
    BSTArray<UnknownSink140164320*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140164320* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140164320::BSTEventSource_Notify_2(const UnknownEvent140164320* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140164320

// @f4 0x140164630
// BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140164640 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct PickRefStateChangedEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent >* g_1458d42c0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PickRefStateChangedEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_1458d42c0) {
        g_1458d42c0->~EventSource();
        g_1458d42c0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140164640

// @f4 0x140164700
// BSTEventSource<TESHarvestEvent::ItemHarvested>::RegisterSink   bstevent.h:131
namespace f4m_140164710 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140164710

// @f4 0x1401648b0
// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401648c0 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkTESHarvestEvent_ItemHarvested*));
    size -= count;
}
}   // namespace f4m_1401648c0

// @f4 0x140164910
// BSTArray<BSTEventSink<PickRefStateChangedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140164920 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkPickRefStateChangedEventPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkPickRefStateChangedEvent*));
    size -= count;
}
}   // namespace f4m_140164920

// @f4 0x140164980
// NiSwitchNode::SetIndex   niswitchnode.inl:25
namespace f4m_140164990 {
extern "C" void NiAVObject_SetScenegraphChange(void* self);

struct NiAVObject_140164990 {
    uint8_t unk00[0x132];
    uint16_t scenegraphChange;
    uint8_t unk134[0x10];
    int32_t lastScenegraphChange;
};

extern "C" void NiSwitchNode_SetIndex(NiAVObject_140164990* self, int32_t value)
{
    if (value >= -1) {
        uint16_t scenegraphChange = self->scenegraphChange;
        if (value < (int32_t)scenegraphChange) {
            if (self->lastScenegraphChange != value) {
                NiAVObject_SetScenegraphChange(self);
            }
            self->lastScenegraphChange = value;
        }
    }
}
}   // namespace f4m_140164990

// @f4 0x1401649e0
// BSTEventSource<TESHarvestEvent::ItemHarvested>::UnregisterSink   bstevent.h:166
namespace f4m_1401649f0 {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1401649f0

// @f4 0x1429aca20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429aca30 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429aca30

// @f4 0x1429aca40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429aca50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429aca50

// @f4 0x1429aca60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429aca70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429aca70

// @f4 0x1429aca70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429aca80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429aca80

// @f4 0x1429aca90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429acaa0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429acaa0

// @f4 0x1429acab0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429acac0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429acac0

// @f4 0x1429acad0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429acae0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429acae0

// @f4 0x1429acaf0
// `anonymous namespace'::`dynamic initializer for 'iFloraEmptyAlpha''   tesproduceform.cpp:38
namespace f4m_1429acb00 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436d7ad0[];
void SettingT_InitCollection();
void destroy_iFloraEmptyAlpha();
int atexit_f(void (*callback)());

// src: string iFloraEmptyAlpha; registers the game setting and its exit handler.
int RegisterIFloraEmptyAlpha() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436d7ad0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iFloraEmptyAlpha);
}
}   // namespace f4m_1429acb00

// @f4 0x1429acb50
// `anonymous namespace'::`dynamic initializer for 'iFloraFullAlpha''   tesproduceform.cpp:39
namespace f4m_1429acb60 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436d7ae8[];
void SettingT_InitCollection();
void destroy_iFloraFullAlpha();
int atexit_f(void (*callback)());

// src: string iFloraFullAlpha; registers the game setting and its exit handler.
int RegisterIFloraFullAlpha() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436d7ae8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iFloraFullAlpha);
}
}   // namespace f4m_1429acb60

// @f4 0x1429acbb0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429acbc0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d4254;
extern "C" float DAT_1458d4258;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d4254 = v;
    DAT_1458d4258 = v;
}
}   // namespace f4m_1429acbc0

// @f4 0x1429acbe0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429acbf0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d4244;
extern "C" float DAT_1458d4248;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d4244 = v;
    DAT_1458d4248 = v;
}
}   // namespace f4m_1429acbf0

// @f4 0x142b581e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b581f0 {
class BSHandleRefObject142b581f0 {
public:
    virtual ~BSHandleRefObject142b581f0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b581f0 {
    BSHandleRefObject142b581f0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b581f0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b581f0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b581f0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b581f0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b581f0

// @f4 0x142b58270
// `TESHarvestEvent::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b58280 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1458d4298;
extern ElementArray DAT_1458d4280;
extern ElementArray DAT_1458d4268;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_1458d4298);
    DestroyArray(&DAT_1458d4280);
    DestroyArray(&DAT_1458d4268);
}
}   // namespace f4m_142b58280

// @f4 0x142b58360
// `anonymous namespace'::`dynamic atexit destructor for 'iFloraEmptyAlpha''
namespace f4m_142b58370 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iFloraEmptyAlpha".
extern SettingT<GameSettingCollection> DAT_1436d7ad0;

// Exit-time destructor of the game setting "iFloraEmptyAlpha".  src: STRING "iFloraEmptyAlpha" (the setting's key)
void DestroyGameSetting_iFloraEmptyAlpha()
{
    DAT_1436d7ad0.~SettingT();
}
}   // namespace f4m_142b58370

// @f4 0x142b583a0
// `anonymous namespace'::`dynamic atexit destructor for 'iFloraFullAlpha''
namespace f4m_142b583b0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iFloraFullAlpha".
extern SettingT<GameSettingCollection> DAT_1436d7ae8;

// Exit-time destructor of the game setting "iFloraFullAlpha".  src: STRING "iFloraFullAlpha" (the setting's key)
void DestroyGameSetting_iFloraFullAlpha()
{
    DAT_1436d7ae8.~SettingT();
}
}   // namespace f4m_142b583b0
