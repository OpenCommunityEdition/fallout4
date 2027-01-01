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
