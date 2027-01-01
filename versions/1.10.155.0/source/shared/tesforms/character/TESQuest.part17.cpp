#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "TESForm.h"
#include "BSSimpleList.h"
#include <stddef.h>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <type_traits>
#include <atomic>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "BSPointerHandle.h"
#include <stdlib.h>
#include <emmintrin.h>
#include "NiPointer.h"

// @f4 0x1405d3f30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405d3f40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405d3f40

// @f4 0x1405d3f80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405d3f90 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405d3f90

// @f4 0x1405d3ff0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1405d4000 {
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
}   // namespace f4m_1405d4000

// @f4 0x1405d4050
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1405d4060 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1405d4060;

class Checker_1405d4060 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1405d4060* a_item);  // 20
};

struct Callback_1405d4060 {
    bool*              result;   // 00
    Checker_1405d4060* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1405d4060* a_item);
};

uint32_t Callback_1405d4060::lambda_8070c6ed_op_call(void* a_key, Item_1405d4060* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1405d4060

// @f4 0x1405d4090
// <lambda_b4f449ec2d5c10e168e1bb113b200785>::operator()   bgsbasealias.h:166
namespace f4m_1405d40a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_b4f449ec_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405d40a0

// @f4 0x1405d40c0
// <lambda_b4f449ec2d5c10e168e1bb113b200785>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1405d40d0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_b4f449ec(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405d40d0

// @f4 0x1405d40f0
// QuestStatus::RegisterSink   tesquest.cpp:134
namespace f4m_1405d4100 {
struct Object;
struct Owner;
Owner* QuestStatus_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void QuestStatus_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(QuestStatus_QEventSource(object), object);
}
}   // namespace f4m_1405d4100

// @f4 0x1405d4120
// QuestStatus::UnregisterSink   tesquest.cpp:139
namespace f4m_1405d4130 {
struct Object;
struct Owner;
Owner* QuestStatus_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void QuestStatus_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(QuestStatus_QEventSource(object), object);
}
}   // namespace f4m_1405d4130

// @f4 0x1405d4150
// QuestStatus::NotifyOfQuestStatus   tesquest.cpp:144
namespace f4m_1405d4160 {
// The parameter block handed to the second call.  src: reasoned name
struct CallParams
{
    int m_iField0;    // +0x00
    void* m_pField8;  // +0x08
};

extern "C" void* QuestStatus_QEventSource(void* aObject);
extern "C" void BSTEventSource_Notify(void* aTarget, CallParams* aParams);

// Resolves the object and applies the parameters to it.  src: reasoned name
void QuestStatus_NotifyOfQuestStatus(void* aObject, int aValue)
{
    if (!aObject)
        return;

    CallParams params;
    params.m_iField0 = aValue;
    params.m_pField8 = aObject;

    BSTEventSource_Notify(QuestStatus_QEventSource(aObject), &params);
}
}   // namespace f4m_1405d4160

// @f4 0x1405d4180
// TESQuestEvent::RegisterSink   tesquest.cpp:161
namespace f4m_1405d4190 {
struct Object;
struct Owner;
Owner* TESQuestEvent_QEventSource(Object* object);
void BSTEventSource_RegisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESQuestEvent_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_2(TESQuestEvent_QEventSource(object), object);
}
}   // namespace f4m_1405d4190

// @f4 0x1405d41b0
// TESQuestEvent::UnregisterSink   tesquest.cpp:166
namespace f4m_1405d41c0 {
struct Object;
struct Owner;
Owner* TESQuestEvent_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESQuestEvent_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_2(TESQuestEvent_QEventSource(object), object);
}
}   // namespace f4m_1405d41c0

// @f4 0x1405d41e0
// TESQuestEvent::Notify   tesquest.cpp:171
namespace f4m_1405d41f0 {
struct Values
{
    uint32_t first;
    uint64_t second;
};

void* TESQuestEvent_QEventSource();
void BSTEventSource_Notify_2(void* object, Values* values);

void TESQuestEvent_Notify(uint32_t first, uint64_t second)
{
    Values values;
    values.first = first;
    values.second = second;
    void* object = TESQuestEvent_QEventSource();
    BSTEventSource_Notify_2(object, &values);
}
}   // namespace f4m_1405d41f0

// @f4 0x1405d4240
// TESQuest::TESQuest   tesquest.cpp:235
namespace f4m_1405d4250 {
class TESForm;
void TESForm_ctor(TESForm *) throw();
class __declspec(novtable) TESForm {
public:
  TESForm() { TESForm_ctor(this); }
  virtual ~TESForm();
  void *SourceFiles;
  unsigned iFormFlags, iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
  BGSStoryManagerTreeForm() : lastVisitorID(0) {}
  virtual ~BGSStoryManagerTreeForm();
  unsigned lastVisitorID;
};

struct BGSLocalizedString;
void BGSLocalizedString_ctor(BGSLocalizedString *) throw();
struct BGSLocalizedString {
  const char *text;
  BGSLocalizedString() { BGSLocalizedString_ctor(this); }
};
class TESFullName {
public:
  virtual ~TESFullName();
  BGSLocalizedString strFullName;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
void BSTArrayBase_ctor(BSTArrayBase *) throw();
template <class T> class BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;

public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};

extern char DAT_1436eb46c, DAT_143715ca0;
extern unsigned BSTSmallIndexScatterTableUtil_uiInvalidTableA[];
template <class K, class V> struct BSTHashMapTraits {
  unsigned char policy;
};
template <class K, class V> struct BSTScatterTableKernel {
  unsigned char hashPolicy;
  unsigned uiSize, uiFree, uiLastFree;
  const void *pTerminator;
  explicit BSTScatterTableKernel(const void *end)
      : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(end) {}
};
template <class K, class V>
struct BSTScatterTableBase : BSTScatterTableKernel<K, V> {
  unsigned char allocator;
  void *pTable;
  explicit BSTScatterTableBase(const void *end)
      : BSTScatterTableKernel<K, V>(end), pTable(0) {}
};
template <class K, class V>
struct BSTHashMap : BSTHashMapTraits<K, V>, BSTScatterTableBase<K, V> {
  explicit BSTHashMap(const void *end) : BSTScatterTableBase<K, V>(end) {}
};

struct BSReadWriteLock;
BSReadWriteLock BSReadWriteLock_ctor() throw();
struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  BSReadWriteLock() {}
};
struct BSFixedString;
void BSFixedString_ctor(BSFixedString *) throw();
struct BSFixedString {
  const void *pData;
  BSFixedString() { BSFixedString_ctor(this); }
};
struct QUEST_DATA {
  float delay;
  unsigned short flags;
  unsigned char priority, type;
  QUEST_DATA() : delay(0), flags(0), priority(0), type(0) {}
};
struct BSTSmallIndexScatterTable {
  void *access;
  unsigned *pTableA;
  unsigned uiSize, uiMask, uiAvail, uiLastFree;
  BSTSmallIndexScatterTable()
      : pTableA(BSTSmallIndexScatterTableUtil_uiInvalidTableA), uiSize(2), uiMask(1), uiAvail(0),
        uiLastFree(0) {}
};
struct TESCondition;
void TESCondition_ctor(TESCondition *) throw();
struct TESCondition {
  void *pHead;
  TESCondition() { TESCondition_ctor(this); }
};
template <class C> struct DynamicMemoryManagementPol {};
template <class C, int Max, template <class> class Storage>
struct BSStringT : Storage<C> {
  C *pString;
  unsigned short sLen, sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};
class BGSQuestInstanceText;
class TESFile;
class BGSBaseAlias;
class BGSLocation;
class BGSDialogueBranch;
class TESTopic;
class BGSScene;
class TESQuestStage;
class BGSQuestObjective;
class TESGlobal;
class BGSStoryEvent;
class QueuedPromoteQuestTask;
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
template <class T, unsigned Count> class BSTSmallArray;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSTSmallArray<RefHandle, 1> QuestAliasHandles;
typedef BSTHashMap<BGSDialogueBranch *, BSTArray<TESTopic *> *>
    QuestDialogueMap;
struct QuestBranchMap : QuestDialogueMap {
  QuestBranchMap() : QuestDialogueMap(&DAT_143715ca0) {}
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
  TESQuest();
  virtual ~TESQuest();
  BSTArray<BGSQuestInstanceText *> InstanceDataA;
  unsigned uiCurrentInstanceID;
  BSTArray<BSTTuple<TESFile *, unsigned>> FileOffsetA;
  BSTArray<BGSBaseAlias *> pAliasesA;
  BSTHashMap<unsigned, BGSLocation *> pAliasedLocMap;
  BSTArray<QuestAliasHandles> hAliasedHandlesA;
  BSReadWriteLock AliasAccessLock;
  BGSLocation *pNonDormantLocation;
  TESGlobal *pQuestCompleteXPGlobal;
  BSFixedString cSWFFile;
  QUEST_DATA data;
  unsigned uiEventID;
  BSTArray<TESQuestStage *> m_listStages;
  BSTArray<BGSQuestObjective *> m_listObjectives;
  BSTSmallIndexScatterTable StageTable, ObjectiveTable, AliasesTable;
  TESCondition objConditions, StoryManagerConditions;
  QuestBranchMap BranchedDialogueA[2];
  BSTArray<TESTopic *> TopicsA[6];
  BSTArray<BGSScene *> ScenesA;
  BSTArray<TESGlobal *> *pTextGlobalA;
  unsigned uiTotalRefsAliased;
  unsigned short usCurrentStage;
  bool bAlreadyRun;
  BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
  const BGSStoryEvent *pStartEventData;
  NiPointer<QueuedPromoteQuestTask> spPromoteTask;
  BSTArray<RefHandle> PromotedRefsArray;
};

// src: PC_PDB_2019 0x1405d4250
TESQuest::TESQuest()
    : pAliasedLocMap(&DAT_1436eb46c), AliasAccessLock(BSReadWriteLock_ctor()),
      pTextGlobalA(0), uiTotalRefsAliased(0) {
  pNonDormantLocation = 0;
  pQuestCompleteXPGlobal = 0;
  data.flags |= 0x100;
  usCurrentStage = 0;
  pStartEventData = 0;
  uiCurrentInstanceID = 0;
  bAlreadyRun = false;
  cFormType = 80;
  uiEventID = ~0u;
}
static_assert(sizeof(TESQuest) == 752, "quest layout");
}   // namespace f4m_1405d4250

// @f4 0x1405d4850
// TESQuest::InitializeData   tesquest.cpp:263
namespace f4m_1405d4860 {
// Gives the form its default data: no non-dormant location or completion XP global, event ID 0xFFFFFFFF, flag
// 0x100 set, stage 0, no start event, instance 0, not yet run.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class BGSLocation;
class TESGlobal;
class BGSStoryEvent;

// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSStoryManagerTreeForm.h.
struct QUEST_DATA
{
    float questDelayTime;
    uint16_t flags;
    int8_t priority;
    int8_t questType;
};

// src: RTTI (TESQuest)
class TESQuest
{
public:
    virtual ~TESQuest();
    void TESQuest_InitializeData();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x48];
    uint32_t currentInstanceID;
    unsigned char unknown054[0x84];
    BGSLocation* nonDormantLocation;
    TESGlobal* questCompleteXPGlobal;
    unsigned char unknown0E8[0x8];
    QUEST_DATA data;
    uint32_t eventID;
    unsigned char unknown0FC[0x1B8];
    uint16_t currentStage;
    bool alreadyRun;
    unsigned char unknown2B7[0x11];
    const BGSStoryEvent* startEventData;
};

void TESQuest::TESQuest_InitializeData()
{
    nonDormantLocation = 0;
    questCompleteXPGlobal = 0;
    eventID = 0xFFFFFFFF;
    data.flags |= 0x100;
    currentStage = 0;
    startEventData = 0;
    currentInstanceID = 0;
    alreadyRun = false;
}
}   // namespace f4m_1405d4860

// @f4 0x1405d48a0
// TESQuest::ClearData   tesquest.cpp:307
namespace f4m_1405d48b0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void* vf76();
    uint8_t pad8[0x30];
    unsigned char m38; // +0x38
    uint8_t pad39[0xaf];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x17];
    unsigned char m100; // +0x100
    uint8_t pad101[0x17];
    unsigned char m118; // +0x118
    uint8_t pad119[0x1f];
    void* m138; // +0x138
    int m140; // +0x140
    uint8_t pad144[0x4];
    int m148; // +0x148
    int m14c; // +0x14c
    uint8_t pad150[0x8];
    void* m158; // +0x158
    int m160; // +0x160
    uint8_t pad164[0x4];
    int m168; // +0x168
    int m16c; // +0x16c
    uint8_t pad170[0x28];
    unsigned char m198; // +0x198
    uint8_t pad199[0x10f];
    Object2* m2a8; // +0x2a8
    uint8_t pad2b0[0x18];
    void* m2c8; // +0x2c8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
void* TESQuest_ClearAliasArray(Object*);
void ClearArray_f(void*, unsigned char);
void* ClearArray_2(void*, unsigned char);
void* ClearArray_3(void*, unsigned char);
void* TESCondition_ClearAllConditionItems(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(void*, int);
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void TESQuest_ClearData(Object* apArg1)
{
    void* result = apArg1->vf76();
    TESCondition_ClearAllConditionItems(result);
    TESCondition_ClearAllConditionItems(&apArg1->m198);
    ClearArray_3(&apArg1->m100, 1);
    if (apArg1->m138 != BSTSmallIndexScatterTableUtil_uiInvalidTableA)
    {
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(apArg1->m138, apArg1->m140);
        apArg1->m148 = apArg1->m140;
        apArg1->m14c = apArg1->m140 - 1;
    }
    ClearArray_2(&apArg1->m118, 1);
    if (apArg1->m158 != BSTSmallIndexScatterTableUtil_uiInvalidTableA)
    {
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(apArg1->m158, apArg1->m160);
        apArg1->m168 = apArg1->m160;
        apArg1->m16c = apArg1->m160 - 1;
    }
    TESQuest_ClearAliasArray(apArg1);
    void* value16 = apArg1->m2a8;
    if (apArg1->m2a8 != 0)
    {
        Object2* value11 = apArg1->m2a8;
        if (apArg1->m2a8->m0 != 0)
        {
            Object2* value9 = apArg1->m2a8;
            BSTArrayHeapAllocator_Deallocate(apArg1->m2a8);
            value9->m10 = 0;
            value11 = value9;
        }
        BSTArrayBase_dtor(&value11->m10);
        BSTArrayHeapAllocator_dtor(value11);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value11, 0);
        apArg1->m2a8 = 0;
        value16 = value11;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(&apArg1->me8, DAT_1458d4170);
    void* value22 = apArg1->m2c8;
    if (DAT_1438cce00 != 2)
    {
        void* value20 = apArg1->m2c8;
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        value22 = value20;
    }
    MemoryManager_Deallocate(DAT_1438cc980, value22, 0);
    apArg1->m2c8 = 0;
    ClearArray_f(&apArg1->m38, 1);
}
}   // namespace f4m_1405d48b0

// @f4 0x1405d4a60
// TESQuest::InitSDM   tesquest.cpp:286
namespace f4m_1405d4a70 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

// src: RTTI
class BSFixedString
{
public:
	BSFixedString(const char* string) throw();
	~BSFixedString() throw();

	const char* data;
};

// Stand-in for a stored BSFixedString; its assignment is BSFixedString_op_assign.
class StoredName_FUN_141b41ed0
{
public:
	StoredName_FUN_141b41ed0& operator=(const BSFixedString& other) throw();

	const char* data;
};

struct PlayerDefault_1405d4a70
{
	char pad00[8];
	StoredName_FUN_141b41ed0 name;      // 0x08
	char pad10[0x48 - 0x10];
};

extern PlayerDefault_1405d4a70* TESQuest_pPlayerDefaultAlias;

PlayerDefault_1405d4a70* BGSRefAlias_ctor(PlayerDefault_1405d4a70* self, int a, uint32_t b) throw();

void TESQuest_InitSDM()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x48, 0, false);
	if (memory)
		TESQuest_pPlayerDefaultAlias = BGSRefAlias_ctor((PlayerDefault_1405d4a70*)memory, 0, 0xfffffffe);
	else
		TESQuest_pPlayerDefaultAlias = 0;
	char buffer[260];
	strcpy_s(buffer, sizeof(buffer), "Player Default");
	TESQuest_pPlayerDefaultAlias->name = BSFixedString(buffer);
}
}   // namespace f4m_1405d4a70

// @f4 0x1405d4b20
// TESQuest::KillSDM   tesquest.cpp:300
namespace f4m_1405d4b30 {
// Reference: saved FNV singleton material teardown. Target singleton independently bound; concrete type unknown.
struct Child {virtual ~Child();};extern Child* TESQuest_pPlayerDefaultAlias;
void TESQuest_KillSDM(){delete TESQuest_pPlayerDefaultAlias;TESQuest_pPlayerDefaultAlias=0;}
}   // namespace f4m_1405d4b30

// @f4 0x1405d5550
// TESQuest::LoadPartial   tesquest.cpp:4989
namespace f4m_1405d5560 {
// src: PC_PDB_2019 (layout)
class TESFile
{
public:
    uint8_t pad000[0x2c0];
    uint32_t m_fileoffset;          // 2c0
};

class TESQuest;

// src: PC_PDB_2019 (BSTScatterTableEntry<const TESQuest*, TESFile*, BSTScatterTableDefaultKVStorage>)
struct QuestFileEntry
{
    const TESQuest* key;            // 00
    TESFile* value;                 // 08
    QuestFileEntry* next;           // 10
};

// src: PC_PDB_2019 (BSTScatterTableBase of a BSTHashMap<const TESQuest*, TESFile*>; layout from the code)
struct QuestFileMap
{
    void BSTScatterTableBase_Rehash();           // Rehash (grows the table)

    // BSTScatterTableDefaultHashPolicy for pointers.  src: reasoned name
    static uint32_t CalcHash(const TESQuest* apKey)
    {
        return (uint32_t)((uintptr_t)apKey >> 3);
    }

    QuestFileEntry* Find(const TESQuest* apKey) const
    {
        const uint32_t hash = CalcHash(apKey);
        QuestFileEntry* result = 0;
        if (m_entries) {
            QuestFileEntry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == apKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    QuestFileEntry* GetFreeEntry(QuestFileEntry* apEntries)
    {
        QuestFileEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                QuestFileEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            --m_freeCount;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    __forceinline void Insert(const TESQuest* apKey, TESFile* apValue)
    {
        const uint32_t hash = CalcHash(apKey);
        for (;;) {
            QuestFileEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                QuestFileEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    QuestFileEntry* sentinel = m_sentinel;
                    entry->key = apKey;
                    entry->value = apValue;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                QuestFileEntry* iter = entry;
                do {
                    if (iter->key == apKey) {
                        iter->value = apValue;
                        return;
                    }
                    iter = iter->next;
                } while (iter != m_sentinel);
                QuestFileEntry* free = GetFreeEntry(entries);
                if (free) {
                    QuestFileEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        QuestFileEntry* next = entry->next;
                        free->key = apKey;
                        free->value = apValue;
                        free->next = next;
                        entry->next = free;
                    } else {
                        QuestFileEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(QuestFileEntry), entry, sizeof(QuestFileEntry));
                        prev->next = free;
                        entry->next = m_sentinel;
                        entry->key = apKey;
                        entry->value = apValue;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    QuestFileEntry* m_sentinel;     // 10
    uint8_t pad18[0x20 - 0x18];
    QuestFileEntry* m_entries;      // 20
};

extern QuestFileMap DAT_143715ab8;  // the file each partially loaded quest came from

// src: PC_PDB_2019 (layout); virtual functions: modding community
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);

    TESFile* GetFile(int aiIndex);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019
class TESQuest : public TESForm
{
public:
    virtual bool LoadPartial(TESFile* apFile);
    void SetOffsetForFile(TESFile* apFile, uint32_t auiOffset);
};

// src: PC_PDB_2019 0x1405d5560
bool TESQuest::LoadPartial(TESFile* apFile)
{
    SetOffsetForFile(apFile, apFile->m_fileoffset);
    if (!DAT_143715ab8.Find(this))
        DAT_143715ab8.Insert(this, GetFile(-1));
    return true;
}
}   // namespace f4m_1405d5560

// @f4 0x1405d5750
// TESQuest::GetRevertFile   tesquest.cpp:6242
namespace f4m_1405d5760 {
void TESQuest_GetQuestDataFile();

void TESQuest_GetRevertFile(void)
{
    TESQuest_GetQuestDataFile();
    return;
}
}   // namespace f4m_1405d5760

// @f4 0x1405d5760
// TESQuest::GetQuestDataFile   tesquest.cpp:5007
namespace f4m_1405d5770 {
// Hash map lookup (pointer key, value at +8), falls back to TESForm_GetFile when not found.
struct MapEntry_1405d5770
{
	void* key;
	void* value;
	MapEntry_1405d5770* next;
};

extern unsigned int DAT_143715abc;
extern MapEntry_1405d5770* DAT_143715ac8;
extern MapEntry_1405d5770* DAT_143715ad8;

void* TESForm_GetFile(void* key, int arg);

static MapEntry_1405d5770* FindEntry_1405d5770(void* key)
{
	MapEntry_1405d5770* found = 0;
	if (DAT_143715ad8)
	{
		MapEntry_1405d5770* e = &DAT_143715ad8[(unsigned int)((unsigned long long)key >> 3) & (DAT_143715abc - 1)];
		if (e && e->next)
		{
			MapEntry_1405d5770* sentinel = DAT_143715ac8;
			do
			{
				if (e->key == key)
				{
					found = e;
					break;
				}
				e = e->next;
			} while (e && e != sentinel);
		}
	}
	return found;
}

static bool Lookup_1405d5770(void* key, void*& value)
{
	MapEntry_1405d5770* e = FindEntry_1405d5770(key);
	bool ok = e != 0;
	if (ok)
		value = e->value;
	return ok;
}

void* TESQuest_GetQuestDataFile(void* key)
{
	void* value;
	if (Lookup_1405d5770(key, value))
		return value;
	return TESForm_GetFile(key, -1);
}
}   // namespace f4m_1405d5770

// @f4 0x1405d5cb0
// TESQuest::IsParentForm   tesquest.cpp:7969
namespace f4m_1405d5cc0 {
class TESQuest;

bool TESQuest_IsParentForm(const TESQuest*)
{
    return true;
}
}   // namespace f4m_1405d5cc0

// @f4 0x1405d5cc0
// TESQuest::IsFormTypeChild   tesquest.cpp:7978
namespace f4m_1405d5cd0 {
// src: RTTI
//
// The executable's RTTI names the owner: the table at 0x142cbb580 is preceded by
// an object locator that reaches the type descriptor for class TESQuest, and this
// function is the entry 62 slots into that table.  The class and the slot number
// are the evidence; nothing here says what the slot is for, so it is named for
// what it does.
//
// The function never reads the object.  It reports whether its one byte argument
// is one of four byte values; the values are what the function selects, and the
// argument's meaning is not recoverable from the function itself.  The class is
// declared with only this member, and the member is virtual because the table it
// sits in is the class's own: nothing else about TESQuest is modelled.
class TESQuest
{
public:
    virtual bool IsByteInSet(unsigned char value);
};

bool TESQuest::IsByteInSet(unsigned char value)
{
    switch (value)
    {
        case 0x4e:
        case 0x4f:
        case 0x77:
        case 0x7e:
            return true;
        default:
            return false;
    }
}
}   // namespace f4m_1405d5cd0

// @f4 0x1405d5cf0
// TESQuest::IsFormTypeQuestChild   tesquest.cpp:7987
namespace f4m_1405d5d00 {
// Reasoned: whether the character is one of 'N', 'O', 'w', '~'.
bool TESQuest_IsFormTypeQuestChild(uint8_t c)
{
    switch (c)
    {
    case 'N':
    case 'O':
    case 'w':
    case '~':
        return true;
    }
    return false;
}
}   // namespace f4m_1405d5d00

// @f4 0x1405d5d20
// TESQuest::FindInFileFast   tesquest.cpp:5414
namespace f4m_1405d5d30 {
struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
};

class TESFile {
public:
    TESFile* GetThreadSafeParent();
    bool SetOffset(uint32_t auiOffset);

    uint64_t unk000;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint32_t m_currRefOffset;
    FORM m_currentform;
};

void* ResolvePreparedReferenceHandle(void* apHandle);

template<class T1, class T2> struct BSTTuple {
    T1 first;
    T2 second;
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* begin() { T* r = 0; if (size) r = static_cast<T*>(data); return r; }
    T* end() { T* r = 0; if (size) r = static_cast<T*>(data) + size; return r; }
};

class TESQuest {
public:
    virtual void unk00();
    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    BSTArray<BSTTuple<TESFile*, uint32_t>, BSTArrayHeapAllocator> FileOffsetA;

    bool FindInFileFast(TESFile* apFile);
};

// src: PC_PDB_2019 0x1405d5d30
bool TESQuest::FindInFileFast(TESFile* apFile)
{
    bool bFound = false;
    if (apFile) {
        TESFile* pParent = apFile->GetThreadSafeParent();
        BSTTuple<TESFile*, uint32_t>* it = FileOffsetA.begin();
        BSTTuple<TESFile*, uint32_t>* end = FileOffsetA.end();
        for (; it != end; ++it) {
            if (it->first == pParent) {
                if (it->second) {
                    apFile->SetOffset(it->second);
                    if ((int)(intptr_t)ResolvePreparedReferenceHandle(apFile) == 0x50)
                        if (apFile->m_currentform.formID == formID) bFound = true;
                }
                break;
            }
        }
    }
    return bFound;
}
}   // namespace f4m_1405d5d30

// @f4 0x1405d5de0
// TESQuest::GetOffsetForFile   tesquest.cpp:5433
namespace f4m_1405d5df0 {
// src: PC_PDB_2019 0x1405d5df0

class TESFile {
public:
    TESFile* GetThreadSafeParent();
};

struct FileEntry {
    TESFile* file;   // +0x00
    uint32_t index;  // +0x08
    uint32_t unk0C;  // +0x0C
};

class FileList {
public:
    uint32_t GetFileIndex(TESFile* file);

private:
    uint8_t unk00[0x58];       // +0x00
    FileEntry* entries;        // +0x58
    uint32_t entryCapacity;    // +0x60
    uint32_t unk64;            // +0x64
    uint32_t entryCount;       // +0x68
};

uint32_t FileList::GetFileIndex(TESFile* file)
{
    uint32_t result = 0;
    if (file) {
        TESFile* parent = file->GetThreadSafeParent();

        FileEntry* begin = entryCount == 0 ? 0 : entries;
        FileEntry* end = entryCount == 0 ? 0 : entries + entryCount;

        for (FileEntry* it = begin; it != end; ++it) {
            if (it->file == parent) {
                result = it->index;
                break;
            }
        }
    }

    return result;
}
}   // namespace f4m_1405d5df0

// @f4 0x1405d5e50
// TESQuest::SetOffsetForFile   tesquest.cpp:5457
namespace f4m_1405d5e60 {
// src: PC_PDB_2019 0x140132360
class TESFile {
public:
    TESFile* GetThreadSafeParent();
};

// src: PC_PDB_2019 0x1405d5e60
template <class First, class Second>
struct BSTTuple {
    BSTTuple(First first, Second second) : first(first), second(second) {}

    First first;
    Second second;
};

// src: PC_PDB_2019 0x1405d5e60
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* entry = 0) : entry(entry) {}

        T* operator->() const { return entry; }
        iterator& operator++()
        {
            ++entry;
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }

    private:
        T* entry;
    };

    iterator begin()
    {
        iterator result;
        if (size) {
            result = iterator(static_cast<T*>(data));
        }
        return result;
    }

    iterator end()
    {
        iterator result;
        if (size) {
            result = iterator(static_cast<T*>(data) + size);
        }
        return result;
    }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, capacity, sizeof(T));
    }

    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }

    template <class First, class Second>
    unsigned int Add(First first, Second second)
    {
        unsigned int index = AddUninitialized();
        if (index != static_cast<unsigned int>(-1)) {
            new (&(*this)[index]) T(first, second);
        }
        return index;
    }

};

class BGSQuestInstanceText;

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

private:
    struct SourceFileList;
    SourceFileList* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

// src: modding community
class BGSStoryManagerTreeForm : public TESForm {
    unsigned int lastVisitorID;
};

// src: PC_PDB_2019 0x1405d5e60
class TESFullName {
public:
    virtual ~TESFullName();

private:
    const char* fullName;
};

// src: PC_PDB_2019 0x1405d5e60
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    void SetOffsetForFile(TESFile* apFile, unsigned int aOffset);

private:
    typedef BSTTuple<TESFile*, unsigned int> FileOffset;
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<FileOffset, BSTArrayHeapAllocator> FileOffsetA;
};

// src: PC_PDB_2019 0x1405d5e60
void TESQuest::SetOffsetForFile(TESFile* apFile, unsigned int aOffset)
{
    if (!apFile || !aOffset) {
        return;
    }

    TESFile* parentFile = apFile->GetThreadSafeParent();
    BSTArray<FileOffset, BSTArrayHeapAllocator>& offsets = FileOffsetA;
    for (BSTArray<FileOffset, BSTArrayHeapAllocator>::iterator entry = offsets.begin(), end = offsets.end(); entry != end; ++entry) {
        if (entry->first == parentFile) {
            entry->second = aOffset;
            return;
        }
    }

    FileOffsetA.Add(parentFile, aOffset);
}
}   // namespace f4m_1405d5e60

// @f4 0x1405d5f20
// TESQuest::GetHasStage   tesquest.cpp:374
namespace f4m_1405d5f30 {
// addr: 0x1405d5f30
// src: reasoned name; PC_PDB_2019 0x1405d5f30

struct TESQuestStage_1405d5f30
{
    char pad00[0x18];
    unsigned short usIndex;
};

struct StageHashTable_1405d5f30
{
    void* pPad00;
    unsigned int* pEntries;
    unsigned int uiPad10;
    unsigned int uiMask;
};

struct TESQuest_1405d5f30
{
    char pad000[0x100];
    TESQuestStage_1405d5f30** pStages;
    char pad108[0x28];
    StageHashTable_1405d5f30 kTable;
};

bool TESQuest_GetHasStage(TESQuest_1405d5f30* pQuest, unsigned short ausIndex)
{
    const StageHashTable_1405d5f30* pHead = &pQuest->kTable;
    unsigned int uiEntry = pHead->pEntries[pHead->uiMask & ausIndex];
    if ((uiEntry & 0xFFFF0000) != 0xFFFF0000)
    {
        unsigned int uiCur = uiEntry;
        bool bFound;
        do
        {
            bFound = pQuest->pStages[(unsigned __int64)uiEntry >> 16]->usIndex == ausIndex;
            if (bFound || (uiEntry & 0xFFFF) == 0xFFFF)
            {
                break;
            }
            const StageHashTable_1405d5f30& rTable = pQuest->kTable;
            uiEntry = rTable.pEntries[uiCur & 0xFFFF];
            uiCur = uiEntry;
        } while (true);
        return bFound;
    }
    return false;
}
}   // namespace f4m_1405d5f30

// @f4 0x1405d5fb0
// TESQuest::GetObjective   tesquest.cpp:4343
namespace f4m_1405d5fc0 {
// src: PC_PDB_2019 and the quest member layout.
class TESFile;
class BGSStoryManagerBranchNode;
class BGSQuestInstanceText;
class BGSBaseAlias;
class BGSLocation;
class TESGlobal;
class TESQuestStage;
class TESQuestTarget;
class TESQuest;

class BGSStoryManagerTreeForm : public TESForm {
    BGSStoryManagerBranchNode* parent;
};

class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](size_t index) const { return static_cast<const T*>(this->data)[index]; }
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class Key, class Value>
class BSTHashMap {
    struct Entry {
        BSTTuple<Key, Value> value;
        Entry* next;
    };

    unsigned int size;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    Entry* entries;
    BSTArrayHeapAllocator allocator;
};

template <class T, unsigned int InlineCapacity>
class BSTSmallArray {
    union {
        T inlineData[InlineCapacity];
        T* heapData;
    };
    unsigned int capacity;
    unsigned int size;
};

struct BSReadWriteLock {
    unsigned int owningThread;
    unsigned int lockState;
};

struct QUEST_DATA {
    unsigned short flags;
    unsigned char priority;
    unsigned char questType;
    unsigned int resetHours;
};

class BGSQuestObjective {
public:
    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    unsigned int uiNumTargets;
    unsigned short usIndex;
};

// src: reasoned names for the packed indices and bucket mask.
struct SmallIndexEntry {
    unsigned int packed;

    bool IsEmpty() const { return (packed & 0xFFFF0000u) == 0xFFFF0000u; }
    bool HasNext() const { return (packed & 0xFFFFu) != 0xFFFFu; }
    size_t ItemIndex() const { return static_cast<size_t>(packed) >> 16; }
    size_t NextIndex() const { return packed & 0xFFFFu; }
};

struct BSTSmallIndexScatterTable {
    const void* source;
    SmallIndexEntry* entries;
    unsigned int freeCount;
    unsigned int bucketMask;
    unsigned int freeIndex;

    SmallIndexEntry GetBucket(size_t index) const { return entries[index & bucketMask]; }
    const SmallIndexEntry& GetNext(size_t link) const { return entries[static_cast<unsigned short>(link)]; }
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BGSQuestObjective* GetObjective(unsigned int aiIndex);

private:
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int> > FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;
    BSTArray<BSTSmallArray<unsigned int, 1> > hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    const char* cSWFFile;
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
    BSTSmallIndexScatterTable StageTable;
    BSTSmallIndexScatterTable ObjectiveTable;
};

// src: reasoned name for testing an objective against the requested index.
inline BGSQuestObjective* MatchObjective(BGSQuestObjective* const& objective, unsigned int index)
{
    if (objective->usIndex == index) {
        return objective;
    }
    return nullptr;
}

// src: PC_PDB_2019 0x1405d5fc0
BGSQuestObjective* TESQuest::GetObjective(unsigned int aiIndex)
{
    BGSQuestObjective* result = nullptr;
    SmallIndexEntry entry = ObjectiveTable.GetBucket(aiIndex);
    if (!entry.IsEmpty()) {
        size_t nextLink = entry.packed;
        result = MatchObjective(m_listObjectives[entry.ItemIndex()], aiIndex);
        if (result) {
            return result;
        }
        do {
            if (!entry.HasNext()) {
                break;
            }
            const SmallIndexEntry& next = ObjectiveTable.GetNext(nextLink);
            nextLink = next.packed;
            BGSQuestObjective* objective = m_listObjectives[next.ItemIndex()];
            if (objective->usIndex == aiIndex) {
                result = objective;
            }
            entry = next;
        } while (!result);
    }
    return result;
}
}   // namespace f4m_1405d5fc0

// @f4 0x1405d6050
// TESQuest::OnObjectiveDisplayed   tesquest.cpp:4506
namespace f4m_1405d6060 {
class TESQuest;

namespace QuestStatus {
struct Event {
    Event(uint32_t s, TESQuest* q) throw() : status(s), quest(q) {}
    uint32_t status;
    TESQuest* quest;
};
}

namespace TESQuestEvent {
struct Event {
    Event(uint32_t s, TESQuest* q) throw() : status(s), quest(q) {}
    uint32_t status;
    TESQuest* quest;
};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);
};

class BSTEventSource_1405e2fd0 : public BSTEventSource<TESQuestEvent::Event> {
};

BSTEventSource<QuestStatus::Event>* QuestStatus_QEventSource();
BSTEventSource_1405e2fd0* GetEventSource_1405e2fd0();

namespace SendHUDMessage {
void DisplayQuestStarted(TESQuest& akQuest);
}

class QuestMenuUtils {
public:
    static void SetDisplayingMiscObjectives(bool abDisplay);
};

class PlayerCharacter {
public:
    bool HasActiveQuests() const;
};

extern PlayerCharacter* pPlayer;

class TESQuest {
public:
    char pad[0xf4];
    uint16_t flags;     // 0xf4 QUEST_DATA::usFlags
    char pad2;
    uint8_t type;
    bool Started() const { return (flags >> 5) & 1; }
    // src: PC_PDB_2019 0x1405d6060
    void OnObjectiveDisplayed();
};

void TESQuest::OnObjectiveDisplayed()
{
    if (Started())
        return;
    if (type != 6) {
        QuestStatus_QEventSource()->Notify(QuestStatus::Event(1, this));
        SendHUDMessage::DisplayQuestStarted(*this);
        flags |= 0x20;
    }
    if (!pPlayer->HasActiveQuests()) {
        flags |= 0x800;
        GetEventSource_1405e2fd0()->Notify(TESQuestEvent::Event(0, this));
        if (type == 6)
            QuestMenuUtils::SetDisplayingMiscObjectives(true);
    }
}
}   // namespace f4m_1405d6060

// @f4 0x1405d6100
// TESQuest::SetAllObjectivesComplete   tesquest.cpp:4377
namespace f4m_1405d6110 {
// The engine's dynamic array, built on the shared allocator and base types.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? NULL : static_cast<T*>(data); }
    T* end() { return size == 0 ? NULL : static_cast<T*>(data) + size; }
};

struct ListedObject
{
    bool IsOddKind() const
    {
        return kind == 1 || kind == 3 || kind == 5;
    }

    uint8_t unk00[0x1F];
    uint8_t kind; // 0x1F
};

void BGSQuestObjective_SetState(ListedObject* object, uint32_t mode);

struct ObjectListOwner
{
    void TESQuest_SetAllObjectivesComplete();

    uint8_t                 unk000[0x118];
    BSTArray<ListedObject*> objects; // 0x118
};

// Updates every listed object, using mode 3 for kinds 1, 3 and 5 and mode 2 for the rest.
void ObjectListOwner::TESQuest_SetAllObjectivesComplete()
{
    for (ListedObject** object = objects.begin(), **last = objects.end(); object != last; ++object)
        BGSQuestObjective_SetState(*object, (*object)->IsOddKind() ? 3 : 2);
}
}   // namespace f4m_1405d6110

// @f4 0x1405d6190
// TESQuest::SetAllObjectivesFailed   tesquest.cpp:4387
namespace f4m_1405d61a0 {
// Whether a state is 2 or 3.
inline bool IsSettledState(uint8_t state)
{
    return state == 2 || state == 3;
}

// Whether a state is 1 or 5.
inline bool IsPendingState(uint8_t state)
{
    return state == 1 || state == 5;
}

struct Item {
    void BGSQuestObjective_SetState(uint32_t newState);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
    uint8_t unk1E;
    uint8_t state;
};

// An array of item pointers, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

struct Owner {
    void TESQuest_SetAllObjectivesFailed();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    ItemArray items;
};

// Moves every item that is not in state 2 or 3 on: to state 5 when it was in state 1 or 5, else to state 4.
void Owner::TESQuest_SetAllObjectivesFailed()
{
    Item** item = items.begin();
    Item** last = items.end();
    for (; item != last; ++item) {
        if (*item) {
            uint8_t state = (*item)->state;
            if (!IsSettledState(state)) {
                (*item)->BGSQuestObjective_SetState(IsPendingState(state) ? 5 : 4);
            }
        }
    }
}
}   // namespace f4m_1405d61a0

// @f4 0x1405d6220
// TESQuest::GetObjectiveORBlock   tesquest.cpp:7913
namespace f4m_1405d6230 {
// src: PC_PDB_2019 (BGSQuestObjective, 40 bytes: usIndex at 0x1c, uiFlags at 0x20; bit 0 read as "ORed with the previous
// objective", meaning assumed)
class BGSQuestObjective
{
public:
    bool IsORWithPrevious() const { return (uiFlags & 1) > 0; }

    char cData00[0x1c];
    unsigned short usIndex;   // 0x1c
    char cData1e[0x20 - 0x1e];
    unsigned int uiFlags;     // 0x20
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int auiSize) const;

    void* pAllocator;
};

// Objects stored in pages of PAGE_SIZE, each page ending with the link to the next.
// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE_SIZE>)
template <class T, class Allocator, int PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        Page() : pNext(0) {}

        char* Begin() { return kItems; }
        char* End() { return kItems + sizeof(T) * PAGE_SIZE; }

        char kItems[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    // Takes a free page, or allocates one, and links it at the tail.
    __forceinline Page* NewPage()
    {
        void* pMemory = pAvail;
        if (pMemory)
            pAvail = pAvail->pNext;
        else
            pMemory = this->Allocate(sizeof(Page));
        Page* pPage = new (pMemory) Page;
        if (pPage)
        {
            *ppTail = pPage;
            ppTail = &pPage->pNext;
        }
        return pPage;
    }

    __forceinline void push_back(const T& arItem)
    {
        if (!pCurr || pCurrAddPos == pCurr->End())
        {
            Page* pPage = NewPage();
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        char* pPos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pPos + sizeof(T);
        if (pPos)
            new (pPos) T(arItem);
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    char* pCurrAddPos;    // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;    // 0x38
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<...TESQuest::ListObjectivesAccess...>, 32 bytes: a slot per index hash,
// each holding the objective's position in its high half and the next slot of the chain in its low half, 0xffff
// ending either; field names assumed)
struct ObjectiveScatterTable
{
    unsigned int QFirstSlot(unsigned int auiIndex) const { return pSlots[auiIndex & uiMask]; }
    unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

    void* pArray;           // 0x00
    unsigned int* pSlots;   // 0x08
    unsigned int uiSize;    // 0x10
    unsigned int uiMask;    // 0x14
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>: the buffer, its capacity and the size)
struct ObjectiveArray
{
    BGSQuestObjective* const& operator[](unsigned int auiIndex) const { return ppData[auiIndex]; }

    BGSQuestObjective** ppData;   // 0x00
    unsigned int uiCapacity;      // 0x08
    char cData0c[0x10 - 0xc];
    unsigned int uiSize;          // 0x10
};

// src: PC_PDB_2019 (TESQuest: the objectives BSTArray at 0x118 (buffer, then the size at 0x128), the objective table
// at 0x150)
class TESQuest
{
public:
    void GetObjectiveORBlock(BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32>& arArray, BGSQuestObjective* apObjective);

    char cData00[0x118];
    ObjectiveArray m_listObjectives;          // 0x118
    char cData130[0x150 - 0x130];
    ObjectiveScatterTable ObjectiveTable;     // 0x150
};

// Collects the objective and the ones ORed with it (the run of objectives joined by the OR flag around it).
// src: PC_PDB_2019 0x1405d6230
void TESQuest::GetObjectiveORBlock(BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32>& arArray, BGSQuestObjective* apObjective)
{
    const unsigned int uiIndex = apObjective->usIndex;
    unsigned int uiStart = m_listObjectives.uiSize;
    unsigned int uiSlot = ObjectiveTable.QFirstSlot(uiIndex);
    if ((uiSlot & 0xffff0000) != 0xffff0000)
    {
        bool bFound = m_listObjectives[uiSlot >> 16]->usIndex == uiIndex;
        const ObjectiveScatterTable& rTable = ObjectiveTable;
        while (!bFound)
        {
            if ((uiSlot & 0xffff) == 0xffff)
                break;
            uiSlot = rTable.QNextSlot(uiSlot);
            bFound = m_listObjectives[uiSlot >> 16]->usIndex == uiIndex;
        }
        if (bFound)
            uiStart = uiSlot >> 16;
    }
    if (uiStart < m_listObjectives.uiSize)
    {
        unsigned int uiEnd = uiStart + 1;
        while (uiEnd < m_listObjectives.uiSize && m_listObjectives[uiEnd]->IsORWithPrevious())
            ++uiEnd;
        while (uiStart > 0 && m_listObjectives[uiStart]->IsORWithPrevious())
            --uiStart;
        do
        {
            BGSQuestObjective** ppObjectives = m_listObjectives.ppData;
            arArray.push_back(ppObjectives[uiStart]);
            ++uiStart;
        } while (uiStart < uiEnd);
    }
}
}   // namespace f4m_1405d6230

// @f4 0x1405d63f0
// TESQuest::ResetAllSpeechChallenges   tesquest.cpp:4435
namespace f4m_1405d6400 {
struct SceneNode;
struct SceneObject;

bool BGSScene_QPlayerDialogueScene(SceneNode* node);
void BGSScene_ResetSpeechChallengeInfos(SceneObject* object);

struct SceneObject
{
    uint8_t objectState[0xb0];
    SceneNode* node;
    uint32_t flags;

    bool IsReady()
    {
        bool ready;
        if (node)
            ready = BGSScene_QPlayerDialogueScene(node);
        else
            ready = (static_cast<uint8_t>(flags >> 5) & 1) != 0;
        return ready;
    }
};

struct SceneObjectCollection
{
    uint8_t sceneState[0x290];
    SceneObject** objects;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    void TESQuest_ResetAllSpeechChallenges();
};

void SceneObjectCollection::TESQuest_ResetAllSpeechChallenges()
{
    SceneObject** end = 0;
    SceneObject** current = 0;
    if (count)
        current = objects;
    if (count)
        end = objects + count;

    for (; current != end; ++current)
    {
        SceneObject* object = *current;
        if (object && object->IsReady())
            BGSScene_ResetSpeechChallengeInfos(object);
    }
}
}   // namespace f4m_1405d6400

// @f4 0x1405d6480
// TESQuest::AddScene   tesquest.cpp:4397
namespace f4m_1405d6490 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0xa8];
	Object* pa8;
};

struct Member290_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf4];
	unsigned short uf4;
	char padf6[0x19a];
	Member290_Object k290;
};

extern __declspec(thread) unsigned int etMemContextS;
void AddUnique_f(void*, void*);

void TESQuest_AddScene(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x6c;
	apArg1->pa8 = apThis;
	AddUnique_f(&apThis->k290, &apArg1);
	apThis->uf4 = apThis->uf4 | 0x8000;
	etMemContextS = v0;
}
}   // namespace f4m_1405d6490

// @f4 0x1405d6500
// TESQuest::RemoveScene   tesquest.cpp:4412
namespace f4m_1405d6510 {
struct Attachment {
    uint8_t unk00[0xa8];
    void* owner;
};

// An array of attachment pointers.
struct AttachmentArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void RemoveAt(uint32_t index) {
        if (base.size == 1) {
            if (heap.data) {
                base.size = 0;
            }
        } else {
            base.MoveItems(heap.data, index, index + 1, base.size - index - 1, sizeof(Attachment*));
            --base.size;
        }
    }
};

struct AttachmentOwner {
    uint8_t unk00[0x290];
    AttachmentArray attachments;
};

// Detaches attachment and removes it from the owner's list.
void TESQuest_RemoveScene(AttachmentOwner* owner, Attachment* attachment) {
    AttachmentArray& attachments = owner->attachments;
    attachment->owner = 0;
    uint32_t index = 0xffffffff;
    uint32_t size = attachments.base.size;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
        if (static_cast<Attachment**>(attachments.heap.data)[i] == attachment) {
            index = i;
        }
    }
    if (index < 0xffffffff) {
        attachments.RemoveAt(index);
    }
}
}   // namespace f4m_1405d6510

// @f4 0x1405d65b0
// TESQuest::SetEnabled   tesquest.cpp:4466
namespace f4m_1405d65c0 {
struct Widget_1405d65c0
{
    void** vtable;
    uint8_t unk08[236];
    uint16_t flag;
};

void TESQuest_SetEnabled(Widget_1405d65c0* widget, bool enabled)
{
    if (enabled)
        widget->flag |= 1;
    else
        widget->flag &= 0xfffe;

    ((void (*)(Widget_1405d65c0*, int))widget->vtable[13])(widget, 2);
}
}   // namespace f4m_1405d65c0

// @f4 0x1405d65f0
// TESQuest::SetWantDormant   tesquest.cpp:4576
namespace f4m_1405d6600 {
class DispatchInterface1405d6600_7d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t TESQuest_LoadAllChildData(uint64_t);
uint64_t BGSStoryTeller_AddQuestToTopicArrays(uint64_t, uint64_t);
uint64_t BGSStoryTeller_HandleGoDormant(uint64_t, uint64_t);

extern uint64_t DAT_1458d0778;

void TESQuest_SetWantDormant(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value91 = *reinterpret_cast<const uint16_t*>(arg1 + 0xf4);
    if (!(static_cast<uint8_t>(arg2) == (static_cast<uint8_t>((static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value91)))) >> 14)) & 1))) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint16_t*>(arg1 + 0xf4) = (static_cast<uint16_t>(static_cast<uint32_t>(value91)) | static_cast<uint16_t>(0x4000));
            const uint64_t value511 = DAT_1458d0778;
            BGSStoryTeller_HandleGoDormant(value511, arg1);
        } else {
            const uint8_t value651 = *reinterpret_cast<const uint8_t*>(arg1 + 0xf4);
            if (!((value651 & 1) == 0)) {
                TESQuest_LoadAllChildData(arg1);
                const uint64_t value821 = DAT_1458d0778;
                BGSStoryTeller_AddQuestToTopicArrays(value821, arg1);
            }
            *reinterpret_cast<uint16_t*>(arg1 + 0xf4) = (*reinterpret_cast<const uint16_t*>(arg1 + 0xf4) & static_cast<uint16_t>(0xbfff));
        }
        const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface1405d6600_7d*>(arg1)->Invoke(2);
    }
}
}   // namespace f4m_1405d6600

// @f4 0x1405d6680
// TESQuest::SetFailed   tesquest.cpp:4534
namespace f4m_1405d6690 {
class BSTEventSource_1405e2fd0;
BSTEventSource_1405e2fd0* GetEventSource_1405e2fd0();
void BSTEventSource_Notify_2(BSTEventSource_1405e2fd0* source, void* event);
void SendHUDMessage_DisplayQuestFailed(void* obj);

struct StateEvent {
    uint32_t type;
    void* object;
};

class StateObject {
public:
    virtual void Slot00(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12();
    virtual void SetMode(uint32_t mode);
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    uint32_t unkF0;
    uint16_t flags;
    uint8_t unkF6;
    uint8_t kind;
};

void TESQuest_SetFailed(StateObject* self, bool enable)
{
    if (enable) {
        uint16_t f = self->flags;
        if ((uint8_t)((uint32_t)f >> 1) & 1) return;
        if (f & 0x40) return;
        self->flags = f | 0x42;
        self->SetMode(2);
        if ((uint8_t)((uint32_t)self->flags >> 5) & 1)
            SendHUDMessage_DisplayQuestFailed(self);
        StateEvent ev;
        if (self->kind != 6) {
            ev.type = 0;
            ev.object = self;
            self->flags &= 0xf7ff;
            BSTEventSource_Notify_2(GetEventSource_1405e2fd0(), &ev);
        }
        ev.type = 1;
        ev.object = self;
        BSTEventSource_Notify_2(GetEventSource_1405e2fd0(), &ev);
    } else {
        uint16_t f = self->flags;
        if (f & 0x40) {
            self->flags = f & 0xffbf;
            self->SetMode(2);
        }
    }
}
}   // namespace f4m_1405d6690

// @f4 0x1405d6770
// TESQuest::SetKeepInstance   tesquest.cpp:4422
namespace f4m_1405d6780 {
extern "C" void TESQuest_SetKeepInstance(void* self, uint8_t value);

extern "C" void TESQuest_SetKeepInstance(void* self, uint8_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint16_t flags = *reinterpret_cast<uint16_t*>(p + 0xF4);
    uint8_t current = static_cast<uint8_t>((flags >> 13) & 1);
    if (value == current) {
        return;
    }
    if (value != 0) {
        flags |= 0x2000;
    } else {
        flags &= 0xDFFF;
    }
    *reinterpret_cast<uint16_t*>(p + 0xF4) = flags;
    void** vtable = *reinterpret_cast<void***>(p);
    typedef void (*Func)(void*, int);
    Func func = reinterpret_cast<Func>(vtable[0x68 / 8]);
    func(p, 2);
}
}   // namespace f4m_1405d6780

// @f4 0x1405d69a0
// TESQuest::SetCompleted   tesquest.cpp:4475
namespace f4m_1405d69b0 {
uint64_t TESQuestEvent_QEventSource();
uint64_t BSTEventSource_Notify_2(uint64_t, uint64_t);
class DispatchInterface1405d69b0_b8 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1405d69b0_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t QuestStatus_QEventSource();
uint64_t BSTEventSource_Notify(uint64_t, uint64_t);
uint64_t PlayerCharacter_OnQuestCompleted(uint64_t, uint64_t);

extern uint64_t pPlayer;

uint64_t TESQuest_SetCompleted(uint64_t arg1, uint8_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint16_t value61 = *reinterpret_cast<const uint16_t*>(arg1 + 0xf4);
    if (!(arg2 == 0)) {
        if (!((static_cast<uint8_t>(static_cast<uint32_t>(value61)) & 2) != 0)) {
            *reinterpret_cast<uint16_t*>(arg1 + 0xf4) = static_cast<uint16_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value61)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value61)) | 2)));
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface1405d69b0_33*>(arg1)->Invoke(2);
            localState1.value1 = 0;
            localState1.value2 = arg1;
            const uint64_t callResult671 = QuestStatus_QEventSource();
            BSTEventSource_Notify(callResult671, reinterpret_cast<uintptr_t>(&localState1));
            const uint64_t value851 = pPlayer;
            PlayerCharacter_OnQuestCompleted(value851, arg1);
            const uint8_t value1001 = *reinterpret_cast<const uint8_t*>(arg1 + 0xf7);
            if (!(value1001 == 6)) {
                localState1.value1 = 0;
                localState1.value2 = arg1;
                *reinterpret_cast<uint16_t*>(arg1 + 0xf4) = (*reinterpret_cast<const uint16_t*>(arg1 + 0xf4) & static_cast<uint16_t>(0xf7ff));
                const uint64_t callResult1341 = TESQuestEvent_QEventSource();
                BSTEventSource_Notify_2(callResult1341, reinterpret_cast<uintptr_t>(&localState1));
            }
        }
    } else {
        if (!((static_cast<uint8_t>(static_cast<uint32_t>(value61)) & 2) == 0)) {
            *reinterpret_cast<uint16_t*>(arg1 + 0xf4) = static_cast<uint16_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value61)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value61)) & static_cast<uint16_t>(0xfffd))));
            const uint64_t value1811 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface1405d69b0_b8*>(arg1)->Invoke(2);
        }
    }
    localState1.value1 = 1;
    localState1.value2 = arg1;
    const uint64_t callResult2001 = TESQuestEvent_QEventSource();
    const uint64_t callResult2131 = BSTEventSource_Notify_2(callResult2001, reinterpret_cast<uintptr_t>(&localState1));
    return callResult2131;
}
}   // namespace f4m_1405d69b0

// @f4 0x1405d6a90
// TESQuest::GetActive   tesquest.cpp:4606
namespace f4m_1405d6aa0 {
// An object with packed flags at +0xf4.  src: reasoned name
struct Flags {
    char unknown000[0xf4];
    uint16_t bits;

    uint32_t TESQuest_GetActive() const;
};

// The 1-bit field at bit 11.
uint32_t Flags::TESQuest_GetActive() const
{
    return (bits >> 11) & 1;
}
}   // namespace f4m_1405d6aa0

// @f4 0x1405d6ab0
// TESQuest::SetActive   tesquest.cpp:4612
namespace f4m_1405d6ac0 {
struct ActorState
{
    unsigned char actorData[0xf4];
    uint16_t flags;
};

struct ActorStateEvent
{
    uint32_t kind;
    ActorState* actor;
};

struct ActorStateEventSource;
ActorStateEventSource* TESQuestEvent_QEventSource();
void BSTEventSource_Notify_2(ActorStateEventSource* source, const ActorStateEvent* event);

void TESQuest_SetActive(ActorState* actor, bool enabled)
{
    const uint16_t stateMask = 0x0800;
    if (enabled)
    {
        actor->flags |= stateMask;
    }
    else
    {
        actor->flags &= static_cast<uint16_t>(~stateMask);
    }

    const ActorStateEvent event = { 0, actor };
    BSTEventSource_Notify_2(TESQuestEvent_QEventSource(), &event);
}
}   // namespace f4m_1405d6ac0

// @f4 0x1405d6b00
// TESQuest::CheckForRepeatConditions   tesquest.cpp:4824
namespace f4m_1405d6b10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown1405d6b10ScrapAllocator {
    void BSScrapArrayAllocator_Deallocate();

    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405d6b10Functor {
    const void* const* vtable;
    Unknown1405d6b10ScrapAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

class Unknown1405d6b10Target;

// A BSScrapArray of targets.
struct Unknown1405d6b10Array {
    Unknown1405d6b10Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    void Release()
    {
        if (allocator.data) {
            allocator.BSScrapArrayAllocator_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Unknown1405d6b10Target** Data() const { return static_cast<Unknown1405d6b10Target**>(allocator.data); }

    void Push(Unknown1405d6b10Target* target)
    {
        Unknown1405d6b10Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown1405d6b10Target*(target);
        }
    }

    Unknown1405d6b10ScrapAllocator allocator;
    BSTArrayBase base;
};

bool TESCondition_Compare(Unknown1405d6b10Target* target, Unknown1405d6b10Target* other);

// The type record an entry reports.
struct Unknown1405d6b10Type {
    void* unk00;
};

extern void* BGSRefAlias_Type;
extern void* BGSRefAlias_CollType;

// An entry of the owner's list.
class Unknown1405d6b10Entry {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual Unknown1405d6b10Type* Unk18();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Unknown1405d6b10Target* target;
};

// The owner of the entries.
class Unknown1405d6b10 {
public:
    void TESQuest_CheckForRepeatConditions();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Unknown1405d6b10Entry** entries;
    uint32_t entriesCapacity;
    uint32_t unk7C;
    uint32_t entryCount;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint32_t unkF0;
    uint16_t flags;
};

static const uint16_t kUnknown1405d6b10Conflict = 0x1000;

// Collects the targets of the entries and sets the conflict flag when two of them clash.
void Unknown1405d6b10::TESQuest_CheckForRepeatConditions()
{
    bool conflict = false;
    Unknown1405d6b10Array targets;
    uint32_t count = entryCount;
    uint32_t added = 0;
    for (uint32_t i = 0; i < count && !conflict; ++i) {
        Unknown1405d6b10Entry* entry = entries[i];
        if (entry && (entry->Unk18()->unk00 == BGSRefAlias_Type || entry->Unk18()->unk00 == BGSRefAlias_CollType)) {
            if (entry->unk20 == 0 && entry->target) {
                for (uint32_t j = 0; j < added && !conflict; ++j) {
                    conflict = !TESCondition_Compare(entry->target, targets.Data()[j]);
                }
                if (!conflict) {
                    targets.Push(entry->target);
                    ++added;
                }
            }
        }
    }
    if (conflict) {
        flags |= kUnknown1405d6b10Conflict;
    } else {
        flags &= ~kUnknown1405d6b10Conflict;
    }
    targets.Release();
}
}   // namespace f4m_1405d6b10

// @f4 0x1405d6d00
// TESQuest::CompleteREFSceneAction   tesquest.cpp:7553
namespace f4m_1405d6d10 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A reference.  src: RTTI
class TESObjectREFR;

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::CompleteActionforRef  // src: modding community (Buffout 4 PDB)
    void BGSScene_CompleteActionforRef(TESObjectREFR* ref);

    uint8_t pad000[0x28];
    uint8_t stateFlags;  // src: reasoned (+0x28; bit 0: the scene is running)
};

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::CompleteREFSceneAction  // src: modding community (Buffout 4 PDB)
    void CompleteREFSceneAction(TESObjectREFR* ref);

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Completes the actions of the reference in every running scene.
void TESQuest::CompleteREFSceneAction(TESObjectREFR* ref)
{
    for (BGSScene* scene : scenes) {
        if (scene && (scene->stateFlags & 1)) {
            scene->BGSScene_CompleteActionforRef(ref);
        }
    }
}
}   // namespace f4m_1405d6d10

// @f4 0x1405d6e80
// TESQuest::SortOnQuestPriority   tesquest.cpp:8005
namespace f4m_1405d6e90 {
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8;
    uint64_t unkE0, unkE8;
    uint32_t unkF0;
    uint16_t flags;   // 0xf4
    unsigned char priority;   // 0xf6
};

// src: reasoned name (sorts the array of TESQuest pointers in BGSStoryTeller::UpdateRunningQuests)
// Highest priority first, then highest form id; missing quests go last.
int CompareQuests(TESQuest* const& left, TESQuest* const& right)
{
    int result = 0;
    if (left) {
        if (right) {
            if (left->priority > right->priority)
                return -1;
            if (left->priority < right->priority)
                return 1;
            if (left->iFormID > right->iFormID)
                result = -1;
            else
                result = left->iFormID < right->iFormID;
        } else {
            return -1;
        }
    } else if (right) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1405d6e90

// @f4 0x1405d6ee0
// TESQuest::RunStartUpStage   tesquest.cpp:5496
namespace f4m_1405d6ef0 {
struct Child_1405d6ef0
{
    char pad00[0x18];
    uint16_t value;     // 0x18
    uint8_t flags;      // 0x1a
};

struct Owner_1405d6ef0;
void TESQuestStage_SetDone(Child_1405d6ef0* child, Owner_1405d6ef0* owner, uint32_t arg) throw();

struct Owner_1405d6ef0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void Notify(uint32_t flags);

    char pad08[0xf8];
    Child_1405d6ef0** children;     // 0x100
    uint32_t capacity;              // 0x108
    uint32_t pad10c;
    uint32_t count;                 // 0x110
    char pad114[0x2b4 - 0x114];
    uint16_t maxValue;              // 0x2b4

    void TESQuest_RunStartUpStage();
};

void Owner_1405d6ef0::TESQuest_RunStartUpStage()
{
    bool any = false;
    Child_1405d6ef0** it = count == 0 ? 0 : children;
    Child_1405d6ef0** last = count == 0 ? 0 : children + count;
    for (; it != last; ++it)
    {
        Child_1405d6ef0* child = *it;
        if (child->flags & 2)
        {
            TESQuestStage_SetDone(child, this, 0);
            if (child->value > maxValue)
                maxValue = child->value;
            any = true;
        }
    }
    if (any)
        Notify(0x80000000);
}
}   // namespace f4m_1405d6ef0

// @f4 0x1405d6f90
// TESQuest::RunShutDownStage   tesquest.cpp:5517
namespace f4m_1405d6fa0 {
class TESQuest;

class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abDone);

    char pad00[0x18];
    uint16_t index;             // 0x18
    uint8_t flags;              // 0x1a
};

class TESQuest
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void MarkChanged(uint32_t flags);       // 0x68

    void RunShutDownStage();

    char pad08[0x100 - 8];
    TESQuestStage** stagesData;     // 0x100
    uint32_t stagesCapacity;        // 0x108
    uint32_t pad10c;
    uint32_t stagesSize;            // 0x110
    char pad114[0x2b4 - 0x114];
    uint16_t usCurrentStage;        // 0x2b4

    TESQuestStage** begin() { return stagesSize == 0 ? 0 : stagesData; }
    TESQuestStage** end() { return stagesSize == 0 ? 0 : stagesData + stagesSize; }
};

// src: PC_PDB_2019 0x1405d6fa0
void TESQuest::RunShutDownStage()
{
    bool changed = false;
    TESQuestStage** it = begin();
    TESQuestStage** last = end();
    for (; it != last; ++it)
    {
        TESQuestStage* stage = *it;
        if (stage->flags & 4)
        {
            stage->SetDone(this, false);
            if (stage->index > usCurrentStage)
                usCurrentStage = stage->index;
            changed = true;
        }
    }
    if (changed)
        MarkChanged(0x80000000);
}
}   // namespace f4m_1405d6fa0

// @f4 0x1405d7040
// TESQuest::RestartSceneActionsOnForcedAliasRef   tesquest.cpp:7563
namespace f4m_1405d7050 {
struct Child_1405d7050 {
    unsigned char pad[0x28];
    uint8_t flags;
};

void BGSScene_RestartActiveActionForAlias(Child_1405d7050* child, uint32_t arg);

struct Parent_1405d7050 {
    unsigned char pad[0x290];
    Child_1405d7050** data;
    uint32_t capacity;
    uint32_t pad2;
    uint32_t size;

    Child_1405d7050** begin() { return size == 0 ? 0 : data; }
    Child_1405d7050** end() { return size == 0 ? 0 : data + size; }
};

void TESQuest_RestartSceneActionsOnForcedAliasRef(Parent_1405d7050* self, uint32_t arg)
{
    Child_1405d7050** it = self->begin();
    Child_1405d7050** last = self->end();
    for (; it != last; ++it) {
        Child_1405d7050* child = *it;
        if (child && (child->flags & 1))
            BGSScene_RestartActiveActionForAlias(child, arg);
    }
}
}   // namespace f4m_1405d7050

// @f4 0x1405d70b0
// TESQuest::EnsureQuestStarted   tesquest.cpp:5539
namespace f4m_1405d70c0 {
class TESQuest;
class BGSStoryEvent;
class PeriodicUpdateTimer;
class QueuedPromoteQuestTask;

struct QUEST_DATA {
    uint32_t delay;
    union {
        unsigned short flags;
        struct {
            unsigned char runtimeFlags;
            unsigned char persistenceFlags;
        } flagBytes;
    };
    unsigned char priority;
    unsigned char type;
};

struct BGSLocationLoadedStoryEvent {
    TESQuest* quest;
};

extern "C" void BGSStartQuestEvent_ctor(BGSLocationLoadedStoryEvent* event, TESQuest* quest);
extern "C" unsigned int BGSStartQuestEvent_uiIndex;

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
    friend class TESQuest;

protected:
    unsigned int AddEvent(unsigned int eventID, const void* eventData);
};

class BGSStoryTeller {
public:
    void BeginStartUpQuest(TESQuest* quest);
};

extern "C" BGSStoryTeller* DAT_1458d0778;

class TESQuest {
public:
    bool EnsureQuestStarted(bool& abOutStartDelayed, bool abImmediate);
    bool FillAliases(const BGSStoryEvent* event, PeriodicUpdateTimer* timer, bool* delayed);

private:
    enum { kRunning = 1, kRunOnce = 1, kStoppingBit = 7 };
    bool CanStart() const { return !(data.flagBytes.persistenceFlags & kRunOnce) || !bAlreadyRun; }
    bool IsStopping() const { return (data.flags >> kStoppingBit) & 1; }
    bool IsStartingOrStopping() const { return IsStopping() || spPromoteTask != 0; }

    char questFormData[0xf0];
    QUEST_DATA data;
    char questContents[0x1be];
    bool bAlreadyRun;
    char startupData[0x19];
    QueuedPromoteQuestTask* spPromoteTask;
};

// src: PC_PDB_2019 0x1405d70c0
bool TESQuest::EnsureQuestStarted(bool& abOutStartDelayed, bool abImmediate)
{
    abOutStartDelayed = false;
    if (!(data.flagBytes.runtimeFlags & kRunning)) {
        const bool canStart = CanStart();
        if (abImmediate) {
            if (canStart && FillAliases(0, 0, 0)) {
                DAT_1458d0778->BeginStartUpQuest(this);
                abOutStartDelayed = true;
                return true;
            }
            return false;
        }
        if (canStart) {
            BGSLocationLoadedStoryEvent queststarter;
            BGSStartQuestEvent_ctor(&queststarter, this);
            BGSStoryEventManager::QInstance().AddEvent(BGSStartQuestEvent_uiIndex, &queststarter);
            abOutStartDelayed = true;
        }
        return canStart;
    }
    abOutStartDelayed = IsStartingOrStopping() && !IsStopping();
    return true;
}
}   // namespace f4m_1405d70c0

// @f4 0x1405d71d0
// TESQuest::SetStage   tesquest.cpp:5589
namespace f4m_1405d71e0 {
class TESQuest;

// src: PC_PDB_2019 (TESQuestStage: its index at 0x18)
class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abForce);

    char cData00[0x18];
    unsigned short usIndex;   // 0x18
};

namespace TESQuestEvent
{
    // src: PC_PDB_2019 (TESQuestEvent::Event; names assumed)
    struct Event
    {
        unsigned int uiType;   // 0x00
        TESQuest* pQuest;      // 0x08
    };
}

// src: PC_PDB_2019 (BSTEventSource)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace TESQuestEvent
{
    namespace
    {
        BSTEventSource<Event>& QEventSource();
    }
}

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<...TESQuestStage...>, 32 bytes: the quest's stages by index; a slot per
// index hash, each holding the stage's position in its high half and the next slot of the chain in its low half,
// 0xffff ending either; field names assumed)
struct StageScatterTable
{
    unsigned int QFirstSlot(unsigned short ausIndex) const { return pSlots[ausIndex & uiMask]; }
    unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

    void* pArray;           // 0x00
    unsigned int* pSlots;   // 0x08
    unsigned int uiSize;    // 0x10
    unsigned int uiMask;    // 0x14
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (TESQuest, 752 bytes: m_listStages at 0x100, StageTable at 0x130, usCurrentStage at 0x2b4; the flags
// at 0xf4 assumed)
class TESQuest
{
public:
    virtual ~TESQuest();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void AddChange(unsigned int auiChangeFlags);   // slot 13 (+0x68)

    bool SetStage(unsigned short ausIndex);

    char cData08[0xf4 - 8];
    unsigned int uiQuestFlags;            // 0xf4
    char cDataF8[0x100 - 0xf8];
    TESQuestStage** m_listStages;         // 0x100 (the buffer of the BSTArray<TESQuestStage*>)
    char cData108[0x130 - 0x108];
    StageScatterTable StageTable;         // 0x130
    char cData150[0x2b4 - 0x150];
    unsigned short usCurrentStage;        // 0x2b4
};

// Marks the stage done, raises the current stage to it and sends the stage event. False when the quest is not running
// or has no such stage.
// src: PC_PDB_2019 0x1405d71e0
bool TESQuest::SetStage(unsigned short ausIndex)
{
    if (uiQuestFlags & 1)
    {
        unsigned int uiSlot = StageTable.QFirstSlot(ausIndex);
        if ((uiSlot & 0xffff0000) != 0xffff0000)
        {
            bool bFound = m_listStages[uiSlot >> 16]->usIndex == ausIndex;
            const StageScatterTable& rTable = StageTable;
            while (!bFound)
            {
                if ((uiSlot & 0xffff) == 0xffff)
                    break;
                uiSlot = rTable.QNextSlot(uiSlot);
                bFound = m_listStages[uiSlot >> 16]->usIndex == ausIndex;
            }
            if (bFound)
            {
                const bool bDone = m_listStages[uiSlot >> 16]->SetDone(this, false);
                if (ausIndex > usCurrentStage)
                    usCurrentStage = ausIndex;
                AddChange(0x80000000);
                TESQuestEvent::Event kEvent = { 2, this };
                TESQuestEvent::QEventSource().Notify(kEvent);
                return bDone;
            }
        }
    }
    return false;
}
}   // namespace f4m_1405d71e0

// @f4 0x1405d7360
// TESQuest::IsStageDone   tesquest.cpp:5625
namespace f4m_1405d7370 {
// One entry of the open-addressed table: the low 16 bits chain to the next bucket,
// the high 16 bits index the object table, and 0xffff0000 marks an empty bucket.
// src: reasoned name
struct Entry {
    char pad00[0x18];
    uint16_t key;        // +0x18
    uint8_t  flags;      // +0x1a
};

// The table itself.  src: reasoned name
struct Table {
    char pad000[0x100];
    Entry** objects;            // +0x100
    char pad108[0x30];
    volatile uint32_t* buckets; // +0x138
    uint32_t field140;          // +0x140
    uint32_t mask;              // +0x144
};

// Reports whether the key is present with bit 0 of the entry's flag byte set.
// src: reasoned name
bool TESQuest_IsStageDone(Table* self, uint16_t key)
{
    uint32_t entry = self->buckets[key & self->mask];
    if ((entry & 0xffff0000) != 0xffff0000) {
        Entry** objects = self->objects;

        bool found = objects[entry >> 16]->key == key;
        while (!found && (entry & 0xffff) != 0xffff) {
            entry = self->buckets[entry & 0xffff];
            found = objects[entry >> 16]->key == key;
        }

        if (found && (objects[entry >> 16]->flags & 1) != 0)
            return true;
    }

    return false;
}
}   // namespace f4m_1405d7370

// @f4 0x1405d7410
// TESQuest::GetQuestLog   tesquest.cpp:5693
namespace f4m_1405d7420 {
class TESQuestStageItem;typedef BSSimpleList<TESQuestStageItem*>List;
extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void*MemoryManager_Allocate(size_t,unsigned,bool);void MemoryManager_Deallocate(void*,bool);};extern Heap DAT_1438cc980;
inline void Free(void*p){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(p,false);}
inline void*Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}
class TESQuest{public:unsigned char unknown00[0xf4];unsigned char flags;static void GetQuestLog(List*,TESQuest*,bool,bool,bool);};
class TESQuestStageItem{public:unsigned char unknown00[0x16];bool displayed;TESQuest*owner;};
struct Player{unsigned char unknown00[0x7c8];List questLog;};extern Player*pPlayer;
struct Arena{void*data;void BSTObjectArenaScrapAllocBase_ctor();Arena(){BSTObjectArenaScrapAllocBase_ctor();}void*BSTObjectArenaScrapAlloc_Allocate(unsigned);};
struct TreeNode{unsigned char unknown00[0x30];void*child;unsigned char unknown38[0x68-0x38];unsigned count;};
struct FoundList{Arena arena;unsigned count,degree;TreeNode*root;void*last;FoundList():count(0),degree(6),root(0),last(0){TreeNode*n=(TreeNode*)arena.BSTObjectArenaScrapAlloc_Allocate(128);n->count=0;n->child=0;root=n;}void BSTBTreePolicy_dtor();bool BSTBTreePolicy_SetAtIfNotPresentImpl(TESQuest**,TESQuest**);};
struct Node:List{Node(TESQuestStageItem*p){m_item=p;m_pkNext=0;}static void*operator new(size_t n){return Allocate(n);}};
void BSSimpleList_RemoveAll(List*,bool,bool);
// src: PC_PDB_2019 0x1405d7420
void TESQuest::GetQuestLog(List*out,TESQuest*quest,bool completed,bool newest,bool all){if(!out)return;
 while(out->m_pkNext){List*next=out->m_pkNext->m_pkNext;out->m_pkNext->m_pkNext=0;List*node=out->m_pkNext;if(node){BSSimpleList_RemoveAll(node,false,false);Free(node);}out->m_pkNext=next;}out->m_item=0;
 FoundList found;List*it=&pPlayer->questLog;
 while(it){TESQuestStageItem*item=it->m_item;if(!item)break;TESQuest*owner=item->owner;it=it->m_pkNext;
 if(!owner)continue;
 bool include = !quest ? ((completed==((owner->flags>>1)&1)||all) && !found.BSTBTreePolicy_SetAtIfNotPresentImpl(&owner,&owner)) : owner==quest; if(!include)continue;
 if(!item->displayed)continue;
 if(newest){List*last=out;while(last->m_pkNext)last=last->m_pkNext;if(last->m_item)last->m_pkNext=new Node(item);else last->m_item=item;}
 else{if(out->m_item){List*node=new Node(out->m_item);node->m_pkNext=out->m_pkNext;out->m_pkNext=node;}out->m_item=item;}
 }
 found.BSTBTreePolicy_dtor();
}
}   // namespace f4m_1405d7420

// @f4 0x1405d76c0
// TESQuest::GetCurrentStage   tesquest.cpp:5659
namespace f4m_1405d76d0 {
// TESQuest_GetCurrentStage: returns the 16-bit value at +0x2B4.
// src: reasoned (name unknown)
struct Object_1405d76d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint32_t unk2B0;  // 2B0
    uint16_t value;  // 2B4

    uint16_t TESQuest_GetCurrentStage();
};

uint16_t Object_1405d76d0::TESQuest_GetCurrentStage()
{
    return value;
}
}   // namespace f4m_1405d76d0

// @f4 0x1405d7a10
// TESQuest::StartEnabledScenes   tesquest.cpp:7512
namespace f4m_1405d7a20 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::SetSceneActive  // src: modding community (Buffout 4 PDB)
    void BGSScene_SetSceneActive(bool active);

    uint8_t pad000[0xb8];
    uint32_t flags;  // src: reasoned (+0xb8; bit 0: starts with the quest)
};

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::StartEnabledScenes  // src: modding community (Buffout 4 PDB)
    void StartEnabledScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Starts the scenes that begin with the quest.
void TESQuest::StartEnabledScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene && (scene->flags & 1)) {
            scene->BGSScene_SetSceneActive(true);
        }
    }
}
}   // namespace f4m_1405d7a20

// @f4 0x1405d7a80
// TESQuest::StopAllScenes   tesquest.cpp:7520
namespace f4m_1405d7a90 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::SetSceneActive  // src: modding community (Buffout 4 PDB)
    void BGSScene_SetSceneActive(bool active);

    uint8_t pad000[0xb8];
    uint32_t flags;  // src: reasoned (+0xb8; bit 0: starts with the quest)
};

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::StopAllScenes  // src: modding community (Buffout 4 PDB)
    void StopAllScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Stops every scene of the quest.
void TESQuest::StopAllScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene) {
            scene->BGSScene_SetSceneActive(false);
        }
    }
}
}   // namespace f4m_1405d7a90

// @f4 0x1405d7ae0
// TESQuest::UpdateQuest   tesquest.cpp:5487
namespace f4m_1405d7af0 {
void TESQuest_StartOrEndScenes(void*);
void TESQuest_RunActiveScenes(void*);

void TESQuest_UpdateQuest(void* apArg1)
{
    TESQuest_StartOrEndScenes(apArg1);
    TESQuest_RunActiveScenes(apArg1);
}
}   // namespace f4m_1405d7af0

// @f4 0x1405d7b10
// TESQuest::AddQuestUpdateJob   tesquest.cpp:5480
namespace f4m_1405d7b20 {
void UpdateQuestJob_f();
void BSJobs_JobList_AddJob(void*, void (*)(), void*, int);

void TESQuest_AddQuestUpdateJob(void* apArg1, void* apArg2)
{
    BSJobs_JobList_AddJob(apArg2, UpdateQuestJob_f, apArg1, 0);
}
}   // namespace f4m_1405d7b20

// @f4 0x1405d7b30
// TESQuest::HasHellos   tesquest.cpp:7844
namespace f4m_1405d7b40 {
void TESQuest_ForEachTopicArray(void* apThis, bool** appResult);

bool TESQuest_HasHellos(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	TESQuest_ForEachTopicArray(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_1405d7b40

// @f4 0x1405d7b60
// TESQuest::HasGreetings   tesquest.cpp:7834
namespace f4m_1405d7b70 {
void TESQuest_ForEachTopicArray_2(void* apThis, bool** appResult);

bool TESQuest_HasGreetings(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	TESQuest_ForEachTopicArray_2(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_1405d7b70

// @f4 0x1405d7bd0
// TESQuest::ResetAllSpeechChallengesFunctor::operator()   tesquest.cpp:7572
namespace f4m_1405d7be0 {
extern "C" uint8_t BGSScene_QPlayerDialogueScene(void* self);
extern "C" void BGSScene_ResetSpeechChallengeInfos(void* self);

extern "C" int32_t TESQuest_ResetAllSpeechChallengesFunctor_op_call(void* self, void* obj)
{
    if (obj != nullptr) {
        uint8_t result;
        void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xB0);
        if (ptr != nullptr) {
            result = BGSScene_QPlayerDialogueScene(ptr);
        } else {
            uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0xB8);
            result = static_cast<uint8_t>((flags >> 5) & 1);
        }
        if (result != 0) {
            BGSScene_ResetSpeechChallengeInfos(obj);
        }
    }
    return 1;
}
}   // namespace f4m_1405d7be0

// @f4 0x1405d7c20
// TESQuest::OnStartUpShutDownFunctor::operator()   tesquest.cpp:7583
namespace f4m_1405d7c30 {
// Applies the update to the object.  src: reasoned name
extern "C" void BGSScene_SetSceneActive(void* aObject, unsigned char aFlag);

// The object being updated.  src: reasoned name
struct Target
{
    char pad000[0xb8];
    unsigned char m_b8;  // 0xb8
};

// Updates the object when the flag allows it.
// src: reasoned name
int TESQuest_OnStartUpShutDownFunctor_op_call(unsigned char* a1, Target* a2)
{
    if (a2 != NULL && (*a1 == 0 || (a2->m_b8 & 1) != 0))
        BGSScene_SetSceneActive(a2, *a1);

    return 1;
}
}   // namespace f4m_1405d7c30

// @f4 0x1405d7c60
// TESQuest::RunActiveSceneFunctor::operator()   tesquest.cpp:7597
namespace f4m_1405d7c70 {
struct Form_1405d7c70
{
    char pad00[0x28];
    uint32_t flags;             // 0x28
    char pad2c[0xb8 - 0x2c];
    uint32_t state;             // 0xb8

    bool IsBit8() const { return (state >> 8) & 1; }
};

struct Settings_1405d7c70
{
    char pad00[0x1e0];
    uint32_t count;             // 0x1e0
};

struct Owner_1405d7c70;

extern Settings_1405d7c70* DAT_1458d0898;

bool TESAudio_QRadioCategoryPaused(Owner_1405d7c70* self, Form_1405d7c70* form);
void BGSScene_RunScene(Form_1405d7c70* form);

int TESQuest_RunActiveSceneFunctor_op_call(Owner_1405d7c70* self, Form_1405d7c70* form)
{
    if (form && (form->flags & 1))
    {
        if (!(DAT_1458d0898->count > 0) || (form->IsBit8() && !TESAudio_QRadioCategoryPaused(self, form)))
            BGSScene_RunScene(form);
    }
    return 1;
}
}   // namespace f4m_1405d7c70

// @f4 0x1405d7cc0
// TESQuest::CompleteREFSceneActionFunctor::operator()   tesquest.cpp:7611
namespace f4m_1405d7cd0 {
uint64_t BGSScene_CompleteActionforRef(uint64_t, uint64_t);

uint32_t TESQuest_CompleteREFSceneActionFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    if ((value1 & 1) == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BGSScene_CompleteActionforRef(arg2, value2);
    return 1;
}
}   // namespace f4m_1405d7cd0

// @f4 0x1405d7cf0
// TESQuest::RestartSceneActionsOnForcedAliasRefFunctor::operator()   tesquest.cpp:7623
namespace f4m_1405d7d00 {
uint64_t BGSScene_RestartActiveActionForAlias(uint64_t, uint32_t);

uint32_t TESQuest_RestartSceneActionsOnForcedAliasRefFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    if ((value1 & 1) == 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    BGSScene_RestartActiveActionForAlias(arg2, value2);
    return 1;
}
}   // namespace f4m_1405d7d00

// @f4 0x1405d7d20
// TESQuest::StartOrEndScenes   tesquest.cpp:7536
namespace f4m_1405d7d30 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::StartOrEndScene  // src: modding community (Buffout 4 PDB)
    void BGSScene_StartOrEndScene();

    uint8_t pad000[0x28];
    uint8_t stateFlags;  // src: reasoned (+0x28; bit 0: the scene is running)
    uint8_t pad029[0x8f];
    uint32_t flags;  // src: reasoned (+0xb8; bit 8: runs while the count below is not 0)

    bool IsRunning() const { return (stateFlags & 1) != 0; }
    bool RunsDuringActive() const { return (flags & 0x100) != 0; }
};

// The scene manager.  src: reasoned
struct SceneManager {
    uint8_t pad000[0x1e0];
    uint32_t activeCount;  // src: reasoned (+0x1e0)

    bool HasActive() const { return activeCount > 0; }
};

// The scene manager.  src: reasoned
extern SceneManager* DAT_1458d0898;

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::StartOrEndScenes  // src: modding community (Buffout 4 PDB)
    void StartOrEndScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Starts or ends every running scene that may run now.
void TESQuest::StartOrEndScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene && scene->IsRunning() && (!DAT_1458d0898->HasActive() || scene->RunsDuringActive())) {
            scene->BGSScene_StartOrEndScene();
        }
    }
}
}   // namespace f4m_1405d7d30

// @f4 0x1405d7da0
// TESQuest::RunActiveScenes   tesquest.cpp:7528
namespace f4m_1405d7db0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::RunScene  // src: modding community (Buffout 4 PDB)
    void BGSScene_RunScene();

    bool IsRunning() const { return (stateFlags & 1) != 0; }
    bool RunsDuringActive() const { return (flags & 0x100) != 0; }

    uint8_t pad000[0x28];
    uint8_t stateFlags;  // src: reasoned (+0x28; bit 0: the scene is running)
    uint8_t pad029[0x8f];
    uint32_t flags;  // src: reasoned (+0xb8; bit 8: runs while the count below is not 0)
};

// The scene manager.  src: reasoned
struct SceneManager {
    bool HasActive() const { return activeCount > 0; }

    uint8_t pad000[0x1e0];
    uint32_t activeCount;  // src: reasoned (+0x1e0)
};

// The scene manager.  src: reasoned
extern SceneManager* DAT_1458d0898;

// The game's sound.  src: modding community (Buffout 4 PDB)
namespace TESAudio {
// TESAudio::QRadioCategoryPaused  // src: modding community (Buffout 4 PDB)
bool TESAudio_QRadioCategoryPaused();
}

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::RunActiveScenes  // src: modding community (Buffout 4 PDB)
    void RunActiveScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Runs every running scene that may run now.
void TESQuest::RunActiveScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene && scene->IsRunning() &&
            (!DAT_1458d0898->HasActive() || (scene->RunsDuringActive() && !TESAudio::TESAudio_QRadioCategoryPaused()))) {
            scene->BGSScene_RunScene();
        }
    }
}
}   // namespace f4m_1405d7db0

// @f4 0x1405d7e30
// TESQuest::AcceptVisitor   tesquest.cpp:7126
namespace f4m_1405d7e40 {
// Accepts a story manager visitor: the visitor visits this quest.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class TESQuest;

// src: RTTI (BGSStoryManagerTreeVisitor); slots 00-03 after CommonLibF4 BGSStoryManagerTreeForm.h
class BGSStoryManagerTreeVisitor
{
public:
    virtual ~BGSStoryManagerTreeVisitor();
    virtual int32_t VisitBranchNode(BGSStoryManagerBranchNode& node) = 0;          // VisitControl
    virtual int32_t VisitQuestNode(BGSStoryManagerQuestNode& node, bool canReset) = 0;
    virtual int32_t VisitQuest(TESQuest& quest) = 0;
};

// src: RTTI (TESQuest)
class TESQuest
{
public:
    virtual ~TESQuest();
    int32_t TESQuest_AcceptVisitor(BGSStoryManagerTreeVisitor& visitor);
};

int32_t TESQuest::TESQuest_AcceptVisitor(BGSStoryManagerTreeVisitor& visitor)
{
    return visitor.VisitQuest(*this);
}
}   // namespace f4m_1405d7e40

// @f4 0x1405d7e50
// TESQuest::UpdateCurrentTargets   tesquest.cpp:6407
namespace f4m_1405d7e60 {
struct Object;

struct Member118_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x118];
	Member118_Object k118;
};

void UpdateCurrentTargetsUtil(unsigned __int64, unsigned __int64, void*, Object*, unsigned char);

void TESQuest_UpdateCurrentTargets(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	UpdateCurrentTargetsUtil(auiArg1, auiArg2, &apThis->k118, apThis, (unsigned char)auiArg3);
}
}   // namespace f4m_1405d7e60

// @f4 0x1405d7e80
// TESQuest::UpdateCurrentTargets   tesquest.cpp:6402
namespace f4m_1405d7e90 {
struct Object;

struct Member118_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x118];
	Member118_Object k118;
};

void UpdateCurrentTargetsUtil_2(unsigned __int64, unsigned __int64, void*, Object*, unsigned char);

void TESQuest_UpdateCurrentTargets_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	UpdateCurrentTargetsUtil_2(auiArg1, auiArg2, &apThis->k118, apThis, (unsigned char)auiArg3);
}
}   // namespace f4m_1405d7e90

// @f4 0x1405d7eb0
// TESQuest::SetFormEditorID   tesquest.cpp:5747
namespace f4m_1405d7ec0 {
namespace MemoryManager {
struct AutoScrapBuffer {
    char* buffer;
    AutoScrapBuffer(unsigned __int64 size, unsigned __int64 align) throw();
    ~AutoScrapBuffer() throw();
};
} // namespace MemoryManager

class DynamicMemoryManagementPol;
template <class T, int N, class P> struct BSStringT {
    char* pString;
    bool Set(const char* str, unsigned __int64 len) throw();
};
extern char DAT_142c4bb83[];

struct TESQuest {
    char pad[0x2b0];
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
    virtual bool SetFormEditorID(const char* apEditorID);
};

// src: PC_PDB_2019 0x1405d7ec0
bool TESQuest::SetFormEditorID(const char* apEditorID)
{
    int size = (int)strlen(apEditorID) + 1;
    MemoryManager::AutoScrapBuffer kbuf(size, 8);
    char* text = kbuf.buffer;
    strcpy_s(text, size, apEditorID);
    const char* current = cFormEditorID.pString ? cFormEditorID.pString : DAT_142c4bb83;
    bool result = false;
    if (text) {
        if (_stricmp(current, text) != 0)
            goto changed;
    } else if (cFormEditorID.pString) {
        goto changed;
    }
    return result;
changed:
    cFormEditorID.Set(text, 0);
    return true;
}
}   // namespace f4m_1405d7ec0

// @f4 0x1405d7f70
// TESQuest::GetStage   tesquest.cpp:5774
namespace f4m_1405d7f80 {
class TESQuestStageItem;
class BGSQuestInstanceText;
class BGSBaseAlias;
class BGSQuestObjective;
class BGSLocation;
class TESGlobal;
class TESTopic;
class BGSScene;
class BGSStoryEvent;

struct QUEST_STAGE_DATA
{
    unsigned short uiIndex;      // +0x00: the stage's index
    unsigned short unk02;
    unsigned int unk04;
};

class TESQuestStage
{
public:
    BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator> ListStageItemsA;   // 0x00
    QUEST_STAGE_DATA m_Data;                                               // 0x18
};

// A scatter table whose slot words hold two 16-bit indices: the high half is the index into the
// array, the low half the next slot of the chain; 0xFFFF marks "none".
class BSTSmallIndexScatterTable
{
public:
    // Returns the first stage of a_stages whose index equals a_key, or null.
    template <class Array, class Key>
    __forceinline TESQuestStage* Find(const Array& a_stages, Key a_key) const
    {
        TESQuestStage* pResult = 0;
        const BSTSmallIndexScatterTable& table = *this;
        unsigned int uiSlot = table.m_pTable[a_key & table.m_uiMask];
        if ((uiSlot & 0xFFFF0000) != 0xFFFF0000) {
            TESQuestStage* const* pStages = static_cast<TESQuestStage* const*>(a_stages.data);
            if (pStages[uiSlot >> 16]->m_Data.uiIndex == a_key)
                pResult = pStages[uiSlot >> 16];
            while (!pResult) {
                if ((uiSlot & 0xFFFF) == 0xFFFF)
                    break;
                uiSlot = m_pTable[uiSlot & 0xFFFF];
                if (pStages[uiSlot >> 16]->m_Data.uiIndex == a_key)
                    pResult = pStages[uiSlot >> 16];
            }
        }
        return pResult;
    }

    unsigned __int64 unused000;      // 0x00
    unsigned int* m_pTable;          // 0x08: the slot words
    unsigned int m_uiSize;           // 0x10
    unsigned int m_uiMask;           // 0x14
    unsigned __int64 unk018;         // 0x18
};

class TESQuest
{
public:
    TESQuestStage* GetStage(unsigned short ausIndex) const;

    unsigned __int64 unused000[7];                                          // 0x00: bases BGSStoryManagerTreeForm, TESFullName
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;   // 0x38
    unsigned int uiCurrentInstanceID;                                       // 0x50
    unsigned int unused054;
    unsigned __int64 unk058[3];                                             // 0x58: FileOffsetA
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;               // 0x70
    unsigned __int64 unk088[6];                                             // 0x88: pAliasedLocMap
    unsigned __int64 unk0B8[3];                                             // 0xB8: hAliasedHandlesA
    BSReadWriteLock AliasAccessLock;                                        // 0xD0
    BGSLocation* pNonDormantLocation;                                       // 0xD8
    TESGlobal* pQuestCompleteXPGlobal;                                      // 0xE0
    BSFixedString cSWFFile;                                                 // 0xE8
    unsigned __int64 unk0F0;                                                // 0xF0: data
    unsigned int uiEventID;                                                 // 0xF8
    unsigned int unused0FC;
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;           // 0x100
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;   // 0x118
    BSTSmallIndexScatterTable StageTable;                                   // 0x130
    BSTSmallIndexScatterTable ObjectiveTable;                               // 0x150
    BSTSmallIndexScatterTable AliasesTable;                                 // 0x170
    unsigned __int64 unk190;                                                // 0x190: objConditions
    unsigned __int64 unk198;                                                // 0x198: StoryManagerConditions
    unsigned __int64 unk1A0[12];                                            // 0x1A0: BranchedDialogueA
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];                   // 0x200
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;                      // 0x290
    BSTArray<TESGlobal*, BSTArrayHeapAllocator>* pTextGlobalA;               // 0x2A8
    unsigned int uiTotalRefsAliased;                                        // 0x2B0
    unsigned short usCurrentStage;                                          // 0x2B4
    bool bAlreadyRun;                                                       // 0x2B6
    unsigned char unused2B7;
    unsigned __int64 unk2B8[2];                                             // 0x2B8: cFormEditorID
    const BGSStoryEvent* pStartEventData;                                   // 0x2C8
    unsigned __int64 unk2D0;                                                // 0x2D0: spPromoteTask
    unsigned __int64 unk2D8[3];                                             // 0x2D8: PromotedRefsArray
};

// src: PC_PDB_2019 0x1405d7f80
TESQuestStage* TESQuest::GetStage(unsigned short ausIndex) const
{
    return StageTable.Find(m_listStages, ausIndex);
}
}   // namespace f4m_1405d7f80

// @f4 0x1405d8f70
// TESQuest::FinishLoadGame   tesquest.cpp:6187
namespace f4m_1405d8f80 {
// src: PC_PDB_2019 0x1405d8f80

class BGSLoadFormBuffer;
class TESQuest;

class TESForm
{
public:
    virtual ~TESForm();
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
    virtual void AddChange(unsigned int auiChangeFlags);   // +0x68
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class BGSLocation
{
public:
    char pad00[0x108];
    volatile int iLoadedCount;   // +0x108
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual BGSBaseAlias* GetLinkedAlias();   // +0x38
    void LinkToAlias(BGSBaseAlias* apAlias);
    char pad08[0x1c - 0x08];
    unsigned int uiFlags;   // +0x1c
};

class QueuedPromoteReferencesTask
{
public:
    void QueuedPromoteReferencesTask_QueueMe();   // Finish
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(T* apCurrent) : pCurrent(apCurrent) {}
        T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        T* pCurrent;
    };
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

class BGSStoryTeller
{
public:
    void AddQuestToTopicArrays(TESQuest& arQuest);
};

extern "C" BGSStoryTeller* DAT_1458d0778;

class TESQuest : public TESForm
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void LoadAllChildData();
    bool GetRestartFlag() const { return static_cast<bool>((usFlags >> 14) & 1); }

    char pad08[0x70 - 0x08];
    BSTArray<BGSBaseAlias*> pAliasesA;    // +0x70
    char pad88[0xd8 - 0x88];
    BGSLocation* pNonDormantLocation;     // +0xd8
    char padE0[0xf4 - 0xe0];
    union {
        unsigned short usFlags;             // +0xf4
        struct {
            unsigned char bStartGameEnabled : 1;
        };
    };
    char padF6[0x2d0 - 0xf6];
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;   // +0x2d0
};

void TESQuest::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::FinishLoadGame(apLoadGameBuffer);
    if (GetRestartFlag() && (!pNonDormantLocation || pNonDormantLocation->iLoadedCount > 0) && GetRestartFlag()) {
        if (bStartGameEnabled) {
            LoadAllChildData();
            DAT_1458d0778->AddQuestToTopicArrays(*this);
        }
        usFlags &= ~0x4000;
        AddChange(2);
    }
    if (spPromoteTask) {
        spPromoteTask->QueuedPromoteReferencesTask_QueueMe();
    }
    else {
        for (BSTArray<BGSBaseAlias*>::const_iterator kIter = pAliasesA.begin(), kEnd = pAliasesA.end(); kIter != kEnd; ++kIter) {
            BGSBaseAlias* pAlias = *kIter;
            if (pAlias && static_cast<bool>((pAlias->uiFlags >> 20) & 1)) {
                BGSBaseAlias* pLinked = pAlias->GetLinkedAlias();
                if (pLinked)
                    pAlias->LinkToAlias(pLinked);
            }
        }
    }
}
}   // namespace f4m_1405d8f80

// @f4 0x1405d9410
// TESQuest::PostLoadGame   tesquest.cpp:6221
namespace f4m_1405d9420 {
void TESQuest_ClearUnneededChildData();

void TESQuest_PostLoadGame(void)
{
    TESQuest_ClearUnneededChildData();
    return;
}
}   // namespace f4m_1405d9420

// @f4 0x1405d9420
// TESQuest::ClearUnneededChildData   tesquest.cpp:6227
namespace f4m_1405d9430 {
class Actor {
public:
    uint8_t pad0[0xf4];
    uint16_t flags;
};

class FormList {
public:
    uint8_t pad0[0x7e8];
    Actor** data;
    uint32_t capacity;
    uint32_t pad7f4;
    uint32_t size;

    Actor** begin() const { return size == 0 ? 0 : data; }
    Actor** end() const { return size == 0 ? 0 : data + size; }
};

extern FormList* DAT_1458cf080;
extern void* DAT_1458d0778;

uint8_t BGSStoryTeller_GetIsQuestStarted(void* owner, Actor* actor);
void TESQuest_FreeAllChildData(Actor* actor, int value);

void TESQuest_ClearUnneededChildData()
{
    FormList* list = DAT_1458cf080;
    Actor** it = list->begin();
    Actor** last = list->end();
    for (; it != last; ++it) {
        Actor* actor = *it;
        if (actor) {
            uint16_t f = actor->flags;
            if (((uint8_t)(f >> 15) & 1)) {
                if (!(((uint8_t)(f >> 14) & 1))) {
                    if (BGSStoryTeller_GetIsQuestStarted(DAT_1458d0778, actor)) {
                        continue;
                    }
                }
                TESQuest_FreeAllChildData(actor, 0);
            }
        }
    }
}
}   // namespace f4m_1405d9430

// @f4 0x1405d94c0
// TESQuest::SaveGameStaticData   tesquest.cpp:5797
namespace f4m_1405d94d0 {
struct Local10;

struct Local10
{
	void* p0;
};

extern unsigned int DAT_143715a2c;
extern unsigned int DAT_143715a30;
extern char DAT_143715a28[];
void BGSSaveGameBuffer_SaveVariableSizedValue(unsigned __int64, unsigned int);
void BSTScatterTableBase_ForEachImpl(void*, void*);
void BGSScene_SaveGameStaticData(unsigned __int64);

void TESQuest_SaveGameStaticData(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	BGSSaveGameBuffer_SaveVariableSizedValue(auiArg0, DAT_143715a2c - DAT_143715a30);
	kLocal10.p0 = &auiArg0;
	BSTScatterTableBase_ForEachImpl(DAT_143715a28, &kLocal10);
	BGSScene_SaveGameStaticData(auiArg0);
}
}   // namespace f4m_1405d94d0

// @f4 0x1405d9510
// TESQuest::LoadGameStaticData   tesquest.cpp:5808
namespace f4m_1405d9520 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, (uint32_t)hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<uint32_t, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FormIDCountTraits;

extern BSTScatterTable<FormIDCountTraits> DAT_143715a28;     // quest form ID -> reserve count map (static)

// src: PC_PDB_2019
class BGSScene
{
public:
    static void LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019
class TESQuest
{
public:
    static void LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1405d9520
void TESQuest::LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        uint32_t uiformID;
        apLoadGameBuffer->LoadFormID(uiformID);
        uint32_t uireservecount;
        apLoadGameBuffer->LoadDataEndian(&uireservecount, sizeof(uireservecount), sizeof(uireservecount));
        DAT_143715a28.SetAt(uiformID, uireservecount);
    }
    BGSScene::LoadGameStaticData(apLoadGameBuffer);
}
}   // namespace f4m_1405d9520

// @f4 0x1405d9610
// TESQuest::RevertStaticData   tesquest.cpp:5834
namespace f4m_1405d9620 {
void BGSScene_RevertStaticData(void*);
void TESQuest_ClearPartialQuestData(void*);
void TESQuest_ReleaseAllReservedForms();

void TESQuest_RevertStaticData(void* apArg1)
{
    TESQuest_ClearPartialQuestData(apArg1);
    TESQuest_ReleaseAllReservedForms();
    BGSScene_RevertStaticData(apArg1);
}
}   // namespace f4m_1405d9620

// @f4 0x1405d9640
// TESQuest::ClearPartialQuestData   tesquest.cpp:5819
namespace f4m_1405d9650 {
extern "C" void TESQuest_ClearPartialAliasFill(void* self);
extern "C" void BSTArray_ForEach(void* self, void* out);
extern "C" void TESQuest_ClearConditionalAliasStateData();
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);
extern "C" void* TESQuest_pCurrPartialQuest;
extern "C" void* DAT_1459db068;
extern "C" uint32_t DAT_1459db078;
extern "C" uint32_t TESQuest_uiCurrPartialAliasIdx;

extern "C" void TESQuest_ClearPartialQuestData()
{
    void* ptr = TESQuest_pCurrPartialQuest;
    if (ptr != nullptr) {
        TESQuest_ClearPartialAliasFill(ptr);
        void* out;
        TESQuest_pCurrPartialQuest = nullptr;
        BSTArray_ForEach(&DAT_1459db068, &out);
        if (DAT_1459db068 != nullptr) {
            BSTArrayHeapAllocator_Deallocate(&DAT_1459db068);
            DAT_1459db078 = 0;
        }
    }
    TESQuest_ClearConditionalAliasStateData();
    TESQuest_uiCurrPartialAliasIdx = 0;
}
}   // namespace f4m_1405d9650

// @f4 0x1405d96b0
// TESQuest::UpdateCurrentInstanceGlobal   tesquest.cpp:401
namespace f4m_1405d96c0 {
// src: PC_PDB_2019 0x1405d96c0 (TESQuest::UpdateCurrentInstanceGlobal, apGlobal)
// src: PC_PDB_2019 0x1405ebd30 (IsInArray<TESGlobal*, BSTArrayHeapAllocator, TESGlobal*>)

class BGSBaseAlias;
class BGSLocation;
class TESFile;
class TESQuestStage;
class BGSQuestObjective;
class BGSScene;
class TESTopic;
class BGSStoryEvent;
class TESGlobal;
template <class T, class U> struct BSTTuple;

// @f4-second-body 0x1405ebd30
template <class T, class TAllocator, class TValue>
bool IsInArray(const BSTArray<T, TAllocator>& arArray, const TValue& arValue)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (static_cast<const T*>(arArray.data)[i] == arValue)
            uiIndex = i;
    }
    return uiIndex != 0xFFFFFFFF;
}

// src: PC_PDB_2019 0x1405752e0, 0x140574fc0 (BGSQuestInstanceText)
class BGSQuestInstanceText
{
public:
    struct StringData;
    struct GlobalValueData;

    bool UpdateValueForGlobal(const TESGlobal* apGlobal);
    void AddGlobal(const TESGlobal* apGlobal);

    unsigned int uiID;
    unsigned int pad04;
    BSTArray<StringData, BSTArrayHeapAllocator> StringDataA;
    BSTArray<GlobalValueData, BSTArrayHeapAllocator> ValueDataA;
    unsigned short usJournalStage;
    unsigned char ucJournalStageItem;
    unsigned char pad3B[5];
};

// src: PC_PDB_2019 0x1405d96c0 (TESQuest layout from PDB)
class TESQuest
{
public:
    bool UpdateCurrentInstanceGlobal(TESGlobal* apGlobal);
    void ClearCachedTextDataOnAliases();

    BGSQuestInstanceText* GetCurrentInstanceText() const
    {
        BGSQuestInstanceText* pInstance = 0;
        for (unsigned int i = 0; i < InstanceDataA.size && pInstance == 0; ++i)
        {
            BGSQuestInstanceText* pText = static_cast<BGSQuestInstanceText* const*>(InstanceDataA.data)[i];
            if (pText && pText->uiID == uiCurrentInstanceID)
                pInstance = pText;
        }
        return pInstance;
    }

    uint8_t bgsStoryManagerTreeForm[0x28];
    uint8_t tesFullName[0x10];
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    unsigned int pad54;
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
    uint8_t pAliasedLocMap[0x30];
    uint8_t hAliasedHandlesA[0x18];
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    uint8_t data[8];
    unsigned int uiEventID;
    unsigned int padFC;
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;
    uint8_t StageTable[0x20];
    uint8_t ObjectiveTable[0x20];
    uint8_t AliasesTable[0x20];
    uint8_t objConditions[8];
    uint8_t StoryManagerConditions[8];
    uint8_t BranchedDialogueA[0x60];
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;
    BSTArray<TESGlobal*, BSTArrayHeapAllocator>* pTextGlobalA;
    unsigned int uiTotalRefsAliased;
    unsigned short usCurrentStage;
    bool bAlreadyRun;
    uint8_t pad2B7;
    uint8_t cFormEditorID[0x10];
    const BGSStoryEvent* pStartEventData;
    uint8_t spPromoteTask[8];
    uint8_t PromotedRefsArray[0x18];
};

bool TESQuest::UpdateCurrentInstanceGlobal(TESGlobal* apGlobal)
{
    bool bResult = false;
    BGSQuestInstanceText* pInstance = GetCurrentInstanceText();
    if (pInstance && apGlobal)
    {
        bResult = pInstance->UpdateValueForGlobal(apGlobal);
        if (!bResult && pTextGlobalA && IsInArray(*pTextGlobalA, apGlobal))
            pInstance->AddGlobal(apGlobal);
        ClearCachedTextDataOnAliases();
    }
    return bResult;
}
}   // namespace f4m_1405d96c0

// @f4 0x1405d9790
// TESQuest::FreeCurrentInstanceData   tesquest.cpp:422
namespace f4m_1405d97a0 {
// Frees the instance data of the quest's current instance and removes it from the quest's instance list.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The data one quest instance keeps.
class ArrayPair {
public:
    // src: PC_PDB_2019 0x140574810
    ~ArrayPair();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t instanceID;
};

// The engine's dynamic array: the heap block followed by the element count.  src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            clear();
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (class name)
class TESQuest {
public:
    void FreeCurrentInstanceData();

    virtual ~TESQuest();
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    BSTArray<ArrayPair*> instanceData;
    uint32_t currentInstanceID;
};

// src: PC_PDB_2019 0x1405d97a0
void TESQuest::FreeCurrentInstanceData()
{
    for (uint32_t i = 0; i < instanceData.size; ++i) {
        ArrayPair* instance = instanceData[i];
        if (instance && instance->instanceID == currentInstanceID) {
            delete instance;
            instanceData.RemoveAt(i);
            i = instanceData.size;
        }
    }
}
}   // namespace f4m_1405d97a0

// @f4 0x1405d9870
// TESQuest::ClearCachedTextDataOnAliases   tesquest.cpp:464
namespace f4m_1405d9880 {
struct Item;

// What is run on every item; it returns 1 to go on.
struct Visitor {
    uint32_t TextDataClearFunc_op_call(Item* item) throw();
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    Item** begin() throw()
    {
        Item** result = 0;
        if (size) {
            result = static_cast<Item**>(data);
        }
        return result;
    }
    Item** end() throw()
    {
        Item** result = 0;
        if (size) {
            result = static_cast<Item**>(data) + size;
        }
        return result;
    }
};

struct Holder {
    void TESQuest_ClearCachedTextDataOnAliases() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    ItemArray items;
};

// Runs the visitor on the items in order until it asks to stop.
void Holder::TESQuest_ClearCachedTextDataOnAliases() throw()
{
    Visitor visitor;
    Item** it = items.begin();
    Item** last = items.end();
    for (; it != last; ++it) {
        if (visitor.TextDataClearFunc_op_call(*it) != 1) {
            break;
        }
    }
}
}   // namespace f4m_1405d9880

// @f4 0x1405d98d0
// TESQuest::GetAlias   tesquest.cpp:743
namespace f4m_1405d98e0 {
extern "C" void* TESQuest_pPlayerDefaultAlias;
extern "C" uint32_t TESQuest_GetAliasIndex(void* self, int id);

extern "C" void* TESQuest_GetAlias(void* self, int id)
{
    if (id == -2) {
        return TESQuest_pPlayerDefaultAlias;
    }
    uint32_t idx = TESQuest_GetAliasIndex(self, id);
    if (idx != 0xFFFFFFFF) {
        void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x70);
        return table[idx];
    }
    return nullptr;
}
}   // namespace f4m_1405d98e0

// @f4 0x1405d9920
// TESQuest::GetAlias   tesquest.cpp:777
namespace f4m_1405d9930 {
struct SearchElement_1405d9930
{
    uint64_t unk00;                     
    uint64_t key;                       
};

struct SearchContext_1405d9930
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
    uint64_t unk48;                     
    uint64_t unk50;                     
    uint64_t unk58;                     
    uint64_t unk60;                     
    uint64_t unk68;                     
    SearchElement_1405d9930** elements; 
    uint64_t unk78;                     
    uint32_t count;                     
};

SearchElement_1405d9930* TESQuest_GetAlias_2(SearchContext_1405d9930* context, uint64_t* key)
{
    uint32_t count = context->count;
    uint32_t index = 0;
    if (count == 0)
        return 0;

    SearchElement_1405d9930** elements = context->elements;
    SearchElement_1405d9930** cursor = elements;
    do
    {
        SearchElement_1405d9930* element = *cursor;
        if (element != 0 && element->key == *key)
            return elements[index];
        ++index;
        ++cursor;
    } while (index < count);

    return 0;
}
}   // namespace f4m_1405d9930

// @f4 0x1405d9970
// TESQuest::GetRefAlias   tesquest.cpp:795
namespace f4m_1405d9980 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (BGSBaseAlias: its type name from the fourth virtual)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(void* apFile);
    virtual void InitItem(void* apForm);
    virtual const BSFixedString& QType() const;
};

// src: PC_PDB_2019 (BGSRefAlias)
class BGSRefAlias : public BGSBaseAlias
{
};

// The alias returned for the special alias ID -2, and the type names of reference and reference collection aliases.
extern BGSBaseAlias* TESQuest_pPlayerDefaultAlias;
extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;

// src: PC_PDB_2019 (TESQuest, 752 bytes: pAliasesA at 0x70)
class TESQuest
{
public:
    BGSRefAlias* GetRefAlias(unsigned int aiAliasID) const;

private:
    unsigned int GetAliasIndex(unsigned int aiAliasID) const;
    BGSBaseAlias* LookUpAlias(unsigned int aiAliasID) const;

    char cFormData[0x70];
    BSTArray<BGSBaseAlias*> pAliasesA;
};

// The alias with this ID (the inline form of GetAlias), or null.
inline BGSBaseAlias* TESQuest::LookUpAlias(unsigned int aiAliasID) const
{
    BGSBaseAlias* pAlias = 0;
    if (aiAliasID == -2)
        pAlias = TESQuest_pPlayerDefaultAlias;
    else
    {
        unsigned int uiIndex = GetAliasIndex(aiAliasID);
        if (uiIndex != -1)
            pAlias = pAliasesA[uiIndex];
    }
    return pAlias;
}

// src: PC_PDB_2019 0x1405d9980
BGSRefAlias* TESQuest::GetRefAlias(unsigned int aiAliasID) const
{
    BGSBaseAlias* pAlias = LookUpAlias(aiAliasID);
    BGSRefAlias* pRefAlias = 0;
    if (pAlias && (pAlias->QType().pData == BGSRefAlias_Type.pData || pAlias->QType().pData == BGSRefAlias_CollType.pData))
        pRefAlias = static_cast<BGSRefAlias*>(pAlias);
    return pRefAlias;
}
}   // namespace f4m_1405d9980

// @f4 0x1405d9a00
// TESQuest::GetLocAlias   tesquest.cpp:803
namespace f4m_1405d9a10 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t BGSLocAlias_Type;
extern uint64_t TESQuest_pPlayerDefaultAlias;
extern uint64_t TESQuest_GetAliasIndex(void);

int64_t * TESQuest_GetLocAlias(int64_t argument1,int argument2)
{
  uint32_t value1;
  int64_t *value2;
  int64_t *value3;
  int64_t *value4;

  value3 = (int64_t *)0x0;
  if (argument2 == -2) {
    value3 = (int64_t *)TESQuest_pPlayerDefaultAlias;
  }
  else {
    value1 = (uint32_t)TESQuest_GetAliasIndex();
    if (value1 != 0xffffffff) {
      value3 = *(int64_t **)(*(int64_t *)(argument1 + 0x70) + (uint64_t)value1 * 8);
    }
  }
  value4 = (int64_t *)0x0;
  if (value3 != (int64_t *)0x0) {
    value2 = (int64_t *)((Callback1R)(*(uint64_t *)(*value3 + 0x18)))((uint64_t)(value3));
    if (*value2 == BGSLocAlias_Type) {
      value4 = value3;
    }
  }
  return value4;
}
}   // namespace f4m_1405d9a10

// @f4 0x1405d9a70
// TESQuest::IsAliasForcedTo   tesquest.cpp:7898
namespace f4m_1405d9a80 {
uint64_t BSTArray_ForEach_2(uint64_t, uint64_t);

uint32_t TESQuest_IsAliasForcedTo(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint8_t value1;
        uint32_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = static_cast<uint32_t>(arg2);
    localState1.value1 = 0;
    BSTArray_ForEach_2((arg1 + 0x70), reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value4 = localState1.value1;
    return static_cast<uint32_t>(value4);
}
}   // namespace f4m_1405d9a80

// @f4 0x1405d9aa0
// TESQuest::UpdateAliasForcedFromFlags   tesquest.cpp:7907
namespace f4m_1405d9ab0 {
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
    uint32_t flags;
};

// What a search over the items is looking for, and whether it found it.
struct IdSearch {
    IdSearch(uint32_t id) : found(false), id(id) {}

    bool found;
    uint32_t id;
};

// An array of item pointers, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(data) + size; }

    void BSTArray_ForEach_2(IdSearch& search);
};

struct Owner {
    void TESQuest_UpdateAliasForcedFromFlags();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    ItemArray items;
};

// Sets or clears flag 0x800 on every item according to whether the search for the item's id among the items
// succeeds.
void Owner::TESQuest_UpdateAliasForcedFromFlags()
{
    Item** current = items.begin();
    Item** last = items.end();
    for (; current != last; ++current) {
        Item* item = *current;
        IdSearch search(item->id);
        items.BSTArray_ForEach_2(search);
        if (search.found) {
            item->flags |= 0x800;
        } else {
            item->flags &= ~0x800;
        }
    }
}
}   // namespace f4m_1405d9ab0

// @f4 0x1405da050
// TESQuest::ShutDown   tesquest.cpp:1089
namespace f4m_1405da060 {
// src: PC_PDB_2019 0x1405da060
class BGSScene
{
public:
    void SetSceneActive(bool abActive);
};

namespace TESObjectREFR_Events
{
    void SendQuestStartStop(unsigned int auiQuestID, bool abStart, bool abUnk);
}

template <class T> class Array_1405da060
{
public:
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    T* begin() const { return uiSize == 0 ? NULL : pData; }
    T* end() const { return uiSize == 0 ? NULL : pData + uiSize; }
};

class TESQuest
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12();
    virtual void AddChange(unsigned int auiChangeFlags); // slot 13
    char pad008[0x14 - 0x8];
    unsigned int uiFormID;                  // +0x14
    char pad018[0xf4 - 0x18];
    unsigned short usFlags;                 // +0xf4
    char pad0f6[0x290 - 0xf6];
    Array_1405da060<BGSScene*> kScenes;     // +0x290
    bool GetFlag13() const { return (usFlags >> 13) & 1; }
    void FreeCurrentInstanceData();
    void ShutDown();
};

void TESQuest::ShutDown()
{
    usFlags &= ~1;
    AddChange(2);
    for (BGSScene** it = kScenes.begin(), **last = kScenes.end(); it != last; ++it)
    {
        if (*it)
            (*it)->SetSceneActive(false);
    }
    TESObjectREFR_Events::SendQuestStartStop(uiFormID, false, false);
    if (!GetFlag13())
        FreeCurrentInstanceData();
    if (GetFlag13())
    {
        usFlags &= ~0x2000;
        AddChange(2);
    }
}
}   // namespace f4m_1405da060

// @f4 0x1405dafd0
// TESQuest::StoreRefHandleInAlias   tesquest.cpp:1773
namespace f4m_1405dafe0 {
struct TypeInfo_1405dafe0
{
    void* tag;                      
};

struct Item_1405dafe0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual TypeInfo_1405dafe0* unk18();
};

struct Object_1405dafe0
{
    uint32_t flags;                 
    uint32_t unk04;                 
    union
    {
        uint32_t inlineValue;       
        uint32_t* target;           
    };
    uint32_t unk10;                 
    uint32_t unk14;                 
};

struct Context_1405dafe0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    uint64_t unk68;                 
    Item_1405dafe0** itemSlots;     
    uint64_t unk78;                 
    uint64_t unk80;                 
    uint64_t unk88;                 
    uint64_t unk90;                 
    uint64_t unk98;                 
    uint64_t unka0;                 
    uint64_t unka8;                 
    uint64_t unkb0;                 
    Object_1405dafe0* entries;       
    uint64_t unkc0;                 
    uint64_t unkc8;                 
    uint64_t unkd0;                 
    uint64_t unkd8;                 
    uint64_t unke0;                 
    uint64_t unke8;                 
    uint64_t unkf0;                 
    uint64_t unkf8;                 
    uint64_t unk100;                
    uint64_t unk108;                
    uint64_t unk110;                
    uint64_t unk118;                
    uint64_t unk120;                
    uint64_t unk128;                
    uint64_t unk130;                
    uint64_t unk138;                
    uint64_t unk140;                
    uint64_t unk148;                
    uint64_t unk150;                
    uint64_t unk158;                
    uint64_t unk160;                
    uint64_t unk168;                
    uint64_t unk170;                
    uint64_t unk178;                
    uint64_t unk180;                
    uint64_t unk188;                
    uint64_t unk190;                
    uint64_t unk198;                
    uint64_t unk1a0;                
    uint64_t unk1a8;                
    uint64_t unk1b0;                
    uint64_t unk1b8;                
    uint64_t unk1c0;                
    uint64_t unk1c8;                
    uint64_t unk1d0;                
    uint64_t unk1d8;                
    uint64_t unk1e0;                
    uint64_t unk1e8;                
    uint64_t unk1f0;                
    uint64_t unk1f8;                
    uint64_t unk200;                
    uint64_t unk208;                
    uint64_t unk210;                
    uint64_t unk218;                
    uint64_t unk220;                
    uint64_t unk228;                
    uint64_t unk230;                
    uint64_t unk238;                
    uint64_t unk240;                
    uint64_t unk248;                
    uint64_t unk250;                
    uint64_t unk258;                
    uint64_t unk260;                
    uint64_t unk268;                
    uint64_t unk270;                
    uint64_t unk278;                
    uint64_t unk280;                
    uint64_t unk288;                
    uint64_t unk290;                
    uint64_t unk298;                
    uint64_t unk2a0;                
    uint64_t unk2a8;                
    uint32_t count;                 
};

extern void* BGSRefAlias_CollType;

uint32_t TESQuest_GetAliasIndex(Context_1405dafe0* context, void* arg2, uint32_t* value);
void TESQuest_AddUniqueAliasedRefAt(Context_1405dafe0* context, uint32_t index, uint32_t* local);
void BSTArray_Add(Object_1405dafe0* entry, uint32_t* local);

void TESQuest_StoreRefHandleInAlias(Context_1405dafe0* context, void* arg2, uint32_t* value)
{
    uint32_t index = TESQuest_GetAliasIndex(context, arg2, value);
    if (index == -1)
        return;

    Item_1405dafe0* item = context->itemSlots[index];
    if (item != 0) {
        TypeInfo_1405dafe0* type = item->unk18();
        if (type->tag == BGSRefAlias_CollType) {
            uint32_t local = *value;
            TESQuest_AddUniqueAliasedRefAt(context, index, &local);
            return;
        }
    }

    Object_1405dafe0& entry = context->entries[index];
    if (entry.unk10 != 0) {
        uint32_t toStore = *value;
        uint32_t* slot = (entry.flags & 0x80000000) ? &entry.inlineValue : entry.target;
        *slot = toStore;
    } else {
        uint32_t local = *value;
        BSTArray_Add(&entry, &local);
        ++context->count;
    }
}
}   // namespace f4m_1405dafe0

// @f4 0x1405db0a0
// TESQuest::ForceRefIntoAlias   tesquest.cpp:1799
namespace f4m_1405db0b0 {
struct TESQuest;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct TESQuest
{
    uint8_t pad0[0x70];
    void* m70;
    uint8_t pad78[0x40];
    void* mb8;
    uint8_t padc0[0x10];
    unsigned char md0;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual Object3* vf3();
};

struct Object3
{
    void* m0;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object5
{
    int m0;
};

extern int BSUntypedPointerHandle_hNull;
extern void* BGSRefAlias_CollType;
void* BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(void*);
void* BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(void*);
void* TESObjectREFR_GetHandle(void*, void*);
void* TESQuest_AddAliasToRef(void*, Object2*, void*);
int TESQuest_GetAliasIndex(void*, void*);
void* TESQuest_AddAliasedRefAt(void*, int, void*);
void* TESQuest_ClearAliasAtIndex(void*, int);
void* BGSBaseAlias_UpdateLinkedAliases(Object2*);
void* BSReadWriteLock_LockForRead(void*);
void* BSReadWriteLock_LockForWrite(void*);
void* BSReadWriteLock_UnlockRead(void*);
void* BSReadWriteLock_UnlockWrite(void*);

void TESQuest_ForceRefIntoAlias(TESQuest* apThis, void* auiAliasID, void* apRef)
{
    char tmp;
    int tmp2;
    int tmp3;
    Object5* value9;
    unsigned int result;
    Object2* value18;
    Object2* sub;
    Object3* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    void* result13;
    result = TESQuest_GetAliasIndex(apThis, auiAliasID);
    if (result != -1)
    {
        value18 = (Object2*)(((void**)apThis->m70)[(unsigned int)result]);
        if ((((void**)apThis->m70)[(unsigned int)result]) != 0 && apRef != 0)
        {
            sub = value18;
            result2 = (Object3*)sub->vf3();
            if ((void*)result2->m0 != BGSRefAlias_CollType)
            {
                result3 = BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(&tmp);
                result4 = BSReadWriteLock_LockForWrite(&apThis->md0);
                result5 = TESObjectREFR_GetHandle(apRef, &tmp2);
                void* value8;
                if ((*(unsigned int*)((uint8_t*)apThis->mb8 + ((unsigned __int64)result * 3) * 8 + 0x10)) > 0)
                {
                    Object4* sub2 = (Object4*)((uint8_t*)apThis->mb8 + ((unsigned __int64)result * 3) * 8);
                    if ((sub2->m0 & 0x80000000) != 0)
                    {
                        value9 = (Object5*)&sub2->m8;
                    }
                    else
                    {
                        value8 = sub2->m8;
                        value9 = (Object5*)value8;
                    }
                }
                else
                {
                    value9 = (Object5*)&BSUntypedPointerHandle_hNull;
                }
                if (value9->m0 != tmp2)
                {
                    result6 = TESQuest_ClearAliasAtIndex(apThis, result);
                    tmp3 = tmp2;
                    result7 = TESQuest_AddAliasedRefAt(apThis, result, &tmp3);
                    result8 = TESQuest_AddAliasToRef(apThis, sub, apRef);
                }
                if (&apThis->md0 != 0)
                {
                    result9 = BSReadWriteLock_UnlockWrite(&apThis->md0);
                }
                result10 = BSReadWriteLock_LockForRead(&apThis->md0);
                result11 = BGSBaseAlias_UpdateLinkedAliases(sub);
                if (&apThis->md0 != 0)
                {
                    result12 = BSReadWriteLock_UnlockRead(&apThis->md0);
                }
                result13 = BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(&tmp);
            }
        }
    }
}
}   // namespace f4m_1405db0b0

// @f4 0x1405db470
// TESQuest::RemoveRefFromCollectionAlias   tesquest.cpp:1698
namespace f4m_1405db480 {
struct GlobalLock_1405db480 {
    void* unk00;
};

struct BSReadWriteLock_1405db480 {
    uint64_t unk00;
};

struct ArrayItem_1405db480 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct MainObject_1405db480 {
    uint8_t unk00[0xb8];
    ArrayItem_1405db480* items;
    uint8_t unkC0[0x10];
    BSReadWriteLock_1405db480 lock;
    uint8_t unkD8[0x1d8];
    int32_t counter;
};

extern "C" void BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(GlobalLock_1405db480* lock);
extern "C" void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(GlobalLock_1405db480* lock);
extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock_1405db480* lock);
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock_1405db480* lock);
extern "C" int32_t TESQuest_GetAliasIndex_2(MainObject_1405db480* object, void* source);
extern "C" void TESQuest_ClearAliasFromRef(MainObject_1405db480* object, void* source, void* context);
extern "C" void* TESObjectREFR_GetHandle(void* context, void* output);
extern "C" bool RemoveFirstEqual_f(ArrayItem_1405db480* item, void* value);
extern "C" void BGSBaseAlias_UpdateLinkedAliases(void* source);

// src: PC_PDB_2019 0x1405db480
void TESQuest_RemoveRefFromCollectionAlias(MainObject_1405db480* object, void* source, void* context)
{
    GlobalLock_1405db480 globalLock;
    void* output;
    BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(&globalLock);

    BSReadWriteLock_1405db480* rwLock = &object->lock;
    BSReadWriteLock_LockForWrite(rwLock);

    uint32_t index = TESQuest_GetAliasIndex_2(object, source);
    if (index != -1)
    {
        TESQuest_ClearAliasFromRef(object, source, context);
        void* value = TESObjectREFR_GetHandle(context, &output);
        ArrayItem_1405db480* base = object->items;
        uint64_t scaled = (uint64_t)index * 3;
        bool changed = RemoveFirstEqual_f((ArrayItem_1405db480*)((uint8_t*)base + scaled * 8), value);
        object->counter -= changed;
    }

    BGSBaseAlias_UpdateLinkedAliases(source);

    if (rwLock)
        BSReadWriteLock_UnlockWrite(rwLock);

    BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(&globalLock);
}
}   // namespace f4m_1405db480

// @f4 0x1405db680
// TESQuest::FindRefInCollectionAlias   tesquest.cpp:1747
namespace f4m_1405db690 {
// Reader/writer lock.
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForWrite();
    void UnlockWrite();

    uint32_t writerThread; // +0x00
    uint32_t lockValue;    // +0x04
};

// Holds the lock taken for the duration of a lookup.
struct WriteLockScope {
    BSReadWriteLock* lock;
};

struct HandleSource;

// Writes the handle of source (or the invalid handle) to handle and returns handle.
uint32_t* TESObjectREFR_GetHandle(HandleSource* source, uint32_t* handle);

// Handle list with room for two handles inline (bit 31 of the first word selects the inline buffer).
struct HandleList {
    uint32_t capacity; // +0x00
    uint32_t unk04;    // +0x04
    union {
        uint32_t* heap;    // +0x08
        uint32_t local[2]; // +0x08
    };
    uint32_t size;  // +0x10
    uint32_t unk14; // +0x14
};

// Array of handle lists.
struct HandleListArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ListKey;

// Map from keys to handle lists, guarded by the lock at +0xD0.
struct HandleListMap {
    void* unk00;     // +0x00
    void* unk08;     // +0x08
    void* unk10;     // +0x10
    void* unk18;     // +0x18
    void* unk20;     // +0x20
    void* unk28;     // +0x28
    void* unk30;     // +0x30
    void* unk38;     // +0x38
    void* unk40;     // +0x40
    void* unk48;     // +0x48
    void* unk50;     // +0x50
    void* unk58;     // +0x58
    void* unk60;     // +0x60
    void* unk68;     // +0x68
    void* unk70;     // +0x70
    void* unk78;     // +0x78
    void* unk80;     // +0x80
    void* unk88;     // +0x88
    void* unk90;     // +0x90
    void* unk98;     // +0x98
    void* unkA0;     // +0xA0
    void* unkA8;     // +0xA8
    void* unkB0;     // +0xB0
    HandleListArray lists; // +0xB8
    BSReadWriteLock lock;  // +0xD0

    uint32_t TESQuest_GetAliasIndex_2(ListKey* key);
    uint32_t TESQuest_FindRefInCollectionAlias(ListKey* key, HandleSource* source);
};

// Returns the position of source's handle in the list stored for key, or 0xFFFFFFFF when either is missing.
uint32_t HandleListMap::TESQuest_FindRefInCollectionAlias(ListKey* key, HandleSource* source)
{
    WriteLockScope scope = { &lock };
    scope.lock->BSReadWriteLock_LockForWrite();
    uint32_t index = TESQuest_GetAliasIndex_2(key);
    uint32_t result = 0xFFFFFFFF;
    if (index != 0xFFFFFFFF) {
        HandleList* all = static_cast<HandleList*>(lists.data);
        uint32_t storage;
        const uint32_t* handle = TESObjectREFR_GetHandle(source, &storage);
        HandleList& list = all[index];
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < list.size && found == 0xFFFFFFFF; ++i) {
            const uint32_t* data = (list.capacity & 0x80000000) ? list.local : list.heap;
            if (data[i] == *handle) {
                found = i;
            }
        }
        result = found;
    }
    if (scope.lock) {
        scope.lock->UnlockWrite();
    }
    return result;
}
}   // namespace f4m_1405db690

// @f4 0x1405db760
// TESQuest::ClearLocAlias   tesquest.cpp:1838
namespace f4m_1405db770 {
// A lock that guards the owner's map.
struct B770Lock {
    char unk00[0x08];  // 00
};

void BSReadWriteLock_LockForWrite(B770Lock* lock) throw();   // locks for writing
void BSReadWriteLock_UnlockWrite(B770Lock* lock) throw();   // unlocks for writing

// Holds a write lock while in scope.
struct B770WriteLocker {
    B770Lock* lock;

    explicit B770WriteLocker(B770Lock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~B770WriteLocker()
    {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

// An entry of the owner's map (24 bytes): the id, the value and the chain link.
struct B770Entry {
    uint32_t id;          // 00
    char unk04[0x04];     // 04
    void* value;          // 08
    B770Entry* next;      // 10
};

// What is passed in: its id at +0x18.
struct B770Item {
    char unk00[0x18];     // 00
    uint32_t id;          // 18
};

// The owner: its map of ids (capacity, free count, sentinel, entries) and the map's lock.
struct B770Owner {
    char unk00[0x94];          // 00
    uint32_t capacity;         // 94
    uint32_t freeCount;        // 98
    char unk9C[0x04];          // 9C
    B770Entry* sentinel;       // A0
    char unkA8[0x08];          // A8
    B770Entry* entries;        // B0
    char unkB8[0x18];          // B8
    B770Lock lock;             // D0
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed) throw();   // hashes a key
void TESQuest_OnLocAliasRemoved(B770Owner* owner, void* value, B770Item* item) throw(); // handles the removed value

// src: reasoned name (removes an item's entry; the real name is not known yet).
// Under the map's write lock, removes the item's id from the map (keeping the chain intact) and hands the removed
// value (or NULL) and the item on.
void TESQuest_ClearLocAlias(B770Owner* owner, B770Item* item)
{
    if (!item) {
        return;
    }
    B770WriteLocker locker(&owner->lock);
    const uint32_t id = item->id;
    void* value = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, id, 0);
    B770Entry* entries = owner->entries;
    if (entries) {
        B770Entry* entry = &entries[hash & (owner->capacity - 1)];
        if (entry->next) {
            B770Entry* previous = NULL;
            do {
                if (entry->id == id) {
                    goto found;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != owner->sentinel);
            goto notFound;
        found:
            {
                B770Entry* next = entry->next;
                value = entry->value;
                if (next == owner->sentinel) {
                    if (previous) {
                        previous->next = owner->sentinel;
                    }
                    entry->next = NULL;
                } else {
                    entry->next = NULL;
                    memcpy_s(entry, sizeof(B770Entry), next, sizeof(B770Entry));
                    next->next = NULL;
                }
                ++owner->freeCount;
            }
        }
    }
notFound:
    TESQuest_OnLocAliasRemoved(owner, value, item);
}
}   // namespace f4m_1405db770

// @f4 0x1405dbb90
// TESQuest::CanLocBeAlias   tesquest.cpp:1903
namespace f4m_1405dbba0 {
// addr: 0x1405dbba0
// src: reasoned name

struct Cal_1405dbba0;
struct Loc_1405dbba0
{
    char pad[0x14];
    uint32_t formID;
};

extern Cal_1405dbba0* DAT_1458d0ac0;
extern "C" bool TESQuest_IsFormReserved(uint32_t id);
extern "C" uint32_t Calendar_GetHoursPassed(Cal_1405dbba0* cal);
extern "C" bool BGSLocation_CheckLocationCleared(Loc_1405dbba0* loc, uint32_t hours, bool force);

bool TESQuest_CanLocBeAlias(Loc_1405dbba0* apLoc, bool abAllowReserved, bool abAllowCleared)
{
    if (apLoc) {
        if ((!abAllowReserved && TESQuest_IsFormReserved(apLoc->formID)) || (!abAllowCleared && BGSLocation_CheckLocationCleared(apLoc, Calendar_GetHoursPassed(DAT_1458d0ac0), false)))
            return false;
    }
    return true;
}
}   // namespace f4m_1405dbba0

// @f4 0x1405dbc00
// TESQuest::CanRefBeAlias   tesquest.cpp:1923
namespace f4m_1405dbc10 {
// TESQuest::CanRefBeAlias. TESObjectREFR and Actor carry the virtual list and members the shared headers do not declare.
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
    struct Event;
}
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
// Base list as in the shared TESObjectREFR.h (shared/tesforms/world/tesobjectrefr.h); vtable from the exe vftable
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250): map name TESObjectREFR::Predestroy
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258): no map name
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260): map name TESObjectREFR::GetEditorLocation
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268): map name TESObjectREFR::GetEditorLocation
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270): no map name
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278): no map name
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280): map name TESObjectREFR::Update3DPosition
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288): map name TESObjectREFR::UpdateSoundCallBack
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290): no map name
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298): no map name
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0): no map name
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8): no map name
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0): no map name
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8): map name Reference1403f3ff0::GetExtraValue
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0): no map name
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8): no map name
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0): no map name
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8): no map name
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0): no map name
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8): no map name
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0): map name TESObjectREFR::UpdateInDialogue
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8): no map name
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300): no map name
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308): map name TESObjectREFR::StopCurrentDialogue
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310): map name TESObjectREFR::FadeCurrentDialogue
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318): no map name
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320): no map name
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328): map name TESObjectREFR::SetActorCause
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330): no map name
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338): no map name
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340): map name TESObjectREFR::GetActorHeightOrRefBound
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348): no map name
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350): no map name
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358): map name TESObjectREFR::SetStartingPosition
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360): map name TESObjectREFR::UpdateRefLight
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368): map name TESObjectREFR::RemoveItem
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370): no map name
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378): no map name
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380): no map name
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388): no map name
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390): no map name
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398): map name TESObjectREFR::SendContainerChangedEvent
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0): no map name
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8): map name TESObjectREFR::RemoveAllObjectsWorn
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0): map name TESObjectREFR::PostRemoveWornObject
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8): no map name
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0): no map name
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8): no map name
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0): map name TESObjectREFR::AddObjecttoContainer
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8): map name TESObjectREFR::GetLookingAtLocation
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0): map name TESObjectREFR::GetMagicCaster
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8): map name TESObjectREFR::GetMagicTarget
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0): no map name
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8): no map name
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400): no map name
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408): no map name
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410): no map name
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418): no map name
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420): map name TESObjectREFR::DetachHavok
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428): map name TESObjectREFR::InitHavok
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430): map name TESObjectREFR::Load3D
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438): map name TESObjectREFR::Release3DRelatedData
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440): map name TESObjectREFR::Set3D
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448): map name TESObjectREFR::ShouldBackgroundClone
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450): no map name
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458): map name TESObjectREFR::Get3D
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460): map name TESObjectREFR::Get3D
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468): no map name
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470): no map name
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478): no map name
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480): map name TESObjectREFR::GetTESModel
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488): no map name
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490): map name TESObjectREFR::GetPhysicsTransform
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498): map name TESObjectREFR::GetBoundMin
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0): map name TESObjectREFR::GetBoundMax
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8): no map name
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0): no map name
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8): map name TESObjectREFR::GetBehaviorRootData
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0): no map name
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8): map name TESObjectREFR::InitNonNPCAnimation
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0): map name TESObjectREFR::CheckAndFixSkinAndBoneOrder
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8): no map name
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0): no map name
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8): no map name
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0): no map name
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8): map name TESObjectREFR::UpdateAnimation
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500): no map name
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508): no map name
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510): no map name
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518): map name TESObjectREFR::GetCurrentBiped
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520): no map name
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528): map name TESObjectREFR::AttachWeapon
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530): no map name
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538): map name TESObjectREFR::CreateInventoryList
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540): no map name
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548): no map name
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550): map name TESObjectREFR::SetObjectReference
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558): no map name
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560): map name TESObjectREFR::GetLinearVelocity
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568): map name TESObjectREFR::ApplyMovementDelta
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570): no map name
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578): no map name
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580): map name TESObjectREFR::Disable
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588): map name TESObjectREFR::ResetInventory
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590): map name TESObjectREFR::GetCurrent3D
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598): no map name
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0): no map name
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8): no map name
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0): no map name
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8): no map name
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0): no map name
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8): no map name
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0): no map name
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8): no map name
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0): no map name
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8): map name TESObjectREFR::SaveGameTest
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0): no map name
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8): map name TESObjectREFR::SetParentCell
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600): map name TESObjectREFR::IsDead; src: reasoned parameter name
    bool GetRefRespawns() const;
    unsigned int GetFormID() const { return iFormID; }   // Q14: read through an accessor
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }   // src: reasoned (form flag bit 5, disasm 0x1405dbc10+0x29)
    bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }   // src: reasoned (form flag bit 11, disasm 0x1405dbc10+0x9c)
    bool IsDestroyed() const { return ((iFormFlags >> 23) & 1) != 0; }   // src: reasoned (form flag bit 23, disasm 0x1405dbc10+0xb5)
};
// Base list as in the shared Actor.h (game/ai/actor.h); no fields needed here
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool ShouldReset(unsigned int auiCurrent, bool abIgnoreProcess) const;   // src: reasoned parameter names
};
class Calendar {
public:
    unsigned int GetHoursPassed() const;
};
extern Calendar* DAT_1458d0ac0;
class TESQuest {
public:
    static bool IsFormReserved(unsigned int auiFormID);   // src: reasoned parameter name
    static bool CanRefBeAlias(TESObjectREFR* apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed);
};
// src: PC_PDB_2019 0x1405dbc10
bool TESQuest::CanRefBeAlias(TESObjectREFR* apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed)
{
    bool bResult = true;
    if (!apRef || apRef->IsDeleted()) {
        bResult = false;
    } else if (!abAllowReserved && IsFormReserved(apRef->GetFormID())) {
        bResult = false;
    } else {
        if (!abAllowDead) {
            Actor* pActor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;   // src: reasoned (form type 0x41, actor)
            if (pActor && pActor->IsDead(false)) {
                if (!pActor->GetRefRespawns() || !pActor->ShouldReset(DAT_1458d0ac0->GetHoursPassed(), false))
                    bResult = false;
            }
        }
        if (bResult && !abAllowDisabled)
            bResult = !apRef->IsDisabled();
        if (bResult && !abAllowDestroyed)
            bResult = !apRef->IsDestroyed();
    }
    return bResult;
}
}   // namespace f4m_1405dbc10

// @f4 0x1405dbce0
// TESQuest::CanRefBeAlias   tesquest.cpp:1966
namespace f4m_1405dbcf0 {
extern uint32_t BGSLocation_IsRefDisabled(uint64_t);
extern uint32_t BGSLocation_IsRefDead(uint64_t);
extern uint32_t BGSLocation_IsRefDestroyed(uint64_t);
extern uint32_t TESQuest_IsFormReserved(uint64_t);

bool TESQuest_CanRefBeAlias(int64_t argument1,char argument2,char argument3,char argument4,char argument5)
{
  char value1;
  bool value2;

  value2 = true;
  if ((argument4 == '\0') && (value1 = TESQuest_IsFormReserved((uint64_t)(*(uint32_t *)(argument1 + 8))), value1 != '\0')) {
    return false;
  }
  if (argument2 == '\0') {
    value1 = BGSLocation_IsRefDead((uint64_t)(*(uint32_t *)(argument1 + 8)));
    value2 = value1 == '\0';
  }
  if (value2) {
    if (argument3 == '\0') {
      value1 = BGSLocation_IsRefDisabled((uint64_t)(*(uint32_t *)(argument1 + 8)));
      value2 = value1 == '\0';
    }
    if (value2 && (argument5 == '\0')) {
      value1 = BGSLocation_IsRefDestroyed((uint64_t)(*(uint32_t *)(argument1 + 8)));
      return value1 == '\0';
    }
  }
  return value2;
}
}   // namespace f4m_1405dbcf0

// @f4 0x1405dbd80
// TESQuest::IsFormReserved   tesquest.cpp:1995
namespace f4m_1405dbd90 {
struct Entry_1405dbd90
{
    uint32_t key;                     // 0x00
    uint32_t value;                   // 0x04
    Entry_1405dbd90* next;            // 0x08: null when the slot is empty
};

struct Settings_1405dbd90
{
    char pad[0xd0];
    uint8_t enabled;                  // 0xd0
};

struct Key_1405dbd90
{
    uint32_t hash;
};

extern Settings_1405dbd90* DAT_1458d0778;
extern __declspec(thread) bool TESDataHandler_bHotLoading;
extern Entry_1405dbd90* DAT_143715a48;
extern uint32_t DAT_143715a2c;
extern Entry_1405dbd90* DAT_143715a38;

Key_1405dbd90* BSCRC32_GenerateCRC(Key_1405dbd90* out, uint32_t id, int flag) throw();

bool TESQuest_IsFormReserved(uint32_t id)
{
    bool result = false;
    if (DAT_1458d0778->enabled != 0 && !TESDataHandler_bHotLoading && id != 0x14)
    {
        Key_1405dbd90 key;
        BSCRC32_GenerateCRC(&key, id, 0);
        uint32_t hash = key.hash;
        Entry_1405dbd90* found = 0;
        Entry_1405dbd90* entries = DAT_143715a48;
        if (entries)
        {
            Entry_1405dbd90* entry = &entries[hash & (DAT_143715a2c - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != DAT_143715a38);
            }
        }
        bool ok = found != 0;
        uint32_t value = 0;
        if (ok)
            value = found->value;
        if (ok && value != 0)
            result = true;
    }
    return result;
}
}   // namespace f4m_1405dbd90

// @f4 0x1405dbe70
// TESQuest::ReleaseAllReservedForms   tesquest.cpp:2014
namespace f4m_1405dbe80 {
// src: PC_PDB_2019 0x1405dbe80

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const unsigned int& arKey, const unsigned int& arValue);
};

typedef BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >, 8> ReservedTraits;

struct ReservedFormMap
{
    typedef ReservedTraits::Entry Entry;

    __forceinline void Clear()
    {
        if (pEntries) {
            Entry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount--) {
                if (pEntry->pNext) {
                    BSTScatterTableKernel<ReservedTraits>::NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }

        }
        else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // +0x04
    unsigned int uiFree;       // +0x08
    unsigned int uiLastFree;   // +0x0c
    Entry* pSentinel;          // +0x10
    void* pAllocPad;           // +0x18
    Entry* pEntries;           // +0x20
};

extern "C" ReservedFormMap DAT_143715a28;

class TESQuest
{
public:
    static void ReleaseAllReservedForms();
};

void TESQuest::ReleaseAllReservedForms()
{
    DAT_143715a28.Clear();
}
}   // namespace f4m_1405dbe80

// @f4 0x1405dce60
// TESQuest::GetAliasCollectionRef   tesquest.cpp:7095
namespace f4m_1405dce70 {
// A handle to a reference.
struct ReferenceHandle {
    uint32_t value;
};

// The handle that refers to nothing.
extern ReferenceHandle BSUntypedPointerHandle_hNull;

// A list of handles that holds two of them in place.
struct HandleList {
    const ReferenceHandle* GetData() const throw() { return local ? items : heap; }
    const ReferenceHandle& Get(uint32_t index) const throw()
    {
        return size > index ? GetData()[index] : BSUntypedPointerHandle_hNull;
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        ReferenceHandle* heap;
        ReferenceHandle items[2];
    };
    uint32_t size;
};

struct HandleTable;
uint32_t TESQuest_GetAliasIndex(HandleTable* table, uint32_t key) throw();

struct HandleTable {
    ReferenceHandle TESQuest_GetAliasCollectionRef(uint32_t key, uint32_t index) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    HandleList* lists;
};

// The handle at the given position of the key's list; the null handle when the key or the position is not there.
ReferenceHandle HandleTable::TESQuest_GetAliasCollectionRef(uint32_t key, uint32_t index) throw()
{
    uint32_t slot = TESQuest_GetAliasIndex(this, key);
    ReferenceHandle result = BSUntypedPointerHandle_hNull;
    if (slot != 0xFFFFFFFF) {
        result = lists[slot].Get(index);
    }
    return result;
}
}   // namespace f4m_1405dce70

// @f4 0x1405dcef0
// TESQuest::SwapAliasedRefs   tesquest.cpp:7116
namespace f4m_1405dcf00 {
// A 32-bit handle with its own copy constructor, so it travels through memory when passed by value.
struct ObjectHandle {
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}

    uint32_t value;
};

struct Registry {
    void TESQuest_SwapAliasedRefs(void* key, const ObjectHandle& first, const ObjectHandle& second);
    int32_t TESQuest_GetAliasIndex_2(void* key);
    void TESQuest_SwapAliasedRefsAt(int32_t index, ObjectHandle first, ObjectHandle second);
};

// Looks the key up and, when it is there, passes copies of the two handles on for the entry at its index.
void Registry::TESQuest_SwapAliasedRefs(void* key, const ObjectHandle& first, const ObjectHandle& second)
{
    int32_t index = TESQuest_GetAliasIndex_2(key);
    if (index != -1) {
        TESQuest_SwapAliasedRefsAt(index, first, second);
    }
}
}   // namespace f4m_1405dcf00

// @f4 0x1405dcfc0
// TESQuest::IsAliasedRef   tesquest.cpp:4266
namespace f4m_1405dcfd0 {
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
uint32_t TESQuest_GetAliasIndex(const void*, uint32_t);
}

struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lock;
};

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct SmallFormArray {
    uint32_t capacity;
    uint32_t pad04;
    union {
        uint32_t* heapData;
        uint32_t inlineData[2];
    };
    uint32_t size;
    uint32_t pad14;

    uint32_t* data() { return (capacity & 0x80000000u) ? inlineData : heapData; }
};

struct TESQuest {
    uint64_t m00[23];
    SmallFormArray* aliasesB8;
    uint64_t mC0[2];
    BSReadWriteLock lockD0;
};

// src: PC_PDB_2019 0x1405dcfd0
bool fn_1405dcfd0(const TESQuest* self, uint32_t aliasID, const uint32_t* pFormID) {
    BSAutoReadLock guard((BSReadWriteLock*)&self->lockD0);
    uint32_t idx = TESQuest_GetAliasIndex(self, aliasID);
    if (idx != 0xFFFFFFFFu) {
        SmallFormArray& arr = self->aliasesB8[idx];
        int32_t found = -1;
        uint32_t sz = arr.size;
        for (uint32_t i = 0; i < sz && found == -1; ++i) {
            const uint32_t* p = (arr.capacity & 0x80000000u) ? arr.inlineData : arr.heapData;
            if (p[i] == *pFormID) {
                found = (int32_t)i;
            }
        }
        if (found != -1) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1405dcfd0

// @f4 0x1405dd090
// TESQuest::GetAliasedLoc   tesquest.cpp:4276
namespace f4m_1405dd0a0 {
struct BSReadWriteLock_1405dd0a0
{
    void BSReadWriteLock_LockForRead() throw();   // LockForRead
    void BSReadWriteLock_UnlockRead() throw();   // UnlockRead
};

void BSCRC32_GenerateCRC(uint32_t& result, uint32_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

struct BSReadLocker_1405dd0a0
{
    explicit BSReadLocker_1405dd0a0(BSReadWriteLock_1405dd0a0* l) throw() : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSReadLocker_1405dd0a0() throw() { if (lock) lock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock_1405dd0a0* lock;
};

class BGSLocation_1405dd0a0;

struct LocPair_1405dd0a0 { uint32_t key; BGSLocation_1405dd0a0* value; };
struct LocEntry_1405dd0a0 : LocPair_1405dd0a0 { LocEntry_1405dd0a0* next; };
struct LocMap_1405dd0a0
{
    char pad[0xc];
    uint32_t capacity;
    char pad98[8];
    LocEntry_1405dd0a0* sentinel;
    char pada8[8];
    LocEntry_1405dd0a0* entries;
    __forceinline LocEntry_1405dd0a0* FindEntry(uint32_t key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        if (!entries) return 0;
        LocEntry_1405dd0a0* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) return 0;
        do
        {
            if (entry->key == key) return entry;
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }
    __forceinline LocPair_1405dd0a0* Find(uint32_t key) const
    {
        LocEntry_1405dd0a0* e = FindEntry(key);
        return e ? static_cast<LocPair_1405dd0a0*>(e) : 0;
    }
};


class TESQuest_1405dd0a0
{
public:
    char pad0[0x88];
    LocMap_1405dd0a0 map;
    char padb8[0xd0 - 0xb8];
    BSReadWriteLock_1405dd0a0 AliasAccessLock;

    BGSLocation_1405dd0a0* TESQuest_GetAliasedLoc(unsigned int aiAliasID) const;   // GetAliasedLoc
};

// addr: 0x1405dd0a0
// src: reasoned from PC_PDB_2019 0x1405dd0a0 (TESQuest::GetAliasedLoc)
BGSLocation_1405dd0a0* TESQuest_1405dd0a0::TESQuest_GetAliasedLoc(unsigned int aiAliasID) const
{
    BSReadLocker_1405dd0a0 guard(const_cast<BSReadWriteLock_1405dd0a0*>(&AliasAccessLock));
    BGSLocation_1405dd0a0* result = 0;
    LocPair_1405dd0a0* found = map.Find(aiAliasID);
    if (found)
        result = found->value;
    return result;
}
}   // namespace f4m_1405dd0a0

// @f4 0x1405dd150
// TESQuest::GetFormIDAliasID   tesquest.cpp:4290
namespace f4m_1405dd160 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void TESQuest_ForEachAliasedRef(void* self, void* args);

struct Cls_1405dd160 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" uint32_t TESQuest_GetFormIDAliasID(Cls_1405dd160* self, uint32_t id)
{
    uint32_t result = 0xFFFFFFFFU;
    void* obj = TESForm_GetFormByNumericID(id);
    if (obj != nullptr) {
        uint8_t b = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x1a);
        b -= 0x40;
        if (b <= 1) {
            uint64_t local58;
            TESObjectREFR_GetHandle(obj, &local58);
            void* args[2];
            args[0] = &result;
            args[1] = &local58;
            TESQuest_ForEachAliasedRef(self, args);
        }
    }
    return result;
}
}   // namespace f4m_1405dd160

// @f4 0x1405dd1c0
// TESQuest::GetAliasTestCharacter   tesquest.cpp:2193
namespace f4m_1405dd1d0 {
class TESObjectREFR;

extern __declspec(thread) int32_t etMemContextS;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern TESObjectREFR* TESQuest_pAliasTestCharacter;
extern uint32_t TESQuest_hAliasTestCharacter;

void MemoryManager_UpdateInitState(void* manager, uint32_t* initFence);
void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
TESObjectREFR* Actor_ctor(void* memory, bool flag);
void TESForm_SetTemporary(TESObjectREFR* form);
uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* ref, uint32_t* outHandle);

struct MemoryContextScope
{
    int32_t previous;

    void Enter(int32_t contextId)
    {
        previous = etMemContextS;
        etMemContextS = contextId;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

inline void* AllocateAlignedMemory(uint64_t size, uint32_t alignment)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, alignment, true);
}

class TESQuest
{
public:
    static TESObjectREFR* GetAliasTestCharacter();
};

// src: PC_PDB_2019 0x1405dd1d0
TESObjectREFR* TESQuest::GetAliasTestCharacter()
{
    MemoryContextScope context;
    context.Enter(0x57);

    if (!TESQuest_pAliasTestCharacter)
    {
        void* memory = AllocateAlignedMemory(0x490, 0x10);
        TESObjectREFR* actor = memory ? Actor_ctor(memory, false) : 0;
        TESQuest_pAliasTestCharacter = actor;
        TESForm_SetTemporary(actor);

        uint32_t handleStorage;
        TESQuest_hAliasTestCharacter = *TESObjectREFR_GetHandle(TESQuest_pAliasTestCharacter, &handleStorage);
    }

    TESObjectREFR* result = TESQuest_pAliasTestCharacter;
    context.Leave();
    return result;
}
}   // namespace f4m_1405dd1d0

// @f4 0x1405dd3a0
// TESQuest::GetAliasTestCharacterHandle   tesquest.cpp:2226
namespace f4m_1405dd3b0 {
extern "C" uint32_t TESQuest_hAliasTestCharacter;
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void TESQuest_GetAliasTestCharacter();

extern "C" uint32_t* TESQuest_GetAliasTestCharacterHandle(uint32_t* self)
{
    uint32_t value = TESQuest_hAliasTestCharacter;
    if (value == BSUntypedPointerHandle_hNull) {
        TESQuest_GetAliasTestCharacter();
        value = TESQuest_hAliasTestCharacter;
    }
    *self = value;
    return self;
}
}   // namespace f4m_1405dd3b0

// @f4 0x1405dd3e0
// TESQuest::DestroyAliasTestCharacter   tesquest.cpp:2239
namespace f4m_1405dd3f0 {
struct ObjectHandle
{
    uint32_t value;
};

struct ReferenceCountedHandle
{
    virtual void Destroy();
    virtual void DeleteThis();

    long references;
};

struct ObjectReference
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t fileIndex;
    uint8_t formType;
    ReferenceCountedHandle handle;
};

struct ReferenceTracker;

extern ReferenceTracker* TESQuest_pAliasTestCharacter;
extern ObjectHandle TESQuest_hAliasTestCharacter;
extern ObjectHandle BSUntypedPointerHandle_hNull;
extern ObjectReference* TESQuest_pLocationsTestCharacter;

void BSPointerHandleManagerInterface_Destroy(ObjectHandle* handle);
ObjectHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ObjectHandle* result);
void BSPointerHandleManagerInterface_Destroy_2(ObjectHandle* handle);

void TESQuest_DestroyAliasTestCharacter()
{
    if (TESQuest_pAliasTestCharacter)
    {
        TESQuest_pAliasTestCharacter = 0;
        BSPointerHandleManagerInterface_Destroy(&TESQuest_hAliasTestCharacter);
        TESQuest_hAliasTestCharacter = BSUntypedPointerHandle_hNull;
    }

    if (TESQuest_pLocationsTestCharacter)
    {
        {
            ObjectHandle handle;
            BSPointerHandleManagerInterface_Destroy_2(TESObjectREFR_GetHandle(TESQuest_pLocationsTestCharacter, &handle));
        }
        ObjectReference* reference = TESQuest_pLocationsTestCharacter;
        if (reference)
        {
            ReferenceCountedHandle* counted = &reference->handle;
            TESQuest_pLocationsTestCharacter = 0;
            if (!(_InterlockedDecrement(&counted->references) & 0x3ff))
                return counted->DeleteThis();
        }
    }
}
}   // namespace f4m_1405dd3f0

// @f4 0x1405dd480
// TESQuest::ClearConditionalAliasStateData   tesquest.cpp:2746
namespace f4m_1405dd490 {
// A growable array: its data, capacity and size.
struct ResetPairArray {
    void* data;         // 00
    uint64_t capacity;  // 08
    uint32_t size;      // 10
};

// One of the two global states reset here (packed: the 16-bit field at +0xD1 is unaligned).
#pragma pack(push, 1)
struct ResetPairState {
    char base[0x70];        // 00 (reset by ConditionCheckParams_Clear)
    void* unk70;            // 70
    void* unk78;            // 78
    void* unk80;            // 80
    void* unk88;            // 88
    bool unk90;             // 90
    char unk91[0x07];       // 91
    ResetPairArray first;   // 98
    ResetPairArray second;  // B0
    void* unkC8;            // C8
    bool unkD0;             // D0
    uint16_t unkD1;         // D1
    bool unkD3;             // D3
};
#pragma pack(pop)

extern ResetPairState DAT_143715ae8;  // the first state
extern ResetPairState DAT_143715bc8;  // the second state

void ConditionCheckParams_Clear(ResetPairState* state);   // resets the base part
void BSTArrayHeapAllocator_Deallocate(ResetPairArray* array);   // frees an array's storage

// Clears a state: its base, its fields, and both arrays (freed when they hold storage).
__forceinline void ResetPairClear(ResetPairState* state)
{
    ConditionCheckParams_Clear(state);
    state->unk78 = NULL;
    state->unk70 = NULL;
    state->unk88 = NULL;
    state->unk80 = NULL;
    state->unk90 = false;
    state->unkD1 = 0;
    state->unkD0 = false;
    state->unkD3 = false;
    if (state->first.data) {
        BSTArrayHeapAllocator_Deallocate(&state->first);
        state->first.size = 0;
    }
    if (state->second.data) {
        BSTArrayHeapAllocator_Deallocate(&state->second);
        state->second.size = 0;
    }
    state->unkC8 = NULL;
}

// src: reasoned name (resets two global states; the real name is not known yet).
void TESQuest_ClearConditionalAliasStateData()
{
    ResetPairClear(&DAT_143715ae8);
    ResetPairClear(&DAT_143715bc8);
}
}   // namespace f4m_1405dd490

// @f4 0x1405dd590
// TESQuest::GetInstanceData   tesquest.cpp:7717
namespace f4m_1405dd5a0 {
struct FUN_1405dd5a0_Struct {
    uint64_t unk00[7];
    void** unk38;
    uint64_t unk40;
    uint32_t unk48;
};

extern "C" void* TESQuest_GetInstanceData(FUN_1405dd5a0_Struct* self, uint32_t id)
{
    void* result = nullptr;
    uint32_t count = self->unk48;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (result != nullptr)
                break;
            void* entry = *(void**)((uint8_t*)self->unk38 + offset);
            if (entry != nullptr && *(uint32_t*)entry == id)
                result = entry;
            ++i;
            offset += 8;
        } while (i < count);
    }
    return result;
}
}   // namespace f4m_1405dd5a0

// @f4 0x1405dd5e0
// TESQuest::GetInstanceData   tesquest.cpp:7732
namespace f4m_1405dd5f0 {
struct IdentifiedEntry
{
    uint32_t id;
};

struct EntryTable
{
    void* vtable;
    void* unknown08;
    void* unknown10;
    void* unknown18;
    void* unknown20;
    void* unknown28;
    void* unknown30;
    IdentifiedEntry** entries;
    uint32_t unknown40;
    uint32_t unknown44;
    uint32_t count;
};

// Returns the first entry in the table whose id equals the given one, or null.
IdentifiedEntry* TESQuest_GetInstanceData_2(EntryTable* table, uint32_t id)
{
    IdentifiedEntry* found = 0;
    for (uint32_t index = 0; index < table->count; ++index)
    {
        if (found)
        {
            break;
        }
        IdentifiedEntry* entry = table->entries[index];
        if (entry && entry->id == id)
        {
            found = entry;
        }
    }
    return found;
}
}   // namespace f4m_1405dd5f0

// @f4 0x1405dd630
// TESQuest::HasJournalEntry   tesquest.cpp:7747
namespace f4m_1405dd640 {
// addr: 0x1405dd640
// src: reasoned name, quest journal entry check

struct ObjectArray;
bool ObjectArray_AnyFlagged(ObjectArray* a);

struct Q1405dd640;
struct Iter1405dd640
{
    ObjectArray** p;
    Iter1405dd640(ObjectArray** q) : p(q) {}
    Iter1405dd640(Q1405dd640* q);
    ~Iter1405dd640() {}
    bool operator!=(const Iter1405dd640& o) const { return p != o.p; }
};

struct Q1405dd640
{
    char pad[0x100];
    ObjectArray** data;   // +0x100
    char pad2[8];
    uint32_t count;       // +0x110
};

inline Iter1405dd640::Iter1405dd640(Q1405dd640* q) : p(q->count == 0 ? 0 : q->data + q->count) {}

bool TESQuest_HasJournalEntry(Q1405dd640* self)
{
    bool found = false;
    for (Iter1405dd640 it(self->count == 0 ? 0 : self->data);
         it != Iter1405dd640(self) && !found;
         ++it.p)
    {
        ObjectArray* o = *it.p;
        if (o && ObjectArray_AnyFlagged(o))
            found = true;
        else
            found = false;
    }
    return found;
}
}   // namespace f4m_1405dd640

// @f4 0x1405dd6e0
// TESQuest::SetCurrentJournalText   tesquest.cpp:7760
namespace f4m_1405dd6f0 {
struct Record_1405753c0
{
    uint32_t id;
};

void SetRecordValueAndFlags(Record_1405753c0* record, uint16_t value, uint8_t flags);

struct Owner_1405dd6f0
{
    char pad00[0x38];
    Record_1405753c0** records;     // 0x38
    char pad40[8];
    uint32_t count;                 // 0x48
    char pad4c[4];
    uint32_t key;                   // 0x50

    void TESQuest_SetCurrentJournalText(uint16_t value, uint8_t flags);
};

void Owner_1405dd6f0::TESQuest_SetCurrentJournalText(uint16_t value, uint8_t flags)
{
    uint32_t id = key;
    Record_1405753c0* found = 0;
    for (uint32_t i = 0; i < count && !found; ++i)
    {
        Record_1405753c0* record = records[i];
        if (record && record->id == id)
            found = record;
    }
    if (found)
        SetRecordValueAndFlags(found, value, flags);
}
}   // namespace f4m_1405dd6f0

// @f4 0x1405dd760
// TESQuest::GetCurrentJournalText   tesquest.cpp:7769
namespace f4m_1405dd770 {
// addr: 0x1405dd770
// src: reasoned journal text lookup (PC_PDB_2019 0x1405dd770)
extern "C" void BGSQuestInstanceText_GetJournalText(const void* text, const void* quest, void* out);
struct Quest_1405dd770 { char pad[0x38]; void** perks; char padx[8]; int perkCount; int pad3; int field50; };
void TESQuest_GetCurrentJournalText(const Quest_1405dd770* self, void* out) {
    int key = self->field50;
    void* found = 0;
    for (unsigned i = 0; i < (unsigned)self->perkCount; ++i) {
        if (found) break;
        int* p = (int*)self->perks[i];
        if (p && *p == key) found = p;
    }
    if (found) BGSQuestInstanceText_GetJournalText(found, self, out);
}
}   // namespace f4m_1405dd770

// @f4 0x1405dd7d0
// TESQuest::GetJournalTextForInstance   tesquest.cpp:7777
namespace f4m_1405dd7e0 {
extern uint64_t BGSQuestInstanceText_GetJournalText(uint64_t, uint64_t, uint64_t);

void TESQuest_GetJournalTextForInstance(int64_t argument1,uint64_t argument2,int argument3)
{
  int *value1;
  int *value2;
  uint32_t value3;
  int64_t value4;

  value2 = (int *)0x0;
  value3 = 0;
  if (*(uint32_t *)(argument1 + 0x48) != 0) {
    value4 = 0;
    do {
      if (value2 != (int *)0x0) goto finish;
      value1 = *(int **)(value4 + *(int64_t *)(argument1 + 0x38));
      if ((value1 != (int *)0x0) && (*value1 == argument3)) {
        value2 = value1;
      }
      value3 = value3 + 1;
      value4 = value4 + 8;
    } while (value3 < *(uint32_t *)(argument1 + 0x48));
    if (value2 != (int *)0x0) {
finish:
      BGSQuestInstanceText_GetJournalText((uint64_t)(value2), (uint64_t)(argument1), (uint64_t)(argument2));
    }
  }
  return;
}
}   // namespace f4m_1405dd7e0

// @f4 0x1405dd840
// TESQuest::GetJournalTextForStageItem   tesquest.cpp:7788
namespace f4m_1405dd850 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// A text buffer: its characters, length and capacity.
struct DD850Text {
    char* data;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0A

    // Empties the text, keeping a one-character buffer when one can be had, and frees the old buffer if it moved.
    __forceinline void Clear()
    {
        char* old = data;
        size_t wanted = 1;
        if (wanted > capacity) {
            const size_t got = DynamicMemoryManagementPol_Allocate(this, wanted, this);
            capacity = static_cast<uint16_t>(got <= 0xFFFF ? got : 0xFFFF);
            if (capacity < wanted) {
                wanted = capacity;
            }
        }
        if (data) {
            if (wanted) {
                data[0] = '\0';
                length = 0;
            } else {
                data = NULL;
                *reinterpret_cast<uint32_t*>(&length) = 0;
            }
            if (old != data && old) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
    }

    static size_t DynamicMemoryManagementPol_Allocate(DD850Text* text, size_t capacity, DD850Text* source);  // grows the buffer
};

struct DD850Entry {
    char unk00[0x16];   // 00
    bool hasText;       // 16
};

class DD850Owner;

void* TESQuest_GetStage(DD850Owner* owner, uint16_t index);               // the owner's item at an index
DD850Entry* TESQuestStage_GetStageItem(void* item, uint8_t index);                 // the item's entry
const char* TESQuestStageItem_GetLogEntry(DD850Entry* entry, DD850Owner* owner);      // the entry's text
void BSStringT_Set(DD850Text* text, const char* source, uint32_t length);  // sets the text

// src: reasoned name (reads an entry's text; the real name is not known yet).
// Empties the text, then copies in the text of the owner's item entry when it has one.
void TESQuest_GetJournalTextForStageItem(DD850Owner* owner, DD850Text* text, uint16_t itemIndex, uint8_t entryIndex)
{
    text->Clear();
    void* item = TESQuest_GetStage(owner, itemIndex);
    if (item) {
        DD850Entry* entry = TESQuestStage_GetStageItem(item, entryIndex);
        if (entry && entry->hasText) {
            BSStringT_Set(text, TESQuestStageItem_GetLogEntry(entry, owner), 0);
        }
    }
}
}   // namespace f4m_1405dd850

// @f4 0x1405dd960
// TESQuest::GetAllMatchingInfosFunctor::operator()   tesquest.cpp:7499
namespace f4m_1405dd970 {
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long count;
};

struct ObjectReference
{
    uint8_t formState[0x20];
    HandleRefCount handle;
    uint16_t formFlags;
    uint16_t type;
    uint8_t referenceState[0x14];
    const void* owner;
};

struct ReferencePointer
{
    ObjectReference* object;

    void Release()
    {
        if (object)
        {
            HandleRefCount& handle = object->handle;
            if (!(_InterlockedDecrement(&handle.count) & 0x3ff))
                handle.DeleteThis();
        }
    }
};

struct RequestData;
struct MatchContext
{
    RequestData* request;
    uint32_t targetHandle;
    uint32_t sourceHandle;
    uint8_t mode;
    void* options;
    uint64_t operation;
    bool processed;
    uint32_t requestFlags;
    uint32_t type;
    uint32_t flags;
    void* extraContext;
    const void* owner;
    bool result;

    uint32_t TESQuest_GetAllMatchingInfosFunctor_op_call(ObjectReference* object);
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, ObjectReference*& reference);
bool TESTopic_GetAllMatchingInfos(ObjectReference* object, RequestData* request, bool* processed,
                  ObjectReference* target, ObjectReference* source, uint8_t mode, void* options);

uint32_t MatchContext::TESQuest_GetAllMatchingInfosFunctor_op_call(ObjectReference* object)
{
    if (object && object->type == type && owner == object->owner)
    {
        ReferencePointer source = {nullptr};
        BSPointerHandleManagerInterface_GetSmartPointer(sourceHandle, source.object);
        ReferencePointer target = {nullptr};
        BSPointerHandleManagerInterface_GetSmartPointer(targetHandle, target.object);

        ReferencePointer sourceCopy = source;
        ReferencePointer targetCopy = target;
        result = TESTopic_GetAllMatchingInfos(object, request, &processed, targetCopy.object, sourceCopy.object, mode, options);
        if (targetCopy.object)
        {
            targetCopy.Release();
            sourceCopy = source;
        }
        sourceCopy.Release();
    }
    return !result;
}
}   // namespace f4m_1405dd970

// @f4 0x1405dda70
// TESQuest::GetAllMatchingInfos   tesquest.cpp:7135
namespace f4m_1405dda80 {
class BGSKeyword;
class BGSDialogueBranch;
class TESTopic;
class TESTopicInfo;
template <class T, class Allocator>
class BSTArray;

enum DIALOGUE_TYPE {
    kDialogueKeywordOverride = 7,
    kDialogueNone = 8
};

enum DIALOGUE_SUBTYPE {
    kDialogueSubtypeFirstKeyword = 0x58,
    kDialogueSubtypeSecondKeyword = 0x68,
    kDialogueSubtypeNone = 0x7D
};

extern unsigned int BSUntypedPointerHandle_hNull;
extern BGSKeyword* DAT_1459db010;
extern BGSKeyword* DAT_1459db048;

template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_hNull) {}

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class TESQuest {
public:
    class GetAllMatchingInfosFunctor {
    public:
        GetAllMatchingInfosFunctor()
            : topic(nullptr), selectedTopic(nullptr), matchedTopic(false), type(kDialogueNone),
              subtype(kDialogueSubtypeNone), keyword(nullptr), found(false) {}

        BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* infos;
        BSPointerHandle<TESObjectREFR> speaker;
        BSPointerHandle<TESObjectREFR> listener;
        bool checkConditions;
        TESTopic* topic;
        TESTopic* selectedTopic;
        bool matchedTopic;
        DIALOGUE_TYPE type;
        DIALOGUE_SUBTYPE subtype;
        BGSDialogueBranch* branch;
        BGSKeyword* keyword;
        bool found;
    };

    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& arFunctor);
    bool GetAllMatchingInfos(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker,
                             TESObjectREFR* apListener, BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apInfos,
                             bool abCheckConditions, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x1405dda80
bool TESQuest::GetAllMatchingInfos(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker,
                                  TESObjectREFR* apListener, BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apInfos,
                                  bool abCheckConditions, TESTopic* apTopic, BGSDialogueBranch* apBranch,
                                  BGSKeyword* apKeyword) {
    GetAllMatchingInfosFunctor filter;
    filter.infos = apInfos;
    filter.branch = apBranch;
    filter.checkConditions = abCheckConditions;
    filter.speaker = apSpeaker->GetHandle();
    filter.listener = apListener->GetHandle();
    filter.topic = apTopic;
    const BGSKeyword* firstKeyword = DAT_1459db010;
    const BGSKeyword* secondKeyword = DAT_1459db048;
    if (firstKeyword && apKeyword == firstKeyword) {
        filter.subtype = kDialogueSubtypeFirstKeyword;
        filter.type = kDialogueKeywordOverride;
        filter.keyword = nullptr;
    } else if (secondKeyword && apKeyword == secondKeyword) {
        filter.subtype = kDialogueSubtypeSecondKeyword;
        filter.type = kDialogueKeywordOverride;
        filter.keyword = nullptr;
    } else {
        filter.subtype = aeSubtype;
        filter.type = aeType;
        filter.keyword = apKeyword;
    }
    return GetAllMatchingInfos(filter);
}
}   // namespace f4m_1405dda80

// @f4 0x1405ddb90
// TESQuest::GetAllMatchingInfos   tesquest.cpp:7171
namespace f4m_1405ddba0 {
// src: PC_PDB_2019 0x1405ddba0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

enum DIALOGUE_TYPE { };
enum DIALOGUE_SUBTYPE { };

class TESTopic
{
public:
    char pad00[0x32];
    unsigned short usSubtype;   // +0x32
    char pad34[0x3];
    unsigned char ucPriority;   // +0x37
};

class TESTopicInfo;
class BGSDialogueBranch;
class BGSKeyword;

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* pCurrent;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor);
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {};

class TESQuest;

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;
typedef BSTScatterTableEntry<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage> BranchTopicEntry;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESQuest;

protected:
    template <class F>
    void ForEachImpl(const F& arFunctor) const;

public:
    BranchTopicEntry* Find(BGSDialogueBranch* const& arKey, unsigned int auiHash) const
    {
        BranchTopicEntry* pResult = 0;
        if (pEntries) {
            BranchTopicEntry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(BGSDialogueBranch* const& arKey, TopicArray*& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        BranchTopicEntry* pEntry = Find(arKey, uiHash);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    char pad00[0x4];
    unsigned int uiCapacity;        // +0x04
    char pad08[0x8];
    BranchTopicEntry* pSentinel;    // +0x10
    char pad18[0x8];
    BranchTopicEntry* pEntries;     // +0x20
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BranchTopicEntry>, 8> >
    BranchTopicTable;

struct BranchTopicMap
{
    void* pPad00;
    BranchTopicTable kTable;   // +0x08
};

class TESQuest
{
public:
    class GetAllMatchingInfosFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic);

        char pad00[0x2c];
        DIALOGUE_TYPE eType;            // +0x2c
        DIALOGUE_SUBTYPE eSubtype;      // +0x30
        BGSDialogueBranch* pBranch;     // +0x38
        char pad40[0x8];
        bool bDone;                     // +0x48
    };

    template <class T>
    class ForEachTopicFunctor
    {
    public:
        void operator()(TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }
        T& rFunctor;
    };

    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& arMatcher);

    char pad000[0xf4];
    unsigned short usFlags;               // +0xf4
    char pad0f6[0x1a0 - 0xf6];
    BranchTopicMap BranchedDialogueA[2];  // +0x1a0
    TopicArray TopicsA[6];                // +0x200
};

bool TESQuest::GetAllMatchingInfos(GetAllMatchingInfosFunctor& arMatcher)
{
    if (arMatcher.pBranch && arMatcher.eType < 2) {
        TopicArray* pTopics = 0;
        if (BranchedDialogueA[arMatcher.eType].kTable.GetAt(arMatcher.pBranch, pTopics) && pTopics)
            pTopics->ForEach(arMatcher);
    }
    else if (arMatcher.eType < 2) {
        ForEachTopicFunctor<GetAllMatchingInfosFunctor> kFunctor = { arMatcher };
        BranchedDialogueA[arMatcher.eType].kTable.ForEachImpl(kFunctor);
    }
    else {
        const unsigned int uiIndex = arMatcher.eType - 2;
        if (static_cast<bool>((usFlags >> 2) & 1) && arMatcher.eSubtype == 0x58) {
            TESTopic* pHello = 0;
            TESTopic* pGreeting = 0;
            for (TopicArray::iterator kIter = TopicsA[uiIndex].begin(), kEnd = TopicsA[uiIndex].end(); kIter != kEnd; ++kIter) {
                TESTopic* pTopic = *kIter;
                if (pTopic->usSubtype == 0x58) {
                    pHello = pTopic;
                    if (pGreeting)
                        break;
                }
                else if (pTopic->usSubtype == 0x68) {
                    pGreeting = pTopic;
                    if (pHello)
                        break;
                }
            }
            TESTopic* pFirst = pHello;
            TESTopic* pSecond = pGreeting;
            if (pGreeting && (!pHello || (float)pGreeting->ucPriority > (float)pHello->ucPriority)) {
                pFirst = pGreeting;
                pSecond = pHello;
            }
            if (pFirst) {
                arMatcher.eSubtype = (DIALOGUE_SUBTYPE)pFirst->usSubtype;
                if (arMatcher(pFirst) == BSContainer::kContinue && pSecond) {
                    arMatcher.eSubtype = (DIALOGUE_SUBTYPE)pSecond->usSubtype;
                    arMatcher(pSecond);
                }
                arMatcher.eSubtype = (DIALOGUE_SUBTYPE)0x58;
            }
        }
        else
            TopicsA[uiIndex].ForEach(arMatcher);
    }
    return arMatcher.bDone;
}
}   // namespace f4m_1405ddba0

// @f4 0x1405de440
// TESQuest::LoadAllChildDataFromFile   tesquest.cpp:6608
namespace f4m_1405de450 {
class TESDataHandler;
class TESFile;
class TESFileArray;
class TESForm;
template <class T> class BSScrapArray;

extern unsigned int TESFileArray_IndexInArray(const TESFileArray* self, TESFile* apFile) throw();
extern TESFile* TESFile_GetThreadSafeFile(TESFile* self, unsigned int auiBufferSize) throw();
extern bool TESFile_IsOpen(TESFile* self) throw();
extern bool TESFile_OpenTES(TESFile* self, int accessmode, bool lock) throw();
extern bool TESFile_FindForm(TESFile* self, TESForm* apForm) throw();
extern bool TESFile_NextForm(TESFile* self, bool abSkipIgnored) throw();
extern bool TESFile_GetOptimizedFile(const TESFile* self) throw();
extern bool TESFile_SetOffset(TESFile* self, unsigned int newoffset) throw();
extern bool TESFile_GetTempIDCanLoadFromFile(unsigned int aiID, TESFile* apFile) throw();
extern bool TESDataHandler_ConstructObject(TESDataHandler* self, TESFile* pFile, bool abNoExistingForms, TESForm* apOldForm, bool abIgnoreMissingLastLoadedCell) throw();
extern TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID) throw();
extern unsigned int AddUnique_2(BSScrapArray<TESForm*>& arArray, TESForm* const& arValue) throw();

// Record type signatures read at startup.
extern unsigned DAT_1436d6810;
extern unsigned DAT_1436d6f30;
extern unsigned DAT_1436d6f48;
extern unsigned DAT_1436d7038;
extern unsigned DAT_1436d7308;
extern unsigned DAT_1436d73b0;
extern TESDataHandler* DAT_1458cf080;

class TESFileArray {
public:
    unsigned IndexInArray(TESFile* apFile) const throw() { return TESFileArray_IndexInArray(this, apFile); }
    TESFile** data;
    unsigned size;
};

class TESFile {
public:
    TESFile* GetThreadSafeFile(unsigned auiBufferSize) throw() { return TESFile_GetThreadSafeFile(this, auiBufferSize); }
    bool IsOpen() throw() { return TESFile_IsOpen(this); }
    bool OpenTES(int accessmode, bool lock) throw() { return TESFile_OpenTES(this, accessmode, lock); }
    bool FindForm(TESForm* apForm) throw() { return TESFile_FindForm(this, apForm); }
    bool NextForm(bool abSkipIgnored) throw() { return TESFile_NextForm(this, abSkipIgnored); }
    bool GetOptimizedFile() const throw() { return TESFile_GetOptimizedFile(this); }
    bool SetOffset(unsigned newoffset) throw() { return TESFile_SetOffset(this, newoffset); }

    char pad000[0x29c];
    unsigned uiFormType;
    char pad2a0[8];
    unsigned uiFormID;
};

class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* pSourceFiles;
    char pad10[0x0a];
    unsigned char formType;
};

class TESQuest : public TESForm {
public:
    void LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arLoadedFormsA);
};

// src: PC_PDB_2019 0x1405de450
void TESQuest::LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arLoadedFormsA)
{
    TESFileArray* files = pSourceFiles;
    if (!files)
        return;
    unsigned count = files->size;
    if (files->IndexInArray(apFile) == count)
        return;
    TESFile* file = apFile->GetThreadSafeFile(0x4000);
    if (!file)
        return;
    if (!file->IsOpen() && !file->OpenTES(0, false))
        return;
    if (!file->FindForm(this) || !file->NextForm(true))
        return;
    if (file->GetOptimizedFile() && file->uiFormType == DAT_1436d7038)
        file->SetOffset(file->uiFormID);
    if (file->uiFormType != DAT_1436d6810 || file->uiFormID != 10 || !file->NextForm(true))
        return;
    for (;;) {
        unsigned type = file->uiFormType;
        if (type == DAT_1436d6f48 || type == DAT_1436d6f30 || type == DAT_1436d7308 || type == DAT_1436d73b0) {
            if (TESFile_GetTempIDCanLoadFromFile(file->uiFormID, file) || file->uiFormType == DAT_1436d6f30) {
                if (TESDataHandler_ConstructObject(DAT_1458cf080, file, false, 0, false)) {
                    TESForm* plastloaded = TESForm_GetFormByNumericID(file->uiFormID);
                    if (plastloaded && plastloaded->formType != 0x4f)
                        AddUnique_2(arLoadedFormsA, plastloaded);
                }
            }
            file->NextForm(true);
        } else if ((type == DAT_1436d6810 && file->uiFormID == 7) || (type != DAT_1436d6810 && type == DAT_1436d7038)) {
            file->NextForm(true);
        } else {
            return;
        }
    }
}
}   // namespace f4m_1405de450

// @f4 0x1405df890
// TESQuest::AddTopic   tesquest.cpp:7240
namespace f4m_1405df8a0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESTopic;
class TESQuest;

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

void* AllocateDefaultAlignedBytes(size_t auiSize);
// BSTArrayHeapAllocator constructor.  src: symbol map
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
// BSTArrayBase constructor.  src: symbol map
void BSTArrayBase_ctor(BSTArrayBase* apThis);

class BGSDialogueBranch;

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }


    // Constructs an empty array in raw memory.  src: reasoned name
    static __forceinline BSTArray* Construct(void* apMemory)
    {
        BSTArray* parray = static_cast<BSTArray*>(apMemory);
        BSTArrayHeapAllocator_ctor(parray);
        BSTArrayBase_ctor(parray);
        return parray;
    }
};

// src: symbol map (body reconstructed from its out-of-line copy)
template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiindex = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && uiindex == (uint32_t)-1; ++i) {
        if (arArray[i] == arItem)
            uiindex = i;
    }
    if (uiindex != (uint32_t)-1)
        return uiindex;
    BSTArrayAllocatorFunctor<Allocator> functor(&arArray);
    const uint32_t uinew = arArray.AddUninitialized(functor, arArray.capacity, sizeof(T));
    if (uinew != (uint32_t)-1) {
        T* pitem = &arArray[uinew];
        if (pitem)
            *pitem = arItem;
    }
    return uinew;
}

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct DIALOGUE_DATA
{
    uint8_t cFlags;             // 00
    uint8_t cType;              // 01
    uint16_t sSubtype;          // 02
};

// One entry of the dialogue subtype table.  src: reasoned name
struct DialogueSubtypeInfo
{
    uint8_t pad00[0x08];
    DIALOGUE_TYPE eType;        // 08
    uint8_t pad0c[0x28 - 0x0c];
};

extern DialogueSubtypeInfo pTopicSubtypeData[];     // the dialogue subtype table

// src: PC_PDB_2019
class TESTopic
{
public:
    DIALOGUE_TYPE GetDialogueType() const { return pTopicSubtypeData[m_Data.sSubtype].eType; }
    uint8_t pad00[0x30];
    DIALOGUE_DATA m_Data;                       // 30
    uint32_t m_uiPriorityAndJournalIndex;       // 34
    BGSDialogueBranch* pOwnerBranch;            // 38
    TESQuest* pOwnerQuest;                      // 40
};


// src: PC_PDB_2019
struct QUEST_DATA
{
    float fQuestDelayTime;      // 00
    uint16_t sFlags;            // 04
    uint8_t cPriority;          // 06
    uint8_t cQuestType;         // 07
};

// src: PC_PDB_2019
class TESQuest
{
public:
    void AddTopic(TESTopic* apTopic);
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
};

// src: PC_PDB_2019 0x1405df8a0
void TESQuest::AddTopic(TESTopic* apTopic)
{
    FormTypeScope scope(0x6c);
    if (apTopic) {
        const DIALOGUE_TYPE etype = apTopic->GetDialogueType();
        BSTArray<TESTopic*, BSTArrayHeapAllocator>* ptopics = GetTopicArray(etype, apTopic->pOwnerBranch);
        if (etype < 2 && !ptopics && apTopic->pOwnerBranch) {
            void* pmemory = AllocateDefaultAlignedBytes(sizeof(BSTArray<TESTopic*, BSTArrayHeapAllocator>));
            ptopics = pmemory ? BSTArray<TESTopic*, BSTArrayHeapAllocator>::Construct(pmemory) : 0;
            BranchedDialogueA[etype].m_table.SetAt(apTopic->pOwnerBranch, ptopics);
        }
        if (ptopics) {
            AddUnique(*ptopics, apTopic);
            apTopic->pOwnerQuest = this;
            data.sFlags |= 0x8000;
        } else if (apTopic->GetDialogueType() != 2) {
            apTopic->pOwnerQuest = 0;
        }
    }
    scope.Restore();
}
}   // namespace f4m_1405df8a0

// @f4 0x1405dfa70
// TESQuest::RemoveTopic   tesquest.cpp:7323
namespace f4m_1405dfa80 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESTopic;
class TESQuest;
class BGSDialogueBranch;

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    // The scalar deleting destructor.  src: symbol map (BSTArray<TESTopic*>::`scalar deleting destructor')
    void* BSTArray_scalar_deleting_destructor(uint32_t auiFlags);

    // Index of the first element equal to the item, or -1.  src: reasoned name
    int32_t GetItemIndex(const T& arItem) const
    {
        uint32_t uiindex = (uint32_t)-1;
        for (uint32_t i = 0; i < this->size && uiindex == (uint32_t)-1; ++i) {
            if ((*this)[i] == arItem)
                uiindex = i;
        }
        return uiindex;
    }
};

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct DIALOGUE_DATA
{
    uint8_t cFlags;             // 00
    uint8_t cType;              // 01
    uint16_t sSubtype;          // 02
};

// src: PC_PDB_2019
class TESTopic
{
public:
    uint8_t pad00[0x30];
    DIALOGUE_DATA m_Data;                       // 30
    uint32_t m_uiPriorityAndJournalIndex;       // 34
    BGSDialogueBranch* pOwnerBranch;            // 38
    TESQuest* pOwnerQuest;                      // 40
};

// One entry of the dialogue subtype table.  src: reasoned name
struct DialogueSubtypeInfo
{
    DIALOGUE_TYPE eType;        // 00
    uint8_t pad04[0x28 - 0x04];
};

extern DialogueSubtypeInfo DAT_143716438[];     // the dialogue subtype table

// src: PC_PDB_2019
struct QUEST_DATA
{
    float fQuestDelayTime;      // 00
    uint16_t sFlags;            // 04
    uint8_t cPriority;          // 06
    uint8_t cQuestType;         // 07
};

// src: PC_PDB_2019
class TESQuest
{
public:
    void RemoveTopic(TESTopic* apTopic);
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
};

// src: PC_PDB_2019 0x1405dfa80
void TESQuest::RemoveTopic(TESTopic* apTopic)
{
    if (apTopic) {
        const DIALOGUE_TYPE etype = DAT_143716438[apTopic->m_Data.sSubtype].eType;
        BSTArray<TESTopic*, BSTArrayHeapAllocator>* ptopics = GetTopicArray(etype, apTopic->pOwnerBranch);
        if (ptopics) {
            const int32_t iindex = ptopics->GetItemIndex(apTopic);
            if (iindex > -1)
                ptopics->Remove(iindex, 1);
            if (ptopics->size == 0 && etype < 2) {
                BranchedDialogueA[etype].m_table.SetAt(apTopic->pOwnerBranch, 0);
                ptopics->BSTArray_scalar_deleting_destructor(1);
            }
        }
    }
}
}   // namespace f4m_1405dfa80

// @f4 0x1405dfbd0
// TESQuest::AddBranch   tesquest.cpp:7355
namespace f4m_1405dfbe0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESTopic;
class BGSDialogueBranch;

// src: symbol map
template <class T, class Allocator>
class BSTArray;

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct QUEST_DATA
{
    float fQuestDelayTime;      // 00
    uint16_t sFlags;            // 04
    uint8_t cPriority;          // 06
    uint8_t cQuestType;         // 07
};

// src: PC_PDB_2019
class TESQuest
{
public:
    void AddBranch(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
};

// src: PC_PDB_2019 0x1405dfbe0
void TESQuest::AddBranch(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch)
{
    if (apBranch) {
        BranchTopicsHashMap& map = BranchedDialogueA[aeType];
        if (!map.m_table.Find(apBranch))
            map.m_table.SetAt(apBranch, 0);
        data.sFlags |= 0x8000;
    }
}
}   // namespace f4m_1405dfbe0

// @f4 0x1405dfd00
// TESQuest::RemoveBranch   tesquest.cpp:7371
namespace f4m_1405dfd10 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_Deallocate(void* allocator) throw();   // frees an array's heap buffer
void BSTArrayBase_dtor(uint32_t* size) throw();    // the array base's destructor
void BSTArrayHeapAllocator_dtor(void* allocator) throw();   // the heap allocator's destructor
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// A list filed in a map.
struct DFD10List {
    void* data;           // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    ~DFD10List()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// One entry of a map (24 bytes): its key, list and chain link.
struct DFD10Entry {
    const void* key;        // 00
    DFD10List* list;        // 08
    DFD10Entry* next;       // 10
};

// A map of keys to lists (0x30 bytes).
struct DFD10Map {
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    char unk0C[0x04];        // 0C
    DFD10Entry* sentinel;    // 10
    char unk18[0x08];        // 18
    DFD10Entry* entries;     // 20
    char unk28[0x08];        // 28
};

// The owner of the maps: one per kind at +0x1A8.
struct DFD10Owner {
    char unk000[0x1A8];      // 000
    DFD10Map maps[1];        // 1A8
};

// src: reasoned name (removes a key from one of the owner's maps; the real name is not known yet).
// Removes the key from the map of the given kind (keeping the chain intact) and destroys and frees its list.
void TESQuest_RemoveBranch(DFD10Owner* owner, int32_t kind, const void* key)
{
    if (!key) {
        return;
    }
    DFD10Map* map = &owner->maps[kind];
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    DFD10Entry* entries = map->entries;
    if (!entries) {
        return;
    }
    DFD10Entry* entry = &entries[hash & (map->capacity - 1)];
    if (!entry->next) {
        return;
    }
    DFD10Entry* previous = NULL;
    do {
        if (entry->key == key) {
            goto found;
        }
        previous = entry;
        entry = entry->next;
    } while (entry != map->sentinel);
    return;
found:
    DFD10List* list = entry->list;
    DFD10Entry* next = entry->next;
    if (next == map->sentinel) {
        if (previous) {
            previous->next = map->sentinel;
        }
        entry->next = NULL;
    } else {
        entry->next = NULL;
        memcpy_s(entry, sizeof(DFD10Entry), next, sizeof(DFD10Entry));
        next->next = NULL;
    }
    ++map->freeCount;
    if (list) {
        list->~DFD10List();
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.MemoryManager_Deallocate(list, false);
    }
}
}   // namespace f4m_1405dfd10

// @f4 0x1405dfe50
// TESQuest::GetTopicArray   tesquest.cpp:7385
namespace f4m_1405dfe60 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESTopic;
class BGSDialogueBranch;

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }


};

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    typedef BSTScatterTable<BranchTopicsTraits>::Entry Entry;

    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct QUEST_DATA
{
    float fQuestDelayTime;      // 00
    uint16_t sFlags;            // 04
    uint8_t cPriority;          // 06
    uint8_t cQuestType;         // 07
};

// src: PC_PDB_2019
class TESQuest
{
public:
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];     // 200
};

// src: PC_PDB_2019 0x1405dfe60
BSTArray<TESTopic*, BSTArrayHeapAllocator>* TESQuest::GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch)
{
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* ptopics = 0;
    if (aeType < 2) {
        const BranchTopicsHashMap::Entry* pentry = BranchedDialogueA[aeType].m_table.Find(apBranch);
        if (pentry)
            ptopics = pentry->value;
    } else {
        ptopics = &TopicsA[aeType - 2];
    }
    return ptopics;
}
}   // namespace f4m_1405dfe60

// @f4 0x1405dff10
// TESQuest::GetContainsDialogueOfSubtype   tesquest.cpp:7404
namespace f4m_1405dff20 {
struct FormLookupCapture {
  void *result;
  void *context;
  uint32_t index;
};
extern void TESQuest_ForEachTopicArray_3(void *owner, FormLookupCapture *const *capture);
// src: reasoned — returns a lookup result collected through an indexed context.
void *FindFormWithIndexedContext(void *owner, uint32_t index, void *context) {
  FormLookupCapture capture = {0, context, index};
  FormLookupCapture *argument = &capture;
  TESQuest_ForEachTopicArray_3(owner, &argument);
  return capture.result;
}
}   // namespace f4m_1405dff20

// @f4 0x1405dff50
// TESQuest::GetContainsKeywordDialogue   tesquest.cpp:7462
namespace f4m_1405dff60 {
struct FoundItem;
struct ItemContainer;

// What the search visitor fills in.
struct FindContext {
    FoundItem* result;
    void* key;
    void* filter;
};

// The visitor handed to the container walk.
struct FindVisitor {
    FindContext* context;
};

void TESQuest_ForEachTopicArray_4(ItemContainer* container, FindVisitor& visitor);

// Walks container for the item matching key and filter; null when none does.
FoundItem* TESQuest_GetContainsKeywordDialogue(ItemContainer* container, void* key, void* filter) {
    FindContext context;
    context.result = 0;
    context.key = key;
    context.filter = filter;
    FindVisitor visitor = { &context };
    TESQuest_ForEachTopicArray_4(container, visitor);
    return context.result;
}
}   // namespace f4m_1405dff60

// @f4 0x1405dff90
// TESQuest::QCompletionXP   tesquest.cpp:7825
namespace f4m_1405dffa0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAtE0Offset30(const float* const* pointers) {
    const float* values = pointers[28];
    if (values) {
        return values[12];
    }
    return 0.0f;
}
}   // namespace f4m_1405dffa0

// @f4 0x1405dffb0
// TESQuest::ClearAliasFromRef   tesquest.cpp:1550
namespace f4m_1405dffc0 {
template <unsigned, unsigned> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &other) : value(other.value) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class BGSScene;
class TESObjectREFR : public TESForm {
public:
  RefHandle GetHandle();
  virtual void unresolved_vfunc_74();
  virtual void unresolved_vfunc_75();
  virtual void unresolved_vfunc_76();
  virtual void unresolved_vfunc_77();
  virtual void unresolved_vfunc_78();
  virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80();
  virtual void unresolved_vfunc_81();
  virtual void unresolved_vfunc_82();
  virtual void unresolved_vfunc_83();
  virtual void unresolved_vfunc_84();
  virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86();
  virtual void unresolved_vfunc_87();
  virtual void unresolved_vfunc_88();
  virtual void unresolved_vfunc_89();
  virtual void unresolved_vfunc_90();
  virtual void unresolved_vfunc_91();
  virtual BGSScene *GetCurrentScene() const throw();
  virtual void SetCurrentScene(BGSScene *scene) throw();
};

class BGSBaseAlias {
public:
  char nameAndQuest[24];
  unsigned uiAliasID, uiFlags;
};
class BGSRefAlias : public BGSBaseAlias {
public:
  void RemoveFromRef(RefHandle) const;
};
class TESQuest;
class BGSScene {
public:
  char sceneData[0xa8];
  TESQuest *pParentQuest;
  unsigned GetReferencesSceneID(const TESObjectREFR *) const;
};
class BGSDynamicPersistenceManager;
template <class T> struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned Find(const T &value) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < size && found == ~0u; ++i)
      if (items()[i].value == value.value)
        found = i;
    return found;
  }
  T *items() const { return static_cast<T *>(data); }
};
struct IsRefInOtherAliasFunctor {
  bool &bfound;
  RefHandle href;
  const BGSRefAlias &alias;
};
class TESQuest : public TESForm {
public:
  char questData[0x2d8 - sizeof(TESForm)];
  QuestArray<RefHandle> PromotedRefsArray;

public:
  template <class F> void ForEachAliasedRef(const F &) const;

protected:
  void ClearAliasFromRef(const BGSRefAlias &, TESObjectREFR &);
};
extern BGSDynamicPersistenceManager *DAT_1458d0888;
struct AliasCountMap {
  struct Entry {
    unsigned key, value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Lookup(unsigned hash, unsigned id) const {
    Entry *match = 0;
    if (entries) {
      AliasCountMap::Entry *entry = &entries[(capacity - 1) & hash];
      if (entry && entry->next) {

        do {
          if (entry->key == id) {
            match = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return match;
  }
};
extern AliasCountMap DAT_143715a28;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned, unsigned);
extern bool BSTScatterTableKernel_SetAt(AliasCountMap *, AliasCountMap::Entry *, unsigned,
                          const unsigned &, const unsigned &, void *);
extern void BSTScatterTableBase_Rehash_2(AliasCountMap *);
extern void BSTArray_Remove(QuestArray<RefHandle> *, unsigned, unsigned);
class BGSDynamicPersistenceManager {
public:
  bool DemoteReference(TESObjectREFR *, TESForm *, bool);
};
// src: PC_PDB_2019 0x1405dffc0
void TESQuest::ClearAliasFromRef(const BGSRefAlias &arAlias,
                                 TESObjectREFR &arRef) {
  BGSScene *scene = arRef.GetCurrentScene();
  if (scene && scene->pParentQuest == this) {
    unsigned aliasID = arAlias.uiAliasID;
    if (scene->GetReferencesSceneID(&arRef) == aliasID)
      arRef.SetCurrentScene(0);
  }
  RefHandle href = arRef.GetHandle();
  arAlias.RemoveFromRef(href);
  if (arAlias.uiFlags & 1) {
    AliasCountMap &map = DAT_143715a28;
    AliasCountMap::Entry *entry;
    {
      unsigned key = arRef.iFormID, hash;
      BSCRC32_GenerateCRC(hash, key, 0);
      entry = map.Lookup(hash, key);
    }
    bool found = entry != 0;
    unsigned uicount;
    if (found)
      uicount = entry->value;
    if (found && uicount) {
      if (--uicount) {
        unsigned insertKey = arRef.iFormID, insertHash;
        BSCRC32_GenerateCRC(insertHash, insertKey, 0);
        unsigned hashValue = insertHash;
        struct NoOpPreviousValueFunctor {
        } previous;
        while (!BSTScatterTableKernel_SetAt(&map, map.entries, hashValue, insertKey, uicount,
                              &previous))
          BSTScatterTableBase_Rehash_2(&map);
      } else {
        unsigned removeKey = arRef.iFormID, removeHash;
        BSCRC32_GenerateCRC(removeHash, removeKey, 0);
        if (map.entries) {
          AliasCountMap::Entry *current =
              &map.entries[(map.capacity - 1) & removeHash];
          if (current->next) {
            AliasCountMap::Entry *previous = 0;
            do {
              if (current->key == removeKey) {
                AliasCountMap::Entry *next = current->next;
                if (next == map.sentinel) {
                  if (previous)
                    previous->next = map.sentinel;
                  current->next = 0;
                } else {
                  current->next = 0;
                  memcpy_s(current, sizeof(*current), next, sizeof(*next));
                  next->next = 0;
                }
                ++map.freeCount;
                break;
              }
              previous = current;
              current = current->next;
            } while (current != map.sentinel);
          }
        }
      }
    }
  }
  bool bfound = false;
  IsRefInOtherAliasFunctor check = {bfound, href, arAlias};
  ForEachAliasedRef(check);
  if (!bfound) {
    unsigned index = PromotedRefsArray.Find(href);
    if (index != ~0u)
      BSTArray_Remove(&PromotedRefsArray, index, 1);
    DAT_1458d0888->DemoteReference(&arRef, this, false);
  }
}
}   // namespace f4m_1405dffc0

// @f4 0x1405e0270
// TESQuest::AddAliasToRef   tesquest.cpp:1603
namespace f4m_1405e0280 {
template <uint32_t uiBits, uint32_t uiAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const
    {
        return uiHandle == arOther.uiHandle;
    }

    uint32_t uiHandle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : HandleT(arOther) {}
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    struct Iterator
    {
        T* pCur;
        Iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const Iterator& arOther) const { return pCur != arOther.pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }
    };

    Iterator begin()
    {
        return Iterator(this->size == 0 ? 0 : static_cast<T*>(this->data));
    }

    Iterator end()
    {
        return Iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size);
    }

    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }

    uint32_t Find(const T& arVal) const
    {
        uint32_t uiResult = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < this->size && uiResult == 0xFFFFFFFFu; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == arVal)
            {
                uiResult = i;
            }
        }
        return uiResult;
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<AllocatorT> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }

    template <class FunctorT>
    void ForEach(FunctorT& arFunctor)
    {
        Iterator it = begin();
        Iterator endIt = end();
        for (; it != endIt; ++it)
        {
            arFunctor(*it);
        }
    }

    uint32_t Add(const T& arVal)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pElem = static_cast<T*>(this->data) + uiIndex;
            if (pElem)
            {
                new (pElem) T(arVal);
            }
        }
        return uiIndex;
    }
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry(Entry* table);

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1400345a0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAtVal(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAtVal(const K& key, const V& value) { table.SetAtVal(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> DAT_143715a28;

class TESObjectREFR : public TESForm
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    uint32_t GetFormID() const
    {
        return iFormID;
    }
};

class BGSDynamicPersistenceManager
{
public:
    bool PromoteReference(TESObjectREFR* apRef, TESForm* apOwner);
};

extern BGSDynamicPersistenceManager* DAT_1458d0888;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    bool IsReserved() const
    {
        return (uiFlags & 1) != 0;
    }

    bool UsesStoredText() const
    {
        return ((uiFlags >> 8) & 1) != 0;
    }

    uint8_t aAliasHeader[0x10];
    uint32_t uiAliasID;
    uint32_t uiFlags;
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    void ApplyToRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
        bool abApply) const;
};

class TESQuest;

class BGSQuestInstanceText
{
public:
    void UpdateValueForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);

    uint32_t uiInstanceID;
};

class BGSScene
{
public:
    void RestartActiveActionForAlias(uint32_t auiAliasID);

    bool IsPlaying() const
    {
        return (uiSceneFlags & 1) != 0;
    }

    uint8_t aSceneHeader[0x28];
    uint32_t uiSceneFlags;
};

struct RestartSceneFunctor
{
    uint32_t uiAliasID;
    RestartSceneFunctor(uint32_t auiAliasID) : uiAliasID(auiAliasID) {}
    void operator()(BGSScene* apScene) const
    {
        if (apScene && apScene->IsPlaying())
        {
            apScene->RestartActiveActionForAlias(uiAliasID);
        }
    }
};

class TESQuest : public TESForm
{
public:
    void ClearCachedTextDataOnAliases();

protected:
    void AddAliasToRef(const BGSRefAlias& arAlias, TESObjectREFR& arRef);

public:
    uint8_t aQuestHeader[0x18];
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    uint8_t aQuestMidData[0x23c];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;
    uint8_t aQuestTailData[0x30];
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PromotedRefsArray;
};

// src: PC_PDB_2019 0x1405e0280
void TESQuest::AddAliasToRef(const BGSRefAlias& arAlias, TESObjectREFR& arRef)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = arRef.GetHandle();
    if (PromotedRefsArray.Find(href) == 0xFFFFFFFFu)
    {
        PromotedRefsArray.Add(href);
        DAT_1458d0888->PromoteReference(&arRef, this);
    }

    arAlias.ApplyToRef(href, true);

    if (arAlias.IsReserved())
    {
        uint32_t uicount = 0;
        DAT_143715a28.GetAt(arRef.GetFormID(), uicount);
        ++uicount;
        DAT_143715a28.SetAtVal(arRef.GetFormID(), uicount);
    }

    if (arAlias.UsesStoredText())
    {
        BGSQuestInstanceText* pInstance = 0;
        for (uint32_t i = 0; i < InstanceDataA.size && !pInstance; ++i)
        {
            BGSQuestInstanceText* pCur = InstanceDataA[i];
            if (pCur && pCur->uiInstanceID == uiCurrentInstanceID)
            {
                pInstance = pCur;
            }
        }
        if (pInstance)
        {
            pInstance->UpdateValueForAlias(&arAlias, this);
            ClearCachedTextDataOnAliases();
        }
    }

    RestartSceneFunctor kFunctor(arAlias.uiAliasID);
    ScenesA.ForEach(kFunctor);
}
}   // namespace f4m_1405e0280

// @f4 0x1405e0530
// TESQuest::ClearStageList   tesquest.cpp:338
namespace f4m_1405e0540 {
extern "C" void ClearArray_3(void* self, bool flag);
extern "C" void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(void* self, uint32_t count);
extern "C" void* BSTSmallIndexScatterTableUtil_uiInvalidTableA;

struct Cls_1405e0540 {
    uint8_t unk00[0x100];
    uint8_t unk100[0x38];
    void* ptr138;
    uint32_t count140;
    uint32_t unk144;
    uint32_t field148;
    uint32_t field14c;
};

extern "C" void TESQuest_ClearStageList(Cls_1405e0540* self)
{
    ClearArray_3(&self->unk100[0], true);
    if (self->ptr138 != &BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(self->ptr138, self->count140);
        uint32_t n = self->count140;
        self->field148 = n;
        self->field14c = n - 1;
    }
}
}   // namespace f4m_1405e0540

// @f4 0x1405e0590
// TESQuest::ClearObjectiveList   tesquest.cpp:347
namespace f4m_1405e05a0 {
struct HashSlotStorage {
  void *slots;
  uint32_t capacity;
  uint32_t size;
  uint32_t freeCount;
  uint32_t freeIndex;
};
extern uint8_t BSTSmallIndexScatterTableUtil_uiInvalidTableA;
extern void ClearArray_2(void *collection, bool release);
extern void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(void *slots, uint32_t capacity);
// src: reasoned — resets the object's collection and its allocated hash slots.
void ResetObjectHashSlots(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  ClearArray_2(data + 0x118, true);
  HashSlotStorage *storage = reinterpret_cast<HashSlotStorage *>(data + 0x158);
  if (storage->slots != &BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(storage->slots, storage->capacity);
    storage->freeCount = storage->capacity;
    storage->freeIndex = storage->capacity - 1;
  }
}
}   // namespace f4m_1405e05a0

// @f4 0x1405e05f0
// TESQuest::ClearAliasArray   tesquest.cpp:356
namespace f4m_1405e0600 {
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);              // frees a small array's heap buffer
void BSTArrayBase_dtor(uint32_t* size);               // the array base's destructor
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(void* buffer, uint32_t size);  // resets a buffer

// An item of the pending list: slot 5 (vtable offset 0x28) shuts it down.
class E0600Item {
public:
    virtual ~E0600Item();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Shutdown();  // 5
};

// One element of the small-array list (24 bytes): its storage is inline when bit 31 of the capacity word is set.
struct E0600Element {
    uint32_t capacityFlags;   // 00
    char unk04[0x04];         // 04
    void* data;               // 08 (or the inline storage)
    uint32_t size;            // 10
    char unk14[0x04];         // 14

    ~E0600Element()
    {
        void* storage = (capacityFlags & 0x80000000) ? static_cast<void*>(&data) : data;
        if (storage) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

extern char BSTSmallIndexScatterTableUtil_uiInvalidTableA;  // the empty buffer

// The pending item list.
struct E0600Pending {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10

    // Takes the first item off the list, moving the last one into its place.
    __forceinline void RemoveFirst()
    {
        const uint32_t size = base.size;
        uint32_t moved = 1;
        if (size - 1 < moved) {
            moved = size - 1;
        }
        base.MoveItems(allocator.data, 0, size - moved, moved, sizeof(void*));
        --base.size;
    }
};

// The object being cleared.
struct E0600Object {
    char unk000[0x10];                   // 000
    uint32_t flags;                      // 010 (bit 3: shutting down)
    char unk014[0x5C];                   // 014
    E0600Pending pending;                // 070
    char unk088[0x30];                   // 088
    E0600Element* elements;              // 0B8
    char unk0C0[0x08];                   // 0C0
    uint32_t elementCount;               // 0C8
    char unk0CC[0xAC];                   // 0CC
    char* buffer;                        // 178
    uint32_t bufferSize;                 // 180
    char unk184[0x04];                   // 184
    uint32_t bufferFree;                 // 188
    uint32_t bufferLast;                 // 18C
};

inline bool E0600Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (clears an object's pending work; the real name is not known yet).
// Takes every pending item off the front of the list (the last one takes its place), shuts it down unless the
// object is shutting down and deletes it; resets the buffer unless it is the empty one; destroys every element.
void TESQuest_ClearAliasArray(E0600Object* object)
{
    while (object->pending.base.size) {
        E0600Item* item = static_cast<E0600Item**>(object->pending.allocator.data)[0];
        object->pending.RemoveFirst();
        if (item) {
            if (!E0600Bit(object->flags, 3)) {
                item->Shutdown();
            }
            delete item;
        }
    }
    if (object->buffer != &BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(object->buffer, object->bufferSize);
        object->bufferFree = object->bufferSize;
        object->bufferLast = object->bufferSize - 1;
    }
    E0600Element* element = object->elements;
    if (element) {
        const uint32_t count = object->elementCount;
        if (count) {
            uint64_t i = count;
            do {
                element->~E0600Element();
                ++element;
            } while (--i);
        }
        object->elementCount = 0;
    }
}
}   // namespace f4m_1405e0600

// @f4 0x1405e0730
// TESQuest::CollectInstanceData   tesquest.cpp:7703
namespace f4m_1405e0740 {
class BGSQuestInstanceText
{
public:
    static BGSQuestInstanceText* CreateInstanceData(const class TESQuest* apQuest, uint32_t auiInstanceID);
};

struct InstanceTextArray
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10

    void Add(BGSQuestInstanceText* item)
    {
        uint32_t cap = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, cap, sizeof(void*));
        if (index != 0xffffffff)
            new ((BGSQuestInstanceText**)allocator.data + index) BGSQuestInstanceText*(item);
    }
};

class TESQuest
{
public:
    virtual ~TESQuest();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void SetFormFlags(uint32_t flags);      // slot 13

    void CollectInstanceData();

    char pad08[0x30];
    InstanceTextArray InstanceDataA;                // 0x38
    uint32_t uiCurrentInstanceID;                   // 0x50
};

// src: PC_PDB_2019 0x1405e0740
void TESQuest::CollectInstanceData()
{
    BGSQuestInstanceText* pInstance = BGSQuestInstanceText::CreateInstanceData(this, uiCurrentInstanceID + 1);
    if (pInstance)
    {
        uiCurrentInstanceID++;
        InstanceDataA.Add(pInstance);
        SetFormFlags(0x8000000);
    }
}
}   // namespace f4m_1405e0740

// @f4 0x1405e07c0
// TESQuest::InitSearchTables   tesquest.cpp:713
namespace f4m_1405e07d0 {
void BSTSmallIndexScatterTable_InitFrom(void* dest, void* source, uint16_t count);
void BSTSmallIndexScatterTable_InitFrom_2(void* dest, void* source, uint16_t count);
void BSTSmallIndexScatterTable_InitFrom_3(void* dest, void* source, uint16_t count);
void BSTArray_SetSize(void* dest, uint32_t count);

// src: reasoned
struct Data_1405e07d0
{
    void TESQuest_InitSearchTables();

    uint8_t  unk000[0x70];
    uint8_t  list070[0x10]; // 0x70
    uint32_t count080;      // 0x80
    uint8_t  unk084[0x34];
    uint8_t  buffer0B8[0x48]; // 0xB8
    uint8_t  list100[0x10]; // 0x100
    uint32_t count110;      // 0x110
    uint32_t unk114;
    uint8_t  list118[0x10]; // 0x118
    uint32_t count128;      // 0x128
    uint32_t unk12C;
    uint8_t  out130[0x20];  // 0x130
    uint8_t  out150[0x20];  // 0x150
    uint8_t  out170[0x10];  // 0x170
};

// Rebuilds the derived tables from the three source lists.
void Data_1405e07d0::TESQuest_InitSearchTables()
{
    BSTSmallIndexScatterTable_InitFrom(out130, list100, (uint16_t)count110);
    BSTSmallIndexScatterTable_InitFrom_2(out150, list118, (uint16_t)count128);
    BSTSmallIndexScatterTable_InitFrom_3(out170, list070, (uint16_t)count080);
    BSTArray_SetSize(buffer0B8, count080);
}
}   // namespace f4m_1405e07d0

// @f4 0x1405e0840
// TESQuest::AddObjectiveSorted   tesquest.cpp:4316
namespace f4m_1405e0850 {
struct SortedOwner;

struct SortedEntry {
    uint8_t field_00[8];
    SortedOwner* owner;
    uint8_t field_10[0x0c];
    uint16_t sortKey;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct SortedOwner {
    uint8_t field_00[0x118];
    EntryArray entries;
};

// Orders two entries by sort key; a missing entry compares equal.
inline int CompareEntries(const SortedEntry* left, const SortedEntry* right)
{
    if (left == 0 || right == 0) {
        return 0;
    }
    if (left->sortKey < right->sortKey) {
        return -1;
    }
    if (left->sortKey > right->sortKey) {
        return 1;
    }
    return 0;
}

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts an entry into the owner's entries array, kept ordered by sort key, and points the entry back at the owner.
void TESQuest_AddObjectiveSorted(SortedOwner* owner, SortedEntry* entry)
{
    EntryArray& entries = owner->entries;
    uint32_t index = -1;
    if (entries.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = entries.size - 1;
        while (low <= high && index == -1) {
            int middle = low + ((high - low) >> 1);
            uint32_t position = middle;
            SortedEntry* other = static_cast<SortedEntry**>(entries.data)[position];
            int order = CompareEntries(entry, other);
            if (order == 0) {
                index = position;
            } else if (order < 0) {
                high = middle - 1;
            } else {
                low = middle + 1;
            }
        }
        if (index == -1) {
            index = low;
        }
    }
    if (index != -1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&entries);
        if (BSTArrayBase_InsertUninitialized(&entries, functor, entries.data, entries.capacity, index, 8)) {
            SortedEntry** slot = &static_cast<SortedEntry**>(entries.data)[index];
            if (slot) {
                *slot = entry;
            }
        }
    }
    entry->owner = owner;
}
}   // namespace f4m_1405e0850

// @f4 0x1405e2aa0
// TESQuest::CheckIsRefAlreadyAliased   tesquest.cpp:2152
namespace f4m_1405e2ab0 {
struct Object;

// Captures by reference.  src: reasoned name
struct Pack {
    bool* result;
    uint32_t value;
};

void TESQuest_ForEachAliasedRef_2(Object* object, Pack* pack);

// Runs the worker and returns what it found.
bool TESQuest_CheckIsRefAlreadyAliased(Object* object, uint32_t value)
{
    bool result = false;
    Pack pack = { &result, value };
    TESQuest_ForEachAliasedRef_2(object, &pack);
    return result;
}
}   // namespace f4m_1405e2ab0

// @f4 0x1405e2ae0
// TESQuest::CheckIsLocAlreadyAliased   tesquest.cpp:2172
namespace f4m_1405e2af0 {
// src: PC_PDB_2019 0x1405e2af0

class BGSLocation;

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    class const_iterator
    {
    public:
        explicit const_iterator(const BSTHashMap& arMap) : pCurrent(0), pLimit(0)
        {
            if (arMap.pEntries) {
                pLimit = arMap.pEntries + arMap.uiCapacity;
                pCurrent = arMap.pEntries;
                bool bDone = false;
                do {
                    if (pCurrent < pLimit && !pCurrent->pNext)
                        ++pCurrent;
                    else
                        bDone = true;
                } while (!bDone);
            }
        }
        explicit const_iterator(Entry* apEnd) : pCurrent(apEnd), pLimit(apEnd) {}
        V GetValue() const
        {
            V value = 0;
            if (pCurrent)
                value = pCurrent->value;
            return value;
        }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pLimit && !pCurrent->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        Entry* pCurrent;
        Entry* pLimit;
    };

    const_iterator begin() const { return const_iterator(*this); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x18];
    Entry* pEntries;           // +0x28
};

class TESQuest
{
public:
    bool CheckIsLocAlreadyAliased(BGSLocation* apLocation) const;

    char pad00[0x88];
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;   // +0x88
};

bool TESQuest::CheckIsLocAlreadyAliased(BGSLocation* apLocation) const
{
    bool bFound = false;
    BSTHashMap<unsigned int, BGSLocation*>::const_iterator kIter = pAliasedLocMap.begin();
    const BSTHashMap<unsigned int, BGSLocation*>::const_iterator kEnd = pAliasedLocMap.end();
    while (kIter != kEnd && !bFound) {
        BGSLocation* pLocation = kIter.GetValue();
        ++kIter;
        if (pLocation && pLocation == apLocation)
            bFound = true;
    }
    return bFound;
}
}   // namespace f4m_1405e2af0

// @f4 0x1405e2b90
// TESQuest::GetAliasIndex   tesquest.cpp:473
namespace f4m_1405e2ba0 {
// src: PC_PDB_2019 (BGSBaseAlias: its id at 0x18)
class BGSBaseAlias
{
public:
    char cData00[0x18];
    unsigned int uiAliasID;   // 0x18
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<...BGSBaseAlias...>, 32 bytes: the quest's aliases by id; a slot per id
// hash, each holding the alias's index in its high half and the next slot of the chain in its low half, 0xffff ending
// either; field names assumed)
struct AliasScatterTable
{
    unsigned int QFirstSlot(unsigned int auiAliasID) const { return pSlots[auiAliasID & uiMask]; }
    unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

    void* pArray;           // 0x00
    unsigned int* pSlots;   // 0x08
    unsigned int uiSize;    // 0x10
    unsigned int uiMask;    // 0x14
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (TESQuest, 752 bytes: pAliasesA at 0x70, AliasesTable at 0x170)
class TESQuest
{
private:
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;

    // One slot of the alias-id index: the alias's index in the high half, the next slot of the chain in the low half
    // (0xffff ends either).
    static unsigned int QAliasOfSlot(unsigned int auiSlot) { return auiSlot >> 16; }
    static unsigned int QNextOfSlot(unsigned int auiSlot) { return auiSlot & 0xffff; }

public:
    char cData00[0x70];
    BGSBaseAlias** pAliasesA;          // 0x70 (the buffer of the BSTArray<BGSBaseAlias*>)
    char cData78[0x170 - 0x78];
    AliasScatterTable AliasesTable;    // 0x170
};

// The index in the alias array of the alias with this id, or -1.
// src: PC_PDB_2019 0x1405e2ba0
unsigned int TESQuest::GetAliasIndex(unsigned int auiAliasID) const
{
    unsigned int uiIndex = 0xffffffff;
    if (auiAliasID != 0xffffffff)
    {
        unsigned int uiSlot = AliasesTable.QFirstSlot(auiAliasID);
        if ((uiSlot & 0xffff0000) != 0xffff0000)
        {
            if (pAliasesA[QAliasOfSlot(uiSlot)]->uiAliasID == auiAliasID)
                uiIndex = QAliasOfSlot(uiSlot);
            else if (QNextOfSlot(uiSlot) != 0xffff)
            {
                const AliasScatterTable& rIndex = AliasesTable;
                do
                {
                    uiSlot = rIndex.QNextSlot(uiSlot);
                    if (pAliasesA[QAliasOfSlot(uiSlot)]->uiAliasID == auiAliasID)
                        uiIndex = QAliasOfSlot(uiSlot);
                } while (uiIndex == 0xffffffff && QNextOfSlot(uiSlot) != 0xffff);
            }
        }
    }
    return uiIndex;
}
}   // namespace f4m_1405e2ba0

// @f4 0x1405e2c40
// TESQuest::GetAliasIndex   tesquest.cpp:505
namespace f4m_1405e2c50 {
class TESQuest;
class TESFile;
class BGSLocation;
class BGSQuestInstanceText;
class TESQuestStage;
class BGSQuestObjective;
class TESGlobal;
class TESObjectREFR;

// src: reasoned name for the quest form's inherited form data
class BGSStoryManagerTreeForm {
protected:
    virtual ~BGSStoryManagerTreeForm();

    const void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    BGSStoryManagerTreeForm* parent;
};

class TESFullName {
protected:
    virtual ~TESFullName();

    BSFixedString fullName;
};

// src: PC_PDB_2019 0x1405e2c50
class BGSBaseAlias {
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;
    TESQuest* pOwningQuest;

public:
    unsigned int uiAliasID;

private:
    unsigned int uiFlags;
    unsigned short eFillType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    const T& operator[](size_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// src: reasoned names for the scatter table's allocation and bucket state
template <class Key, class Value>
struct BSTHashMap {
    struct Entry {
        BSTTuple<Key, Value> value;
        Entry* next;
    };

    uintptr_t tableState;
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    Entry* sentinel;
    uintptr_t heapState;
    Entry* entries;
};

template <class T, class Handle>
class BSPointerHandle {
    Handle handle;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, unsigned int InlineCapacity>
class BSTSmallArray;

class BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lockState;
};

struct QUEST_DATA {
    uint16_t flags;
    uint8_t priority;
    uint8_t type;
    uint32_t delay;
};

// src: reasoned names for the packed index table's bucket storage and mask
template <class Array, class Access>
struct BSTSmallIndexScatterTable {
    const Array* source;
    uint32_t* entries;
    uint32_t capacity;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t nextFreeIndex;

    // src: reasoned name for the first entry in a key's bucket
    uint32_t GetBucket(unsigned int key) const
    {
        return entries[mask & key];
    }
};

// src: PC_PDB_2019 0x1405e2c50
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
    struct ListStagesAccess;
    struct ListObjectivesAccess;
    struct AliasesAccess;

    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int> > FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1> > hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
    BSTSmallIndexScatterTable<BSTArray<TESQuestStage*>, ListStagesAccess> StageTable;
    BSTSmallIndexScatterTable<BSTArray<BGSQuestObjective*>, ListObjectivesAccess> ObjectiveTable;
    BSTSmallIndexScatterTable<BSTArray<BGSBaseAlias*>, AliasesAccess> AliasesTable;

    unsigned int GetAliasIndex(const BGSBaseAlias& arAlias) const;
};

// src: PC_PDB_2019 0x1405e2c50
unsigned int TESQuest::GetAliasIndex(const BGSBaseAlias& arAlias) const
{
    const unsigned int aliasID = arAlias.uiAliasID;
    const unsigned int invalidIndex = static_cast<unsigned int>(-1);
    const unsigned int indexMask = 0xffff0000u;
    const uint16_t endOfChain = 0xffffu;
    unsigned int index = invalidIndex;
    if (aliasID != invalidIndex) {
        const uint32_t bucket = AliasesTable.GetBucket(aliasID);
        if ((bucket & indexMask) != indexMask) {
            if (pAliasesA[bucket >> 16]->uiAliasID == aliasID) {
                index = bucket >> 16;
            } else if ((bucket & endOfChain) != endOfChain) {
                size_t entry = bucket;
                const uint32_t* entries = AliasesTable.entries;
                for (;;) {
                    const uint32_t nextEntry = entries[static_cast<uint16_t>(entry)];
                    entry = nextEntry;
                    if (pAliasesA[nextEntry >> 16]->uiAliasID == aliasID) {
                        index = nextEntry >> 16;
                    }
                    if (index != invalidIndex || (nextEntry & endOfChain) == endOfChain) {
                        break;
                    }
                }
            }
        }
    }
    return index;
}
}   // namespace f4m_1405e2c50

// @f4 0x1405e2d00
// TESQuest::ClearAllSaidOnceInfosFunctor::operator()   tesquest.cpp:7490
namespace f4m_1405e2d10 {
void TESTopic_ClearSaidOnceInfos(void*, void*);

int TESQuest_ClearAllSaidOnceInfosFunctor_op_call(void* apArg1, void* apArg2)
{
    TESTopic_ClearSaidOnceInfos(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_1405e2d10

// @f4 0x1405e2d20
// TESQuest::ClearArraysFunctor::operator()   tesquest.cpp:7671
namespace f4m_1405e2d30 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_Deallocate(void* allocator) throw();   // frees an array's heap buffer
void BSTArrayBase_dtor(uint32_t* size) throw();    // the array base's destructor
void BSTArrayHeapAllocator_dtor(void* allocator) throw();   // the heap allocator's destructor

// An item of the list: its owner link at +0x40.
class E2D30Item {
public:
    virtual ~E2D30Item();

    char unk08[0x38];    // 08
    void* owner;         // 40
};

// The holder of the list: its link at +0x28 and its state at +0x38.
class E2D30Holder {
public:
    virtual ~E2D30Holder();

    char unk08[0x20];    // 08
    void* owner;         // 28
    char unk30[0x08];    // 30
    int32_t state;       // 38
};

// A list of items.
struct E2D30List {
    E2D30Item** data;     // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    ~E2D30List()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

extern void* DAT_1458cf080;  // the manager that unregisters items

void TESDataHandler_ReleaseForm(void* manager, void* item);  // unregisters an item

// src: reasoned name (deletes a holder's items; the real name is not known yet).
// Unregisters and deletes every item of the list and empties it; for a holder in a state below 2, also unregisters
// and deletes the holder and destroys and frees the list. Returns 1.
uint32_t TESQuest_ClearArraysFunctor_op_call(void* unused, E2D30Holder* holder, E2D30List* list)
{
    if (list) {
        E2D30Item** it = list->size == 0 ? 0 : list->data;
        E2D30Item** end = list->size == 0 ? 0 : list->data + list->size;
        for (; it != end; ++it) {
            E2D30Item* item = *it;
            if (item) {
                TESDataHandler_ReleaseForm(DAT_1458cf080, item);
                item->owner = NULL;
                delete item;
            }
        }
        if (list->data) {
            BSTArrayHeapAllocator_Deallocate(list);
            list->size = 0;
        }
    }
    if (holder && holder->state < 2) {
        TESDataHandler_ReleaseForm(DAT_1458cf080, holder);
        holder->owner = NULL;
        delete holder;
        if (list) {
            list->~E2D30List();
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.MemoryManager_Deallocate(list, false);
        }
    }
    return 1;
}
}   // namespace f4m_1405e2d30

// @f4 0x1405e2ed0
// <lambda_6cb16139da9c46cb1badafdf8a6f295f>::operator()   aiprocess.h:1380
namespace f4m_1405e2ee0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_6cb16139_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1405e2ee0

// @f4 0x1405e2f00
// <lambda_8a185714ff8a55582405ecb1b92c1b0a>::operator()   aiprocess.h:1395
namespace f4m_1405e2f10 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_8a185714_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_1405e2f10

// @f4 0x1405e2f20
// QuestStatus::`anonymous namespace'::QEventSource   tesquest.cpp:127
namespace f4m_1405e2f30 {
struct QueueLock
{
    union
    {
        struct
        {
            volatile uint32_t owner;
            uint32_t depth;
        };
        volatile uint64_t state;
    };

    void Initialize()
    {
        owner = 0;
        depth = 0;
        (void)state;
    }
};

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);
int atexit_f(void (*cleanup)());
void QEventSource_2_destroy_evtSource();

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

struct WorkQueues
{
    QueueLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;
};

extern WorkQueues evtSource_f;
extern uint32_t DAT_1459db0f8;

WorkQueues* QuestStatus_QEventSource()
{
    if (!(DAT_1459db0f8 & 1))
    {
        DAT_1459db0f8 |= 1;
        evtSource_f.lock.Initialize();
        evtSource_f.pending.Initialize();
        evtSource_f.running.Initialize();
        evtSource_f.completed.Initialize();
        evtSource_f.stopped = false;
        atexit_f(QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_1405e2f30

// @f4 0x1405e2fc0
// TESQuestEvent::`anonymous namespace'::QEventSource   tesquest.cpp:154
namespace f4m_1405e2fd0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1405e2fd0 {
public:
    BSTEventSource_1405e2fd0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_1459db158;
extern BSTEventSource_1405e2fd0 evtSource_2;
void QEventSource_2_destroy_evtSource_2();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_1405e2fd0* GetEventSource_1405e2fd0()
{
    if (!(DAT_1459db158 & 1)) {
        DAT_1459db158 |= 1;
        evtSource_2.BSTEventSource_1405e2fd0::BSTEventSource_1405e2fd0();
        atexit_f(QEventSource_2_destroy_evtSource_2);
    }
    return &evtSource_2;
}
}   // namespace f4m_1405e2fd0

// @f4 0x1405e3060
// `anonymous namespace'::UpdateQuestJob   tesquest.cpp:205
namespace f4m_1405e3070 {
void TESQuest_StartOrEndScenes(void*);
void TESQuest_RunActiveScenes(void*);

void UpdateQuestJob_f(void* object)
{
    if (object != 0) {
        TESQuest_StartOrEndScenes(object);
        TESQuest_RunActiveScenes(object);
    }
}
}   // namespace f4m_1405e3070

// @f4 0x1405e3090
// `anonymous namespace'::ClearConditionsCache   tesquest.cpp:1112
namespace f4m_1405e30a0 {
struct Array { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern Array DAT_1459db068;
void BSTArray_ForEach(Array*, void**);
void ClearConditionsCache_f()
{
    void* input;
    BSTArray_ForEach(&DAT_1459db068, &input);
    if (DAT_1459db068.allocator.data) {
        DAT_1459db068.allocator.Deallocate();
        DAT_1459db068.base.size = 0;
    }
}
}   // namespace f4m_1405e30a0

// @f4 0x1405e30d0
// <lambda_cb75554cda61aad62a815b3f5d46286e>::operator()   tesquest.cpp:1494
namespace f4m_1405e30e0 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual unsigned __int64 V7();
	char pad08[0x14];
	unsigned int u1c;
};

void BGSBaseAlias_DetachFromAlias(Arg1*, unsigned __int64);
void BGSBaseAlias_UpdateLinkedAliases(Arg1*);

unsigned int lambda_cb75554c_op_call(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	if (((unsigned char)(apArg1->u1c >> 0x14) & 1))
	{
	unsigned __int64 r0 = apArg1->V7();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BGSBaseAlias_DetachFromAlias(apArg1, v0);
	}
	}
	BGSBaseAlias_UpdateLinkedAliases(apArg1);
	}
	return 1;
}
}   // namespace f4m_1405e30e0

// @f4 0x1405e3120
// <lambda_cb75554cda61aad62a815b3f5d46286e>::<helper_func_cdecl>   tesquest.cpp:1509
namespace f4m_1405e3130 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual unsigned __int64 V7();
	char pad08[0x14];
	unsigned int u1c;
};

void BGSBaseAlias_DetachFromAlias(Object*, unsigned __int64);
void BGSBaseAlias_UpdateLinkedAliases(Object*);

unsigned int lambda_cb75554c(Object* apThis)
{
	if (apThis)
	{
	if (((unsigned char)(apThis->u1c >> 0x14) & 1))
	{
	unsigned __int64 r0 = apThis->V7();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BGSBaseAlias_DetachFromAlias(apThis, v0);
	}
	}
	BGSBaseAlias_UpdateLinkedAliases(apThis);
	}
	return 1;
}
}   // namespace f4m_1405e3130

// @f4 0x1405e3180
// <lambda_70f841fb9da9444230baebd0b11ce1ca>::operator()   tesquest.cpp:1519
namespace f4m_1405e3190 {
// Resolves the object referenced by a3.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* source, void** out);
// Applies the queued id to the object.  src: reasoned name
extern "C" void TESObjectCELL_RemoveReference(void* owner, uint32_t* id);
// Runs the flush/notify work.  src: reasoned name
extern "C" void TESObjectREFR_SetLinkedRef(void* object, int a, int b);
// Finishes the operation on a3.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_Destroy(void* source);

// Reference-counted header at object + 0x20.  src: reasoned name
struct RefHeader {
    void** vtbl;        // +0
    volatile long refs; // +8
};

// Resolved object.  src: reasoned name
struct Obj {
    char pad000[0x10];
    uint32_t flags;     // +0x10
    char pad014[0xa4];
    void* fieldb8;      // +0xb8
};

// Flushes the queued reference and releases it.  src: reasoned name
int lambda_70f841fb_op_call(void* a1, void* a2, void* a3)
{
    void* object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(a3, &object);
    if (!object)
        return 1;

    Obj* obj = (Obj*)object;
    uint8_t bit = (uint8_t)(obj->flags >> 14) & 1;
    if (bit != 0) {
        if (obj->fieldb8) {
            uint32_t id = *(uint32_t*)a3;
            TESObjectCELL_RemoveReference(obj->fieldb8, &id);
        }
        TESObjectREFR_SetLinkedRef(obj, 0, 0);
        BSPointerHandleManagerInterface_Destroy(a3);
    }

    RefHeader* header = (RefHeader*)((char*)obj + 0x20);
    if ((_InterlockedDecrement(&header->refs) & 0x3ff) == 0) {
        void** vtbl = header->vtbl;
        ((void (*)(RefHeader*))vtbl[1])(header);
    }
    return 1;
}
}   // namespace f4m_1405e3190

// @f4 0x1405e3220
// <lambda_70f841fb9da9444230baebd0b11ce1ca>::<helper_func_cdecl>   tesquest.cpp:1532
namespace f4m_1405e3230 {
extern "C" {
    void lambda_70f841fb_op_call(void* param_rcx, uint32_t param_rdx, void* param_r8);
}

void lambda_70f841fb(uint32_t param_rcx, uint32_t* param_rdx)
{
    uint32_t param_eax = *param_rdx;
    uint32_t param_ecx_zero = 0;
    uint32_t param_r8_val = param_eax;

    lambda_70f841fb_op_call((void*)(uintptr_t)param_ecx_zero, param_rcx, &param_r8_val);
}
}   // namespace f4m_1405e3230

// @f4 0x1405e32c0
// <lambda_eee2d8e3b635cc29d26b552b26d00577>::operator()   tesquest.cpp:2030
namespace f4m_1405e32d0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct ReserveEntry {
    unsigned int uiKey;
    unsigned int uiValue;
    ReserveEntry* pNext;
};

struct NoOpPreviousValueFunctor {
};

class ReserveTable {
public:
    __declspec(noalias) bool BSTScatterTableKernel_SetAt(ReserveEntry* apEntries, unsigned int auiHash, const unsigned int& auiKey, const unsigned int& auiValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_2();

    static unsigned int CalcHash(unsigned int auiKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return uiHash;
    }

    ReserveEntry* Find(unsigned int auiKey)
    {
        unsigned int uiHash = CalcHash(auiKey);
        ReserveEntry* pResult = 0;
        if (pEntries) {
            ReserveEntry* pProbe = &pEntries[uiHash & (uiSize - 1)];
            if (pProbe && pProbe->pNext) {
                do {
                    if (pProbe->uiKey == auiKey) {
                        pResult = pProbe;
                        break;
                    }
                    pProbe = pProbe->pNext;
                } while (pProbe && pProbe != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int auiKey, unsigned int& auiValue)
    {
        ReserveEntry* pEntry = Find(auiKey);
        if (pEntry) {
            auiValue = pEntry->uiValue;
            return true;
        }
        return false;
    }

    __forceinline void SetAt(const unsigned int& auiKey, const unsigned int& auiValue)
    {
        NoOpPreviousValueFunctor kFunctor;
        unsigned int uiHash = CalcHash(auiKey);
        while (!BSTScatterTableKernel_SetAt(pEntries, uiHash, auiKey, auiValue, kFunctor))
            BSTScatterTableBase_Rehash_2();
    }

    __forceinline void Remove(unsigned int auiKey)
    {
        unsigned int uiHash = CalcHash(auiKey);
        if (!pEntries)
            return;
        ReserveEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
        if (!pEntry->pNext)
            return;
        ReserveEntry* pPrev = 0;
        do {
            if (pEntry->uiKey == auiKey) {
                ReserveEntry* pNext = pEntry->pNext;
                if (pNext == pSentinel) {
                    if (pPrev)
                        pPrev->pNext = pSentinel;
                    pEntry->pNext = 0;
                } else {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(ReserveEntry), pNext, sizeof(ReserveEntry));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
    }

    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int unk0c;
    ReserveEntry* pSentinel;
    void* unk18;
    ReserveEntry* pEntries;
};

extern ReserveTable DAT_143715a28;

struct ReserveLambda {
    bool* pbAdd;
    void lambda_eee2d8e3_op_call(unsigned int auiReserveID);
};

// src: PC_PDB_2019 0x1405e32d0
void ReserveLambda::lambda_eee2d8e3_op_call(unsigned int auiReserveID)
{
    if (auiReserveID) {
        if (*pbAdd) {
            unsigned int uireservecount = 0;
            DAT_143715a28.GetAt(auiReserveID, uireservecount);
            ++uireservecount;
            DAT_143715a28.SetAt(auiReserveID, uireservecount);
        } else {
            unsigned int uireservecount;
            if (DAT_143715a28.GetAt(auiReserveID, uireservecount) && uireservecount && --uireservecount)
                DAT_143715a28.SetAt(auiReserveID, uireservecount);
            else
                DAT_143715a28.Remove(auiReserveID);
        }
    }
}
}   // namespace f4m_1405e32d0

// @f4 0x1405e35b0
// <lambda_efb4f76737841a67c25d2be417817c0d>::operator()   tesquest.cpp:2067
namespace f4m_1405e35c0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" void lambda_eee2d8e3_op_call(void* self, uint32_t id);

struct Cls_1405e35c0 {
    void* unk00;
};

struct RefCountBase_1405e35c0 {
    void* vtable;
    volatile long refCount;
};

extern "C" int lambda_efb4f767_op_call(Cls_1405e35c0* self, void* a)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        uint32_t id = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x14);
        lambda_eee2d8e3_op_call(self->unk00, id);
        RefCountBase_1405e35c0* rc = reinterpret_cast<RefCountBase_1405e35c0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = reinterpret_cast<void**>(rc->vtable);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_1405e35c0

// @f4 0x1405e36c0
// `anonymous namespace'::FindCacheForConditions   tesquest.cpp:2591
namespace f4m_1405e36d0 {
struct Object_1405e36d0
{
    void* unk00;                 
};

extern Object_1405e36d0** DAT_1459db068;
extern uint32_t DAT_1459db078;

extern bool TESCondition_Compare(void* object, void* value);

Object_1405e36d0* FindCacheForConditions_f(void* object)
{
    Object_1405e36d0* result = 0;
    if (object != 0) {
        uint32_t count = DAT_1459db078;
        for (uint32_t index = 0; index < count; ++index) {
            if (result != 0)
                break;
            if (!TESCondition_Compare(object, DAT_1459db068[index]->unk00))
                result = DAT_1459db068[index];
        }
    }
    return result;
}
}   // namespace f4m_1405e36d0

// @f4 0x1405e3880
// `anonymous namespace'::MaxInitialHelper   tesquest.cpp:2834
namespace f4m_1405e3890 {
// src: PC_PDB_2019 0x1405e3890
// `anonymous namespace'::MaxInitialHelper (Shared/TESForms/Character/TESQuest.cpp): how many references a
// ref-collection alias takes when the quest starts (its max initial fill, or every valid one), with room made
// for them in the output array.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }
    bool operator!=(const BSFixedString& arRHS) const { return pData != arRHS.pData; }

    const char* pData;
};

// src: PC_PDB_2019 (BGSBaseAlias, reduced)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(void* apFile);
    virtual void InitItem(void* apOwner);
    virtual const BSFixedString& QType() const;
};

// src: PC_PDB_2019 (BGSRefAlias, reduced)
class BGSRefAlias : public BGSBaseAlias
{
public:
    char unk08[0x48 - 0x08];
};

// src: PC_PDB_2019 (BGSRefCollectionAlias, reduced)
class BGSRefCollectionAlias : public BGSRefAlias
{
public:
    unsigned char ucMaxInitialFillCount;
};

// BGSRefCollectionAlias type name
extern const BSFixedString BGSRefAlias_CollType;

class TESObjectREFR;

// src: PC_PDB_2019 (BSTSmallArray<ObjectRefHandle, 1>)
class ObjectRefHandleSmallArray;

// AllocateSufficient<ObjectRefHandle, BSTSmallArrayHeapAllocator<4> >
void AllocateSufficient_f(ObjectRefHandleSmallArray& arArray, unsigned int auiCount);

namespace
{
    unsigned int MaxInitialHelper(BGSRefAlias* apAlias, unsigned int auiValidCount, ObjectRefHandleSmallArray* apOutRefA)
    {
        unsigned int uiMaxInitial = 1;
        if (auiValidCount && apAlias)
        {
            const BSFixedString& kType = apAlias->QType();
            if (kType == BGSRefAlias_CollType && apOutRefA)
            {
                uiMaxInitial = static_cast<BGSRefCollectionAlias*>(apAlias)->ucMaxInitialFillCount;
                if (!uiMaxInitial)
                    uiMaxInitial = auiValidCount;
                AllocateSufficient_f(*apOutRefA, uiMaxInitial < auiValidCount ? uiMaxInitial : auiValidCount);
            }
        }
        return uiMaxInitial;
    }
}
}   // namespace f4m_1405e3890

// @f4 0x1405e3920
// <lambda_41724be00e3fa78d8b2ef360ed3df609>::operator()   tesquest.cpp:3073
namespace f4m_1405e3930 {
struct HandleArray : BSScrapArrayAllocator, BSTArrayBase {
    void push_back(const uint32_t& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (static_cast<uint32_t*>(data) + index) uint32_t(item);
    }
};

struct RefPointer {
    TESObjectREFR* object;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, RefPointer& out);

struct FilterContext {
    TESObjectREFR* ref;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    uint8_t unk64;

    FilterContext* ConditionCheckParams_ctor();
    void ConditionCheckParams_InitFromForm(TESForm* form);
};

struct FilterList {
    void* first;

    bool TESCondition_IsTrue(FilterContext& context);
};

struct FilterOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    FilterList* filters;
};

struct CollectHandlesFunctor {
    FilterOwner** owner;
    TESForm* form;
    HandleArray* handles;

    int lambda_41724be0_op_call(const uint32_t& handle);
};

int CollectHandlesFunctor::lambda_41724be0_op_call(const uint32_t& handle)
{
    bool add = true;
    FilterList* filters = (*owner)->filters;
    if (filters && filters->first) {
        FilterContext context;
        context.ConditionCheckParams_ctor();
        RefPointer ref = { 0 };
        BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
        context.ref = ref.object;
        RefPointer held = ref;
        context.ConditionCheckParams_InitFromForm(form);
        if (!(*owner)->filters->TESCondition_IsTrue(context))
            add = false;
        if (held.object)
            held.object->DecRefCount();
    }
    if (add)
        handles->push_back(handle);
    return 1;
}
}   // namespace f4m_1405e3930

// @f4 0x1405e3ed0
// <lambda_cfce860408249e45e758144a5a413bba>::operator()   tesquest.cpp:5801
namespace f4m_1405e3ee0 {
uint64_t BGSSaveGameBuffer_SaveFormID(uint64_t, uint32_t, uint32_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint32_t lambda_cfce8604_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value201);
    BGSSaveGameBuffer_SaveFormID(value231, value151, 0);
    const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg3);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value391);
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(value421 + 0x14);
    const uint32_t value511 = *reinterpret_cast<const uint32_t*>(value421 + 0x10);
    if (!((value451 + 4) <= value511)) {
        BGSSaveGameBuffer_ExpandBuffer(value421, (value451 + 4));
    }
    const uint32_t value661 = *reinterpret_cast<const uint32_t*>(value421 + 0x14);
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value421 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value661) + value691) = value371;
    *reinterpret_cast<uint32_t*>(value421 + 0x14) = (value451 + 4);
    return 1;
}
}   // namespace f4m_1405e3ee0

// @f4 0x1405e40c0
// <lambda_5b4d7653ebb31ef07cbd58b968724462>::operator()   tesquest.cpp:5929
namespace f4m_1405e40d0 {
class TESForm;

// src: PC_PDB_2019 (BGSLocation, a form)
class BGSLocation;

// src: PC_PDB_2019 (BGSSaveGameBuffer, 24 bytes: the buffer at 0x8, its size at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&Buffer[iBufferPosition]) = kValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* Buffer;                      // 0x08 (BGSSaveLoadBuffer)
    unsigned int iBufferSize;          // 0x10
    unsigned int iBufferPosition;      // 0x14
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The captures of the quest's lambda that saves each id and location pair: the save buffer.
struct SaveIDLocationClosure
{
    BGSSaveGameBuffer* pSaveGameBuffer;
};

// Saves one entry: its id, then the location's form id (the lambda's body; the closure is its first parameter).
// src: PC_PDB_2019 0x1405e40d0
BSContainer::ForEachResult lambda_5b4d7653_op_call(const SaveIDLocationClosure* apClosure, unsigned int auiID, BGSLocation* apLoc)
{
    apClosure->pSaveGameBuffer->SaveData(auiID);
    apClosure->pSaveGameBuffer->SaveFormID(reinterpret_cast<const TESForm*>(apLoc), 0);
    return BSContainer::Continue;
}
}   // namespace f4m_1405e40d0

// @f4 0x1405e4140
// <lambda_8ecbb0c9928d9f1de62f0cef591eea00>::operator()   tesquest.cpp:6203
namespace f4m_1405e4150 {
class DispatchInterface1405e4150_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSBaseAlias_LinkToAlias(uint64_t, uint64_t);

uint32_t lambda_8ecbb0c9_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    if ((static_cast<uint8_t>((value1 >> 0x14)) & 1) == 0) {
        return 1;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1405e4150_1e*>(arg2)->Invoke();
    if (callResult1 == 0) {
        return 1;
    }
    BGSBaseAlias_LinkToAlias(arg2, callResult1);
    return 1;
}
}   // namespace f4m_1405e4150

// @f4 0x1405e4190
// <lambda_8ecbb0c9928d9f1de62f0cef591eea00>::<helper_func_cdecl>   tesquest.cpp:6215
namespace f4m_1405e41a0 {
class DispatchInterface1405e41a0_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSBaseAlias_LinkToAlias(uint64_t, uint64_t);

uint32_t lambda_8ecbb0c9(uint64_t arg1)
{
    if (arg1 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
    if ((static_cast<uint8_t>((value1 >> 0x14)) & 1) == 0) {
        return 1;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1405e41a0_1b*>(arg1)->Invoke();
    if (callResult1 == 0) {
        return 1;
    }
    BGSBaseAlias_LinkToAlias(arg1, callResult1);
    return 1;
}
}   // namespace f4m_1405e41a0

// @f4 0x1405e41e0
// <lambda_2c04837f51d7f4466d1e8aeddc1a2de5>::operator()   tesquest.cpp:6229
namespace f4m_1405e41f0 {
uint64_t TESQuest_FreeAllChildData(uint64_t, uint32_t);
uint64_t BGSStoryTeller_GetIsQuestStarted(uint64_t);

extern uint64_t DAT_1458d0778;

uint32_t lambda_2c04837f_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2 + 0xf4);
    if ((static_cast<uint8_t>((static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value1)))) >> 15)) & 1) == 0) {
        return 1;
    }
    if ((static_cast<uint8_t>((static_cast<uint16_t>(static_cast<uint32_t>(value1)) >> 14)) & 1) != 0) {
        const uint64_t callResult1 = TESQuest_FreeAllChildData(arg2, 0);
        return 1;
    }
    const uint64_t value2 = DAT_1458d0778;
    const uint64_t callResult1 = BGSStoryTeller_GetIsQuestStarted(value2);
    if (static_cast<uint8_t>(callResult1) != 0) {
        return 1;
    }
    TESQuest_FreeAllChildData(arg2, 0);
    return 1;
}
}   // namespace f4m_1405e41f0

// @f4 0x1405e4230
// <lambda_2c04837f51d7f4466d1e8aeddc1a2de5>::<helper_func_cdecl>   tesquest.cpp:6236
namespace f4m_1405e4240 {
extern void* DAT_1458d0778;

bool BGSStoryTeller_GetIsQuestStarted(void* manager, void* object);
void TESQuest_FreeAllChildData(void* object, int flag);

struct FlaggedObject_1405e4240 {
    char unk00[0xf4];
    uint16_t flags;
};

int lambda_2c04837f(FlaggedObject_1405e4240* object)
{
    uint16_t flags = object->flags;

    if ((uint8_t)(flags >> 15) & 1) {
        if (!((uint8_t)(flags >> 14) & 1)) {
            if (BGSStoryTeller_GetIsQuestStarted(DAT_1458d0778, object))
                return 1;
        }
        TESQuest_FreeAllChildData(object, 0);
    }
    return 1;
}
}   // namespace f4m_1405e4240

// @f4 0x1405e42b0
// <lambda_9b9616e65934704d15cb10dcd56e6c4b>::operator()   tesquest.cpp:6459
namespace f4m_1405e42c0 {
struct TESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;   // 0x1a
    uint8_t unk1b[0xf4 - 0x1b];
    uint16_t flagsF4;   // 0xf4, bit 15: excluded

    bool IsExcluded() const { return (flagsF4 >> 15) & 1; }
};

// BSScrapArray<TESForm*>.
struct FormScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    TESForm** items() const { return static_cast<TESForm**>(data); }
};

struct FormFilter;

extern FormFilter* DAT_1458d0778;

bool BGSStoryTeller_GetIsQuestStarted(FormFilter* filter, TESForm* form);

// Collector callback state.
struct FormCollector
{
    FormScrapArray* forms;

    uint32_t lambda_9b9616e6_op_call(TESForm* form);
};

// Collects forms of type 0x50 that pass the filter and are not excluded; always continues the walk.
uint32_t FormCollector::lambda_9b9616e6_op_call(TESForm* form)
{
    if (form && form->formType == 0x50 && BGSStoryTeller_GetIsQuestStarted(DAT_1458d0778, form) && !form->IsExcluded())
    {
        FormScrapArray* array = forms;
        uint32_t capacity = array->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        uint32_t index = array->AddUninitialized(functor, capacity, sizeof(TESForm*));
        if (index != (uint32_t)-1)
            new (&array->items()[index]) TESForm*(form);
    }
    return 1;
}
}   // namespace f4m_1405e42c0

// @f4 0x1405e4380
// <lambda_f9d9086a29b20642b30d85012146fa8d>::operator()   tesquest.cpp:6484
namespace f4m_1405e4390 {
// 120 B: flagged iteration over a header-indirect pointer array: the header and
// its count/items are re-read every iteration (the callee may modify them).
struct E {
    unsigned char pad[0xF4];
    unsigned short flagsF4;
};

struct H {
    unsigned char pad0[8];
    E** items;
    unsigned char pad10[8];
    unsigned int count18;
};

struct S {
    H* hdr;
    void* field8;
};

extern void TESQuest_LoadAllChildDataFromFile(E* e, void* arg2, void* field8);

// src: reasoned name (flagged per-element dispatch)
int lambda_f9d9086a_op_call(S* self, void* arg2)
{
    for (unsigned i = 0; i < self->hdr->count18; ++i) {
        E* e = self->hdr->items[i];
        TESQuest_LoadAllChildDataFromFile(e, arg2, self->field8);
        e->flagsF4 |= 0x8000;
    }
    return 1;
}
}   // namespace f4m_1405e4390

// @f4 0x1405e4400
// <lambda_7d47fbdd9a8504bed856d3d07d0aebe7>::operator()   tesquest.cpp:6516
namespace f4m_1405e4410 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64);

unsigned int lambda_7d47fbdd_op_call(void*, Arg1* apArg1)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame);
	apArg1->u10 = apArg1->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4410

// @f4 0x1405e4430
// <lambda_7d47fbdd9a8504bed856d3d07d0aebe7>::<helper_func_cdecl>   tesquest.cpp:6516
namespace f4m_1405e4440 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64, Object*);

unsigned int lambda_7d47fbdd(Object* apThis)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame, apThis);
	apThis->u10 = apThis->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4440

// @f4 0x1405e4470
// <lambda_47d8dd0d248f647cbc441d21f8e31a97>::operator()   tesquest.cpp:6523
namespace f4m_1405e4480 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64);

unsigned int lambda_47d8dd0d_op_call(void*, Arg1* apArg1)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame);
	apArg1->u10 = apArg1->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4480

// @f4 0x1405e44a0
// <lambda_47d8dd0d248f647cbc441d21f8e31a97>::<helper_func_cdecl>   tesquest.cpp:6523
namespace f4m_1405e44b0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64, Object*);

unsigned int lambda_47d8dd0d(Object* apThis)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame, apThis);
	apThis->u10 = apThis->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e44b0

// @f4 0x1405e44e0
// <lambda_58211eaf473454fd99244719eee1abb8>::operator()   tesquest.cpp:6575
namespace f4m_1405e44f0 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64);

unsigned int lambda_58211eaf_op_call(void*, Arg1* apArg1)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame);
	apArg1->u10 = apArg1->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e44f0

// @f4 0x1405e4510
// <lambda_58211eaf473454fd99244719eee1abb8>::<helper_func_cdecl>   tesquest.cpp:6580
namespace f4m_1405e4520 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64, Object*);

unsigned int lambda_58211eaf(Object* apThis)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame, apThis);
	apThis->u10 = apThis->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4520

// @f4 0x1405e4550
// <lambda_64fa20a531dfdd26967455cada768658>::operator()   tesquest.cpp:6582
namespace f4m_1405e4560 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64);

unsigned int lambda_64fa20a5_op_call(void*, Arg1* apArg1)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame);
	apArg1->u10 = apArg1->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4560

// @f4 0x1405e4580
// <lambda_64fa20a531dfdd26967455cada768658>::<helper_func_cdecl>   tesquest.cpp:6587
namespace f4m_1405e4590 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64, Object*);

unsigned int lambda_64fa20a5(Object* apThis)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame, apThis);
	apThis->u10 = apThis->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4590

// @f4 0x1405e45c0
// <lambda_b1cbd501a76db0d4d2f82520aeb0708f>::operator()   tesquest.cpp:6700
namespace f4m_1405e45d0 {
extern void* pSaveLoadGame;
void BGSSaveLoadGame_UnloadForm(void*, void*, int);

int lambda_b1cbd501_op_call(void* apArg1, void* apArg2)
{
    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, apArg2, 0);
    return 1;
}
}   // namespace f4m_1405e45d0

// @f4 0x1405e45f0
// <lambda_b1cbd501a76db0d4d2f82520aeb0708f>::<helper_func_cdecl>   tesquest.cpp:6704
namespace f4m_1405e4600 {
extern void* pSaveLoadGame;
void BGSSaveLoadGame_UnloadForm(void*, void*, int);

int lambda_b1cbd501(void* apArg1)
{
    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, apArg1, 0);
    return 1;
}
}   // namespace f4m_1405e4600

// @f4 0x1405e4630
// <lambda_4b4612593568fd72f4d48566de063748>::operator()   tesquest.cpp:6706
namespace f4m_1405e4640 {
extern void* pSaveLoadGame;
void BGSSaveLoadGame_UnloadForm(void*, void*, int);

int lambda_4b461259_op_call(void* apArg1, void* apArg2)
{
    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, apArg2, 0);
    return 1;
}
}   // namespace f4m_1405e4640

// @f4 0x1405e4660
// <lambda_4b4612593568fd72f4d48566de063748>::<helper_func_cdecl>   tesquest.cpp:6710
namespace f4m_1405e4670 {
extern void* pSaveLoadGame;

void BGSSaveLoadGame_UnloadForm(void*, void*, int);

uint32_t lambda_4b461259(void* object)
{
    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, object, 0);
    return 1;
}
}   // namespace f4m_1405e4670

// @f4 0x1405e46b0
// <lambda_d90fba811f1c37d739d2bbabb21152e7>::operator()   tesquest.cpp:6729
namespace f4m_1405e46c0 {
extern "C" void TESDataHandler_ReleaseForm(void* self);
extern "C" void* DAT_1458cf080;
extern "C" void* pPlayer;

struct Cls_1405e46c0 {
    void** vtable;
    uint8_t unk08[0xa0];
    void* unk_a8;
    void* unk_b0;
};

extern "C" int lambda_d90fba81_op_call(void* self, Cls_1405e46c0* obj, uint8_t* out)
{
    if (obj != nullptr && obj->unk_b0 != nullptr) {
        TESDataHandler_ReleaseForm(DAT_1458cf080);
        obj->unk_a8 = nullptr;
        void* rax = pPlayer;
        if (rax != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xd70) == obj) {
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xd70) = nullptr;
        }
        void** vtbl = obj->vtable;
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(obj, 1);
        *out = 1;
    }
    return 1;
}
}   // namespace f4m_1405e46c0

// @f4 0x1405e4770
// <lambda_b4b4c465d8feead620da650cac38b076>::operator()   tesquest.cpp:7070
namespace f4m_1405e4780 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual unsigned __int64 V7();
	char pad08[0x14];
	unsigned int u1c;
};

void BGSBaseAlias_LinkToAlias(Arg1*, unsigned __int64);
void BGSBaseAlias_UpdateLinkedAliases(Arg1*);

unsigned int lambda_b4b4c465_op_call(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	if (((unsigned char)(apArg1->u1c >> 0x14) & 1))
	{
	unsigned __int64 r0 = apArg1->V7();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BGSBaseAlias_LinkToAlias(apArg1, v0);
	}
	}
	BGSBaseAlias_UpdateLinkedAliases(apArg1);
	}
	return 1;
}
}   // namespace f4m_1405e4780

// @f4 0x1405e47c0
// <lambda_b4b4c465d8feead620da650cac38b076>::<helper_func_cdecl>   tesquest.cpp:7085
namespace f4m_1405e47d0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual unsigned __int64 V7();
	char pad08[0x14];
	unsigned int u1c;
};

void BGSBaseAlias_LinkToAlias(Object*, unsigned __int64);
void BGSBaseAlias_UpdateLinkedAliases(Object*);

unsigned int lambda_b4b4c465(Object* apThis)
{
	if (apThis)
	{
	if (((unsigned char)(apThis->u1c >> 0x14) & 1))
	{
	unsigned __int64 r0 = apThis->V7();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BGSBaseAlias_LinkToAlias(apThis, v0);
	}
	}
	BGSBaseAlias_UpdateLinkedAliases(apThis);
	}
	return 1;
}
}   // namespace f4m_1405e47d0

// @f4 0x1405e4820
// <lambda_f52152e578b259609f765d07e3b9f473>::operator()   tesquest.cpp:7538
namespace f4m_1405e4830 {
uint64_t BGSScene_StartOrEndScene(uint64_t);

extern uint64_t DAT_1458d0898;

uint32_t lambda_f52152e5_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    if ((value1 & 1) == 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458d0898;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x1e0);
    if (value3 <= 0) {
        const uint64_t callResult1 = BGSScene_StartOrEndScene(arg2);
        return 1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb8);
    if ((static_cast<uint8_t>((value4 >> 8)) & 1) == 0) {
        return 1;
    }
    const uint64_t callResult1 = BGSScene_StartOrEndScene(arg2);
    return 1;
}
}   // namespace f4m_1405e4830

// @f4 0x1405e4870
// <lambda_f52152e578b259609f765d07e3b9f473>::<helper_func_cdecl>   tesquest.cpp:7547
namespace f4m_1405e4880 {
uint64_t BGSScene_StartOrEndScene();

extern uint64_t DAT_1458d0898;

uint32_t lambda_f52152e5(uint64_t arg1)
{
    if (arg1 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
    if ((value1 & 1) == 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458d0898;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x1e0);
    if (value3 <= 0) {
        const uint64_t callResult1 = BGSScene_StartOrEndScene();
        return 1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb8);
    if ((static_cast<uint8_t>((value4 >> 8)) & 1) == 0) {
        return 1;
    }
    const uint64_t callResult1 = BGSScene_StartOrEndScene();
    return 1;
}
}   // namespace f4m_1405e4880

// @f4 0x1405e48d0
// <lambda_fc6c46d61a38d2d277b13d35c164ada2>::operator()   tesquest.cpp:7676
namespace f4m_1405e48e0 {
// The manager pointer.  src: reasoned name
extern "C" void* DAT_1458cf080;

// The object handler.  src: traced callee
extern "C" void TESDataHandler_ReleaseForm(void* pManager, void* pObject);

// The object's vtable; slot 0 releases the object.  src: reasoned name
struct ObjectVtbl {
    void (*Delete)(void* pSelf, uint32_t uFlags);   // +0x00
};

// The object being released.  src: reasoned name
struct Object {
    ObjectVtbl* m_pVTable;   // +0x00
    uint8_t m_pad08[0x38];
    void* m_pField40;        // +0x40
};

// Notifies the manager and releases the object.  src: reasoned name
uint32_t lambda_fc6c46d6_op_call(void* self, Object* pObject)
{
    if (pObject) {
        TESDataHandler_ReleaseForm(DAT_1458cf080, pObject);

        void** pField40 = &pObject->m_pField40;
        *pField40 = 0;

        pObject->m_pVTable->Delete(pObject, 1);
    }

    return 1;
}
}   // namespace f4m_1405e48e0

// @f4 0x1405e4920
// <lambda_fc6c46d61a38d2d277b13d35c164ada2>::<helper_func_cdecl>   tesquest.cpp:7684
namespace f4m_1405e4930 {
struct TESForm
{
  virtual ~TESForm();

  uint8_t pad[0x38];
  uint64_t unk40;
};

extern uint64_t DAT_1458cf080;
extern void TESDataHandler_ReleaseForm(uint64_t, uint64_t);

uint64_t lambda_fc6c46d6(TESForm *form)
{
  if (form) {
    TESDataHandler_ReleaseForm(DAT_1458cf080, (uint64_t)(form));
    form->unk40 = 0;
    delete form;
  }
  return 1;
}
}   // namespace f4m_1405e4930

// @f4 0x1405e4990
// <lambda_aeacf5cd01f8cf3be97d2cc632c01efc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405e49a0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_aeacf5cd_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405e49a0

// @f4 0x1405e4a10
// <lambda_2969ffcb99e6db3fd51ba90ef5718e05>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405e4a20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2969ffcb_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405e4a20

// @f4 0x1405e4aa0
// <lambda_a43c9fcf9fcdff8fffb947c68b48fada>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405e4ab0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_a43c9fcf_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405e4ab0

// @f4 0x1405e4ac0
// <lambda_a43c9fcf9fcdff8fffb947c68b48fada>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405e4ad0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_a43c9fcf(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405e4ad0

// @f4 0x1405e4b10
// <lambda_24378ab729d72e9163cedd68715f991e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405e4b20 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_24378ab7_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405e4b20

// @f4 0x1405e4b60
// <lambda_24378ab729d72e9163cedd68715f991e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405e4b70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_24378ab7(ManagedObject* const& object)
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
}   // namespace f4m_1405e4b70

// @f4 0x1405e4c40
// <lambda_d04e885fff61592607bea83af7096f86>::operator()   aiprocess.h:1441
namespace f4m_1405e4c50 {
class TESForm;
class FormEntryArray;

struct FormEntry1405e4c50 {
    TESForm* form;
};

struct FormTypeCollector1405e4c50 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add_2(FormEntryArray* output, const FormEntry1405e4c50* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1405e4c50(FormTypeCollector1405e4c50* collector, const FormEntry1405e4c50& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add_2(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1405e4c50

// @f4 0x1405e4c80
// <lambda_43fb9fa4e039d2e0ced452287ab7ffa5>::operator()   aiprocess.h:1453
namespace f4m_1405e4c90 {
void BSTArray_Add_3(void* apArg1);

int lambda_43fb9fa4_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_1405e4c90

// @f4 0x1405e4d40
// <lambda_2b5bf754f1aac2003c8fe0510ae5ab09>::operator()   bgslocation.h:376
namespace f4m_1405e4d50 {
uint64_t TESQuest_CanRefBeAlias(uint64_t, uint32_t, uint32_t, uint32_t, uint8_t);
uint64_t BSTArray_Add_4(uint64_t, uint64_t);

uint32_t lambda_2b5bf754_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value181) = value151;
    const uint32_t value271 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value301 + 0x8) = value271;
    const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value371 + 0x8);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value411);
    if (!(value481 != value441)) {
        const uint8_t value531 = *reinterpret_cast<const uint8_t*>(value371 + 0x1b);
        const uint8_t value571 = *reinterpret_cast<const uint8_t*>(value371 + 0x1a);
        const uint8_t value621 = *reinterpret_cast<const uint8_t*>(value371 + 0x19);
        const uint8_t value671 = *reinterpret_cast<const uint8_t*>(value371 + 0x18);
        const uint64_t callResult781 = TESQuest_CanRefBeAlias(value411, static_cast<uint32_t>(value671), static_cast<uint32_t>(value621), static_cast<uint32_t>(value571), static_cast<uint8_t>(static_cast<uint32_t>(value531)));
        if (!(static_cast<uint8_t>(callResult781) == 0)) {
            const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value371);
            BSTArray_Add_4(value871, value411);
        }
    }
    const uint64_t value981 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value981) = 1;
    const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value1221 = *reinterpret_cast<const uint32_t*>(value1131);
    return value1221;
}
}   // namespace f4m_1405e4d50

// @f4 0x1405e4df0
// <lambda_bc51f26d83b2a5ee53f5343caef3bc4f>::operator()   tesquest.h:1016
namespace f4m_1405e4e00 {
struct Node
{
    uint32_t* value;
    void* unknown008;
};

void BSTArray_ForEach_3(void* visitor, Node* node);

uint32_t lambda_bc51f26d_op_call(Node* object, void* context, void* visitor)
{
    if (visitor != NULL)
    {
        Node snapshot;
        snapshot.value = object->value;
        snapshot.unknown008 = object->unknown008;
        BSTArray_ForEach_3(visitor, &snapshot);
    }
    return *object->value;
}
}   // namespace f4m_1405e4e00

// @f4 0x1405e4e50
// <lambda_f5e8f02630d0cd7b385713f72e014263>::operator()   tesquest.h:1030
namespace f4m_1405e4e60 {
class TESForm
{
public:
    uint8_t pad[0x10];
    uint32_t iFormFlags;   // 0x10
};

class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

extern BGSSaveLoadGame* pSaveLoadGame;

struct Topic
{
    uint8_t pad[0x50];
    TESForm** forms;       // 0x50
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;        // 0x60
};

struct Lambda_1405e50e0
{
    int& result;

    int lambda_f5e8f026_op_call(Topic* apTopic);
};

// src: PC_PDB_2019 0x1405e50e0
int Lambda_1405e50e0::lambda_f5e8f026_op_call(Topic* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= apTopic->count) {
            done = true;
        } else {
            TESForm* form = apTopic->forms[i];
            pSaveLoadGame->LoadForm(form);
            form->iFormFlags &= ~0x200000u;
            i++;
        }
    }
    result = 1;
    return result;
}
}   // namespace f4m_1405e4e60

// @f4 0x1405e4ef0
// <lambda_2506c8c69bbaf7a62872b932d7dc615d>::operator()   tesquest.h:1016
namespace f4m_1405e4f00 {
struct Node
{
    uint32_t* value;
    void* unknown008;
};

void BSTArray_ForEach_4(void* visitor, Node* node);

uint32_t lambda_2506c8c6_op_call(Node* object, void* context, void* visitor)
{
    if (visitor != NULL)
    {
        Node snapshot;
        snapshot.value = object->value;
        snapshot.unknown008 = object->unknown008;
        BSTArray_ForEach_4(visitor, &snapshot);
    }
    return *object->value;
}
}   // namespace f4m_1405e4f00

// @f4 0x1405e4f50
// <lambda_fe8e86d2f2036dea6fe0734e7a3d8a18>::operator()   tesquest.h:1030
namespace f4m_1405e4f60 {
class TESForm
{
public:
    uint8_t pad[0x10];
    uint32_t iFormFlags;   // 0x10
};

class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

extern BGSSaveLoadGame* pSaveLoadGame;

struct Topic
{
    uint8_t pad[0x50];
    TESForm** forms;       // 0x50
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;        // 0x60
};

struct Lambda_1405e50e0
{
    int& result;

    int lambda_fe8e86d2_op_call(Topic* apTopic);
};

// src: PC_PDB_2019 0x1405e50e0
int Lambda_1405e50e0::lambda_fe8e86d2_op_call(Topic* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= apTopic->count) {
            done = true;
        } else {
            TESForm* form = apTopic->forms[i];
            pSaveLoadGame->LoadForm(form);
            form->iFormFlags &= ~0x200000u;
            i++;
        }
    }
    result = 1;
    return result;
}
}   // namespace f4m_1405e4f60

// @f4 0x1405e4ff0
// <lambda_58603c1d51a6e94a90de351d9489b47e>::operator()   tesquest.h:1016
namespace f4m_1405e5000 {
struct Node
{
    uint32_t* value;
    void* unknown008;
};

void BSTArray_ForEach_5(void* visitor, Node* node);

uint32_t lambda_58603c1d_op_call(Node* object, void* context, void* visitor)
{
    if (visitor != NULL)
    {
        Node snapshot;
        snapshot.value = object->value;
        snapshot.unknown008 = object->unknown008;
        BSTArray_ForEach_5(visitor, &snapshot);
    }
    return *object->value;
}
}   // namespace f4m_1405e5000

// @f4 0x1405e5050
// <lambda_c61225d1a921bdc45100bc50c344ab83>::operator()   tesquest.h:1030
namespace f4m_1405e5060 {
extern void* pSaveLoadGame;
extern void BGSSaveLoadGame_UnloadForm(void* manager, void* item, uint32_t flags);

struct ItemContainer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BSTArrayHeapAllocator itemsAlloc;
    BSTArrayBase items;
};

uint32_t lambda_c61225d1_op_call(uint32_t** resultPtr, ItemContainer* container) {
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i < container->items.size) {
            BGSSaveLoadGame_UnloadForm(pSaveLoadGame, static_cast<void**>(container->itemsAlloc.data)[i], 0);
            ++i;
        } else {
            done = true;
        }
    }
    **resultPtr = 1;
    return **resultPtr;
}
}   // namespace f4m_1405e5060

// @f4 0x1405e50d0
// <lambda_2c8a76c0508413733b2b83d458e91fdf>::operator()   tesquest.h:1019
namespace f4m_1405e50e0 {
class TESForm
{
public:
    uint8_t pad[0x10];
    uint32_t iFormFlags;   // 0x10
};

class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

extern BGSSaveLoadGame* pSaveLoadGame;

struct Topic
{
    uint8_t pad[0x50];
    TESForm** forms;       // 0x50
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;        // 0x60
};

struct Lambda_1405e50e0
{
    int& result;

    int lambda_2c8a76c0_op_call(Topic* apTopic);
};

// src: PC_PDB_2019 0x1405e50e0
int Lambda_1405e50e0::lambda_2c8a76c0_op_call(Topic* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= apTopic->count) {
            done = true;
        } else {
            TESForm* form = apTopic->forms[i];
            pSaveLoadGame->LoadForm(form);
            form->iFormFlags &= ~0x200000u;
            i++;
        }
    }
    result = 1;
    return result;
}
}   // namespace f4m_1405e50e0

// @f4 0x1405e5170
// <lambda_72ddcbe0fd2e21d08bdaec2030b3af98>::operator()   tesquest.h:1019
namespace f4m_1405e5180 {
struct Item_1405e5180
{
    char pad00[0x10];
    uint32_t flags;             // 0x10
};

struct Group_1405e5180
{
    char pad00[0x50];
    Item_1405e5180** items;     // 0x50
    char pad58[8];
    uint32_t count;             // 0x60
};

struct State_1405e5180
{
    volatile int value;
};

extern void* pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(void* manager, Item_1405e5180* item) throw();

struct Owner_1405e5180
{
    State_1405e5180* state;     // 0x00

    int lambda_72ddcbe0_op_call(Group_1405e5180* group);
};

int Owner_1405e5180::lambda_72ddcbe0_op_call(Group_1405e5180* group)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= group->count)
            done = true;
        else
        {
            Item_1405e5180* item = group->items[i];
            BGSSaveLoadGame_LoadForm(pSaveLoadGame, item);
            item->flags &= 0xffdfffff;
            ++i;
        }
    }
    state->value = 1;
    return state->value;
}
}   // namespace f4m_1405e5180

// @f4 0x1405e5210
// <lambda_326451871f573b17742508ab3902e864>::operator()   tesquest.h:1019
namespace f4m_1405e5220 {
struct Item_1405e5220;

struct Source_1405e5220
{
    char pad00[0x50];
    Item_1405e5220** items;         // 0x50
    char pad58[8];
    uint32_t count;                 // 0x60
};

struct Result_1405e5220
{
    int value;
};

struct Context_1405e5220;
extern Context_1405e5220* pSaveLoadGame;

void BGSSaveLoadGame_UnloadForm(Context_1405e5220* ctx, Item_1405e5220* item, int flag);

struct Owner_1405e5220
{
    Result_1405e5220* result;       // 0x00

    int lambda_32645187_op_call(Source_1405e5220* source);
};

int Owner_1405e5220::lambda_32645187_op_call(Source_1405e5220* source)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= source->count)
            done = true;
        else
        {
            BGSSaveLoadGame_UnloadForm(pSaveLoadGame, source->items[i], 0);
            ++i;
        }
    }
    result->value = 1;
    return result->value;
}
}   // namespace f4m_1405e5220

// @f4 0x1405e5290
// <lambda_47dff08e568e5b02e1472ffffce13d2b>::operator()   aiprocess.h:1441
namespace f4m_1405e52a0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_3(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_47dff08e_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_3(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1405e52a0

// @f4 0x1405e52f0
// <lambda_662347f50b0d2ac87b23623ee2afca83>::operator()   extradataobjects.h:1304
namespace f4m_1405e5300 {
uint64_t ExtraLinkedRef_GetReferenceFromData(uint64_t, uint64_t, uint32_t);
typedef uint64_t (*HelperCallback1405e5300_48)(uint64_t, uint64_t, uint64_t);

void lambda_662347f5_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value3);
    const uint64_t callResult1 = ExtraLinkedRef_GetReferenceFromData(value4, arg2, static_cast<uint32_t>(value5));
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    reinterpret_cast<HelperCallback1405e5300_48>(value9)(value8, value7, callResult1);
    return;
}
}   // namespace f4m_1405e5300

// @f4 0x1405e5780
// AllocateSufficient<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >   bstarrayalg.h:162
namespace f4m_1405e5790 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct SmallArray_1405e5790 : public BSTSmallArrayHeapAllocator<4>
{
    BSTArrayBase base;          // 0x10
};

void AllocateSufficient_f(SmallArray_1405e5790* self, uint32_t count)
{
    uint32_t newSize = self->base.size + count;
    uint32_t capacity = self->capacity & ~0x80000000;
    if (newSize > capacity)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(self);
        BSTArrayBase_SetAllocSize(&self->base, functor, capacity, newSize, 4);
    }
}
}   // namespace f4m_1405e5790

// @f4 0x1405e57d0
// ArrayPartitionRecursive<BGSLocation *,<lambda_650bd8fc7b32e307cfc118e0a7c78de9>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_1405e57e0 {
class BGSLocation;
class BSScrapArrayAllocator : public BSTArrayBase {
public:
    void* data;
    uint64_t pad10;
    uint64_t pad18;
};

namespace {
struct ItemEntrySorter {};
}

extern int lambda_650bd8fc_op_call(const void* self, BGSLocation* apP0, BGSLocation* apP1);

template <class T, class A>
class BSTArray : public A {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef BGSLocation* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x1405e57e0
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSScrapArrayAllocator>(
    BSTArray<ItemPtr,BSScrapArrayAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && lambda_650bd8fc_op_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && lambda_650bd8fc_op_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_1405e57e0

// @f4 0x1405e58c0
// ArrayPartitionRecursive<TESQuest *,`anonymous namespace'::QuestSorter,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_1405e58d0 {
// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    // Exchanges two elements.
    void SwapItems(uint32_t auiA, uint32_t auiB)
    {
        T& rA = (*this)[auiA];
        T& rB = (*this)[auiB];
        T kTemp = rA;
        rA = rB;
        rB = kTemp;
    }
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
};

namespace
{
    // Orders quests by form id.
    // src: PC_PDB_2019 (anonymous QuestSorter)
    struct QuestSorter
    {
        int operator()(const TESQuest* apA, const TESQuest* apB) const
        {
            if (apA->iFormID > apB->iFormID)
                return 1;
            if (apA->iFormID < apB->iFormID)
                return -1;
            return 0;
        }
    };
}

// Partitions [low, high] around the element at low: smaller or equal ones before it, greater ones after; returns
// the pivot's final index.
// src: PC_PDB_2019 0x1405e58d0
template <class T, class Compare, class Allocator>
uint32_t ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Compare& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    uint32_t uiLeft = aiLowIndex;
    T& rPivot = arArray[aiLowIndex];
    uint32_t uiRight = aiHighIndex;
    while (uiLeft < uiRight)
    {
        while (uiLeft < uiRight && arFunctor(arArray[uiRight], rPivot) > 0)
            --uiRight;
        while (uiLeft < uiRight && arFunctor(arArray[uiLeft], rPivot) <= 0)
            ++uiLeft;
        if (uiLeft < uiRight)
            arArray.SwapItems(uiLeft, uiRight);
    }
    arArray.SwapItems(aiLowIndex, uiRight);
    return uiRight;
}

template uint32_t ArrayPartitionRecursive<TESQuest*, QuestSorter, BSScrapArrayAllocator>(BSTArray<TESQuest*, BSScrapArrayAllocator>& arArray,
    const QuestSorter& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex);
}   // namespace f4m_1405e58d0

// @f4 0x1405e5990
// ArrayPartitionRecursive<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,<lambda_f1dca0982ef383869c212adeb9bd1aea>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1405e59a0 {
// src: PC_PDB_2019 0x1405e59a0 (ArrayPartitionRecursive on a BSTArray of pointer handles)
//
// Partition of the handle array between the two indices around the element at the low
// index: the predicate decides which of the two elements has to move, the low element is
// swapped with the high one when neither loop finds a stop, and the pivot is swapped into
// the gap at the end.  The pivot is read through a reference, so its address is taken once.

// One handle of the array: a single 32-bit handle with a user-written copy.
struct Handle {
    unsigned int value;
    Handle(const Handle& rhs) : value(rhs.value) {}
    Handle(unsigned int v) : value(v) {}
};

// The element block of the array.
struct HandleArray {
    Handle* data;
};

int lambda_f1dca098_op_call(void* context, Handle a, Handle b);

void SwapHandles(Handle& left, Handle& right)
{
    unsigned int tmp = right.value;
    right.value = left.value;
    left.value = tmp;
}

unsigned int ArrayPartitionRecursive_f(HandleArray* array, void* context, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    unsigned int i = aiLowIndex;
    Handle& pivot = array->data[aiLowIndex];
    if (i < aiHighIndex) {
        for (;;) {
            while (i < aiHighIndex) {
                Handle high(array->data[aiHighIndex]);
                Handle low(pivot);
                if (lambda_f1dca098_op_call(context, high, low) <= 0) {
                    break;
                }
                --aiHighIndex;
            }
            while (i < aiHighIndex) {
                Handle element(array->data[i]);
                Handle low(pivot);
                if (lambda_f1dca098_op_call(context, element, low) > 0) {
                    break;
                }
                ++i;
            }
            if (i >= aiHighIndex) {
                break;
            }
            SwapHandles(array->data[aiHighIndex], array->data[i]);
        }
    }
    SwapHandles(array->data[aiHighIndex], array->data[aiLowIndex]);
    return aiHighIndex;
}
}   // namespace f4m_1405e59a0

// @f4 0x1405e5a90
// ArrayQuickSortRecursive<BGSLocation *,<lambda_650bd8fc7b32e307cfc118e0a7c78de9>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_1405e5aa0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_2(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_2(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1405e5aa0

// @f4 0x1405e5b20
// ArrayQuickSortRecursive<TESQuest *,`anonymous namespace'::QuestSorter,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_1405e5b30 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_3(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_2(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_3(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_2(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1405e5b30

// @f4 0x1405e5bb0
// ArrayQuickSortRecursive<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,<lambda_f1dca0982ef383869c212adeb9bd1aea>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1405e5bc0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_3(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_3(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1405e5bc0

// @f4 0x1405e5c80
// ClearArray<`anonymous namespace'::SharedConditionCache,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1405e5c90 {
// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

namespace BSContainer {
// src: PDB 1.10.155
template <class T>
class ArrayElementDeleter {
};
}  // namespace BSContainer

// src: PDB 1.10.155 (anonymous namespace in TESQuest.obj)
struct SharedConditionCache;

// BSTArray<SharedConditionCache *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<SharedConditionCache>>  // src: PDB 1.10.155
void BSTArray_ForEach(BSTArray<SharedConditionCache*, BSTArrayHeapAllocator>* arArray,
                   BSContainer::ArrayElementDeleter<SharedConditionCache>* deleter);

// ClearArray<SharedConditionCache,BSTArrayHeapAllocator>  // src: PDB 1.10.155
void ClearArray_4(BSTArray<SharedConditionCache*, BSTArrayHeapAllocator>* arArray, bool abFreeMemory)
{
    BSContainer::ArrayElementDeleter<SharedConditionCache> deleter;
    BSTArray_ForEach(arArray, &deleter);
    if (arArray->data != nullptr) {
        if (abFreeMemory) {
            arArray->Deallocate();
        }
        arArray->size = 0;
    }
}
}   // namespace f4m_1405e5c90

// @f4 0x1405e5f30
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQue   bstbtree.h:359
namespace f4m_1405e5f40 {
// The allocator whose heap is the first pointer of the table.  src: reasoned name
struct EntryAllocator
{
    void* m_pHeap;  // +0x00
};

// One node of the table's overflow list.  src: reasoned name
struct EntryNode
{
    uint8_t m_auGap00[0x30];
    EntryNode* m_pNext;  // +0x30
};

// The inline array holder handed to the sub-object release.  src: reasoned name
struct EntryBlock
{
    void* m_pData;  // +0x00
};

// A counted table of entries: allocator, count, inline block, overflow list.
// src: reasoned name
struct EntryTable
{
    EntryAllocator m_allocator;  // +0x00
    int32_t m_iCount;            // +0x08
    uint8_t m_auGap0c[0x04];
    EntryBlock m_block;          // +0x10
    EntryNode* m_pHead;          // +0x18
};

extern "C" void BSTBTreePolicy_ClearNode(EntryTable* self, EntryBlock* apBlock, void* apArg, bool aFlag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(EntryTable* self, EntryNode* apNode);

// Releases the block contents and, when asked, frees every overflow node,
// then resets the entry count.  src: reasoned name
void EntryTable_Release(EntryTable* self, void* apArg, bool aFlag)
{
    BSTBTreePolicy_ClearNode(self, &self->m_block, apArg, aFlag);
    if (aFlag)
    {
        EntryNode* pNode = self->m_pHead;
        while (pNode)
        {
            // Take the node out of the list before the free call can touch it.
            EntryNode* pCur = pNode;
            pNode = pNode->m_pNext;
            BSTObjectArenaScrapAlloc_Deallocate(self, pCur);
        }
    }
    self->m_iCount = 0;
}
}   // namespace f4m_1405e5f40

// @f4 0x1405e5f90
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest c   bstbtree.h:1145
namespace f4m_1405e5fa0 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_1405e5fa0

// @f4 0x1405e6070
// BSTArray<BGSScene *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_d90fba811f1c37d739d2bbabb21152e7> >   bstarray.h:614
namespace f4m_1405e6080 {
struct Form_1405e6080 {
    virtual void DeleteThis(uint32_t flags);
    uint8_t pad08[0xa0];
    void* pFieldA8;
    void* pFieldB0;
};

struct GlobalObj_1405e6080 {
    uint8_t pad00[0xd70];
    Form_1405e6080* pFieldD70;
};

extern "C" {
extern void* DAT_1458cf080;
extern GlobalObj_1405e6080* pPlayer;
void TESDataHandler_ReleaseForm(void* handler, Form_1405e6080* form);
}

struct Array_1405e6080 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Form_1405e6080** Data() const { return static_cast<Form_1405e6080**>(data); }

    Form_1405e6080** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Form_1405e6080*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Form_1405e6080** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Form_1405e6080*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter_1405e6080 {
    Form_1405e6080** ptr;
    EndIter_1405e6080(const Array_1405e6080* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_1405e6080() {}
};

// Iterates forms and releases and deletes entries with an active sub-object.
// src: PC_PDB_2019 0x1405e6080
void Array_1405e6080::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    Form_1405e6080** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_1405e6080(this).ptr && result == 1) {
        Form_1405e6080* p = *it;
        if (p && p->pFieldB0) {
            TESDataHandler_ReleaseForm(DAT_1458cf080, p);
            p->pFieldA8 = 0;
            GlobalObj_1405e6080* g = pPlayer;
            if (g && g->pFieldD70 == p) {
                g->pFieldD70 = 0;
            }
            p->DeleteThis(1);
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1405e6080

// @f4 0x1405e6200
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:606
namespace f4m_1405e6210 {
struct ScatterTableEntry1405e6210
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1405e6210* next;
};

struct ScatterTable1405e6210
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1405e6210* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1405e6210(ScatterTable1405e6210* table, ScatterTableEntry1405e6210* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1405e6210* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1405e6210* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1405e6210* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405e6210

// @f4 0x1405e62d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTSc   bstscattertable.h:606
namespace f4m_1405e62e0 {
struct ScatterTableEntry1405e62e0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1405e62e0* next;
};

struct ScatterTable1405e62e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1405e62e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1405e62e0(ScatterTable1405e62e0* table, ScatterTableEntry1405e62e0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1405e62e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1405e62e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1405e62e0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405e62e0

// @f4 0x1405e63b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:606
namespace f4m_1405e63c0 {
struct ScatterTableEntry1405e63c0
{
    uint32_t key;
    ScatterTableEntry1405e63c0* next;
};

struct ScatterTable1405e63c0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1405e63c0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1405e63c0(ScatterTable1405e63c0* table, ScatterTableEntry1405e63c0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1405e63c0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1405e63c0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1405e63c0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405e63c0

// @f4 0x1405e6470
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:606
namespace f4m_1405e6480 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1405e6480(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405e6480

// @f4 0x1405e6750
// BSTArray<BGSLocationReferenceIDArray,BSTArrayHeapAllocator>::ConstructItems<BGSLocationReferenceIDArray const &>   bstarray.inl:1352
namespace f4m_1405e6760 {
// Copy constructor of the 24-byte tail member (placeholder, callee of this function).
void BSTArray_ctor(void* dst, const void* src);

// Stand-in for the 24-byte tail object (layout not modelled yet).
struct FillTail24 {
    uint8_t bytes[24];
};

// One 32-byte element: an 8-byte head copied by value, then the tail copy-constructed.
struct FillElem32 {
    uint64_t head;
    FillTail24 tail;
};

// Owner whose first member is the element buffer pointer.
struct FillOwner {
    FillElem32* data;
};

// Fills `count` consecutive elements starting at `index` with copies of `*value`.
void BSTArray_ConstructItems(FillOwner* self, uint32_t index, uint32_t count, const FillElem32* value)
{
    FillElem32* p = self->data + index;
    if (count == 0) {
        return;
    }
    uint64_t n = count;
    do {
        if (p != NULL) {
            p->head = value->head;
            BSTArray_ctor(&p->tail, &value->tail);
        }
        ++p;
    } while (--n != 0);
}
}   // namespace f4m_1405e6760

// @f4 0x1405e6920
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::CopyTo<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1405e6930 {
namespace {
struct UNLOADED_NPC_DATA
{
    void* pData[4];
};
}

struct Anonymous_namespace_UNLOADED_NPC_DATA;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class Anonymous_namespace_UNLOADED_NPC_DATAArray
{
public:
    uint32_t Add(const Anonymous_namespace_UNLOADED_NPC_DATA& arItem);
    bool SetSize(uint32_t auiSize);
};

template <>
inline uint32_t BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::Add(const UNLOADED_NPC_DATA& arItem)
{
    return reinterpret_cast<Anonymous_namespace_UNLOADED_NPC_DATAArray*>(this)->Add(
        reinterpret_cast<const Anonymous_namespace_UNLOADED_NPC_DATA&>(arItem));
}

template <>
inline bool BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::SetSize(uint32_t auiSize)
{
    return reinterpret_cast<Anonymous_namespace_UNLOADED_NPC_DATAArray*>(this)->SetSize(auiSize);
}

// src: PC_PDB_2019 0x1405e6930
template <>
template <>
bool BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::CopyTo<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>(BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(UNLOADED_NPC_DATA)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1405e6930

// @f4 0x1405e6a90
// Find<BSTEventSink<QuestStatus::Event> *,ArrayEqualFunctor<BSTEventSink<QuestStatus::Event> *,BSTEventSink<QuestStatus::Event> *>,BSTArrayHeapAllocator,BSTEventSink<QuestStatus::Event> *>   bstarrayalg.h:197
namespace f4m_1405e6aa0 {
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
}   // namespace f4m_1405e6aa0

// @f4 0x1405e6ae0
// Find<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator,BSTEventSink<QuestStatus::Event> *>   bstarrayalg.h:220
namespace f4m_1405e6af0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6af0

// @f4 0x1405e6b30
// Find<BSTEventSink<TESQuestEvent::Event> *,ArrayEqualFunctor<BSTEventSink<TESQuestEvent::Event> *,BSTEventSink<TESQuestEvent::Event> *>,BSTArrayHeapAllocator,BSTEventSink<TESQuestEvent::Event> *>   bstarrayalg.h:197
namespace f4m_1405e6b40 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6b40

// @f4 0x1405e6b80
// Find<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator,BSTEventSink<TESQuestEvent::Event> *>   bstarrayalg.h:220
namespace f4m_1405e6b90 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405e6b90

// @f4 0x1405e6e50
// Find<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21   bstarrayalg.h:197
namespace f4m_1405e6e60 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4InlineOrHeapFromIndex(const uint32_t* fields, const uint32_t* key, uint32_t start) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < fields[4] && result == UINT32_MAX; ++i) {
        const uint32_t* data = (fields[0] & 0x80000000u) ? reinterpret_cast<const uint32_t*>(fields + 2) : *reinterpret_cast<const uint32_t* const*>(fields + 2);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1405e6e60

// @f4 0x1405e6eb0
// Find<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:220
namespace f4m_1405e6ec0 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int Find_13(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_1405e6ec0

// @f4 0x1405e6ff0
// FindFirstGreaterEqualSorted<BGSQuestObjective *,<lambda_c44eb92ca7317294ec3e591982e405d4>,BSTArrayHeapAllocator,BGSQuestObjective *>   bstarrayalg.inl:262
namespace f4m_1405e7000 {
// BGSQuestObjective  // src: PDB 1.10.155
struct QuestObjective_1405e7000
{
    char padding[0x1c];
    uint16_t usIndex;   // 0x1c
};

// Compares two objectives by their sort index.  A missing side sorts equal.
static inline int CompareQuestObjective_1405e7000(const QuestObjective_1405e7000* a, const QuestObjective_1405e7000* b)
{
    if (!a || !b) return 0;
    if (a->usIndex < b->usIndex) return -1;
    if (a->usIndex > b->usIndex) return 1;
    return 0;
}

// BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
class QuestObjectiveArray_1405e7000
{
public:
    // FindFirstGreaterEqualSorted  // src: PDB 1.10.155
    int FindFirstGreaterEqual(const QuestObjective_1405e7000* const* value);

    QuestObjective_1405e7000** data;      // 0x00
    uint32_t capacity;                    // 0x08
    uint32_t padding0C;
    BSTArrayBase base;                    // 0x10
};

int QuestObjectiveArray_1405e7000::FindFirstGreaterEqual(const QuestObjective_1405e7000* const* value)
{
    uint32_t iSize = base.size;
    int found = -1;
    int low = 0;
    if (iSize != 0)
    {
        int high = (int)iSize - 1;
        if (high < 0)
            goto return_low;
        bool done = false;
        while (!done)
        {
            if (found != -1)
                return found;
            uint32_t mid = low + ((high - low) >> 1);
            int c = CompareQuestObjective_1405e7000(*value, data[mid]);
            if (c < 0)
                high = mid - 1;
            else if (c > 0)
                low = mid + 1;
            else
                found = mid;
            if (low > high)
                done = true;
        }
    }
    if (found != -1)
        return found;
return_low:
    return low;
}
}   // namespace f4m_1405e7000

// @f4 0x1405e7090
// FindFirstGreaterEqualSorted<BGSQuestObjective *,<lambda_c44eb92ca7317294ec3e591982e405d4>,BSTArrayHeapAllocator,BGSQuestObjective *>   bstarrayalg.inl:210
namespace f4m_1405e70a0 {
// src: PC_PDB_2019 0x1405e70a0
// FindFirstGreaterEqualSorted<BGSQuestObjective*, lambda, BSTArrayHeapAllocator, BGSQuestObjective*>
// (Shared/TESForms/Character/TESQuest.cpp): binary search of a quest's objectives sorted by index; returns the index
// of an equal item (and sets arbFoundExact) or the index the value would be inserted at.

// src: PC_PDB_2019 (BGSQuestObjective, reduced)
class BGSQuestObjective
{
public:
    const char* strDisplayText;      // 00 (BGSLocalizedString)
    void* pOwnerQuest;               // 08 (TESQuest*)
    void* pTargetsA;                 // 10 (TESQuestTarget**)
    unsigned int uiNumTargets;       // 18
    unsigned short usIndex;          // 1C
    bool bInitialized;               // 1E
    char cState;                     // 1F
    unsigned int uiFlags;            // 20
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The shared binary-search core, inlined into every FindFirstGreaterEqualSorted instance.
template <class T, class Func, class Allocator, class V>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const V& arValue, const Func& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    int iCount = arArray.size;
    int iFound = -1;
    int iLow = 0;
    if (iCount == 0)
        return iLow;

    int iHigh = iCount - 1;
    while (iLow <= iHigh && iFound == -1) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iResult = arFunctor(arValue, arArray[iMid]);
        if (iResult > 0) {
            iLow = iMid + 1;
        } else if (iResult < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}

// The sorting lambda of TESQuest's objective list: orders objectives by their index.
struct QuestObjectiveIndexCompare
{
    int operator()(BGSQuestObjective* apLeft, BGSQuestObjective* apRight) const
    {
        if (apLeft && apRight) {
            if (apLeft->usIndex < apRight->usIndex)
                return -1;
            if (apLeft->usIndex > apRight->usIndex)
                return 1;
        }
        return 0;
    }
};

template <class T, class Func, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Func& arFunctor,
    bool& arbFoundExact)
{
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

template unsigned int FindFirstGreaterEqualSorted<BGSQuestObjective*, QuestObjectiveIndexCompare, BSTArrayHeapAllocator,
    BGSQuestObjective*>(const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& arArray,
    BGSQuestObjective* const& arValue, const QuestObjectiveIndexCompare& arFunctor, bool& arbFoundExact);
}   // namespace f4m_1405e70a0

// @f4 0x1405e7270
// BSTArray<`anonymous namespace'::SharedConditionCache *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<`anonymous namespace'::SharedConditionCache> >   bstarray.h:676
namespace f4m_1405e7280 {
class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* manager, uint32_t* state);

    template <class T>
    friend struct HeapObject;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Class operator delete through the game's memory manager.
template <class T>
struct HeapObject {
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
    }
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };

    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& element) const
        {
            delete element;
            return kContinue;
        }
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* first = 0;
        if (size)
            first = static_cast<T*>(this->data);
        return first;
    }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }

    void Destroy()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace {
    class SharedConditionCache : public HeapObject<SharedConditionCache> {
    public:
        ~SharedConditionCache()
        {
            conditions.Destroy();
            forms.Destroy();
        }

        void* owner;
        BSTArray<void*, BSTArrayHeapAllocator> forms;
        BSTArray<void*, BSTArrayHeapAllocator> conditions;
    };
}

// src: PC_PDB_2019 0x1405e7280
template <>
template <>
BSContainer::ForEachResult BSTArray<SharedConditionCache*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<SharedConditionCache> >(BSContainer::ArrayElementDeleter<SharedConditionCache>& functor)
{
    for (SharedConditionCache*& element : *this) {
        if (functor(element) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1405e7280

// @f4 0x1405e7520
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::ActorDialogueChecker>   bstarray.h:688
namespace f4m_1405e7530 {
// A 32-bit object handle (copied by value).
class Handle_1405e7530
{
public:
    Handle_1405e7530(const Handle_1405e7530& other) : value(other.value) {}

    uint32_t value;
};

int ActorDialogueChecker_op_call(void* visitor, Handle_1405e7530 handle);

struct HandleArray_1405e7530
{
    Handle_1405e7530* data;     // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Handle_1405e7530* begin() { return size == 0 ? 0 : data; }
    Handle_1405e7530* end() { return size == 0 ? 0 : data + size; }
};

// Visits every handle; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_9(HandleArray_1405e7530* handles, void* visitor)
{
    Handle_1405e7530* it = handles->begin();
    Handle_1405e7530* last = handles->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = ActorDialogueChecker_op_call(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405e7530

// @f4 0x1405e75a0
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::FindForceIntoFunc>   bstarray.h:688
namespace f4m_1405e75b0 {
namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aOutCrc, uint64_t aKey, uint32_t aSeed);
}

class BGSBaseAlias;

struct AliasIdEntry {
    BGSBaseAlias* pKey;
    int32_t iValue;
    uint32_t uiPad0C;
    AliasIdEntry* pNext;
};

struct AliasIdMap {
    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    AliasIdEntry* pSentinel;
    uint64_t uiPad18;
    AliasIdEntry* pEntries;

    AliasIdEntry* FindEntryInChain(AliasIdEntry* apEntry, BGSBaseAlias* aKey) const {
        AliasIdEntry* pResult = 0;
        AliasIdEntry* pEnd = pSentinel;
        do {
            if (apEntry->pKey == aKey) {
                pResult = apEntry;
                break;
            }
            apEntry = apEntry->pNext;
        } while (apEntry != 0 && apEntry != pEnd);
        return pResult;
    }

    bool GetAt(BGSBaseAlias* aKey, int32_t& arValue) const {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(aKey), 0);
        AliasIdEntry* pBucket = pEntries ? &pEntries[uiHash & (uiSize - 1)] : 0;
        AliasIdEntry* pFound = 0;
        if (pBucket && pBucket->pNext != 0) {
            pFound = FindEntryInChain(pBucket, aKey);
        }
        if (pFound) {
            arValue = pFound->iValue;
            return true;
        }
        return false;
    }
};

extern AliasIdMap DAT_143714138;

namespace {
class FindForceIntoFunc {
public:
    bool bFound;
    int32_t iTargetValue;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* pCurrent;

        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const {
            return *pCurrent;
        }

        const_iterator& operator++() {
            ++pCurrent;
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) const;
};

// src: PC_PDB_2019 0x1405e75b0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::ForEach<FindForceIntoFunc>(FindForceIntoFunc& functor) const {
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    const_iterator it = begin();
    const_iterator itEnd = end();
    while (it != itEnd) {
        BGSBaseAlias* pAlias = *it;
        if (pAlias) {
            int32_t iAliasId = -1;
            DAT_143714138.GetAt(pAlias, iAliasId);
            if (iAliasId == functor.iTargetValue) {
                functor.bFound = true;
            }
        }
        eResult = functor.bFound ? BSContainer::Stop : BSContainer::Continue;
        if (eResult != BSContainer::Continue) {
            break;
        }
        ++it;
    }
    return eResult;
}
}   // namespace f4m_1405e75b0

// @f4 0x1405e7690
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SetForcedIntoFunc>   bstarray.h:676
namespace f4m_1405e76a0 {
// addr: 0x1405e76a0

// BSTArray<BGSBaseAlias_1405e76a0*,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SetForcedIntoFunc>
// src: public symbol PC_PDB_2019 0x1405e76a0
namespace BSContainer { enum ForEachResult_1405e76a0 { kStop = 0, kContinue = 1 }; }

class BGSBaseAlias_1405e76a0
{
public:
    char pad[0x18];
    unsigned int uiAliasID;   // +0x18
    unsigned int uiFlags;     // +0x1c
};

struct FindForceIntoFunc_1405e76a0
{
    bool bFound;
    unsigned int uiAliasID;
};

struct AliasArray_1405e76a0
{
    BGSBaseAlias_1405e76a0** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;

    BGSBaseAlias_1405e76a0* const* begin() const { return uiSize == 0 ? NULL : pData; }
    BGSBaseAlias_1405e76a0* const* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult_1405e76a0 BSTArray_ForEach_2(FindForceIntoFunc_1405e76a0& functor); // ForEach<FindForceIntoFunc>
};

struct Quest_1405e76a0
{
    char pad[0x70];
    AliasArray_1405e76a0 kAliases; // +0x70
};

struct SetForcedIntoFunc_1405e76a0
{
    Quest_1405e76a0* pQuest;
    BSContainer::ForEachResult_1405e76a0 operator()(BGSBaseAlias_1405e76a0* apAlias)
    {
        FindForceIntoFunc_1405e76a0 kFind = { false, apAlias->uiAliasID };
        pQuest->kAliases.BSTArray_ForEach_2(kFind);
        if (kFind.bFound)
            apAlias->uiFlags |= 0x800;
        else
            apAlias->uiFlags &= ~0x800u;
        return BSContainer::kContinue;
    }
};

struct AliasArrayOwner_1405e76a0 : AliasArray_1405e76a0
{
    struct iterator_1405e76a0
    {
        BGSBaseAlias_1405e76a0** p;
        BGSBaseAlias_1405e76a0*& operator*() const { return *p; }
        iterator_1405e76a0& operator++() { ++p; return *this; }
        bool operator!=(BGSBaseAlias_1405e76a0** o) const { return p != o; }
    };
    iterator_1405e76a0 begin() { iterator_1405e76a0 r; r.p = uiSize == 0 ? 0 : pData; return r; }
    BGSBaseAlias_1405e76a0** end() { return uiSize == 0 ? 0 : pData + uiSize; }
    BSContainer::ForEachResult_1405e76a0 BSTArray_ForEach_10(SetForcedIntoFunc_1405e76a0& functor);
};

BSContainer::ForEachResult_1405e76a0 AliasArrayOwner_1405e76a0::BSTArray_ForEach_10(SetForcedIntoFunc_1405e76a0& functor)
{
    iterator_1405e76a0 it = begin();
    BGSBaseAlias_1405e76a0** itEnd = end();
    for (; it != itEnd; ++it)
        functor(*it);
    return BSContainer::kContinue;
}
}   // namespace f4m_1405e76a0

// @f4 0x1405e7730
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::TextDataClearFunc>   bstarray.h:676
namespace f4m_1405e7740 {
struct Item;
struct Context;

uint32_t TextDataClearFunc_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_11(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TextDataClearFunc_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1405e7740

// @f4 0x1405e7890
// BSTArray<TESTopic *,BSTArrayHeapAllocator>::ForEach<<lambda_2c8a76c0508413733b2b83d458e91fdf> >   bstarray.h:700
namespace f4m_1405e77c0 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic

struct BGSSaveLoadGame;

struct TESTopicInfo_1405e77c0
{
    void* vtbl;                 // 0x00
    void* pSourceFiles;         // 0x08
    uint32_t iFormFlags;        // 0x10
};

// BGSSaveLoadGame::LoadForm
bool BGSSaveLoadGame_LoadForm(BGSSaveLoadGame* apSaveLoad, TESTopicInfo_1405e77c0* apForm);

extern BGSSaveLoadGame* pSaveLoadGame;

struct TESTopic_1405e77c0
{
    char pad00[0x50];
    TESTopicInfo_1405e77c0** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult_1405e77c0
{
    kStop_1405e77c0 = 0,
    kContinue_1405e77c0 = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda_1405e77c0
{
    ForEachResult_1405e77c0* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult_1405e77c0 Reload(TESTopicInfo_1405e77c0* pInfo)
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue_1405e77c0;
    }
    ForEachResult_1405e77c0 operator()(TESTopic_1405e77c0* apTopic) const
    {
        ForEachResult_1405e77c0 e = kContinue_1405e77c0;
        for (uint32_t i = 0; e == kContinue_1405e77c0 && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo_1405e77c0* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue_1405e77c0;
        return *pResult;
    }
};

struct TopicArray_1405e77c0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator_1405e77c0
    {
        TESTopic_1405e77c0** p;
        TESTopic_1405e77c0*& operator*() const { return *p; }
        iterator_1405e77c0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405e77c0** o) const { return p != o; }
    };
    iterator_1405e77c0 begin() { iterator_1405e77c0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data); return r; }
    TESTopic_1405e77c0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data) + size; }

    ForEachResult_1405e77c0 BSTArray_ForEach_3(ReloadInfosLambda_1405e77c0& arFunctor);
};

ForEachResult_1405e77c0 TopicArray_1405e77c0::BSTArray_ForEach_3(ReloadInfosLambda_1405e77c0& arFunctor)
{
    ForEachResult_1405e77c0 eResult = kContinue_1405e77c0;
    iterator_1405e77c0 it = begin();
    TESTopic_1405e77c0** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_1405e77c0)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e77c0

// @f4 0x1405e7a10
// BSTArray<BGSScene *,BSTArrayHeapAllocator>::ForEach<<lambda_47d8dd0d248f647cbc441d21f8e31a97> >   bstarray.h:700
namespace f4m_1405e7940 {
// An element of the list: a flags word at +0x10.
struct FlaggedItem5e7940
{
	void*     unk00;    // 00
	void*     unk08;    // 08
	uint32_t  m_flags;  // 10
};

extern void* pSaveLoadGame;

// Hands one element to the manager held in pSaveLoadGame.
void BGSSaveLoadGame_LoadForm(void* a_manager, FlaggedItem5e7940* a_item);

// An array of element pointers (data +0, capacity +8, count +0x10).
struct FlaggedList5e7940
{
	FlaggedItem5e7940** m_data;      // 00
	uint32_t            m_capacity;  // 08
	uint32_t            unk0C;       // 0C
	uint32_t            m_size;      // 10

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	struct iterator
	{
		FlaggedItem5e7940** m_pos;

		iterator(FlaggedItem5e7940** a_pos) : m_pos(a_pos) {}
		FlaggedItem5e7940*& operator*() const { return *m_pos; }
		iterator& operator++() { ++m_pos; return *this; }
		bool operator!=(const iterator& a_other) const { return m_pos != a_other.m_pos; }
	};

	iterator begin() { return iterator(empty() ? 0 : m_data); }
	iterator end() { return iterator(empty() ? 0 : m_data + m_size); }

	int BSTArray_ForEach_12();
};

// Hands every element to the manager, then clears flag bit 21 on it; always returns 1.
int FlaggedList5e7940::BSTArray_ForEach_12()
{
	for (FlaggedItem5e7940* item : *this) {
		BGSSaveLoadGame_LoadForm(pSaveLoadGame, item);
		item->m_flags &= ~0x200000u;
	}
	return 1;
}
}   // namespace f4m_1405e7940

// @f4 0x1405e7a80
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_4914e3c5882166e54010f082c249176f> >   bstarray.h:712
namespace f4m_1405e79b0 {
struct Entry
{
    void* object;
    uint32_t id;
    uint32_t unk0C;
};

struct SearchState
{
    void* object;
    uint32_t id;
    uint32_t unk0C;
    uint32_t unk10;
};

struct FoundData
{
    uint32_t id;
    uint32_t unk04;
    uint32_t unk08;
};

struct SearchTarget
{
    FoundData* found;
    uint32_t id;
};

struct FindVisitor
{
    SearchState* state;
    int* result;
    SearchTarget* target;

    int operator()(Entry& entry) const
    {
        state->object = entry.object;
        state->id = entry.id;
        SearchState* current = state;
        SearchTarget* wanted = target;
        int visit = 1;
        if (current->id == wanted->id)
        {
            FoundData* found = wanted->found;
            found->id = current->id;
            found->unk04 = current->unk0C;
            found->unk08 = current->unk10;
            visit = 0;
        }
        *result = visit;
        return *result;
    }
};

struct EntryArray
{
    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_13(FindVisitor& visitor);
};

int EntryArray::BSTArray_ForEach_13(FindVisitor& visitor)
{
    int result = 1;
    for (Entry& entry : *this)
    {
        result = visitor(entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405e79b0

// @f4 0x1405e7b20
// BSTArray<BGSScene *,BSTArrayHeapAllocator>::ForEach<<lambda_4b4612593568fd72f4d48566de063748> >   bstarray.h:700
namespace f4m_1405e7a50 {
extern "C" void BGSSaveLoadGame_UnloadForm(void* object, void* element, uint32_t flags);

extern void* pSaveLoadGame;

class ItemArray
{
public:
    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_14(ItemArray* array)
{
    void** current = array->count == 0 ? 0 : array->items;
    void** end = array->count == 0 ? 0 : array->items + array->count;
    for (; current != end; ++current)
        BGSSaveLoadGame_UnloadForm(pSaveLoadGame, *current, 0);
    return 1;
}
}   // namespace f4m_1405e7a50

// @f4 0x1405e7ba0
// BSTArray<BGSScene *,BSTArrayHeapAllocator>::ForEach<<lambda_64fa20a531dfdd26967455cada768658> >   bstarray.h:700
namespace f4m_1405e7ad0 {
// An element of the list: a flags word at +0x10.
struct FlaggedItem5e7ad0
{
	void*     unk00;    // 00
	void*     unk08;    // 08
	uint32_t  m_flags;  // 10
};

extern void* pSaveLoadGame;

// Hands one element to the manager held in pSaveLoadGame.
void BGSSaveLoadGame_LoadForm(void* a_manager, FlaggedItem5e7ad0* a_item);

// An array of element pointers (data +0, capacity +8, count +0x10).
struct FlaggedList5e7ad0
{
	FlaggedItem5e7ad0** m_data;      // 00
	uint32_t            m_capacity;  // 08
	uint32_t            unk0C;       // 0C
	uint32_t            m_size;      // 10

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	struct iterator
	{
		FlaggedItem5e7ad0** m_pos;

		iterator(FlaggedItem5e7ad0** a_pos) : m_pos(a_pos) {}
		FlaggedItem5e7ad0*& operator*() const { return *m_pos; }
		iterator& operator++() { ++m_pos; return *this; }
		bool operator!=(const iterator& a_other) const { return m_pos != a_other.m_pos; }
	};

	iterator begin() { return iterator(empty() ? 0 : m_data); }
	iterator end() { return iterator(empty() ? 0 : m_data + m_size); }

	int BSTArray_ForEach_15();
};

// Hands every element to the manager, then clears flag bit 21 on it; always returns 1.
int FlaggedList5e7ad0::BSTArray_ForEach_15()
{
	for (FlaggedItem5e7ad0* item : *this) {
		BGSSaveLoadGame_LoadForm(pSaveLoadGame, item);
		item->m_flags &= ~0x200000u;
	}
	return 1;
}
}   // namespace f4m_1405e7ad0

// @f4 0x1405e8130
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<<lambda_cb75554cda61aad62a815b3f5d46286e> >   bstarray.h:700
namespace f4m_1405e8140 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSBaseAlias;
void BGSBaseAlias_DetachFromAlias(BGSBaseAlias* self, BGSBaseAlias* alias);

class BGSBaseAlias
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual BGSBaseAlias* GetLinkedAlias();

    bool LinksToAlias() const { return ((flags >> 20) & 1) != 0; }
    void LinkToAlias(BGSBaseAlias* alias);
    void UpdateLinkedAliases() const;

    void* owner;
    uint32_t aliasID;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t flags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// The per-alias step of TESQuest's alias linking: link each alias that wants it, then refresh its linked aliases.
struct LinkQuestAliasesFunctor_1405e8140
{
    BSContainer::ForEachResult operator()(BGSBaseAlias* alias) const
    {
        if (alias)
        {
            if (alias->LinksToAlias())
            {
                BGSBaseAlias* linked = alias->GetLinkedAlias();
                if (linked)
                    BGSBaseAlias_DetachFromAlias(alias, linked);
            }
            alias->UpdateLinkedAliases();
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1405e7eb0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::ForEach<LinkQuestAliasesFunctor_1405e8140>(const LinkQuestAliasesFunctor_1405e8140& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e8140

// @f4 0x1405e81d0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::ForEach<<lambda_efb4f76737841a67c25d2be417817c0d> >   bstarray.h:712
namespace f4m_1405e81e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    int m10;
};

struct Object2
{
    int m0;
};

struct Object3
{
    uint8_t pad0[0x14];
    int m14;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* lambda_eee2d8e3_op_call(void*, int);

int BSTArray_ForEach_16(Object* apArg1, Object4* apArg2)
{
    Object3* tmp;
    int tmp2;
    void* value2;
    if (apArg1->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        if ((apArg1->m0 & 0x80000000) != 0)
        {
            value2 = &apArg1->m8;
        }
        else
        {
            value2 = apArg1->m8;
        }
    }
    void* value4;
    if (apArg1->m10 == 0)
    {
        value4 = 0;
    }
    else
    {
        void* value3;
        if ((apArg1->m0 & 0x80000000) != 0)
        {
            value3 = &apArg1->m8;
        }
        else
        {
            value3 = apArg1->m8;
        }
        value4 = (uint8_t*)value3 + ((unsigned __int64)(unsigned int)apArg1->m10) * 4;
    }
    Object2* value15 = (Object2*)value2;
    if ((void*)value2 != (void*)value4)
    {
        Object2* cur = (Object2*)value2;
        void* value14;
        do
        {
            tmp2 = cur->m0;
            tmp = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp);
            value14 = tmp;
            if (tmp != 0)
            {
                Object5* value9 = (Object5*)tmp;
                lambda_eee2d8e3_op_call(apArg2->m0, tmp->m14);
                Object6* sub = (Object6*)&value9->m20;
                long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result3 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
                value14 = value9;
            }
            cur = (Object2*)((uint8_t*)cur + 0x4);
        } while (((void*)(cur)) != (void*)value4);
        value15 = cur;
    }
    return 1;
}
}   // namespace f4m_1405e81e0

// @f4 0x1405e82a0
// BSTArray<BGSScene *,BSTArrayHeapAllocator>::ForEach<<lambda_f52152e578b259609f765d07e3b9f473> >   bstarray.h:700
namespace f4m_1405e82b0 {
struct Item {
    uint8_t pad0[0x28];
    uint8_t flags;
    uint8_t pad29[0x8f];
    uint32_t value;
};

struct Context {
    uint8_t pad0[0x1e0];
    uint32_t count;
};

struct Group {
    Item** items;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

extern Context* DAT_1458d0898;

void BGSScene_StartOrEndScene(Item* item);

int BSTArray_ForEach_17(Group* self)
{
    Item** it = 0;
    if (self->count != 0) {
        it = self->items;
    }
    Item** end = 0;
    if (self->count != 0) {
        end = self->items + self->count;
    }
    for (; it != end; ++it) {
        Item* item = *it;
        if (item && (item->flags & 1)) {
            Context* ctx = DAT_1458d0898;
            if (ctx->count <= 0 || ((uint8_t)(item->value >> 8) & 1)) {
                BGSScene_StartOrEndScene(item);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405e82b0

// @f4 0x1405e8310
// BSTArray<TESTopic *,BSTArrayHeapAllocator>::ForEach<<lambda_f5e8f02630d0cd7b385713f72e014263> >   bstarray.h:712
namespace f4m_1405e8320 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic

struct BGSSaveLoadGame;

struct TESTopicInfo_1405e77c0
{
    void* vtbl;                 // 0x00
    void* pSourceFiles;         // 0x08
    uint32_t iFormFlags;        // 0x10
};

// BGSSaveLoadGame::LoadForm
bool BGSSaveLoadGame_LoadForm(BGSSaveLoadGame* apSaveLoad, TESTopicInfo_1405e77c0* apForm);

extern BGSSaveLoadGame* pSaveLoadGame;

struct TESTopic_1405e77c0
{
    char pad00[0x50];
    TESTopicInfo_1405e77c0** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult_1405e77c0
{
    kStop_1405e77c0 = 0,
    kContinue_1405e77c0 = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda_1405e77c0
{
    ForEachResult_1405e77c0* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult_1405e77c0 Reload(TESTopicInfo_1405e77c0* pInfo)
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue_1405e77c0;
    }
    ForEachResult_1405e77c0 operator()(TESTopic_1405e77c0* apTopic) const
    {
        ForEachResult_1405e77c0 e = kContinue_1405e77c0;
        for (uint32_t i = 0; e == kContinue_1405e77c0 && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo_1405e77c0* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue_1405e77c0;
        return *pResult;
    }
};

struct TopicArray_1405e77c0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator_1405e77c0
    {
        TESTopic_1405e77c0** p;
        TESTopic_1405e77c0*& operator*() const { return *p; }
        iterator_1405e77c0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405e77c0** o) const { return p != o; }
    };
    iterator_1405e77c0 begin() { iterator_1405e77c0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data); return r; }
    TESTopic_1405e77c0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data) + size; }

    ForEachResult_1405e77c0 BSTArray_ForEach_18(ReloadInfosLambda_1405e77c0& arFunctor);
};

ForEachResult_1405e77c0 TopicArray_1405e77c0::BSTArray_ForEach_18(ReloadInfosLambda_1405e77c0& arFunctor)
{
    ForEachResult_1405e77c0 eResult = kContinue_1405e77c0;
    iterator_1405e77c0 it = begin();
    TESTopic_1405e77c0** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_1405e77c0)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e8320

// @f4 0x1405e83d0
// BSTArray<TESTopic *,BSTArrayHeapAllocator>::ForEach<<lambda_fc6c46d61a38d2d277b13d35c164ada2> >   bstarray.h:700
namespace f4m_1405e83e0 {
// src: PC_PDB_2019 0x1405e83e0
// Shared/TESForms/Character/TESQuest.cpp
//
// BSTArray<TESTopic*,BSTArrayHeapAllocator>::ForEach<lambda>: walks the
// quest's topic array and releases and deletes every topic.

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESForm;

class TESTopic;

class TESDataHandler
{
public:
    void ReleaseForm(TESForm* form);
};

class TESForm
{
public:
    virtual ~TESForm();
};

class TESTopic : public TESForm
{
public:
    uint8_t unk08[0x38];  // 0x08
    void* unk40;          // 0x40
};

extern TESDataHandler* DAT_1458cf080;

struct Releaser
{
    BSContainer::ForEachResult operator()(TESTopic* pTopic) const
    {
        if (pTopic)
        {
            DAT_1458cf080->ReleaseForm(pTopic);
            pTopic->unk40 = 0;
            delete pTopic;
        }
        return BSContainer::kContinue;
    }
};

template <class T>
class TopicArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    T** begin() const { return empty() ? 0 : (T**)data; }
    T** end() const { return empty() ? 0 : (T**)data + size; }
};

BSContainer::ForEachResult BSTArray_ForEach_19(TopicArray<TESTopic> const* apArray, Releaser const& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    TESTopic** pBegin = apArray->begin();
    TESTopic** pEnd = apArray->end();
    for (; pBegin != pEnd; ++pBegin)
    {
        eResult = arFunctor(*pBegin);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e83e0

// @f4 0x1405e8460
// BSTArray<TESTopic *,BSTArrayHeapAllocator>::ForEach<<lambda_fe8e86d2f2036dea6fe0734e7a3d8a18> >   bstarray.h:712
namespace f4m_1405e8470 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic

struct BGSSaveLoadGame;

struct TESTopicInfo_1405e77c0
{
    void* vtbl;                 // 0x00
    void* pSourceFiles;         // 0x08
    uint32_t iFormFlags;        // 0x10
};

// BGSSaveLoadGame::LoadForm
bool BGSSaveLoadGame_LoadForm(BGSSaveLoadGame* apSaveLoad, TESTopicInfo_1405e77c0* apForm);

extern BGSSaveLoadGame* pSaveLoadGame;

struct TESTopic_1405e77c0
{
    char pad00[0x50];
    TESTopicInfo_1405e77c0** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult_1405e77c0
{
    kStop_1405e77c0 = 0,
    kContinue_1405e77c0 = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda_1405e77c0
{
    ForEachResult_1405e77c0* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult_1405e77c0 Reload(TESTopicInfo_1405e77c0* pInfo)
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue_1405e77c0;
    }
    ForEachResult_1405e77c0 operator()(TESTopic_1405e77c0* apTopic) const
    {
        ForEachResult_1405e77c0 e = kContinue_1405e77c0;
        for (uint32_t i = 0; e == kContinue_1405e77c0 && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo_1405e77c0* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue_1405e77c0;
        return *pResult;
    }
};

struct TopicArray_1405e77c0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator_1405e77c0
    {
        TESTopic_1405e77c0** p;
        TESTopic_1405e77c0*& operator*() const { return *p; }
        iterator_1405e77c0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405e77c0** o) const { return p != o; }
    };
    iterator_1405e77c0 begin() { iterator_1405e77c0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data); return r; }
    TESTopic_1405e77c0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data) + size; }

    ForEachResult_1405e77c0 BSTArray_ForEach_20(ReloadInfosLambda_1405e77c0& arFunctor);
};

ForEachResult_1405e77c0 TopicArray_1405e77c0::BSTArray_ForEach_20(ReloadInfosLambda_1405e77c0& arFunctor)
{
    ForEachResult_1405e77c0 eResult = kContinue_1405e77c0;
    iterator_1405e77c0 it = begin();
    TESTopic_1405e77c0** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_1405e77c0)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e8470

// @f4 0x1405e8660
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::CheckRefAgainstConditionsFunc>   bstarray.h:676
namespace f4m_1405e8670 {
struct Item;
struct Context;

uint32_t CheckRefAgainstConditionsFunc_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_21(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = CheckRefAgainstConditionsFunc_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1405e8670

// @f4 0x1405e86d0
// BSTArray<TESTopic *,BSTArrayHeapAllocator>::ForEach<TESQuest::ClearAllSaidOnceInfosFunctor>   bstarray.h:676
namespace f4m_1405e86e0 {
extern "C" void TESTopic_ClearSaidOnceInfos(void* item);

class ItemArray
{
public:
    uint32_t BSTArray_ForEach_22();

    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_22()
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
        TESTopic_ClearSaidOnceInfos(*element);
    return 1;
}
}   // namespace f4m_1405e86e0

// @f4 0x1405e8730
// BSTArray<BGSScene *,BSTArrayHeapAllocator>::ForEach<TESQuest::CompleteREFSceneActionFunctor>   bstarray.h:676
namespace f4m_1405e8740 {
struct ListedItem
{
    uint8_t unk00[0x28];
    uint8_t flags;

    void BGSScene_CompleteActionforRef(void* target);
};

struct ItemVisitor
{
    void* unk00;
    void* target;
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ListedItem** begin()
    {
        ListedItem** first = 0;
        if (size)
            first = static_cast<ListedItem**>(data);
        return first;
    }
    ListedItem** end()
    {
        ListedItem** last = 0;
        if (size)
            last = static_cast<ListedItem**>(data) + size;
        return last;
    }

    int BSTArray_ForEach_23(const ItemVisitor& visitor);
};

int ItemArray::BSTArray_ForEach_23(const ItemVisitor& visitor)
{
    for (ListedItem* item : *this)
    {
        if (item && (item->flags & 1))
            item->BGSScene_CompleteActionforRef(visitor.target);
    }
    return 1;
}
}   // namespace f4m_1405e8740

// @f4 0x1405e87a0
// BSTArray<TESTopic *,BSTArrayHeapAllocator>::ForEach<TESQuest::ContainsDialogueOfSubtypeFunctor>   bstarray.h:676
namespace f4m_1405e87b0 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

class BGSDialogueBranch;
struct DIALOGUE_DATA {
    uint8_t flags;
    uint8_t type;
    uint16_t subtype;
};
class TESTopic {
public:
    uint8_t storage[0x30];
    DIALOGUE_DATA data;
    uint32_t priorityAndJournalIndex;
    BGSDialogueBranch* ownerBranch;
};

enum DIALOGUE_SUBTYPE : int;
class TESQuest {
public:
    class ContainsDialogueOfSubtypeFunctor {
    public:
        TESTopic* pResult;
        BGSDialogueBranch* pBranch;
        DIALOGUE_SUBTYPE eSubtype;

        BSContainer::ForEachResult operator()(TESTopic* topic)
        {
            if ((!pBranch || topic->ownerBranch == pBranch) && topic->data.subtype == eSubtype)
                pResult = topic;
            return pResult ? BSContainer::Stop : BSContainer::Continue;
        }
    };
};


template<class T> class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : current(p) {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template<class F> BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x1405e87b0
template<class T, class Allocator> template<class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<TESTopic*, BSTArrayHeapAllocator>::ForEach(TESQuest::ContainsDialogueOfSubtypeFunctor&);
}   // namespace f4m_1405e87b0

// @f4 0x1405e8810
// BSTArray<TESTopic *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::ContainsKeywordDialogueFunctor>   bstarray.h:676
namespace f4m_1405e8820 {
class TESTopic
{
public:
    uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
    uint16_t unknown30;
    uint16_t usKeywordMode;
    uint32_t unknown34;
    void* pOwnerQuest;
    uint64_t unknown40;
    void* pKeyword;
};

enum ForEachResult { kStop, kContinue };

struct ContainsKeywordDialogueFunctor
{
    TESTopic* found;
    void* keyword;
    void* quest;

    ForEachResult operator()(TESTopic* const& apTopic)
    {
        TESTopic* topic = apTopic;
        if (!quest || topic->pOwnerQuest == quest) {
            switch (topic->usKeywordMode) {
            case 0:
                if (keyword == topic->pKeyword)
                    found = topic;
                break;
            case 2:
                if (keyword == nullptr)
                    found = topic;
                break;
            }
        }
        return found ? kStop : kContinue;
    }
};

class TESTopicArray
{
public:
    class iterator
    {
    public:
        iterator(TESTopic** apEntry) : entry(apEntry) {}
        TESTopic*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        TESTopic** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult BSTArray_ForEach_24(ContainsKeywordDialogueFunctor& functor) const;

    TESTopic** data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x1405e8820 (BSTArray<TESTopic*>::ForEach<ContainsKeywordDialogueFunctor>; placeholder name)
ForEachResult TESTopicArray::BSTArray_ForEach_24(ContainsKeywordDialogueFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1405e8820

// @f4 0x1405e8890
// BSTArray<TESTopic *,BSTArrayHeapAllocator>::ForEach<TESQuest::GetAllMatchingInfosFunctor>   bstarray.h:676
namespace f4m_1405e88a0 {
struct Item;
struct Context;

uint32_t TESQuest_GetAllMatchingInfosFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_25(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TESQuest_GetAllMatchingInfosFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1405e88a0

// @f4 0x1405e8980
// BSTArray<BGSScene *,BSTArrayHeapAllocator>::ForEach<TESQuest::OnStartUpShutDownFunctor>   bstarray.h:676
namespace f4m_1405e8990 {
struct Item {
    uint8_t pad[0xb8];
    uint8_t flags;
};

struct List {
    Item** data;
    uint64_t capacity;
    uint32_t size;

    Item** begin() const
    {
        Item** p = 0;
        if (size)
            p = data;
        return p;
    }
    Item** end() const
    {
        Item** p = 0;
        if (size)
            p = data + size;
        return p;
    }
};

void BGSScene_SetSceneActive(Item* item, uint8_t flag);

int BSTArray_ForEach_26(List* list, const uint8_t* flag)
{
    Item** it = list->begin();
    Item** last = list->end();
    for (; it != last; ++it) {
        Item* item = *it;
        if (item) {
            uint8_t f = *flag;
            if (!f || (item->flags & 1))
                BGSScene_SetSceneActive(item, f);
        }
    }
    return 1;
}
}   // namespace f4m_1405e8990

// @f4 0x1405e89f0
// BSTArray<BGSScene *,BSTArrayHeapAllocator>::ForEach<TESQuest::ResetAllSpeechChallengesFunctor>   bstarray.h:676
namespace f4m_1405e8a00 {
struct Node {
    uint8_t unk00[0xb0];
    Node* parent;    // +0xb0
    uint32_t flags;  // +0xb8

    bool BGSScene_QPlayerDialogueScene();
    void BGSScene_ResetSpeechChallengeInfos();

    // One level of the recursive flag lookup: ask the parent, else read bit 5.
    bool IsFlagSet() {
        if (parent)
            return parent->BGSScene_QPlayerDialogueScene();
        return (flags >> 5) & 1;
    }
};

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    Node** begin() {
        Node** first = 0;
        if (size)
            first = static_cast<Node**>(data);
        return first;
    }
    Node** end() {
        Node** last = 0;
        if (size)
            last = static_cast<Node**>(data) + size;
        return last;
    }

    int BSTArray_ForEach_27();
};

int NodeArray::BSTArray_ForEach_27() {
    for (Node* node : *this) {
        if (node && node->IsFlagSet())
            node->BGSScene_ResetSpeechChallengeInfos();
    }
    return 1;
}
}   // namespace f4m_1405e8a00

// @f4 0x1405e8a70
// BSTArray<BGSScene *,BSTArrayHeapAllocator>::ForEach<TESQuest::RestartSceneActionsOnForcedAliasRefFunctor>   bstarray.h:676
namespace f4m_1405e8a80 {
namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSScene
{
public:
    void RestartActiveActionForAlias(unsigned int aiAliasID);

    uint8_t  unk00[0x28];   // 0x00
    uint8_t  ucFlags28;     // 0x28
};

class TESQuest
{
public:
    class RestartSceneActionsOnForcedAliasRefFunctor
    {
    public:
        unsigned int iAliasID;  // 0x00
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;
    uint32_t  size;

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

template <class T, class Allocator>
template <class Functor>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(Functor& functor)
{
    T* iter = 0;
    if (size)
        iter = static_cast<T*>(allocator.data);
    T* end = 0;
    if (size)
        end = static_cast<T*>(allocator.data) + size;
    while (iter != end)
    {
        T pScene = *iter;
        if (pScene && (pScene->ucFlags28 & 1))
            pScene->RestartActiveActionForAlias(functor.iAliasID);
        ++iter;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult
BSTArray<BGSScene*, BSTArrayHeapAllocator>::ForEach<TESQuest::RestartSceneActionsOnForcedAliasRefFunctor>(
    TESQuest::RestartSceneActionsOnForcedAliasRefFunctor& functor);
}   // namespace f4m_1405e8a80

// @f4 0x1405e8ae0
// BSTArray<BGSScene *,BSTArrayHeapAllocator>::ForEach<TESQuest::RunActiveSceneFunctor>   bstarray.h:676
namespace f4m_1405e8af0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class name).  Reasoned field: how many menus hold the game in menu mode.
class UI {
public:
    bool GameIsPaused() const { return uiMenuModeCounter > 0; }

    uint8_t unk00[0x1e0];
    unsigned int uiMenuModeCounter;
};

extern UI* DAT_1458d0898;   // UI::pinstanceS

namespace TESAudio {
    bool QRadioCategoryPaused();
}

// src: PC_PDB_2019 (class and member names).  Reasoned flags.
class BGSScene {
public:
    enum {
        kFlag_RunInMenuMode = 1 << 8
    };

    void RunScene();

    bool IsActive() const { return (cActiveFlags & 1) != 0; }
    bool RunsInMenuMode() const { return ((uiFlags >> 8) & 1) != 0; }

    uint8_t unk00[0x28];
    uint8_t cActiveFlags;
    uint8_t unk29[0xb8 - 0x29];
    unsigned int uiFlags;
};

class TESQuest {
public:
    // src: PC_PDB_2019 (class and field names)
    class RunActiveSceneFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSScene* apScene)
        {
            if (apScene && apScene->IsActive()) {
                if (!DAT_1458d0898->GameIsPaused() ||
                    (apScene->RunsInMenuMode() && !TESAudio::QRadioCategoryPaused())) {
                    apScene->RunScene();
                }
            }
            return BSContainer::Continue;
        }

        TESQuest* pQuest;
    };
};

// src: PC_PDB_2019 0x1405e8af0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSScene*, BSTArrayHeapAllocator>::ForEach(TESQuest::RunActiveSceneFunctor&);
}   // namespace f4m_1405e8af0

// @f4 0x1405e8bd0
// TESQuest::ForEachAliasedRef<<lambda_2c176e51624649ec999a66516919935b> >   tesquest.h:859
namespace f4m_1405e8be0 {
// src: modding community (form header and reference counting)
struct TESFileArray;
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    T* get() const { return object; }

private:
    T* object;
};


// src: reasoned name for the owner of a resolved reference
class ScopedAliasedRef {
public:
    explicit ScopedAliasedRef(TESObjectREFR* ref) : object(ref) {}
    ~ScopedAliasedRef()
    {
        if (object)
            object->DecRef();
    }

    TESObjectREFR* get() const { return object; }

private:
    TESObjectREFR* object;
};

// src: PC_PDB_2019 0x14000ab60
class HandleManager;
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t bits;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ObjectRefHandle& handle, NiPointer<T>& ref) throw();
};

// src: PC_PDB_2019 0x1405e8be0 (quest fields and handle array types)
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* GetData() const { return static_cast<T*>(data); }
};

template <class T, unsigned InlineCount>
struct BSTSmallArray {
    uint32_t capacity;
    union {
        T* heapData;
        uint32_t inlineData[InlineCount];
    };
    BSTArrayBase elements;

    const T* GetData() const
    {
        return (capacity & 0x80000000u) ? reinterpret_cast<const T*>(inlineData) : heapData;
    }
};

// src: reasoned names for the quest's preceding subobjects
class BGSStoryManagerTreeForm : public TESForm {
    void* storyManagerData;
};

class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

struct AliasedLocationMap {
    void* allocator;
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const void* sentinel;
    void* allocation;
    void* entries;
};

struct FindAliasedRef;
class BGSQuestInstanceText;
class BGSBaseAlias;
class TESFile;

struct QuestFileOffset {
    TESFile* file;
    uint32_t offset;
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<QuestFileOffset> FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    AliasedLocationMap pAliasedLocMap;
    BSTArray<BSTSmallArray<ObjectRefHandle, 1> > hAliasedHandlesA;

    template <class Callback>
    void ForEachAliasedRef(const Callback& arFunc) const;
};

// src: reasoned name for the predicate that records a matching form ID
struct FindAliasedRef {
    bool* found;
    uint32_t formID;

    bool operator()(const TESObjectREFR* ref) const
    {
        if (ref && ref->iFormID == formID)
            *found = true;
        return !*found;
    }
};

// src: PC_PDB_2019 0x1405e8be0
template <>
void TESQuest::ForEachAliasedRef(const FindAliasedRef& arFunc) const
{
    uint32_t handleIndex = 0;
    int keepGoing = 1;
    for (uint32_t aliasIndex = 0; aliasIndex < pAliasesA.size && keepGoing == 1; ++aliasIndex) {
        const BSTSmallArray<ObjectRefHandle, 1>* handles = &hAliasedHandlesA.GetData()[aliasIndex];
        handleIndex = 0;
        for (; handleIndex < handles->elements.size && keepGoing == 1; ++handleIndex) {
            const ObjectRefHandle* data = (handles->capacity & 0x80000000u)
                                              ? reinterpret_cast<const ObjectRefHandle*>(handles->inlineData)
                                              : handles->heapData;
            TESObjectREFR* object;
            {
                NiPointer<TESObjectREFR> lookup;
                ObjectRefHandle handle = data[handleIndex];
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, lookup);
                object = lookup.get();
            }
            ScopedAliasedRef ref(object);
            keepGoing = arFunc(ref.get());
        }
    }
}
}   // namespace f4m_1405e8be0

// @f4 0x1405e8e20
// TESQuest::ForEachAliasedRef<<lambda_9dd4943cf4d300c34d22a000be3d1db1> >   tesquest.h:859
namespace f4m_1405e8e30 {
// src: PC_PDB_2019 0x1405e8e30
// void TESQuest::ForEachAliasedRef<lambda>(const lambda& arFunc) const (Shared/TESForms/Character/TESQuest.cpp): hands
// every reference filled into every alias of the quest to the functor until it asks to stop. This instance's lambda
// looks whether a reference also fills some alias other than a given one. Alias IDs are handed over by value.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>, reduced)
struct ObjectRefHandle
{
    ObjectRefHandle(const ObjectRefHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    bool operator==(const ObjectRefHandle& aRhs) const { return uiHandle == aRhs.uiHandle; }

    uint32_t uiHandle;   // 00
};

// src: PC_PDB_2019 (BGSBaseAlias, reduced)
class BGSBaseAlias
{
public:
    void* pVTable;            // 00
    void* pAliasNamePad;      // 08
    void* pOwningQuest;       // 10
    uint32_t uiAliasID;       // 18
};

// src: PC_PDB_2019 (BSTArray<T*, BSTArrayHeapAllocator>, reduced)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* const& operator[](uint32_t i) const { return ((T**)data)[i]; }
};

// src: PC_PDB_2019 (BSTSmallArray<ObjectRefHandle,1>)
struct HandleSmallArray
{
    const ObjectRefHandle* GetData() const { return bLocal ? (const ObjectRefHandle*)Local : pHeap; }
    const ObjectRefHandle& operator[](uint32_t i) const { return GetData()[i]; }

    uint32_t uiCapacity : 31;   // 00
    uint32_t bLocal : 1;
    union
    {
        ObjectRefHandle* pHeap;
        char Local[sizeof(ObjectRefHandle)];
    };                          // 08
    uint32_t uiSize;            // 10
};

// src: PC_PDB_2019 (BSTArray<BSTSmallArray<ObjectRefHandle,1>, BSTArrayHeapAllocator>, reduced)
struct HandleArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const HandleSmallArray& operator[](uint32_t i) const { return ((HandleSmallArray*)data)[i]; }
};

// src: PC_PDB_2019 (TESQuest, reduced to the alias arrays)
class TESQuest
{
public:
    template <class F>
    void ForEachAliasedRef(const F& arFunc) const;

    char unk00[0x70];
    PointerArray<BGSBaseAlias> pAliasesA;   // 70
    char unk88[0xb8 - 0x88];
    HandleArrayArray hAliasedHandlesA;      // b8
};

template <class F>
void TESQuest::ForEachAliasedRef(const F& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < pAliasesA.size && eResult == BSContainer::kContinue; ++i)
    {
        uint32_t uiAliasID = pAliasesA[i]->uiAliasID;
        const HandleSmallArray& rHandles = hAliasedHandlesA[i];
        for (uint32_t j = 0; j < rHandles.uiSize && eResult == BSContainer::kContinue; ++j)
            eResult = arFunc(uiAliasID, rHandles[j]);
    }
}

// The lambda: is the reference also in an alias other than the given one?
struct IsRefInOtherAliasFunctor
{
    BSContainer::ForEachResult operator()(uint32_t auiAliasID, ObjectRefHandle ahRef) const
    {
        if (auiAliasID != pAlias->uiAliasID)
            rbFound = (hRef == ahRef);
        return rbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbFound;                  // 00
    ObjectRefHandle hRef;           // 08
    const BGSBaseAlias* pAlias;     // 10
};

template void TESQuest::ForEachAliasedRef<IsRefInOtherAliasFunctor>(const IsRefInOtherAliasFunctor& arFunc) const;
}   // namespace f4m_1405e8e30

// @f4 0x1405e8ee0
// TESQuest::ForEachAliasedRef<<lambda_aef0cb9124e0518d5e0daec59236e7f7> >   tesquest.h:859
namespace f4m_1405e8ef0 {
// Walks a list of entries and, for each entry, every handle in its matching handle list, until the visitor stops.

namespace BSContainer
{
    // src: PC_PDB_2019 (enum name)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (class name)
class BSTSmallArrayHeapAllocatorCore
{
public:
    // src: PC_PDB_2019 0x141b11be0
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t local : 1;
};

// src: PC_PDB_2019 (class name)
template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    union {
        void* heapData;
        char localData[LOCAL_SIZE];
    };
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetData())[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T, uint32_t LOCAL_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * LOCAL_COUNT> > {
};

struct UnkEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
};

struct UnkOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<UnkEntry*, BSTArrayHeapAllocator> entries;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    BSTArray<BSTSmallArray<uint32_t, 2>, BSTArrayHeapAllocator> handleLists;
};

struct UnkVisitor;

BSContainer::ForEachResult lambda_aef0cb91_op_call(UnkVisitor* visitor, uint32_t id, uint32_t* handle);

void TESQuest_ForEachAliasedRef_3(UnkOwner* owner, UnkVisitor* visitor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < owner->entries.size && result == BSContainer::kContinue; ++i) {
        uint32_t id = static_cast<UnkEntry**>(owner->entries.data)[i]->id;
        BSTSmallArray<uint32_t, 2>& handles = static_cast<BSTSmallArray<uint32_t, 2>*>(owner->handleLists.data)[i];
        for (uint32_t j = 0; j < handles.size && result == BSContainer::kContinue; ++j) {
            uint32_t handle = handles[j];
            result = lambda_aef0cb91_op_call(visitor, id, &handle);
        }
    }
}
}   // namespace f4m_1405e8ef0

// @f4 0x1405e8fb0
// TESQuest::ForEachAliasedRef<<lambda_cd9b20f196e5f2c63879ee1fb0f985d7> >   tesquest.h:859
namespace f4m_1405e8fc0 {
class TESObjectREFR;
class BGSQuestInstanceText;
class TESFile;
class BGSLocation;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// BSUntypedPointerHandle<21, 5>: BSUntypedPointerHandle_21_5.h has the layout only. The game's handle has a user-declared
// copy constructor: a copy of it stays a load of its own (the layout alone would let the copy fold into its use), which
// is what the by-value handle of the functor below is in the game's code. It compares with operator==.
template <int V0, int V1> class BSUntypedPointerHandle;

template <> class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& a_rhs) : iBits(a_rhs.iBits) {}
    bool operator==(const BSUntypedPointerHandle& a_rhs) const { return iBits == a_rhs.iBits; }

    unsigned int iBits;   // 0x0
};

// BSPointerHandle<T0, T1>: BSPointerHandle.h has the layout only
template <class T0, class T1> class BSPointerHandle : public T1
{
};

// BSTArray<T, Allocator>: BSTArray_inst.h has the layout only; these are the two accessors this unit inlines
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return ((T*)this->data)[auiIndex]; }
    uint32_t GetSize() const { return this->size; }
};

// BSTSmallArrayHeapAllocator<Size>: BSTSmallArrayHeapAllocator_4.h has the bytes only. The top bit of the first word is
// set while the elements live in the buffer behind it, and clear while they live in a heap block.
template <uint32_t Size>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t unk00 : 31;
    uint32_t bUsingBuffer : 1;
    union
    {
        void* pHeapData;
        char Buffer[Size];
    };
};

// BSTSmallArray<T, N> (not in include/ yet): a BSTArray whose first N elements need no heap block
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    T* Data() const { return this->bUsingBuffer ? (T*)this->Buffer : (T*)this->pHeapData; }
    T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }
    uint32_t GetSize() const { return this->size; }
};

// BSTTuple<T0, T1> (not in include/ yet): a pair
template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

// BSTDefaultScatterTable<T0, T1> (TESForm.h declares it; not defined in include/ yet): no state of its own so far
template <class T0, class T1>
struct BSTDefaultScatterTable
{
};

// BSTHashMap<T0, T1, T2> (TESForm.h declares it; not defined in include/ yet): 0x30 bytes, layout not known yet
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

class TESQuest;

// BGSBaseAlias (not in include/ yet): BGSRefAlias::BGSRefAlias(TESQuest*, uint32_t) builds on its constructor
// 0x14056b810, which stores the string at 0x8, the quest at 0x10 and the alias ID at 0x18
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString unk08;   // 0x8
    TESQuest* unk10;       // 0x10
    unsigned int uiAliasID;   // 0x18
};

// BGSStoryManagerTreeForm (not in include/ yet): TESForm with one more field, which its constructor 0x140123fe0 zeroes
class BGSStoryManagerTreeForm : public TESForm
{
public:
    unsigned int unk20;
};

// TESFullName (not in include/ yet): BaseFormComponent with the name; its constructor 0x1400524a0 builds a
// BGSLocalizedString (8 bytes) at 0x8
class TESFullName : public BaseFormComponent
{
public:
    void* unk08;
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;                                               // 0x38
    unsigned int uiCurrentInstanceID;                                                                                  // 0x50
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;                                     // 0x58
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;                                                          // 0x70
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;                                     // 0x88
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;   // 0xB8

    template <class F>
    void ForEachAliasedRef(const F& arFunc) const;
};

// The lambda TESQuest::GetFormIDAliasID (0x1405dd160) hands over: the alias ID to fill in, and the handle to find
struct lambda_cd9b20f196e5f2c63879ee1fb0f985d7
{
    unsigned int* puiAliasID;
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* phRef;

    BSContainer::ForEachResult operator()(uint32_t auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
};

inline BSContainer::ForEachResult lambda_cd9b20f196e5f2c63879ee1fb0f985d7::operator()(uint32_t auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const
{
    if (ahRef == *phRef) {
        *puiAliasID = auiAliasID;
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x1405e8fc0
template <class F>
void TESQuest::ForEachAliasedRef(const F& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t uiAlias = 0; uiAlias < pAliasesA.GetSize() && eResult == BSContainer::kContinue; uiAlias++) {
        // Q14: the alias ID is read before the handles of the alias are bound, as the compiled order shows
        uint32_t uiAliasID = pAliasesA[uiAlias]->uiAliasID;
        const BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>& handles = hAliasedHandlesA[uiAlias];
        for (uint32_t uiRef = 0; uiRef < handles.GetSize() && eResult == BSContainer::kContinue; uiRef++)
            eResult = arFunc(uiAliasID, handles[uiRef]);
    }
}

template void TESQuest::ForEachAliasedRef<lambda_cd9b20f196e5f2c63879ee1fb0f985d7>(const lambda_cd9b20f196e5f2c63879ee1fb0f985d7&) const;
}   // namespace f4m_1405e8fc0

// @f4 0x1405e9060
// GridCellArray::ForEachAttachedCell<ForEachReferenceFunc<`anonymous namespace'::CheckRefAgainstConditionsFunc> >   gridcell.h:118
namespace f4m_1405e9070 {
struct GridEntry_1405e9070
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry_1405e9070** GridCellArray_Get(Grid* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference(GridEntry_1405e9070* entry, void* target);

int GridCellArray_ForEachAttachedCell(Grid* grid, void** target, GridEntry_1405e9070* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_1405e9070* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = TESObjectCELL_ForEachReference(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_1405e9070

// @f4 0x1405e9110
// TESDataHandler::ForEachCompiledFileInLoadOrder<<lambda_f9d9086a29b20642b30d85012146fa8d> >   tesdatahandler.h:570
namespace f4m_1405e9120 {
// TESDataHandler_ForEachCompiledFileInLoadOrder

// src: PC_PDB_2019 (BSScrapArray<T> = BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }
};

// src: PC_PDB_2019 (0x140130540 ?IsCompiledFile@TESFile@@QEBA_NXZ)
class TESFile {
public:
    bool IsCompiledFile() const;
};

// src: PC_PDB_2019 (0x1405de450 ?LoadAllChildDataFromFile@TESQuest@@QEAAXPEAVTESFile@@AEAV?$BSScrapArray@PEAVTESForm@@@@@Z)
class TESQuest {
public:
    uint8_t pad_00[0xF4];
    uint16_t flags;

    void LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arForms);
};

// src: reasoned name (TESDataHandler compiled file list slice)
class TESDataHandler {
public:
    uint8_t pad_00[0xFA8];
    TESFile* activeFile;
    BSSimpleList<TESFile*> files;
};

// src: reasoned name (functor holding quest and form scrap arrays)
struct QuestChildLoadFunctor {
    BSScrapArray<TESQuest*>* quests;
    BSScrapArray<TESForm*>* forms;
};

extern "C" int lambda_f9d9086a_op_call(QuestChildLoadFunctor* apFunctor, TESFile* apFile);

// Iterate compiled files in TESDataHandler, loading quest child data for each non-active compiled file,
// then dispatch the active file through lambda_f9d9086a_op_call if present.
// src: reasoned name
int LoadQuestChildDataFromCompiledFiles(TESDataHandler* apDataHandler, QuestChildLoadFunctor* apFunctor)
{
    int iResult = 1;
    BSSimpleList<TESFile*>* pNode = &apDataHandler->files;
    while (pNode && (pNode->m_pkNext || pNode->m_item))
    {
        TESFile* pFile = pNode->m_item;
        pNode = pNode->m_pkNext;
        if (pFile->IsCompiledFile() && pFile != apDataHandler->activeFile)
        {
            for (uint32_t i = 0; i < apFunctor->quests->size; ++i)
            {
                TESQuest* pQuest = (*apFunctor->quests)[i];
                pQuest->LoadAllChildDataFromFile(pFile, *apFunctor->forms);
                pQuest->flags |= 0x8000;
            }
            iResult = 1;
        }
    }

    if (apDataHandler->activeFile)
    {
        iResult = lambda_f9d9086a_op_call(apFunctor, apDataHandler->activeFile);
    }
    return iResult;
}
}   // namespace f4m_1405e9120

// @f4 0x1405e9210
// TESWorldSpace::ForEachFixedPersistentRef<`anonymous namespace'::CheckRefAgainstConditionsFunc>   tesworldspace.h:469
namespace f4m_1405e9220 {
class TESObjectREFR;
template <class T> struct BSTArrayIterator {
  T *ptr;
  template <class A> BSTArrayIterator(const A &array, unsigned index) {
    if (array.size == 0)
      ptr = 0;
    else
      ptr = static_cast<T *>(array.data) + index;
  }
  T &operator*() const { return *ptr; }
  bool operator!=(const BSTArrayIterator &other) const {
    return ptr != other.ptr;
  }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
};
struct RefArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArrayIterator<TESObjectREFR *> begin() const {
    return BSTArrayIterator<TESObjectREFR *>(*this, 0);
  }
  BSTArrayIterator<TESObjectREFR *> end() const {
    return BSTArrayIterator<TESObjectREFR *>(*this, size);
  }
};
extern void BSCRC32_GenerateCRC(unsigned &, unsigned, unsigned);
struct PersistentRefMap {
  struct Entry {
    unsigned key;
    RefArray *refs;
    Entry *next;
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Get(unsigned key, RefArray *&out) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *slot = entries + (size_t(hash) & (capacity - 1));
      if (slot && slot->next)
        do {
          if (slot->key == key) {
            found = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
    }
    bool exists = found != 0;
    if (exists)
      out = found->refs;
    return exists;
  }
};
extern BSSpinLock TESWorldSpace_PersistentDataLock;
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
namespace {
class CheckRefAgainstConditionsFunc {
public:
  BSContainer::ForEachResult CheckRefAgainstConditionsFunc_op_call(TESObjectREFR *);
};
} // namespace
class TESWorldSpace {
  char worldData[0x98];
  PersistentRefMap fixedPersistentRefMap;

public:
  void TESWorldSpace_GetMinimumCellCoord(int &, int &);
  void TESWorldSpace_GetMaximumCellCoord(int &, int &);
  template <class F>
  BSContainer::ForEachResult ForEachFixedPersistentRef(F &aFunc,
                                                       unsigned auiStartKey);
};
// src: PC_PDB_2019 0x1405e9220
template <>
BSContainer::ForEachResult
TESWorldSpace::ForEachFixedPersistentRef(CheckRefAgainstConditionsFunc &aFunc,
                                         unsigned auiStartKey) {
  using namespace BSContainer;
  TESWorldSpace_PersistentDataLock.Lock();
  int istartx, istarty, iendx, iendy;
  TESWorldSpace_GetMinimumCellCoord(istartx, istarty);
  TESWorldSpace_GetMaximumCellCoord(iendx, iendy);
  int y;
  if (auiStartKey != 0x7fff7fff) {
    istartx = static_cast<short>(auiStartKey >> 16);
    y = static_cast<short>(auiStartKey);
  } else
    y = istarty;
  ForEachResult result = Continue;
  for (int x = istartx; x < iendx && result == Continue; ++x, y = istarty) {
    for (; y < iendy && result == Continue; ++y) {
      unsigned key = (unsigned(x) << 16) | static_cast<unsigned short>(y);
      RefArray *refs = 0;
      if (fixedPersistentRefMap.Get(key, refs) && refs) {
        result = Continue;
        auto &&it = refs->begin();
        auto end = refs->end();
        if (it != end) {
          do {
            result = aFunc.CheckRefAgainstConditionsFunc_op_call(*it);
            if (result != Continue)
              goto nextCell;
          } while (++it != end);
        }
      }
    nextCell:
      continue;
    }
  }
  TESWorldSpace_PersistentDataLock.Unlock();
  return result;
}
}   // namespace f4m_1405e9220

// @f4 0x1405e9430
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::ForEachWorldSpaceFunctor<`anonymous namespace'::CheckRefAgainstConditionsFunc> >   tesdatahandler.h:384
namespace f4m_1405e9440 {
namespace BSContainer {enum ForEachResult { Stop,Continue };}
enum ENUM_FORM_ID { FORM_NONE=0 };
namespace {class CheckRefAgainstConditionsFunc;}
class TESWorldSpace:public TESForm {
public:
 BSContainer::ForEachResult TESWorldSpace_ForEachFixedPersistentRef(CheckRefAgainstConditionsFunc&,unsigned int);
 BSContainer::ForEachResult TESWorldSpace_ForEachMobilePersistentRef(CheckRefAgainstConditionsFunc&);
};
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : item(nullptr) {}
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* end) const { return item != end; }
    BSTArrayConstIterator& operator++() {
        ++item;
        return *this;
    }

private:
    const T* item;
};

// src: PC_PDB_2019, array bases and iteration over occupied elements
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0)
            return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }

    const T* EndPointer() const {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->data) + size;
    }
    T operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

};


namespace {
// Field meanings inferred from the current packet's continuation protocol.
template<class F>class ForEachWorldSpaceFunctor {
public:
 unsigned int currentKey,resumeKey;BSContainer::ForEachResult result;F& function;
 TESWorldSpace* startingWorld;bool started;
 BSContainer::ForEachResult operator()(TESForm* form) {
  TESWorldSpace* world=static_cast<TESWorldSpace*>(form);
  if(!started) {if(!startingWorld||startingWorld==world)started=true;}
  if(started) {
   if(currentKey==resumeKey)result=world->TESWorldSpace_ForEachMobilePersistentRef(function);
   if(result==BSContainer::Continue) {result=world->TESWorldSpace_ForEachFixedPersistentRef(function,currentKey);currentKey=resumeKey;}
  }
  return result;
 }
};
}
class TESDataHandler {
public:
 unsigned char precedingFields[104];BSTArray<TESForm*> pFormArrayA[159];
 template<class F>void ForEachFormOfType(ENUM_FORM_ID aeType,F& arFunc);
};
// src: PC_PDB_2019 0x1405e9440
template<>void TESDataHandler::ForEachFormOfType<ForEachWorldSpaceFunctor<CheckRefAgainstConditionsFunc> >(ENUM_FORM_ID aeType,ForEachWorldSpaceFunctor<CheckRefAgainstConditionsFunc>& arFunc) {
 const BSTArray<TESForm*>& forms=pFormArrayA[aeType];
 BSTArrayConstIterator<TESForm*> it=forms.begin();
 TESForm* const* last=forms.EndPointer();
 for(;it!=last;++it) {
  if(*it && arFunc(*it)==BSContainer::Stop)break;
 }
}
}   // namespace f4m_1405e9440

// @f4 0x1405e94f0
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::CheckUnloadedRefsFunctor>   tesdatahandler.h:384
namespace f4m_1405e9500 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int CheckUnloadedRefsFunctor_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && CheckUnloadedRefsFunctor_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1405e9500

// @f4 0x1405e9560
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::GetAllGoodLocationsFunctor>   tesdatahandler.h:384
namespace f4m_1405e9570 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int GetAllGoodLocationsFunctor_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_2(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && GetAllGoodLocationsFunctor_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1405e9570

// @f4 0x1405e95d0
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::LocationUnloadedUniqueActorFunctor>   tesdatahandler.h:384
namespace f4m_1405e95e0 {
struct FormRecord;
struct FormVisitor;
int32_t LocationUnloadedUniqueActorFunctor_op_call(FormVisitor* visitor, FormRecord* record);

struct FormArray
{
    FormRecord** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

};

struct FormRegistry
{
    unsigned char registryState[0x68];
    FormArray groups[1];

    void TESDataHandler_ForEachFormOfType_3(int32_t group, FormVisitor* visitor);
};

void FormRegistry::TESDataHandler_ForEachFormOfType_3(int32_t group, FormVisitor* visitor)
{
    const FormArray& forms = groups[group];
    FormRecord** cursor = 0;
    if (forms.count)
        cursor = forms.entries;
    FormRecord** end = 0;
    if (forms.count)
        end = forms.entries + forms.count;
    for (; cursor != end; ++cursor)
    {
        FormRecord* record = *cursor;
        if (record && LocationUnloadedUniqueActorFunctor_op_call(visitor, record) == 0)
            break;
    }
}
}   // namespace f4m_1405e95e0

// @f4 0x1405e9640
// TESDataHandler::ForEachFormOfType<<lambda_2c04837f51d7f4466d1e8aeddc1a2de5> >   tesdatahandler.h:413
namespace f4m_1405e9650 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kLCTN = 0x6b
};

// A quest.  src: RTTI; layout src: reasoned (flags at +0xf4)
class TESQuest : public TESForm {
public:
    // TESQuest::FreeAllChildData  // src: modding community (Buffout 4 PDB)
    void TESQuest_FreeAllChildData(bool force);

    bool IsFlag8000() const { return (flags & 0x8000) != 0; }
    bool IsFlag4000() const { return (flags & 0x4000) != 0; }

    uint8_t pad20[0xd4];
    uint16_t flags;
};

// The story manager.  src: RTTI
class BGSStoryTeller {
public:
    // BGSStoryTeller::GetIsQuestStarted  // src: modding community (Buffout 4 PDB)
    bool BGSStoryTeller_GetIsQuestStarted(TESQuest* quest);
};

// The story manager.  src: reasoned
extern BGSStoryTeller* DAT_1458d0778;

// _lambda_2c04837f51d7f4466d1e8aeddc1a2de5_: frees the child data of the quests that are not running (its type has no
// name in C++).
struct FreeQuestData2c04837f {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        TESQuest* quest = static_cast<TESQuest*>(form);
        if (quest->IsFlag8000() && (quest->IsFlag4000() || !DAT_1458d0778->BGSStoryTeller_GetIsQuestStarted(quest))) {
            quest->TESQuest_FreeAllChildData(false);
        }
        return BSContainer::kContinue;
    }
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<_lambda_2c04837f51d7f4466d1e8aeddc1a2de5_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_4(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_4<FreeQuestData2c04837f>(ENUM_FORM_ID type, FreeQuestData2c04837f& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_1405e9650

// @f4 0x1405e96d0
// TESDataHandler::ForEachFormOfType<<lambda_9b9616e65934704d15cb10dcd56e6c4b> >   tesdatahandler.h:413
namespace f4m_1405e96e0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_9b9616e6_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_5(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_9b9616e6_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1405e96e0

// @f4 0x1405e9890
// BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTScat   bstscattertable.h:1505
namespace f4m_1405e98a0 {

class BGSDialogueBranch;
class TESQuest;
// src: RTTI for the form type and its TESForm base.
class TESTopicInfo : public TESForm {};

// src: RTTI for the component and base classes, reasoned name for the localized text.
class TESFullName : public BaseFormComponent {
public:
    BSFixedString fullName;
};

// src: RTTI for the form and its bases, reasoned names for the dialogue fields.
class TESTopic : public TESForm, public TESFullName {
public:
    uint32_t GetTopicInfoCount() const { return topicInfos.size; }
    TESTopicInfo* GetTopicInfo(uint32_t index) const
    {
        return static_cast<TESTopicInfo* const*>(topicInfos.data)[index];
    }

    uint32_t dialogueData;
    float priority;
    BGSDialogueBranch* ownerBranch;
    TESQuest* ownerQuest;
    BSFixedString formEditorID;
    BSTArray<TESTopicInfo*, BSTArrayHeapAllocator> topicInfos;
};

class BGSSaveLoadGame {
public:
    // src: PC_PDB_2019 0x140cdc9d0
    void UnloadForm(TESForm* form, bool remove);
};

// src: reasoned name for the save/load manager singleton.
extern BGSSaveLoadGame* pSaveLoadGame;

namespace BSContainer {
    // src: PC_PDB_2019 for the enum, reasoned name for the continue value.
    enum ForEachResult : int { kContinue = 1 };
}

// src: reasoned names for the map's occupied entries and its allocator state.
typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> DialogueTopics;

struct TopicIter {
    explicit TopicIter(TESTopic* const* position) : ptr(position) {}
    TESTopic* const* ptr;
};

struct DialogueBranchEntry {
    BGSDialogueBranch* branch;
    DialogueTopics* topics;
    DialogueBranchEntry* next;
};

struct UnloadTopicInfos;

struct DialogueBranchTable {
    void ForEachImpl(const UnloadTopicInfos& aFunctor) const;

    uint32_t firstFree;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const DialogueBranchEntry* sentinel;
    void* allocatorContext;
    const DialogueBranchEntry* entries;
};

// src: reasoned name for the closure that unloads each topic's info forms.
struct UnloadTopicInfos {
    BSContainer::ForEachResult& result;
};

// src: PC_PDB_2019 0x1405e98a0
void DialogueBranchTable::ForEachImpl(const UnloadTopicInfos& aFunctor) const
{
    const DialogueBranchEntry* bucketStorage = entries;
    const DialogueBranchEntry* current = nullptr;
    const DialogueBranchEntry* limit = nullptr;
    // Q14: Keep the initial scan and the end lookup in traversal order.
    if (bucketStorage != nullptr) {
        current = bucketStorage;
        limit = bucketStorage + capacity;
        while (current < limit ? current->next == nullptr : false) {
            ++current;
        }
    }
    const DialogueBranchEntry* end = entries ? entries + capacity : nullptr;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; current != end && result == BSContainer::kContinue;) {
        const DialogueTopics* topics = current->topics;
        if (topics) {
            BSContainer::ForEachResult& topicResult = aFunctor.result;
            TopicIter start(topics->size == 0 ? nullptr :
                static_cast<TESTopic* const*>(topics->data));
            TopicIter finish(topics->size == 0 ? nullptr :
                static_cast<TESTopic* const*>(topics->data) + topics->size);

            const auto unloadTopic = [&topicResult](const TESTopic* topic) {
                uint32_t index = 0;
                const uint32_t& infoCount = topic->topicInfos.size;
                // Q14: Preserve the bounds check at the start of each iteration.
                while (index < infoCount ? index != infoCount : false) {
                    TESTopicInfo* info = topic->GetTopicInfo(index);
                    pSaveLoadGame->UnloadForm(info, false);
                    ++index;
                }
                topicResult = BSContainer::kContinue;
            };

            for (; start.ptr != finish.ptr; ++start.ptr) {
                unloadTopic(*start.ptr);
            }
        }
        result = aFunctor.result;
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace f4m_1405e98a0

// @f4 0x1405e99d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1505
namespace f4m_1405e99e0 {
class BGSLocation : public TESForm {};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm* apForm, unsigned auiVersion);
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const unsigned* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            unsigned uiValue = *apValues;
            unsigned uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

struct lambda_5b4d7653ebb31ef07cbd58b968724462
{
    BGSSaveGameBuffer* pBuffer; // name inferred

    void operator()(unsigned key, BGSLocation* location) const
    {
        pBuffer->SaveData(&key, 1, 0);
        pBuffer->SaveFormID(location, 0);
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const Entry* end) : current(end), limit(end) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    Iterator begin() const { return Iterator(*this); }
    Iterator end() const { return Iterator(pTable ? pTable + this->uiSize : 0); }

    // src: PC_PDB_2019 0x1405e99e0
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it = begin();
        Iterator last = end();
        for (; it != last; ++it)
            aFunctor(it.current->key, it.current->value);
    }

};

typedef BSTScatterTableEntry<unsigned, BGSLocation*, BSTScatterTableDefaultKVStorage> LocationEntry;
typedef BSTScatterTableTraits<unsigned, BGSLocation*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<LocationEntry>, 8> LocationTraits;
template void BSTScatterTableBase<LocationTraits>::ForEachImpl(const lambda_5b4d7653ebb31ef07cbd58b968724462&) const;
}   // namespace f4m_1405e99e0

// @f4 0x1405e9c10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1505
namespace f4m_1405e9c20 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the
// data at +8, its capacity at +0x10, the bytes written at +0x14)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID(uint32_t formID, uint32_t flags);
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID_2(TESForm* form, uint32_t flags);
    // BGSSaveGameBuffer::ExpandBuffer  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);

    // Writes one value.  src: modding community (Buffout 4 PDB, name)
    template <class T>
    void SaveSimpleData(T value)
    {
        uint32_t newSize = size + sizeof(T);
        if (newSize > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        }
        *reinterpret_cast<T*>(data + size) = value;
        size = newSize;
    }

    uint64_t pad00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// A hash table: form ids to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CountTable {
public:
    struct Entry {
        uint32_t key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_cfce860408249e45e758144a5a413bba_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_cfce860408249e45e758144a5a413bba_: saves each key with its count (its type has no name in C++).
struct SaveCounts {
    BSContainer::ForEachResult operator()(uint32_t& key, uint32_t& count)
    {
        buffer->BGSSaveGameBuffer_SaveFormID(key, 0);
        buffer->SaveSimpleData(count);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CountTable::BSTScatterTableBase_ForEachImpl<SaveCounts>(SaveCounts& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1405e9c20

// @f4 0x1405e9d00
// BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTScat   bstscattertable.h:1505
namespace f4m_1405e9d10 {
class BGSDialogueBranch;

class TESTopic
{
public:
    void ClearSaidOnceInfos();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        T* p;
        const_iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& o) const { return p != o.p; }
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<T*>(data) + size);
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiHeader;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

class TESQuest
{
public:
    class ClearAllSaidOnceInfosFunctor
    {
    public:
        void operator()(TESTopic* apTopic) const
        {
            apTopic->ClearSaidOnceInfos();
        }
    };

    template <class Functor>
    class ForEachTopicFunctor
    {
    public:
        const Functor& rFunctor;

        void operator()(const BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTScatterTableDefaultKVStorage>& arEntry) const
        {
            BSTArray<TESTopic*>* pTopics = arEntry.value;
            if (pTopics)
            {
                for (BSTArray<TESTopic*>::const_iterator pIt = pTopics->begin(), pEnd = pTopics->end(); pIt != pEnd; ++pIt)
                {
                    rFunctor(*pIt);
                }
            }
        }
    };
};

template <class Traits>
struct BSTScatterTableBase
{
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::allocator_type allocator_type;

    struct const_iterator
    {
        const entry_type* pCur;
        const entry_type* pEnd;

        const_iterator() : pCur(0), pEnd(0) {}

        const_iterator(const entry_type* apStart, const entry_type* apEnd) : pCur(apStart), pEnd(apEnd) {}

        void AdvanceToValid()
        {
            while (pCur < pEnd ? pCur->pNext == 0 : false)
                ++pCur;
        }

        const entry_type& operator*() const { return *pCur; }

        const_iterator& operator++()
        {
            do
            {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const { return pCur != arOther.pCur; }
    };

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;
    allocator_type kAllocator;

    const_iterator begin() const
    {
        const_iterator it;
        const entry_type* pEntries = kAllocator.pEntries;
        if (pEntries)
        {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiSize;
            it.AdvanceToValid();
        }
        return it;
    }

    const_iterator end() const
    {
        const entry_type* pEntries = kAllocator.pEntries;
        const entry_type* pEnd = pEntries ? (pEntries + uiSize) : 0;
        return const_iterator(pEnd, pEnd);
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;
};

typedef BSTScatterTableTraits<
    BGSDialogueBranch*,
    BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> >,
    8>
    BranchTopicTableTraits;

// src: PC_PDB_2019 0x1405e9d10
template <>
template <>
void BSTScatterTableBase<BranchTopicTableTraits>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor> >(
    const TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor>& aFunctor) const
{
    const_iterator it = begin();
    const_iterator endIt = end();
    for (; it != endIt; ++it)
    {
        aFunctor(*it);
    }
}
}   // namespace f4m_1405e9d10

// @f4 0x1405e9de0
// BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTScat   bstscattertable.h:1505
namespace f4m_1405e9df0 {
class BGSDialogueBranch;  // src: RTTI

// src: RTTI
class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;  // src: reasoned name
};

// src: RTTI. Field names describe dialogue topic data.
class TESTopic : public TESForm, public TESFullName {
public:
    uint8_t topicFlags;
    uint8_t dialogueType;
    uint16_t subtype;
    uint32_t subtypeName;
    BGSDialogueBranch* ownerBranch;
};

// src: modding community
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }

    template <class Functor>
    void ForEach(Functor& aFunctor)
    {
        T* current = begin();
        T* last = end();
        for (; current != last; ++current) {
            if (!aFunctor(*current))
                break;
        }
    }
};

// src: PC_PDB_2019
class TESQuest {
public:
    class ContainsDialogueOfSubtypeFunctor {
    public:
        TESTopic* topic;  // src: reasoned name
        BGSDialogueBranch* branch;  // src: reasoned name
        uint32_t subtype;  // src: reasoned name

        bool operator()(TESTopic* aTopic)
        {
            if ((!branch || aTopic->ownerBranch == branch) && aTopic->subtype == subtype)
                topic = aTopic;
            return topic == 0;
        }
    };

    template <class Functor>
    class ForEachTopicFunctor {
    public:
        Functor& rFunctor;

        void operator()(BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>* aTopics) const
        {
            if (aTopics)
                aTopics->ForEach(rFunctor);
        }
    };
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage;

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t allocationState;  // src: reasoned name
    Entry* entries;  // src: reasoned name
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Allocator EntryAllocator;
};

template <class Traits>
class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;

    // src: reasoned names for the hash table state
    uint32_t hashShift;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    typename Traits::EntryAllocator allocator;

    // src: reasoned name
    class ConstIterator {
    public:
        ConstIterator() : current(0), last(0) {}
        explicit ConstIterator(const Entry* aLast) : current(aLast), last(aLast) {}

        void Reset(const Entry* aCurrent, const Entry* aLast)
        {
            last = aLast;
            current = aCurrent;
            const Entry*& entry = current;
            while (entry < aLast ? entry->next == 0 : false)
                ++entry;
        }

        void operator++()
        {
            do {
                ++current;
            } while (current < last && !current->next);
        }

        bool operator!=(const ConstIterator& other) const { return current != other.current; }

        const Entry* operator->() const { return current; }

    private:
        const Entry* current;
        const Entry* last;
    };

    ConstIterator begin() const
    {
        const Entry* entries = allocator.entries;
        ConstIterator iter;
        if (entries)
            iter.Reset(entries, entries + capacity);
        return iter;
    }

    ConstIterator end() const
    {
        const Entry* entries = allocator.entries;
        if (entries)
            return ConstIterator(entries + capacity);
        return ConstIterator();
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator>* TopicArrayPtr;  // src: reasoned name
typedef BSTScatterTableTraits<
    BGSDialogueBranch*, TopicArrayPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<
        BSTScatterTableEntry<BGSDialogueBranch*, TopicArrayPtr, BSTScatterTableDefaultKVStorage> >,
    8> BranchTopicTraits;  // src: reasoned name

// src: PC_PDB_2019 0x1405e9df0
template <>
template <>
void BSTScatterTableBase<BranchTopicTraits>::ForEachImpl(
    const TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>& aFunctor) const
{
    ConstIterator current = begin();
    ConstIterator last = end();
    for (; current != last; ++current)
        aFunctor(current->key, current->value);
}
}   // namespace f4m_1405e9df0

// @f4 0x1405e9ed0
// BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTScat   bstscattertable.h:1505
namespace f4m_1405e9ee0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) == BSContainer::kStop)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

class BGSDialogueBranch;
class BGSKeyword;

// src: PC_PDB_2019 (TESTopic: the subtype at 0x32, the owning branch at 0x38, the keyword at 0x48)
class TESTopic : public TESForm
{
public:
    char cData20[0x32 - 0x20];
    unsigned short usSubtype;            // 0x32
    char cData34[0x38 - 0x34];
    BGSDialogueBranch* pOwnerBranch;     // 0x38
    char cData40[0x48 - 0x40];
    BGSKeyword* pKeyword;                // 0x48
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits;

// src: PC_PDB_2019 (TESQuest: walks its topics branch by branch)
class TESQuest : public TESForm
{
public:
    // Hands every topic of a branch's topic array to a topic functor.
    template <class Functor>
    class ForEachTopicFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BGSDialogueBranch* const& arpBranch, BSTArray<TESTopic*>* const& arpTopics) const
        {
            if (arpTopics)
                arpTopics->ForEach(rFunctor);
            return BSContainer::kContinue;
        }

        Functor& rFunctor;
    };
};

namespace
{
    // Finds the first topic of a branch (any branch when none is set) with the keyword (subtype 0) or, without a
    // keyword, any subtype 2 topic.
    // src: PC_PDB_2019 (anonymous ContainsKeywordDialogueFunctor)
    class ContainsKeywordDialogueFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if (!pBranch || apTopic->pOwnerBranch == pBranch)
            {
                switch (apTopic->usSubtype)
                {
                case 0:
                    if (pKeyword == apTopic->pKeyword)
                        pFound = apTopic;
                    break;
                case 2:
                    if (!pKeyword)
                        pFound = apTopic;
                    break;
                }
            }
            return pFound ? BSContainer::kStop : BSContainer::kContinue;
        }

        TESTopic* pFound;                // 0x00
        BGSKeyword* pKeyword;            // 0x08
        BGSDialogueBranch* pBranch;      // 0x10
    };
}

// src: PC_PDB_2019 (BSTScatterTableBase: the capacity at 0x04, the entries at 0x20; entry = key, value, next)
template <class Traits>
class BSTScatterTableBase;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
class BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            while (!IsValid())
                ++pEntry;
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;

    uint32_t uiPad00;
    uint32_t uiCapacity;    // 0x04
    char cTableData[0x18];
    Entry* pEntries;        // 0x20
};

// Calls the functor on every entry until it asks to stop.
// src: PC_PDB_2019 0x1405e9ee0
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
template <class Functor>
void BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >::ForEachImpl(const Functor& aFunctor) const
{
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        if (aFunctor(it->kKey, it->kValue) == BSContainer::kStop)
            break;
    }
}

template void BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTScatterTableDefaultKVStorage> >, 8> >::ForEachImpl<TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor> >(
    const TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>& aFunctor) const;
}   // namespace f4m_1405e9ee0

// @f4 0x1405e9fd0
// BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTScat   bstscattertable.h:1505
namespace f4m_1405e9fe0 {
// BSTScatterTableBase<..BGSDialogueBranch*, BSTArray<TESTopic*>*..>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>>
// src: PC_PDB_2019 0x1405e9fe0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

template <class T, class Allocator>
class BSTArray;

namespace BSContainer
{
	template <class Container, class Functor>
	ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
	{
		ForEachResult eResult = kContinue;
		for (typename Container::iterator it = arContainer.begin(), itEnd = arContainer.end(); it != itEnd; ++it)
		{
			eResult = arFunctor(*it);
			if (eResult != kContinue)
				break;
		}
		return eResult;
	}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator
	{
	public:
		iterator(T* apItem) : pItem(apItem) {}
		T& operator*() const { return *pItem; }
		iterator& operator++() { ++pItem; return *this; }
		bool operator!=(const iterator& aRHS) const { return pItem != aRHS.pItem; }
		T* pItem;
	};
	bool empty() const { return size == 0; }
	iterator begin() const { return iterator(empty() ? 0 : static_cast<T*>(Allocator::data)); }
	iterator end() const { return iterator(empty() ? 0 : static_cast<T*>(Allocator::data) + size); }
};

class BGSDialogueBranch;
class TESTopic;

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
	typedef typename Traits::EntryType Entry;

	static bool IsEndOrValid(const Entry* p, const Entry* e) { return p >= e || p->pNext != 0; }

protected:
	template <class Functor>
	void ForEachImpl(const Functor& aFunctor) const;

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

class TESQuest
{
public:
	class GetAllMatchingInfosFunctor
	{
	public:
		BSContainer::ForEachResult operator()(TESTopic* apTopic);
	};

	template <class F>
	class ForEachTopicFunctor
	{
	public:
		template <class Entry>
		BSContainer::ForEachResult operator()(const Entry& arEntry) const
		{
			if (arEntry.value)
				BSContainer::ForEach(*arEntry.value, rFunctor);
			return BSContainer::kContinue;
		}

		F& rFunctor;
	};
};

typedef BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> TopicEntry;
typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>, BSTScatterTableHeapAllocator<TopicEntry>, 8> TopicTraits;

template <>
template <>
void BSTScatterTableBase<TopicTraits>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor> >(
	const TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>& aFunctor) const
{
	const Entry* pCurrent = 0;
	const Entry* pEnd = 0;
	if (kAllocator.pEntries)
	{
		pCurrent = kAllocator.pEntries;
		pEnd = kAllocator.pEntries + uiCapacity;
		while (!IsEndOrValid(pCurrent, pEnd))
			++pCurrent;
	}
	const Entry* pStop = kAllocator.pEntries ? kAllocator.pEntries + uiCapacity : 0;
	while (pCurrent != pStop)
	{
		if (aFunctor(*pCurrent) != BSContainer::kContinue)
			break;
		do
		{
			++pCurrent;
		} while (pCurrent < pEnd && !pCurrent->pNext);
	}
}
}   // namespace f4m_1405e9fe0

// @f4 0x1405ea0d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTScat   bstscattertable.h:1505
namespace f4m_1405ea0e0 {
// addr: 0x1405ea1a0
// src: public symbol PC_PDB_2019 0x1405ea1a0

struct BGSDialogueBranch_1405ea1a0;

struct TESTopic_1405ea1a0
{
    uint8_t pad00[0x32];
    uint16_t eSubtype; // +0x32
};

enum ForEachResult_1405ea1a0
{
    kStop_1405ea1a0 = 0,
    kContinue_1405ea1a0 = 1
};

struct TopicArray_1405ea1a0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct TopicIterator_1405ea1a0
    {
        TESTopic_1405ea1a0** p;
        TESTopic_1405ea1a0*& operator*() const { return *p; }
        TopicIterator_1405ea1a0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405ea1a0** o) const { return p != o; }
    };
    TopicIterator_1405ea1a0 begin() { TopicIterator_1405ea1a0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405ea1a0**>(data); return r; }
    TESTopic_1405ea1a0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405ea1a0**>(data) + size; }

    template <class Functor>
    ForEachResult_1405ea1a0 ForEach(Functor& aFunctor)
    {
        ForEachResult_1405ea1a0 eResult = kContinue_1405ea1a0;
        TopicIterator_1405ea1a0 it = begin();
        TESTopic_1405ea1a0** itEnd = end();
        for (; it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != kContinue_1405ea1a0)
                break;
        }
        return eResult;
    }
};

struct HasHellosFunctor_1405ea1a0
{
    bool bHasHellos;

    ForEachResult_1405ea1a0 operator()(TESTopic_1405ea1a0* apTopic)
    {
        if (apTopic->eSubtype == 0x76)
            bHasHellos = true;
        return kContinue_1405ea1a0;
    }
};

struct ForEachTopicFunctor_1405ea1a0
{
    HasHellosFunctor_1405ea1a0& rFunctor;

    ForEachResult_1405ea1a0 operator()(BGSDialogueBranch_1405ea1a0* /*apBranch*/, TopicArray_1405ea1a0* apTopics) const
    {
        if (apTopics)
            return apTopics->ForEach(rFunctor);
        return kContinue_1405ea1a0;
    }
};

struct BranchTopicEntry_1405ea1a0
{
    static bool IsSlotUnused(const BranchTopicEntry_1405ea1a0* apEntry, const BranchTopicEntry_1405ea1a0* apEnd)
    {
        return apEntry < apEnd && apEntry->pNext == 0;
    }

    BGSDialogueBranch_1405ea1a0* pKey;      // +0x00
    TopicArray_1405ea1a0* pValue;           // +0x08
    BranchTopicEntry_1405ea1a0* pNext;      // +0x10
};

struct BranchTopicTable_1405ea1a0
{
    uint32_t uiPad00;                       // +0x00
    uint32_t uiSize;                        // +0x04
    uint32_t uiFree;                        // +0x08
    uint32_t uiGood;                        // +0x0C
    void* pEOL;                             // +0x10
    void* pAllocPad;                        // +0x18
    const BranchTopicEntry_1405ea1a0* pTable; // +0x20

    struct BranchTopicIterator_1405ea1a0
    {
        const BranchTopicEntry_1405ea1a0* pEntry;
        const BranchTopicEntry_1405ea1a0* pEnd;

        BranchTopicIterator_1405ea1a0(const BranchTopicEntry_1405ea1a0* apEntry, const BranchTopicEntry_1405ea1a0* apEnd)
            : pEntry(apEntry), pEnd(apEnd) {}

        BranchTopicIterator_1405ea1a0& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const BranchTopicEntry_1405ea1a0* apOther) const
        {
            return pEntry != apOther;
        }

        const BranchTopicEntry_1405ea1a0& operator*() const { return *pEntry; }
    };

    BranchTopicIterator_1405ea1a0 begin() const
    {
        const BranchTopicEntry_1405ea1a0* pEntry = 0;
        const BranchTopicEntry_1405ea1a0* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + uiSize;
            pEntry = pTable;
            while (BranchTopicEntry_1405ea1a0::IsSlotUnused(pEntry, pEnd))
                ++pEntry;
        }
        return BranchTopicIterator_1405ea1a0(pEntry, pEnd);
    }

    const BranchTopicEntry_1405ea1a0* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }

    void BSTScatterTableBase_ForEachImpl_2(const ForEachTopicFunctor_1405ea1a0& aFunctor) const;
};

void BranchTopicTable_1405ea1a0::BSTScatterTableBase_ForEachImpl_2(const ForEachTopicFunctor_1405ea1a0& aFunctor) const
{
    BranchTopicIterator_1405ea1a0 it = begin();
    const BranchTopicEntry_1405ea1a0* pLast = end();
    while (it != pLast)
    {
        aFunctor((*it).pKey, (*it).pValue);
        ++it;
    }
}
}   // namespace f4m_1405ea0e0

// @f4 0x1405ea190
// BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTScat   bstscattertable.h:1505
namespace f4m_1405ea1a0 {
// addr: 0x1405ea1a0
// src: public symbol PC_PDB_2019 0x1405ea1a0

struct BGSDialogueBranch_1405ea1a0;

struct TESTopic_1405ea1a0
{
    uint8_t pad00[0x32];
    uint16_t eSubtype; // +0x32
};

enum ForEachResult_1405ea1a0
{
    kStop_1405ea1a0 = 0,
    kContinue_1405ea1a0 = 1
};

struct TopicArray_1405ea1a0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct TopicIterator_1405ea1a0
    {
        TESTopic_1405ea1a0** p;
        TESTopic_1405ea1a0*& operator*() const { return *p; }
        TopicIterator_1405ea1a0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405ea1a0** o) const { return p != o; }
    };
    TopicIterator_1405ea1a0 begin() { TopicIterator_1405ea1a0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405ea1a0**>(data); return r; }
    TESTopic_1405ea1a0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405ea1a0**>(data) + size; }

    template <class Functor>
    ForEachResult_1405ea1a0 ForEach(Functor& aFunctor)
    {
        ForEachResult_1405ea1a0 eResult = kContinue_1405ea1a0;
        TopicIterator_1405ea1a0 it = begin();
        TESTopic_1405ea1a0** itEnd = end();
        for (; it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != kContinue_1405ea1a0)
                break;
        }
        return eResult;
    }
};

struct HasHellosFunctor_1405ea1a0
{
    bool bHasHellos;

    ForEachResult_1405ea1a0 operator()(TESTopic_1405ea1a0* apTopic)
    {
        if (apTopic->eSubtype == 0x58)
            bHasHellos = true;
        return kContinue_1405ea1a0;
    }
};

struct ForEachTopicFunctor_1405ea1a0
{
    HasHellosFunctor_1405ea1a0& rFunctor;

    ForEachResult_1405ea1a0 operator()(BGSDialogueBranch_1405ea1a0* /*apBranch*/, TopicArray_1405ea1a0* apTopics) const
    {
        if (apTopics)
            return apTopics->ForEach(rFunctor);
        return kContinue_1405ea1a0;
    }
};

struct BranchTopicEntry_1405ea1a0
{
    static bool IsSlotUnused(const BranchTopicEntry_1405ea1a0* apEntry, const BranchTopicEntry_1405ea1a0* apEnd)
    {
        return apEntry < apEnd && apEntry->pNext == 0;
    }

    BGSDialogueBranch_1405ea1a0* pKey;      // +0x00
    TopicArray_1405ea1a0* pValue;           // +0x08
    BranchTopicEntry_1405ea1a0* pNext;      // +0x10
};

struct BranchTopicTable_1405ea1a0
{
    uint32_t uiPad00;                       // +0x00
    uint32_t uiSize;                        // +0x04
    uint32_t uiFree;                        // +0x08
    uint32_t uiGood;                        // +0x0C
    void* pEOL;                             // +0x10
    void* pAllocPad;                        // +0x18
    const BranchTopicEntry_1405ea1a0* pTable; // +0x20

    struct BranchTopicIterator_1405ea1a0
    {
        const BranchTopicEntry_1405ea1a0* pEntry;
        const BranchTopicEntry_1405ea1a0* pEnd;

        BranchTopicIterator_1405ea1a0(const BranchTopicEntry_1405ea1a0* apEntry, const BranchTopicEntry_1405ea1a0* apEnd)
            : pEntry(apEntry), pEnd(apEnd) {}

        BranchTopicIterator_1405ea1a0& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const BranchTopicEntry_1405ea1a0* apOther) const
        {
            return pEntry != apOther;
        }

        const BranchTopicEntry_1405ea1a0& operator*() const { return *pEntry; }
    };

    BranchTopicIterator_1405ea1a0 begin() const
    {
        const BranchTopicEntry_1405ea1a0* pEntry = 0;
        const BranchTopicEntry_1405ea1a0* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + uiSize;
            pEntry = pTable;
            while (BranchTopicEntry_1405ea1a0::IsSlotUnused(pEntry, pEnd))
                ++pEntry;
        }
        return BranchTopicIterator_1405ea1a0(pEntry, pEnd);
    }

    const BranchTopicEntry_1405ea1a0* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }

    void BSTScatterTableBase_ForEachImpl_3(const ForEachTopicFunctor_1405ea1a0& aFunctor) const;
};

void BranchTopicTable_1405ea1a0::BSTScatterTableBase_ForEachImpl_3(const ForEachTopicFunctor_1405ea1a0& aFunctor) const
{
    BranchTopicIterator_1405ea1a0 it = begin();
    const BranchTopicEntry_1405ea1a0* pLast = end();
    while (it != pLast)
    {
        aFunctor((*it).pKey, (*it).pValue);
        ++it;
    }
}
}   // namespace f4m_1405ea1a0

// @f4 0x1405ea250
// BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTScat   bstscattertable.h:1505
namespace f4m_1405ea260 {
extern "C" uint32_t TESQuest_ClearArraysFunctor_op_call(void* visitor, uint64_t key, uint64_t val);

struct _1405ea260_Entry {
    uint64_t key;
    uint64_t val;
    _1405ea260_Entry* next;
};

struct _1405ea260_Iter {
    _1405ea260_Entry* cur;
    _1405ea260_Entry* end;

    _1405ea260_Iter(_1405ea260_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1405ea260_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1405ea260_Entry* entries;

    _1405ea260_Iter Begin() const {
        return _1405ea260_Iter(entries, cap);
    }

    _1405ea260_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _1405ea260_TraverseEntries(_1405ea260_Table* table, void* visitor) {
    _1405ea260_Iter it = table->Begin();
    _1405ea260_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = TESQuest_ClearArraysFunctor_op_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1405ea260

// @f4 0x1405ea300
// TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<`anonymous namespace'::CheckRefAgainstConditionsFunc> >   tesdatahandler.h:719
namespace f4m_1405ea310 {
// TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<`anonymous namespace'::CheckRefAgainstConditionsFunc> >
// src: PC_PDB_2019 0x1405ea310
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace { struct CheckRefAgainstConditionsFunc { void* p; }; }

class TESObjectCELL;
BSContainer::ForEachResult TESObjectCELL_ForEachReference(TESObjectCELL* apCell, CheckRefAgainstConditionsFunc& arFunc); // TESObjectCELL::ForEachReference<...>

template <class F> struct ForEachReferenceFunc
{
    F& rFunc;
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const { return TESObjectCELL_ForEachReference(apCell, rFunc); }
};

template <class T> struct NiTPrimitiveArray_1405ea310
{
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

class TESDataHandler
{
public:
    char pad[0xf60];
    NiTPrimitiveArray_1405ea310<TESObjectCELL*> interiorCells; // +0xf60
    template <class F> BSContainer::ForEachResult ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt);
};

template <class F> BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    unsigned int uiCount = interiorCells.m_usSize;
    unsigned int i = 0;
    if (apStartInt)
    {
        for (; i < uiCount; i++)
        {
            if (apStartInt == interiorCells.m_pBase[i])
                break;
        }
    }
    for (; i < uiCount && result == BSContainer::kContinue; i++)
    {
        TESObjectCELL* pCell = interiorCells.m_pBase[i];
        if (pCell)
            result = arFunc(pCell);
    }
    return result;
}

template BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<CheckRefAgainstConditionsFunc> >(const ForEachReferenceFunc<CheckRefAgainstConditionsFunc>&, TESObjectCELL*);
}   // namespace f4m_1405ea310

// @f4 0x1405ea3b0
// ExtraDataList::ForEachLinkedRef<`anonymous namespace'::CheckRefAgainstConditionsFunc>   extradatalist.h:1178
namespace f4m_1405ea3c0 {
struct Pool_FUN_1405ea3c0 { void* a; void* b; void* c; };
struct Lock_FUN_1405ea3c0 { void* a; };
struct Inner_FUN_1405ea3c0 { void* a; };
struct Node_FUN_1405ea3c0 { void* f00; void* f08; void* f10; Inner_FUN_1405ea3c0 inner; };
struct Args_FUN_1405ea3c0 { void* value; Node_FUN_1405ea3c0* node; uint8_t* flag; };

void BSReadWriteLock_LockForRead(Lock_FUN_1405ea3c0* lock) throw();
void BSReadWriteLock_UnlockRead(Lock_FUN_1405ea3c0* lock) throw();
Node_FUN_1405ea3c0* BaseExtraList_GetExtraData(Pool_FUN_1405ea3c0* pool, uint8_t size) throw();
void BSTArray_ForEach_28(Inner_FUN_1405ea3c0* inner, Args_FUN_1405ea3c0* args) throw();

struct Guard_FUN_1405ea3c0 {
    explicit Guard_FUN_1405ea3c0(Lock_FUN_1405ea3c0* l) throw() : lock(l) { BSReadWriteLock_LockForRead(l); }
    void Release() throw() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    Lock_FUN_1405ea3c0* lock;
};

class Owner_FUN_1405ea3c0 {
public:
    void ExtraDataList_ForEachLinkedRef(void* value) throw();

    void* f00;
    Pool_FUN_1405ea3c0 pool;
    Lock_FUN_1405ea3c0 lock;
};

void Owner_FUN_1405ea3c0::ExtraDataList_ForEachLinkedRef(void* value) throw()
{
    Guard_FUN_1405ea3c0 guard(&lock);
    Node_FUN_1405ea3c0* node = BaseExtraList_GetExtraData(&pool, 0x50);
    guard.Release();
    if (node) {
        uint8_t flag = 1;
        Args_FUN_1405ea3c0 args = { value, node, &flag };
        BSTArray_ForEach_28(&node->inner, &args);
    }
}
}   // namespace f4m_1405ea3c0

// @f4 0x1405ea430
// TES::ForEachLoadedCell<ForEachReferenceFunc<`anonymous namespace'::CheckRefAgainstConditionsFunc> >   tes.h:522
namespace f4m_1405ea440 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* tes_f;
extern "C" int GridCellArray_ForEachAttachedCell(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* TES_GetSkyCell(const TES_14053fd70* apTES);
extern "C" int TESObjectCELL_ForEachReference(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int TES_ForEachLoadedCell(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)tes_f + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = TES_GetSkyCell(self);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_1405ea440

// @f4 0x1405ea4c0
// TES::ForEachLoadedReference<`anonymous namespace'::CheckRefAgainstConditionsFunc>   tes.h:728
namespace f4m_1405ea4d0 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class CheckRefAgainstConditionsFunc;
typedef CheckRefAgainstConditionsFunc LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference(const CheckRefAgainstConditionsFunc& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

// src: PC_PDB_2019 0x1405ea4d0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_f->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference(arFunc);
done:
    return result;
}
}   // namespace f4m_1405ea4d0

// @f4 0x1405ea550
// TESWorldSpace::ForEachMobilePersistentRef<`anonymous namespace'::CheckRefAgainstConditionsFunc>   tesworldspace.h:462
namespace f4m_1405ea560 {
extern BSSpinLock TESWorldSpace_PersistentDataLock;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);

struct Part_1405ea560 {};
uint32_t BSTArray_ForEach_21(Part_1405ea560* part, void* argument);

struct Owner_1405ea560
{
    char pad000[0xc8];
    Part_1405ea560 part;    // 0xc8
};

// Calls the part at +0xc8 while holding the global lock, and returns its result.
uint32_t TESWorldSpace_ForEachMobilePersistentRef(Owner_1405ea560* owner, void* argument)
{
    BSSpinLock_Lock(&TESWorldSpace_PersistentDataLock, 0);
    uint32_t result = BSTArray_ForEach_21(&owner->part, argument);
    uint32_t lockCount = TESWorldSpace_PersistentDataLock.lockCount;
    if (lockCount - 1 == 0)
    {
        TESWorldSpace_PersistentDataLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&TESWorldSpace_PersistentDataLock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&TESWorldSpace_PersistentDataLock.lockCount);
    }
    return result;
}
}   // namespace f4m_1405ea560

// @f4 0x1405ea5e0
// ExtraLinkedRef::ForEachPair<`anonymous namespace'::CheckRefAgainstConditionsFunc>   extradataobjects.h:1302
namespace f4m_1405ea5f0 {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct CallArgs
{
    void* unknown000;
    void* unknown008;
    uint8_t* flagPtr;
};

void BSTArray_ForEach_28(void* object, CallArgs* args);

void ExtraLinkedRef_ForEachPair(Object* object, void* source, uint8_t flag)
{
    CallArgs args;
    args.unknown000 = source;
    args.unknown008 = object;
    args.flagPtr = &flag;
    BSTArray_ForEach_28(&object->unknown018, &args);
}
}   // namespace f4m_1405ea5f0

// @f4 0x1405ea610
// `anonymous namespace'::ForEachPersistentCellReference<`anonymous namespace'::CheckRefAgainstConditionsFunc>   tesquest.cpp:2718
namespace f4m_1405ea620 {
// src: PC_PDB_2019 0x1405ea620
struct TESObjectCELL;
struct TESForm;
struct TESWorldSpace;
struct TESObjectList;
struct TESRegionList;
struct CheckRefAgainstConditionsFunc;

struct ForEachWorldSpaceFunctor {
    unsigned int uiStartKey;
    unsigned int uiCursor;
    int eResult;
    CheckRefAgainstConditionsFunc* pFunc;
    TESWorldSpace* pStartWorld;
    bool bStarted;
};

struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct HotloadEventSource {
    BSSpinLock mLock;
    PointerArray pSinksA;
    PointerArray pPendingRegistersA;
    PointerArray pPendingUnregistersA;
    unsigned char cNotifying;
};

struct CellPointerArray {
    void* pVTable;
    TESObjectCELL** pBase;
    unsigned short usMaxSize;
    unsigned short usSize;
    unsigned short usESize;
    unsigned short usGrowBy;
};

struct TESDataHandler : HotloadEventSource {
    char singletonBase;
    TESObjectList* pObjectList;
    PointerArray pFormArrayA[159];
    TESRegionList* pRegionList;
    CellPointerArray arrayInteriorCells;
    int TESDataHandler_ForEachFormOfType_6(unsigned int, ForEachWorldSpaceFunctor&);
};

extern TESDataHandler* DAT_1458cf080;

int TESObjectCELL_ForEachReference(TESObjectCELL* apCell, CheckRefAgainstConditionsFunc& arFunc);

int ForEachPersistentCellReference_f(CheckRefAgainstConditionsFunc& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld, unsigned int auiStartKey)
{
    TESDataHandler* dh = DAT_1458cf080;
    int result;
    if (!apStartWorld) {
        result = 1;
        unsigned int i = 0;
        unsigned int n = dh->arrayInteriorCells.usSize;
        if (apStartCell) {
            for (; i < n; ++i) {
                if (apStartCell == dh->arrayInteriorCells.pBase[i])
                    break;
            }
        }
        for (; i < n; ++i) {
            if (result != 1)
                break;
            TESObjectCELL* c = dh->arrayInteriorCells.pBase[i];
            if (c)
                result = TESObjectCELL_ForEachReference(c, arFunc);
        }
        dh = DAT_1458cf080;
    } else {
        result = 1;
    }
    if (result == 1) {
        ForEachWorldSpaceFunctor f;
        f.uiStartKey = auiStartKey;
        f.uiCursor = 0x7fff7fff;
        f.eResult = 1;
        f.pFunc = &arFunc;
        f.pStartWorld = apStartWorld;
        f.bStarted = false;
        dh->TESDataHandler_ForEachFormOfType_6(0x4a, f);
        result = f.eResult;
    }
    return result;
}
}   // namespace f4m_1405ea620

// @f4 0x1405ea730
// BGSStoryEvent::ForEachRefMember<<lambda_41724be00e3fa78d8b2ef360ed3df609> >   bgsstoryevent.h:43
namespace f4m_1405ea740 {
bool BGSStoryEvent_CheckMemberType(void* object, int index, int unused);
int lambda_41724be0_op_call(void* target, int* value);

struct SlotHolder_1405ea740
{
    uint64_t unk00;
    void* slots[6];
};

void BGSStoryEvent_ForEachRefMember(SlotHolder_1405ea740* holder, void* target)
{
    int result = 1;
    for (uint32_t i = 0; i < 6; ++i)
    {
        if (result != 1)
            break;

        if (holder->slots[i] != 0 && BGSStoryEvent_CheckMemberType(holder, i, 0))
        {
            int value = (int)(uintptr_t)holder->slots[i];
            result = lambda_41724be0_op_call(target, &value);
        }
    }
}
}   // namespace f4m_1405ea740

// @f4 0x1405ea8c0
// TESQuest::ForEachScene<<lambda_4b4612593568fd72f4d48566de063748> >   tesquest.h:809
namespace f4m_1405ea8d0 {
extern "C" void BGSSaveLoadGame_UnloadForm(void* manager, void* item, uint8_t flags);

extern void* pSaveLoadGame;

class ObjectList
{
public:
    uint8_t unknown000[0x290];
    void** items;
    uint8_t unknown298[0x8];
    uint32_t count;
};

void TESQuest_ForEachScene(ObjectList* object)
{
    void** begin = object->count == 0 ? 0 : object->items;
    void** end = object->count == 0 ? 0 : object->items + object->count;
    for (void** item = begin; item != end; ++item)
        BGSSaveLoadGame_UnloadForm(pSaveLoadGame, *item, 0);
}
}   // namespace f4m_1405ea8d0

// @f4 0x1405ea990
// BGSLocation::ForEachSpecialRef<FindUnloadedDataForSpecialRefVisitor>   bgslocation.h:362
namespace f4m_1405ea9a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BGSLocationRefType;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Where an unloaded reference is.  src: PC_PDB_2019 (UnloadedRefData, 12 bytes; layout from its use)
struct UnloadedRefData
{
    UnloadedRefData(unsigned int auiRefID) : uiRefID(auiRefID), uiParentSpaceID(0), iCellKey(0x7fff7fff) {}
    // Q14: member-wise copies, as the kept BSTArray<UnloadedRefData>::Add 0x14018e690 copies the element dword by dword
    UnloadedRefData(const UnloadedRefData& arRhs) : uiRefID(arRhs.uiRefID), uiParentSpaceID(arRhs.uiParentSpaceID), iCellKey(arRhs.iCellKey) {}
    UnloadedRefData& operator=(const UnloadedRefData& arRhs) { uiRefID = arRhs.uiRefID; uiParentSpaceID = arRhs.uiParentSpaceID; iCellKey = arRhs.iCellKey; return *this; }

    unsigned int uiRefID;
    unsigned int uiParentSpaceID;
    int iCellKey;
};

// src: PC_PDB_2019 (SpecialRefData, 24 bytes)
struct SpecialRefData
{
    BGSLocationRefType* pType;
    UnloadedRefData Data;
};

// Finds the unloaded data of a special reference.  src: PC_PDB_2019 (FindUnloadedDataForSpecialRefVisitor, 16 bytes)
class FindUnloadedDataForSpecialRefVisitor
{
public:
    BSContainer::ForEachResult operator()(const UnloadedRefData& arData)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        // Q14: the element ID is the left operand (the game loads it and compares it with the search ID in memory)
        if (arData.uiRefID == uiSearchID)
        {
            *pFoundData = arData;
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    UnloadedRefData* pFoundData;
    unsigned int uiSearchID;
};

// src: PC_PDB_2019 (BGSLocation, 320 bytes: SpecialRefsA at 0x80, NewSpecialRefsA at 0xd0)
class BGSLocation
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachSpecialRef(F& aVisitor) const;

    char cData[0x80];
    BSTArray<SpecialRefData> SpecialRefsA;
    char cData2[0xd0 - 0x98];
    BSTArray<BSTTuple<BGSLocationRefType*, unsigned int> > NewSpecialRefsA;
};

// src: PC_PDB_2019 0x1405ea9a0
template <>
BSContainer::ForEachResult BGSLocation::ForEachSpecialRef<FindUnloadedDataForSpecialRefVisitor>(FindUnloadedDataForSpecialRefVisitor& aVisitor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    const unsigned int uiCount = SpecialRefsA.size;
    for (unsigned int i = 0; i < uiCount && eResult == BSContainer::Continue; ++i)
        eResult = aVisitor(SpecialRefsA[i].Data);
    if (eResult == BSContainer::Continue)
    {
        for (BSTArray<BSTTuple<BGSLocationRefType*, unsigned int> >::const_iterator it = NewSpecialRefsA.begin(), itEnd = NewSpecialRefsA.end(); it != itEnd; ++it)
        {
            eResult = aVisitor(UnloadedRefData((*it).second));
            if (eResult != BSContainer::Continue)
                break;
        }
    }
    return eResult;
}
}   // namespace f4m_1405ea9a0

// @f4 0x1405eaa90
// BGSLocation::ForEachSpecialRef<`anonymous namespace'::FindUnloadedSpecialRefsForRefTypeVisitor>   bgslocation.h:362
namespace f4m_1405eaaa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
    uint8_t pad88[0x8];
    int32_t m90; // +0x90
    uint8_t pad94[0x3c];
    unsigned char md0; // +0xd0
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
    unsigned char m1b; // +0x1b
};

struct Object3
{
    void* __restrict m0; // +0x0
};

struct StackObj48
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void BSTArray_Add_4(void*, Object3*);
unsigned char TESQuest_CanRefBeAlias(Object3*, int, int, int32_t, unsigned char);
void BSTArray_ForEach_29(void*, void*);

int BGSLocation_ForEachSpecialRef(Object* aVisitor, Object2* apArg1)
{
    int tmp;
    StackObj30 tmp2;
    StackObj48 tmp3;
    tmp = 1;
    int value;
    value = aVisitor->m90;
    if (value != 0)
    {
        unsigned __int64 cur = (unsigned int)value;
        __int64 cur2 = 0;
        Object3* sub;
        do
        {
            auto t2 = (uint8_t*)aVisitor->m80;
            sub = (Object3*)(t2 + cur2);
            if ((void*)sub->m0 == (void*)apArg1->m8)
            {
                if ((TESQuest_CanRefBeAlias(sub, apArg1->m18, apArg1->m19, apArg1->m1a, apArg1->m1b)) != 0)
                {
                    auto t1 = apArg1->m0;
                    BSTArray_Add_4(t1, sub);
                }
            }
            tmp = 1;
            cur2 = 0x18 + cur2;
            cur = cur - 1;
        } while ((cur) != 0);
    }
    tmp2.m0 = 0;
    tmp3.m0 = &tmp2;
    tmp2.m8 = 0;
    tmp2.m10 = 0x7fff7fff;
    tmp3.m10 = apArg1;
    tmp3.m8 = &tmp;
    BSTArray_ForEach_29(&aVisitor->md0, &tmp3);
    return tmp;
}
}   // namespace f4m_1405eaaa0

// @f4 0x1405eabf0
// TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor> >   tesquest.h:997
namespace f4m_1405eac00 {
struct Item_1405eac00 { char pad[0x30]; };
struct Target_1405eac00;

void BSTScatterTableBase_ForEachImpl_4(Item_1405eac00* item, void* arg);
void TESTopic_ClearSaidOnceInfos(void* p);

struct PtrArray_1405eac00
{
    void** data;
    uint32_t pad08[2];
    uint32_t size;
    uint32_t pad14;

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Owner_1405eac00
{
    char pad00[0x1a8];
    union
    {
        Item_1405eac00 items[2];
        struct
        {
            char pad[0x58];
            PtrArray_1405eac00 arrays[6];
        } tail;
    };
};

void TESQuest_ForEachTopicArray_5(Owner_1405eac00* self, void* arg)
{
    for (int i = 0; i < 2; ++i)
        BSTScatterTableBase_ForEachImpl_4(&self->items[i], arg);
    for (int i = 0; i < 6; ++i)
    {
        PtrArray_1405eac00* a = &self->tail.arrays[i];
        if (a)
        {
            void** it = a->begin();
            void** last = a->end();
            for (; it != last; ++it)
                TESTopic_ClearSaidOnceInfos(*it);
        }
    }
}
}   // namespace f4m_1405eac00

// @f4 0x1405eaca0
// TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor> >   tesquest.h:997
namespace f4m_1405eacb0 {
class BGSDialogueBranch;
class BGSQuestInstanceText;
class BGSBaseAlias;
class BGSLocation;
class BGSQuestObjective;
class TESFile;
class TESGlobal;
class TESQuestStage;
struct TESConditionItem;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // src: PC_PDB_2019 0x1405e87b0 (the game's own out-of-line copy for this functor)
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class KVStorage> struct BSTScatterTableEntry {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase
{
public:
    template <class Functor>
    void ForEach(const Functor& arFunctor) const { ForEachImpl(arFunctor); }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& arFunctor) const;

public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

template <class Key, class Value> struct BSTDefaultScatterTable;

// Only the part this function uses: an 8-byte header, then the scatter table at +0x08 (layout inferred).
template <class Key, class Value, template <class, class> class TableType>
class BSTHashMap
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
        Table;

    uint64_t uiUnknown00;   // meaning unknown
    Table kTable;
};

template <class Container, class Access> struct BSTSmallIndexScatterTableTraits;

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class BSReadWriteLock
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    uint32_t uiUnknown04;   // meaning unknown
};

class TESCondition
{
public:
    TESConditionItem* pHead;   // meaning inferred
};

struct QUEST_DATA
{
    uint64_t uiUnknown00;   // meaning unknown
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESFullName
{
public:
    virtual ~TESFullName();

    BSFixedString cFullName;   // meaning inferred
};

class BGSStoryManagerTreeForm : public TESForm
{
public:
    uint64_t uiUnknown20;   // meaning unknown
};

class TESTopic : public TESForm, public TESFullName
{
public:
    unsigned char ucUnknown30;   // meaning unknown
    unsigned char ucUnknown31;   // meaning unknown
    unsigned short usSubtype;    // dialogue subtype (name inferred)
    uint32_t uiUnknown34;        // meaning unknown
    BGSDialogueBranch* pOwnerBranch;   // name inferred
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    class ContainsDialogueOfSubtypeFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if ((!pBranch || apTopic->pOwnerBranch == pBranch) && apTopic->usSubtype == uiSubtype)
                pFound = apTopic;
            return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
        }

        TESTopic* pFound;            // name inferred
        BGSDialogueBranch* pBranch;  // name inferred
        unsigned int uiSubtype;      // name inferred
    };

    template <class Functor>
    class ForEachTopicFunctor
    {
    public:
        void operator()(TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }

        Functor& rFunctor;
    };

    template <class Functor>
    void ForEachTopicArray(const Functor& functor);

    struct ListStagesAccess;
    struct ListObjectivesAccess;
    struct AliasesAccess;

    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    BSTArray<void*, BSTArrayHeapAllocator> hAliasedHandlesA;   // element type not modelled
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*, BSTArrayHeapAllocator>,
        ListStagesAccess> > StageTable;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>,
        ListObjectivesAccess> > ObjectiveTable;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>,
        AliasesAccess> > AliasesTable;
    TESCondition objConditions;
    TESCondition StoryManagerConditions;
    BSTHashMap<BGSDialogueBranch*, TopicArray*, BSTDefaultScatterTable> BranchedDialogueA[2];
    TopicArray TopicsA[6];
};

// src: PC_PDB_2019 0x1405eacb0
template <>
void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor> >(
    const TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>& functor)
{
    for (int i = 0; i < 2; ++i)
        BranchedDialogueA[i].kTable.ForEach(functor);

    for (int i = 0; i < 6; ++i)
        functor(&TopicsA[i]);
}
}   // namespace f4m_1405eacb0

// @f4 0x1405ead70
// TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<`anonymous namespace'::ContainsKeywordDialogueFunctor> >   tesquest.h:997
namespace f4m_1405ead80 {
struct TESTopic {
    uint8_t pad00[0x32];
    uint16_t subtype;
    uint8_t pad34[4];
    void* ownerBranch;
    uint8_t pad40[8];
    void* subtypeKeyword;
};

namespace {
struct ContainsKeywordDialogueFunctor {
    TESTopic* result;
    void* keyword;
    void* branch;

    bool operator()(TESTopic* topic) const {
        if (!branch || topic->ownerBranch == branch) {
            switch (topic->subtype) {
            case 0:
                if (keyword == topic->subtypeKeyword) {
                    const_cast<ContainsKeywordDialogueFunctor*>(this)->result = topic;
                }
                break;
            case 2:
                if (keyword == 0) {
                    const_cast<ContainsKeywordDialogueFunctor*>(this)->result = topic;
                }
                break;
            }
        }
        return result == 0;
    }
};
}

struct ScatterTableView {
    uint8_t data[0x28];
};

struct BranchedDialogueSlot {
    uint8_t pad00[8];
    ScatterTableView table;
};

template <typename T>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    struct iterator {
        T* ptr;
        explicit iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() const {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }
    iterator end() const {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size_t(size));
    }
};

class TESQuest {
public:
    template <typename T>
    struct ForEachTopicFunctor {
        T& rFunctor;

        void operator()(BSTArray<TESTopic*>* pTopics) const {
            if (!pTopics) return;
            T& func = rFunctor;
            BSTArray<TESTopic*>::iterator first = pTopics->begin();
            BSTArray<TESTopic*>::iterator last = pTopics->end();
            for (; first != last; ++first) {
                if (!func(*first)) {
                    break;
                }
            }
        }
    };

    uint8_t pad00[0x1a0];
    BranchedDialogueSlot BranchedDialogueA[2];
    BSTArray<TESTopic*> TopicsA[6];

    template <typename T>
    void ForEachTopicArray(const T& functor);
};

void BSTScatterTableBase_ForEachImpl_5(ScatterTableView* table, const TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>* functor);

// src: PC_PDB_2019 0x1405ead80
template <>
void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor> >(
    const TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>& functor)
{
    for (int i = 0; i < 2; ++i) {
        BSTScatterTableBase_ForEachImpl_5(&BranchedDialogueA[i].table, &functor);
    }
    for (int i = 0; i < 6; ++i) {
        functor(&TopicsA[i]);
    }
}
}   // namespace f4m_1405ead80

// @f4 0x1405eae50
// TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor> >   tesquest.h:997
namespace f4m_1405eae60 {
// src: PC_PDB_2019 0x1405eae60

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESTopic
{
public:
    char pad00[0x32];
    unsigned short usSubtype;   // +0x32
};

class BGSDialogueBranch;

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* pCurrent;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd && eResult == BSContainer::kContinue; ++kIter)
            eResult = arFunctor(*kIter);
        return eResult;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {};

class TESQuest;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESQuest;

protected:
    template <class F>
    void ForEachImpl(const F& arFunctor) const;

public:
    char pad00[0x28];
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;
typedef BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage> >, 8> >
    BranchTopicTable;

struct BranchTopicMap
{
    void* pPad00;
    BranchTopicTable kTable;   // +0x08
};

class TESQuest
{
public:
    class HasGreetingsFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if (apTopic->usSubtype == 0x76)
                bHasGreetings = true;
            return BSContainer::kContinue;
        }
        bool bHasGreetings;
    };

    template <class T>
    class ForEachTopicFunctor
    {
    public:
        void operator()(const TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }
        T& rFunctor;
    };

    template <class F>
    void ForEachTopicArray(const F& functor);

    char pad000[0x1a0];
    BranchTopicMap BranchedDialogueA[2];   // +0x1a0
    TopicArray TopicsA[6];                 // +0x200
};

template <class F>
void TESQuest::ForEachTopicArray(const F& functor)
{
    for (unsigned int i = 0; i < 2; ++i)
        BranchedDialogueA[i].kTable.ForEachImpl(functor);
    for (unsigned int i = 0; i < 6; ++i)
        functor(&TopicsA[i]);
}

template void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor> >(const TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor>&);
}   // namespace f4m_1405eae60

// @f4 0x1405eaf10
// TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor> >   tesquest.h:997
namespace f4m_1405eaf20 {
// src: PC_PDB_2019 0x1405eaf20

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESTopic
{
public:
    char pad00[0x32];
    unsigned short usSubtype;   // +0x32
};

class BGSDialogueBranch;

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* pCurrent;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd && eResult == BSContainer::kContinue; ++kIter)
            eResult = arFunctor(*kIter);
        return eResult;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {};

class TESQuest;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESQuest;

protected:
    template <class F>
    void ForEachImpl(const F& arFunctor) const;

public:
    char pad00[0x28];
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;
typedef BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage> >, 8> >
    BranchTopicTable;

struct BranchTopicMap
{
    void* pPad00;
    BranchTopicTable kTable;   // +0x08
};

class TESQuest
{
public:
    class HasHellosFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if (apTopic->usSubtype == 0x58)
                bHasHellos = true;
            return BSContainer::kContinue;
        }
        bool bHasHellos;
    };

    template <class T>
    class ForEachTopicFunctor
    {
    public:
        void operator()(const TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }
        T& rFunctor;
    };

    template <class F>
    void ForEachTopicArray(const F& functor);

    char pad000[0x1a0];
    BranchTopicMap BranchedDialogueA[2];   // +0x1a0
    TopicArray TopicsA[6];                 // +0x200
};

template <class F>
void TESQuest::ForEachTopicArray(const F& functor)
{
    for (unsigned int i = 0; i < 2; ++i)
        BranchedDialogueA[i].kTable.ForEachImpl(functor);
    for (unsigned int i = 0; i < 6; ++i)
        functor(&TopicsA[i]);
}

template void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor> >(const TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor>&);
}   // namespace f4m_1405eaf20

// @f4 0x1405eafd0
// TESQuest::ForEachTopicArray<TESQuest::ClearArraysFunctor>   tesquest.h:997
namespace f4m_1405eafe0 {
struct _1405ea260_Table;
void _1405ea260_TraverseEntries(_1405ea260_Table* table, void* context);

struct Tab_1405eafe0
{
    char bytes[0x30];
};

class Object_1405eafe0
{
public:
    virtual ~Object_1405eafe0();
    char pad[0x38];
    void* field40;
};

extern void* DAT_1458cf080;
void TESDataHandler_ReleaseForm(void* manager, Object_1405eafe0* object);

struct Array_1405eafe0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    Object_1405eafe0** begin() { return size == 0 ? 0 : (Object_1405eafe0**)data; }
    Object_1405eafe0** end() { return size == 0 ? 0 : (Object_1405eafe0**)data + size; }
};

class Owner_1405eafe0
{
public:
    void TESQuest_ForEachTopicArray_6(void* context);

    char pad[0x1a8];
    union
    {
        Tab_1405eafe0 tabs[2];      // 0x1a8
        struct
        {
            char pad1a8[0x58];
            Array_1405eafe0 arrays[6];  // 0x200
        };
    };
};

void Owner_1405eafe0::TESQuest_ForEachTopicArray_6(void* context)
{
    for (int i = 0; i < 2; ++i)
        _1405ea260_TraverseEntries((_1405ea260_Table*)&tabs[i], context);
    Array_1405eafe0* array = arrays;
    for (int64_t n = 6; n != 0; --n, ++array)
    {
        if (array)
        {
            Object_1405eafe0** it = array->begin();
            Object_1405eafe0** last = array->end();
            for (; it != last; ++it)
            {
                Object_1405eafe0* object = *it;
                if (object)
                {
                    TESDataHandler_ReleaseForm(DAT_1458cf080, object);
                    object->field40 = 0;
                    delete object;
                }
            }
            if (array->data)
            {
                array->Deallocate();
                array->size = 0;
            }
        }
    }
}
}   // namespace f4m_1405eafe0

// @f4 0x1405eb0b0
// TESQuest::ForEachTopicInfo<<lambda_58211eaf473454fd99244719eee1abb8> >   tesquest.h:1011
namespace f4m_1405eb0c0 {
struct BSReadWriteLock { uint32_t writerThread; uint32_t lockState; };

class BGSBaseAlias;
class BGSDialogueBranch;
class BGSLocation;
class BGSQuestInstanceText;
class BGSQuestObjective;
class TESFile;
class TESQuest;
class TESQuestStage;
class TESTopic;

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    enum { kPendingTopicInfoLoad = 1 << 21 };  // src: reasoned from topic info loading

    BSSimpleList<TESFile*>* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: modding community
struct BSFixedString {
    const char* data;
};

// src: RTTI
class TESFullName {
public:
    virtual ~TESFullName();

    BSFixedString fullName;
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };  // src: reasoned from the traversal's stop condition
}

// src: PC_PDB_2019, const array iterator
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : item(nullptr) {}
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* end) const { return item != end; }
    BSTArrayConstIterator& operator++() {
        ++item;
        return *this;
    }

private:
    const T* item;
};

// src: PC_PDB_2019, array bases and iteration over occupied elements
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0)
            return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }

    const T* EndPointer() const {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->data) + size;
    }
    T operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

};

struct BranchTopicInfoVisitor;

// src: RTTI, fields reasoned from scatter table allocation and traversal
template <class Key, class Value>
class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeIndex;
    Entry* sentinel;
    void* heap;
    Entry* entries;

public:
    void BSTScatterTableBase_ForEachImpl_6(const BranchTopicInfoVisitor& visitor) const;
};

// src: PC_PDB_2019, policies and wrapped scatter table
template <class Key>
struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableDefaultKVStorage {};

template <class Key, class Value>
class BSTHashMap {
    BSTScatterTableDefaultHashPolicy<Key> hashPolicy;
    BSTScatterTableDefaultKVStorage storagePolicy;

public:
    BSTScatterTableBase<Key, Value> table;
};

// src: PC_PDB_2019 for the table types, fields reasoned from indexed lookup
template <class Array>
struct BSTSmallIndexScatterTable {
    const Array* source;
    uint16_t* indices;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t firstFreeIndex;
};

struct BSTPointerHandle {
    uint32_t handle;
};



struct QUEST_DATA {
    float questDelayTime;
    uint16_t flags;
    uint8_t priority;
    uint8_t type;
};

struct TESCondition {
    class TESConditionItem* head;
};

// src: RTTI
class BGSStoryManagerTreeForm : public TESForm {
    BGSStoryManagerTreeForm* parent;
};

// src: PC_PDB_2019 0x1405eb0c0
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    struct FileOffset {
        TESFile* file;
        uint32_t offset;
    };
    BSTArray<FileOffset> FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<uint32_t, BGSLocation*> pAliasedLocMap;
    BSTArray<BSTPointerHandle> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    class TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    uint32_t uiEventID;
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
    BSTSmallIndexScatterTable<BSTArray<TESQuestStage*> > StageTable;
    BSTSmallIndexScatterTable<BSTArray<BGSQuestObjective*> > ObjectiveTable;
    BSTSmallIndexScatterTable<BSTArray<BGSBaseAlias*> > AliasesTable;
    TESCondition objConditions;
    TESCondition StoryManagerConditions;
    BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*> BranchedDialogueA[2];
    BSTArray<TESTopic*> TopicsA[6];

    template <class Visitor>
    BSContainer::ForEachResult ForEachTopicInfo(const Visitor& arFunctor) const;
};

// src: RTTI, fields reasoned from dialogue records and topic info traversal
class TESTopic : public TESForm, public TESFullName {
public:
    float priority;
    uint32_t subtype;
    BGSDialogueBranch* branch;
    TESQuest* ownerQuest;
    BSFixedString editorID;
    BSTArray<class TESTopicInfo*> topicInfos;

    template <class Visitor>
    BSContainer::ForEachResult ForEachTopicInfo(const Visitor& visitor) const {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (uint32_t infoIndex = 0; result == BSContainer::Continue && infoIndex < topicInfos.size;
             ++infoIndex)
            result = visitor(topicInfos[infoIndex]);
        return result;
    }
};

class TESTopicInfo : public TESForm {};

// src: PC_PDB_2019 0x140cdc660
class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* form);
};

extern BGSSaveLoadGame* pSaveLoadGame;

// src: reasoned from the callback's form load
class QuestTopicInfoLoader {
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* info) const {
        pSaveLoadGame->LoadForm(info);
        info->formFlags &= ~TESForm::kPendingTopicInfoLoad;
        return BSContainer::Continue;
    }
};
struct BranchTopicInfoVisitor {
    BranchTopicInfoVisitor(BSContainer::ForEachResult& result, const QuestTopicInfoLoader& visitor)
        : result(result), visitor(visitor) {}

    BSContainer::ForEachResult& result;
    const QuestTopicInfoLoader& visitor;
};

// src: PC_PDB_2019 0x1405eb0c0
template <>
BSContainer::ForEachResult TESQuest::ForEachTopicInfo<QuestTopicInfoLoader>(const QuestTopicInfoLoader& arFunctor) const {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (uint32_t branchType = 0; eresult == BSContainer::Continue && branchType < 2; ++branchType) {
        BranchedDialogueA[branchType].table.BSTScatterTableBase_ForEachImpl_6(BranchTopicInfoVisitor(eresult, arFunctor));
    }

    for (uint32_t topicType = 0; eresult == BSContainer::Continue && topicType < 6; ++topicType) {
        const auto& topics = TopicsA[topicType];
        auto topic = topics.begin();
        const auto end = topics.EndPointer();
        for (; topic != end; ++topic)
            eresult = (*topic)->ForEachTopicInfo(arFunctor);
    }
    return eresult;
}
}   // namespace f4m_1405eb0c0

// @f4 0x1405eb1e0
// TESQuest::ForEachTopicInfo<<lambda_7d47fbdd9a8504bed856d3d07d0aebe7> >   tesquest.h:1011
namespace f4m_1405eb1f0 {
class BGSBaseAlias;
class BGSDialogueBranch;
class BGSLocation;
class BGSQuestInstanceText;
class BGSQuestObjective;
class TESFile;
class TESQuest;
class TESQuestStage;
class TESTopic;

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    enum { kPendingTopicInfoLoad = 1 << 21 };  // src: reasoned from topic info loading

    BSSimpleList<TESFile*>* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: modding community
struct BSFixedString {
    const char* data;
};

// src: RTTI
class TESFullName {
public:
    virtual ~TESFullName();

    BSFixedString fullName;
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };  // src: reasoned from the traversal's stop condition
}

// src: PC_PDB_2019, const array iterator
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : item(nullptr) {}
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* end) const { return item != end; }
    BSTArrayConstIterator& operator++() {
        ++item;
        return *this;
    }

private:
    const T* item;
};

// src: PC_PDB_2019, array bases and iteration over occupied elements
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0)
            return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }

    const T* EndPointer() const {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->data) + size;
    }
    T operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

};

struct BranchTopicInfoVisitor;

// src: RTTI, fields reasoned from scatter table allocation and traversal
template <class Key, class Value>
class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeIndex;
    Entry* sentinel;
    void* heap;
    Entry* entries;

public:
    void BSTScatterTableBase_ForEachImpl_7(const BranchTopicInfoVisitor& visitor) const;
};

// src: PC_PDB_2019, policies and wrapped scatter table
template <class Key>
struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableDefaultKVStorage {};

template <class Key, class Value>
class BSTHashMap {
    BSTScatterTableDefaultHashPolicy<Key> hashPolicy;
    BSTScatterTableDefaultKVStorage storagePolicy;

public:
    BSTScatterTableBase<Key, Value> table;
};

// src: PC_PDB_2019 for the table types, fields reasoned from indexed lookup
template <class Array>
struct BSTSmallIndexScatterTable {
    const Array* source;
    uint16_t* indices;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t firstFreeIndex;
};

struct BSTPointerHandle {
    uint32_t handle;
};

struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lockState;
};

struct QUEST_DATA {
    float questDelayTime;
    uint16_t flags;
    uint8_t priority;
    uint8_t type;
};

struct TESCondition {
    class TESConditionItem* head;
};

// src: RTTI
class BGSStoryManagerTreeForm : public TESForm {
    BGSStoryManagerTreeForm* parent;
};

// src: PC_PDB_2019 0x1405eb1f0
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    struct FileOffset {
        TESFile* file;
        uint32_t offset;
    };
    BSTArray<FileOffset> FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<uint32_t, BGSLocation*> pAliasedLocMap;
    BSTArray<BSTPointerHandle> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    class TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    uint32_t uiEventID;
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
    BSTSmallIndexScatterTable<BSTArray<TESQuestStage*> > StageTable;
    BSTSmallIndexScatterTable<BSTArray<BGSQuestObjective*> > ObjectiveTable;
    BSTSmallIndexScatterTable<BSTArray<BGSBaseAlias*> > AliasesTable;
    TESCondition objConditions;
    TESCondition StoryManagerConditions;
    BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*> BranchedDialogueA[2];
    BSTArray<TESTopic*> TopicsA[6];

    template <class Visitor>
    BSContainer::ForEachResult ForEachTopicInfo(const Visitor& arFunctor) const;
};

// src: RTTI, fields reasoned from dialogue records and topic info traversal
class TESTopic : public TESForm, public TESFullName {
public:
    float priority;
    uint32_t subtype;
    BGSDialogueBranch* branch;
    TESQuest* ownerQuest;
    BSFixedString editorID;
    BSTArray<class TESTopicInfo*> topicInfos;

    template <class Visitor>
    BSContainer::ForEachResult ForEachTopicInfo(const Visitor& visitor) const {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (uint32_t infoIndex = 0; result == BSContainer::Continue && infoIndex < topicInfos.size;
             ++infoIndex)
            result = visitor(topicInfos[infoIndex]);
        return result;
    }
};

class TESTopicInfo : public TESForm {};

// src: PC_PDB_2019 0x140cdc660
class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* form);
};

extern BGSSaveLoadGame* pSaveLoadGame;

// src: reasoned from the callback's form load
class LoadTopicInfo {
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* info) const {
        pSaveLoadGame->LoadForm(info);
        info->formFlags &= ~TESForm::kPendingTopicInfoLoad;
        return BSContainer::Continue;
    }
};
struct BranchTopicInfoVisitor {
    BranchTopicInfoVisitor(BSContainer::ForEachResult& result, const LoadTopicInfo& visitor)
        : result(result), visitor(visitor) {}

    BSContainer::ForEachResult& result;
    const LoadTopicInfo& visitor;
};

// src: PC_PDB_2019 0x1405eb1f0
template <>
BSContainer::ForEachResult TESQuest::ForEachTopicInfo<LoadTopicInfo>(const LoadTopicInfo& arFunctor) const {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (uint32_t branchType = 0; eresult == BSContainer::Continue && branchType < 2; ++branchType) {
        BranchedDialogueA[branchType].table.BSTScatterTableBase_ForEachImpl_7(BranchTopicInfoVisitor(eresult, arFunctor));
    }

    for (uint32_t topicType = 0; eresult == BSContainer::Continue && topicType < 6; ++topicType) {
        const auto& topics = TopicsA[topicType];
        auto topic = topics.begin();
        const auto end = topics.EndPointer();
        for (; topic != end; ++topic)
            eresult = (*topic)->ForEachTopicInfo(arFunctor);
    }
    return eresult;
}
}   // namespace f4m_1405eb1f0

// @f4 0x1405eb310
// TESQuest::ForEachTopicInfo<<lambda_b1cbd501a76db0d4d2f82520aeb0708f> >   tesquest.h:1011
namespace f4m_1405eb320 {
struct BSReadWriteLock { uint32_t writerThread; uint32_t lockState; };

class BGSBaseAlias;
class BGSDialogueBranch;
class BGSLocation;
class BGSQuestInstanceText;
class BGSQuestObjective;
class TESFile;
class TESQuest;
class TESQuestStage;
class TESTopic;

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    enum { kPendingTopicInfoLoad = 1 << 21 };  // src: reasoned from topic info loading

    BSSimpleList<TESFile*>* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: modding community
struct BSFixedString {
    const char* data;
};

// src: RTTI
class TESFullName {
public:
    virtual ~TESFullName();

    BSFixedString fullName;
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };  // src: reasoned from the traversal's stop condition
}

// src: PC_PDB_2019, const array iterator
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : item(nullptr) {}
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* end) const { return item != end; }
    BSTArrayConstIterator& operator++() {
        ++item;
        return *this;
    }

private:
    const T* item;
};

// src: PC_PDB_2019, array bases and iteration over occupied elements
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0)
            return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }

    const T* EndPointer() const {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->data) + size;
    }
    T operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

};

struct BranchTopicInfoVisitor;

// src: RTTI, fields reasoned from scatter table allocation and traversal
template <class Key, class Value>
class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeIndex;
    Entry* sentinel;
    void* heap;
    Entry* entries;

public:
    void BSTScatterTableBase_ForEachImpl_8(const BranchTopicInfoVisitor& visitor) const;
};

// src: PC_PDB_2019, policies and wrapped scatter table
template <class Key>
struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableDefaultKVStorage {};

template <class Key, class Value>
class BSTHashMap {
    BSTScatterTableDefaultHashPolicy<Key> hashPolicy;
    BSTScatterTableDefaultKVStorage storagePolicy;

public:
    BSTScatterTableBase<Key, Value> table;
};

// src: PC_PDB_2019 for the table types, fields reasoned from indexed lookup
template <class Array>
struct BSTSmallIndexScatterTable {
    const Array* source;
    uint16_t* indices;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t firstFreeIndex;
};

struct BSTPointerHandle {
    uint32_t handle;
};



struct QUEST_DATA {
    float questDelayTime;
    uint16_t flags;
    uint8_t priority;
    uint8_t type;
};

struct TESCondition {
    class TESConditionItem* head;
};

// src: RTTI
class BGSStoryManagerTreeForm : public TESForm {
    BGSStoryManagerTreeForm* parent;
};

// src: PC_PDB_2019 0x1405eb320
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    struct FileOffset {
        TESFile* file;
        uint32_t offset;
    };
    BSTArray<FileOffset> FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<uint32_t, BGSLocation*> pAliasedLocMap;
    BSTArray<BSTPointerHandle> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    class TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    uint32_t uiEventID;
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
    BSTSmallIndexScatterTable<BSTArray<TESQuestStage*> > StageTable;
    BSTSmallIndexScatterTable<BSTArray<BGSQuestObjective*> > ObjectiveTable;
    BSTSmallIndexScatterTable<BSTArray<BGSBaseAlias*> > AliasesTable;
    TESCondition objConditions;
    TESCondition StoryManagerConditions;
    BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*> BranchedDialogueA[2];
    BSTArray<TESTopic*> TopicsA[6];

    template <class Visitor>
    BSContainer::ForEachResult ForEachTopicInfo(const Visitor& arFunctor) const;
};

// src: RTTI, fields reasoned from dialogue records and topic info traversal
class TESTopic : public TESForm, public TESFullName {
public:
    float priority;
    uint32_t subtype;
    BGSDialogueBranch* branch;
    TESQuest* ownerQuest;
    BSFixedString editorID;
    BSTArray<class TESTopicInfo*> topicInfos;

    template <class Visitor>
    BSContainer::ForEachResult ForEachTopicInfo(const Visitor& visitor) const {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (uint32_t infoIndex = 0; result == BSContainer::Continue && infoIndex < topicInfos.size;
             ++infoIndex)
            result = visitor(topicInfos[infoIndex]);
        return result;
    }
};

class TESTopicInfo : public TESForm {};

// src: PC_PDB_2019 0x140cdc660
class BGSSaveLoadGame {
public:
    void UnloadForm(TESForm* form,bool);
};

extern BGSSaveLoadGame* pSaveLoadGame;

// src: reasoned from the callback's form unload
class QuestTopicInfoUnloader {
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* info) const {
        pSaveLoadGame->UnloadForm(info,false);
        return BSContainer::Continue;
    }
};
struct BranchTopicInfoVisitor {
    BranchTopicInfoVisitor(BSContainer::ForEachResult& result, const QuestTopicInfoUnloader& visitor)
        : result(result), visitor(visitor) {}

    BSContainer::ForEachResult& result;
    const QuestTopicInfoUnloader& visitor;
};

// src: PC_PDB_2019 0x1405eb320
template <>
BSContainer::ForEachResult TESQuest::ForEachTopicInfo<QuestTopicInfoUnloader>(const QuestTopicInfoUnloader& arFunctor) const {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (uint32_t branchType = 0; eresult == BSContainer::Continue && branchType < 2; ++branchType) {
        BranchedDialogueA[branchType].table.BSTScatterTableBase_ForEachImpl_8(BranchTopicInfoVisitor(eresult, arFunctor));
    }

    for (uint32_t topicType = 0; eresult == BSContainer::Continue && topicType < 6; ++topicType) {
        const auto& topics = TopicsA[topicType];
        auto topic = topics.begin();
        const auto end = topics.EndPointer();
        for (; topic != end; ++topic)
            eresult = (*topic)->ForEachTopicInfo(arFunctor);
    }
    return eresult;
}
}   // namespace f4m_1405eb320

// @f4 0x1405eb420
// BGSLocation::ForEachUniqueNPC<`anonymous namespace'::FindUnloadedUniqueActorForAliasVisitor>   bgslocation.h:348
namespace f4m_1405eb430 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x98];
    Entry* entries;
    uint8_t unknown0a0[0x8];
    uint32_t count;
};

uint32_t FindUnloadedUniqueActorForAliasVisitor_op_call(void* context, Entry* entry);

void BGSLocation_ForEachUniqueNPC(Object* object, void* context)
{
    uint32_t count = object->count;
    uint32_t result = 1;
    for (uint32_t index = 0; index < count && result == 1; ++index)
    {
        Entry* entries = object->entries;
        result = FindUnloadedUniqueActorForAliasVisitor_op_call(context, &entries[index]);
    }
}
}   // namespace f4m_1405eb430

// @f4 0x1405eb490
// BGSLocation::ForEachUniqueNPC<`anonymous namespace'::FindUnloadedUniqueNPCRefsForAliasVisitor>   bgslocation.h:348
namespace f4m_1405eb4a0 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x98];
    Entry* entries;
    uint8_t unknown0a0[0x8];
    uint32_t count;
};

uint32_t FindUnloadedUniqueNPCRefsForAliasVisitor_op_call(void* context, Entry* entry);

void BGSLocation_ForEachUniqueNPC_2(Object* object, void* context)
{
    uint32_t count = object->count;
    uint32_t result = 1;
    for (uint32_t index = 0; index < count && result == 1; ++index)
    {
        Entry* entries = object->entries;
        result = FindUnloadedUniqueNPCRefsForAliasVisitor_op_call(context, &entries[index]);
    }
}
}   // namespace f4m_1405eb4a0

// @f4 0x1405eb5e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:342
namespace f4m_1405eb5f0 {
struct FUN_1405eb5f0_Entry {
    uint64_t key;
    uint64_t value;
    FUN_1405eb5f0_Entry* next;
};

struct FUN_1405eb5f0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_1405eb5f0_Entry* sentinel;
};

// Looks the key up in its hash chain and copies the found value to the output; false when absent.
bool BSTScatterTableKernel_GetAt_3(FUN_1405eb5f0_Table* table, FUN_1405eb5f0_Entry* entries, uint32_t hash, const uint64_t* key, uint64_t* value)
{
    FUN_1405eb5f0_Entry* result = 0;
    if (entries) {
        FUN_1405eb5f0_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}
}   // namespace f4m_1405eb5f0

// @f4 0x1405eb650
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:342
namespace f4m_1405eb660 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1405eb660
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_4(HashTableHeader_1405eb660* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1405eb660

// @f4 0x1405eb6e0
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest   bstbtree.h:531
namespace f4m_1405eb6f0 {
struct TESQuest;
namespace QuestScrapSet {
typedef const TESQuest *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode();
  bool BSTBTreePolicy_InsertEntry(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode();
  if (hi < 3) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace QuestScrapSet
}   // namespace f4m_1405eb6f0

// @f4 0x1405eb9c0
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest   bstbtree.h:461
namespace f4m_1405eb9d0 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node1405eb9d0 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node1405eb9d0* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls1405eb9d0 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node1405eb9d0* f18;   // +0x18
};

struct A1405eb9d0 {
    void* f0;
    void* f8;
};

struct S1405eb9d0 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry(Cls1405eb9d0*, Node1405eb9d0*, int*, A1405eb9d0*, void*, void*, S1405eb9d0*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls1405eb9d0*, int);

bool BSTBTreePolicy_InsertEntry_2(Cls1405eb9d0* self, Node1405eb9d0** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node1405eb9d0* cur = *pp;
    A1405eb9d0 a;
    a.f8 = 0;
    int status = 0;
    S1405eb9d0 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node1405eb9d0* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node1405eb9d0*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_1405eb9d0

// @f4 0x1405ebaa0
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TE   bstbtree.h:507
namespace f4m_1405ebab0 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1405ebab0

// @f4 0x1405ebb40
// IsInArray<BSTEventSink<QuestStatus::Event> *,ArrayEqualFunctor<BSTEventSink<QuestStatus::Event> *,BSTEventSink<QuestStatus::Event> *>,BSTArrayHeapAllocator,BSTEventSink<QuestStatus::Event> *>   bstarrayalg.h:305
namespace f4m_1405ebb50 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebb50

// @f4 0x1405ebba0
// IsInArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator,BSTEventSink<QuestStatus::Event> *>   bstarrayalg.h:310
namespace f4m_1405ebbb0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_2(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebbb0

// @f4 0x1405ebc00
// IsInArray<BSTEventSink<TESQuestEvent::Event> *,ArrayEqualFunctor<BSTEventSink<TESQuestEvent::Event> *,BSTEventSink<TESQuestEvent::Event> *>,BSTArrayHeapAllocator,BSTEventSink<TESQuestEvent::Event> *>   bstarrayalg.h:305
namespace f4m_1405ebc10 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_3(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebc10

// @f4 0x1405ebc60
// IsInArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator,BSTEventSink<TESQuestEvent::Event> *>   bstarrayalg.h:310
namespace f4m_1405ebc70 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_4(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebc70

// @f4 0x1405ec0c0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:962
namespace f4m_1405ec0d0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1405ec0d0

// @f4 0x1405ec180
// QuickSort<BGSLocation *,<lambda_650bd8fc7b32e307cfc118e0a7c78de9>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_1405ec190 {
class Sorter_1405ec190
{
public:
    void QuickSort_f(void* compare);

    char pad00[0x18];
    uint32_t size;              // 0x18
};

uint32_t ArrayPartitionRecursive_2(Sorter_1405ec190* array, void* compare, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(Sorter_1405ec190* array, void* compare, uint32_t low, uint32_t high);

void Sorter_1405ec190::QuickSort_f(void* compare)
{
    if (size > 1)
    {
        uint32_t high = size - 1;
        if (high != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_2(this, compare, 0, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(this, compare, 0, pivot - 1);
            if (pivot < size - 1)
                ArrayQuickSortRecursive_f(this, compare, pivot + 1, high);
        }
    }
}
}   // namespace f4m_1405ec190

// @f4 0x1405ec200
// QuickSort<TESQuest *,`anonymous namespace'::QuestSorter,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_1405ec210 {
unsigned int ArrayPartitionRecursive_3(void* array, const void* functor, unsigned int low, unsigned int high);
void ArrayQuickSortRecursive_2(void* array, const void* functor, unsigned int low, unsigned int high);

struct QuestArray
{
    char padding[0x18];
    unsigned int iSize;
};

// QuickSort<TESQuest *, QuestSorter, BSScrapArrayAllocator>  // src: PDB 1.10.155
void QuickSort_2(QuestArray* arArray, const void* arFunctor)
{
    unsigned int iSize = arArray->iSize;
    if (iSize > 1)
    {
        unsigned int last = iSize - 1;
        if (last != 0)
        {
            unsigned int pivot = ArrayPartitionRecursive_3(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_2(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->iSize - 1)
                ArrayQuickSortRecursive_2(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1405ec210

// @f4 0x1405ec280
// QuickSort<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,<lambda_f1dca0982ef383869c212adeb9bd1aea>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1405ec290 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_3(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_3(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_3(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_3(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1405ec290

// @f4 0x1405ec300
// RandomElement<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarrayalg.inl:487
namespace f4m_1405ec310 {
uint64_t BSRandom_UnsignedInt(uint32_t);

uint64_t RandomElement_f(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t callResult1 = BSRandom_UnsignedInt(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    return value3 + (static_cast<uint64_t>(static_cast<uint32_t>(callResult1)) * 4);
}
}   // namespace f4m_1405ec310

// @f4 0x1405ec320
// RemoveFirstEqual<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPoin   bstarrayalg.h:409
namespace f4m_1405ec330 {
struct Array_1405ec330 {
    uint32_t m_o00;
    uint32_t m_o04;
    union {
        uint32_t* m_o08_ptr;
        uint32_t m_o08_inline[2];
    };
    uint32_t m_o10;
};

extern void BSTArray_Remove_2(Array_1405ec330* arr, uint32_t index, uint32_t count);

bool RemoveFirstEqual_2(Array_1405ec330* arr, const uint32_t* val) {
    int32_t idx = -1;
    uint32_t count = arr->m_o10;
    for (uint32_t i = 0; i < count && idx == -1; ++i) {
        const uint32_t* data = (arr->m_o00 & 0x80000000) ? arr->m_o08_inline : arr->m_o08_ptr;
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    if (idx != -1) {
        BSTArray_Remove_2(arr, static_cast<uint32_t>(idx), 1);
    }
    return idx != -1;
}
}   // namespace f4m_1405ec330

// @f4 0x1405ec390
// RemoveFirstEqual<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:417
namespace f4m_1405ec3a0 {
struct Array_1405ec330 {
    uint32_t m_o00;
    uint32_t m_o04;
    union {
        uint32_t* m_o08_ptr;
        uint32_t m_o08_inline[2];
    };
    uint32_t m_o10;
};

extern void BSTArray_Remove_2(Array_1405ec330* arr, uint32_t index, uint32_t count);

bool RemoveFirstEqual_f(Array_1405ec330* arr, const uint32_t* val) {
    int32_t idx = -1;
    uint32_t count = arr->m_o10;
    for (uint32_t i = 0; i < count && idx == -1; ++i) {
        const uint32_t* data = (arr->m_o00 & 0x80000000) ? arr->m_o08_inline : arr->m_o08_ptr;
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    if (idx != -1) {
        BSTArray_Remove_2(arr, static_cast<uint32_t>(idx), 1);
    }
    return idx != -1;
}
}   // namespace f4m_1405ec3a0

// @f4 0x1405ec400
// BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTSc   bstscattertable.h:438
namespace f4m_1405ec410 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ec410

// @f4 0x1405ec6e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:438
namespace f4m_1405ec6f0 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1405ec6f0

// @f4 0x1405ec860
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSe   bstbtree.h:280
namespace f4m_1405ec870 {
void BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_2(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot(first, second, third, fourth, 1);
}
}   // namespace f4m_1405ec870

// @f4 0x1405ec880
// BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *,BSTArray<TESTopic *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>,BSTScat   bstscattertable.h:1058
namespace f4m_1405ec890 {
// Scatter table insert: hashes the key with CRC32, then keeps growing the table until the insert at that hash
// succeeds.

void BSCRC32_GenerateCRC_2(uint32_t& a_hash, uint64_t a_key, uint32_t a_seed);

struct KeyHash1405ec890
{
	uint32_t operator()(uint64_t a_key) const
	{
		uint32_t hash;
		BSCRC32_GenerateCRC_2(hash, a_key, 0);
		return hash;
	}
};

struct HashTableEntry1405ec890
{
	uint64_t key;  // 00
};

struct HashTable1405ec890
{
	bool BSTScatterTableKernel_SetAt_2(HashTableEntry1405ec890* a_entries, uint32_t a_hash, const uint64_t& a_key,
		const void* a_value, const void* a_extra);
	void BSTScatterTableBase_Rehash_3();
	void BSTScatterTableBase_SetAtImpl(const uint64_t& a_key, const void* a_value, const void* a_extra);

	uint64_t unk00;                     // 00
	uint32_t capacity;                  // 08
	uint32_t freeCount;                 // 0C
	uint32_t freeOffset;                // 10
	uint32_t unk14;                     // 14
	HashTableEntry1405ec890* sentinel;  // 18
	HashTableEntry1405ec890* entries;   // 20
};

void HashTable1405ec890::BSTScatterTableBase_SetAtImpl(const uint64_t& a_key, const void* a_value, const void* a_extra)
{
	uint32_t hash = KeyHash1405ec890()(a_key);
	while (!BSTScatterTableKernel_SetAt_2(entries, hash, a_key, a_value, a_extra))
		BSTScatterTableBase_Rehash_3();
}
}   // namespace f4m_1405ec890

// @f4 0x1405ec9a0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1058
namespace f4m_1405ec9b0 {
extern bool BSTScatterTableKernel_SetAt_4(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash(void* table);

void BSTScatterTableBase_SetAtImpl_3(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_4(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1405ec9b0

// @f4 0x1405eca40
// SortedInsert<BGSQuestObjective *,<lambda_c44eb92ca7317294ec3e591982e405d4>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_1405eca50 {
class SortedArray;
class SortedObject;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, SortedObject* const& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t SortedInsert_f(SortedArray* entries, SortedObject* const& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_1405eca50

// @f4 0x1405ecd20
// BGSQuestObjective::VisitTargets<`anonymous namespace'::TargetsUpdater<TESQuestTarget *,BSScrapArrayAllocator> >   bgsquestobjective.h:77
namespace f4m_1405ecd30 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class Unknown1405ecd30Allocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405ecd30Functor {
    const void* const* vtable;
    Unknown1405ecd30Allocator* allocator;
};

// A quest.  src: RTTI (TESQuest is a TESForm)
class TESQuest : public TESForm {
};

class TESObjectREFR;

// Sets every field of a ConditionCheckParams to its default.  src: f4decomp_symbols.json
uint8_t* ConditionCheckParams_ctor(uint8_t* fields) throw();

// What a condition is checked against.  src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    ConditionCheckParams() { ConditionCheckParams_ctor(reinterpret_cast<uint8_t*>(this)); }

    void InitFromForm(const TESForm* form);

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// A BSTArray of the references a target points at.
class Unknown1405ecd30RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A target of a quest objective.  src: PC_PDB_2019 TESQuestTarget
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& quest, ConditionCheckParams* params, bool force);

    uint8_t cFlags;
    void* objConditions;
    uint32_t uiTargetAlias;
    void* pKeyword;
    Unknown1405ecd30RefArray TargetA;
};

// An objective of a quest.  src: PC_PDB_2019 BGSQuestObjective
class BGSQuestObjective {
public:

    void BGSQuestObjective_VisitTargets(struct Unknown1405ecd30Updater& arFunc);

    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    int8_t cState;
    uint32_t uiFlags;
};

// A BSScrapArray of quest targets.
class Unknown1405ecd30Array : public Unknown1405ecd30Allocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESQuestTarget* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<TESQuestTarget**>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown1405ecd30Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESQuestTarget*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            TESQuestTarget** slot = static_cast<TESQuestTarget**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(TESQuestTarget*));
        --size;
    }
};

// Updates the targets of an objective and keeps the list of the ones that have something to point at.
struct Unknown1405ecd30Updater {
    void operator()(TESQuestTarget* target)
    {
        if (target && pObjective) {
            ConditionCheckParams params;
            params.InitFromForm(pQuest);
            if (pObjective->cState == 1) {
                target->UpdateTargetArray(*pQuest, &params, bForce);
                if (target->TargetA.size) {
                    if (rTargets.GetItemIndex(target) == (uint32_t)-1) {
                        rTargets.Add(target);
                    }
                    return;
                }
            }
            uint32_t index = rTargets.GetItemIndex(target);
            if (index != (uint32_t)-1) {
                rTargets.RemoveFast(index);
            }
        }
    }

    bool IsDone() const { return pObjective == nullptr; }


    Unknown1405ecd30Array& rTargets;
    const TESQuest* pQuest;
    const BGSQuestObjective* pObjective;
    bool bForce;
};

// Visits every target of the objective with the updater until it asks to stop (VisitTargets).
// src: PC_PDB_2019 0x1405ecd30
void BGSQuestObjective::BGSQuestObjective_VisitTargets(Unknown1405ecd30Updater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        arFunc(pTargetsA[i]);
        if (arFunc.IsDone()) {
            i = uiNumTargets;
        }
    }
}
}   // namespace f4m_1405ecd30

// @f4 0x1405ecf00
// BGSQuestObjective::VisitTargets<`anonymous namespace'::TargetsUpdater<TESQuestTarget *,BSTArrayHeapAllocator> >   bgsquestobjective.h:77
namespace f4m_1405ecf10 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405ecf10Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESQuest : public TESForm {
};

// The context a condition is evaluated in.  src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    ConditionCheckParams();
    void InitFromForm(const TESForm* form);

    void* pActionRef;
    void* pTargetRef;
    const TESQuest* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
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
        Unknown1405ecf10Functor functor;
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

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moved = count;
        uint32_t remaining = size - index - 1;
        if (remaining < moved) {
            moved = remaining;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class TESQuestTarget;

// The quest target's references.  src: PC_PDB_2019 TESQuestTarget
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& quest, ConditionCheckParams* params, bool forceRepath);

    uint8_t cFlags;
    void* objConditions;
    uint32_t uiTargetAlias;
    void* pKeyword;
    BSTArray<void*> TargetA;
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

class BGSQuestObjective;

// Collects the objective's targets that have references and drops the others.
// src: PC_PDB_2019 `anonymous-namespace'::TargetsUpdater<TESQuestTarget *,BSTArrayHeapAllocator>
struct TargetsUpdater {
    BSContainer::ForEachResult operator()(TESQuestTarget* apTarget)
    {
        if (apTarget && pObjective) {
            ConditionCheckParams paramdata;
            paramdata.InitFromForm(pQuest);
            if (ObjectiveState() == 1 && UpdateTarget(apTarget, &paramdata)) {

                if (TargetArray.GetItemIndex(apTarget) == (uint32_t)-1) {
                    TargetArray.Add(apTarget);
                }
            } else {
                uint32_t index = TargetArray.GetItemIndex(apTarget);
                if (index != (uint32_t)-1) {
                    TargetArray.RemoveFast(index, 1);
                }
            }
        }
        return pObjective ? BSContainer::kContinue : BSContainer::kStop;
    }
    // Refreshes the target's references; true when it has any.
    bool UpdateTarget(TESQuestTarget* apTarget, ConditionCheckParams* params)
    {
        apTarget->UpdateTargetArray(*pQuest, params, bForceRepath);
        return apTarget->TargetA.size != 0;
    }
    inline char ObjectiveState() const;

    BSTArray<TESQuestTarget*>& TargetArray;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    bool bForceRepath;
};

// A quest objective.  src: PC_PDB_2019 BGSQuestObjective
class BGSQuestObjective {
public:
    void VisitTargets(TargetsUpdater& arFunc);

    void* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    char cState;
    uint32_t uiFlags;
};

inline char TargetsUpdater::ObjectiveState() const
{
    return pObjective->cState;
}

// Hands every target to arFunc until it asks to stop.  src: PC_PDB_2019 0x1405ecf10
void BGSQuestObjective::VisitTargets(TargetsUpdater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        if (arFunc(pTargetsA[i]) == BSContainer::kStop) {
            i = uiNumTargets;
        }
    }
}
}   // namespace f4m_1405ecf10

// @f4 0x1405ed0d0
// TESTopic::VisitTopicInfos<<lambda_58211eaf473454fd99244719eee1abb8> >   testopic.h:254
namespace f4m_1405ed0e0 {
// Layouts from the 1.10.155 PDB (data\pdb155_types.h).  // src: PDB 1.10.155

struct TESFileContainer
{
    const void* pArray;
};

struct __declspec(align(8)) TESForm
{
    void* __vftable;                  // BaseFormComponent
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned __int16 sInGameFormFlags;
    unsigned __int8 cFormType;
};

struct BSFixedStringCS
{
    const char* data;
};

struct __declspec(align(8)) TESFullName
{
    void* __vftable;                  // BaseFormComponent
    BSFixedStringCS strFullName;
};

struct DIALOGUE_DATA
{
    unsigned int uiFlags;
};

struct TESTopicInfo : TESForm
{
    void* pParentTopic;
    void* pResetGlobal;
    void* pDataInfo;
};

struct __declspec(align(8)) TESTopic
{
    TESForm form;
    TESFullName fullName;
    DIALOGUE_DATA m_Data;
    unsigned int m_uiPriorityAndJournalIndex;
    void* pOwnerBranch;
    void* pOwnerQuest;
    void* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    void* pInfoTree;
    unsigned int uiNumTopicInfos;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
    kDelete = 2
};
}

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64 saveLoadGame, TESTopicInfo* info);

// The visitor used by TESQuest::LoadAllChildData.
struct LoadTopicInfoVisitor
{
    BSContainer::ForEachResult operator()(TESTopicInfo* info) const
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, info);
        info->iFormFlags &= ~0x200000u;
        return BSContainer::kContinue;
    }
};

static bool HasMoreTopicInfos(const TESTopic* topic, unsigned int i)
{
    const unsigned int count = topic->uiNumTopicInfos;
    if (i >= count)
        return false;
    return true;
}

// TESTopic::VisitTopicInfos<lambda>  // src: PC_PDB_2019 0x1405ed0e0
BSContainer::ForEachResult TESTopic_VisitTopicInfos(TESTopic* topic, const LoadTopicInfoVisitor& arFunc)
{
    for (unsigned int i = 0; HasMoreTopicInfos(topic, i); ++i)
    {
        if (arFunc(topic->pTopicInfosA[i]) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1405ed0e0

// @f4 0x1405ed120
// TESTopic::VisitTopicInfos<<lambda_7d47fbdd9a8504bed856d3d07d0aebe7> >   testopic.h:254
namespace f4m_1405ed130 {
struct FormLoadManager;

struct LoadableForm
{
    void* dispatchTable;
    void* sourceFiles;
    uint32_t flags;
};

extern FormLoadManager* pSaveLoadGame;
bool BGSSaveLoadGame_LoadForm(FormLoadManager* manager, LoadableForm* form);

struct FormCollection
{
    LoadableForm** forms;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    bool Get(uint32_t index, LoadableForm*& form) const
    {
        if (index >= count)
            return false;
        form = forms[index];
        return true;
    }
};

struct FormGroup
{
    uint8_t groupState[0x50];
    FormCollection forms;

    int32_t TESTopic_VisitTopicInfos_2();
};

int32_t FormGroup::TESTopic_VisitTopicInfos_2()
{
    const uint32_t pendingLoad = 0x00200000;
    uint32_t index = 0;
    LoadableForm* form;
    while (forms.Get(index, form))
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, form);
        form->flags &= ~pendingLoad;
        ++index;
    }
    return 1;
}
}   // namespace f4m_1405ed130

// @f4 0x1405ed170
// TESTopic::VisitTopicInfos<<lambda_b1cbd501a76db0d4d2f82520aeb0708f> >   testopic.h:254
namespace f4m_1405ed180 {

class TESForm;

class BGSSaveLoadGame {
public:
    void UnloadForm(TESForm* form, bool flag);
};

extern BGSSaveLoadGame* pSaveLoadGame;

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TESTopic {
    char pad00[0x50];
    TESForm** topicInfos;
    char pad58[0x08];
    uint32_t numTopicInfos;
};

struct UnloadTopicInfoFunctor {
    BSContainer::ForEachResult operator()(TESForm* form) const
    {
        pSaveLoadGame->UnloadForm(form, false);
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult TESTopic_VisitTopicInfos_3(const TESTopic* self, const UnloadTopicInfoFunctor& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < self->numTopicInfos; ++i) {
        eResult = arFunc(self->topicInfos[i]);
    }
    return eResult;
}

}   // namespace f4m_1405ed180

// @f4 0x1405ed270
// BSScrapArray<TESQuest *>::BSScrapArray<TESQuest *>   bsscraparray.inl:23
namespace f4m_1405ed280 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405ed280 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1405ed280* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1405ed280* Cls1405ed280::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1405ed280

// @f4 0x1405ed2f0
// BSTArray<`anonymous namespace'::SharedConditionCache *,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::SharedConditionCache *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405ed300 {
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
}   // namespace f4m_1405ed300

// @f4 0x1405ed310
// BSTArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405ed320 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405ed320

// @f4 0x1405ed330
// BSTArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405ed340 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405ed340

// @f4 0x1405ed460
// BSTArray<TESQuest *,BSScrapArrayAllocator>::BSTArray<TESQuest *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1405ed470 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405ed470 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1405ed470* BSTArray_ctor_11();
};

extern void BSTArrayBase_ctor(void*);

Cls1405ed470* Cls1405ed470::BSTArray_ctor_11()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1405ed470

// @f4 0x1405ed520
// BSTArray<BGSLocationReferenceIDArray,BSTArrayHeapAllocator>::BSTArray<BGSLocationReferenceIDArray,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405ed530 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_16(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405ed530

// @f4 0x1405ed540
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405ed550 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_17(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405ed550

// @f4 0x1405ed560
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<   bstarray.inl:43
namespace f4m_1405ed570 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_18(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1405ed570

// @f4 0x1405ed590
// BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>,BSTArrayHeapAllocator>::BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>,BS   bstarray.inl:43
namespace f4m_1405ed5a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_19(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405ed5a0

// @f4 0x1405ed760
// BSTBTree<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObje   bstbtree.h:1212
namespace f4m_1405ed770 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405ed770

// @f4 0x1405ed7b0
// BSTBTree<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5   bstbtree.h:1214
namespace f4m_1405ed7c0 {
struct BlockAllocatorBase;

void BSTObjectArenaScrapAllocBase_ctor(BlockAllocatorBase* allocator);

// Node handed out by the allocator (0x80 bytes).
struct ListNode
{
    uint8_t pad00[0x20];
    ListNode* next;      // 0x20
    uint8_t pad28[0x68 - 0x28];
    uint32_t count;      // 0x68
    uint8_t pad6c[0x80 - 0x6c];
};

// Fixed-size block allocator (initialised by BSTObjectArenaScrapAllocBase_ctor).
struct BlockAllocatorBase
{
    BlockAllocatorBase() { BSTObjectArenaScrapAllocBase_ctor(this); }

    uint8_t data[8];
};

ListNode* BSTObjectArenaScrapAlloc_Allocate(BlockAllocatorBase* allocator, uint32_t size);

// List whose nodes come from its own block allocator; starts with one empty node.
struct NodeList : BlockAllocatorBase
{
    uint32_t used;      // 0x08
    uint32_t pageSize;  // 0x0c
    ListNode* head;     // 0x10
    ListNode* tail;     // 0x18

    NodeList() : used(0), pageSize(8), head(0), tail(0)
    {
        ListNode* node = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(ListNode));
        node->count = 0;
        node->next = 0;
        head = node;
    }

    NodeList* BSTBTree_ctor_2();
};

// Constructor.
NodeList* NodeList::BSTBTree_ctor_2()
{
    this->NodeList::NodeList();
    return this;
}
}   // namespace f4m_1405ed7c0

// @f4 0x1405ed800
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::E   bstbtree.h:212
namespace f4m_1405ed810 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405ed810

// @f4 0x1405ed850
// BSTBTreePolicy<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandl   bstbtree.h:227
namespace f4m_1405ed860 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_2(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1405ed860

// @f4 0x1405ed8e0
// BSTEventSource<QuestStatus::Event>::BSTEventSource<QuestStatus::Event>   bstevent.h:126
namespace f4m_1405ed8f0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1405ED8F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1405ED8F0();
};

// Starts unlocked with empty lists.
LockedLists1405ED8F0::LockedLists1405ED8F0() : flag(false)
{
}
}   // namespace f4m_1405ed8f0

// @f4 0x1405ed950
// BSTEventSource<TESQuestEvent::Event>::BSTEventSource<TESQuestEvent::Event>   bstevent.h:126
namespace f4m_1405ed960 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1405ed960 {
public:
    BSTEventSource_1405ed960();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_1405ed960::BSTEventSource_1405ed960() : notifying(false)
{
}
}   // namespace f4m_1405ed960

// @f4 0x1405eda40
// BSTHashMapBase<BSTHashMapTraits<TESQuest const *,TESQuest const *,BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapB   bsthashmap.h:151
namespace f4m_1405eda50 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405eda50

// @f4 0x1405eda90
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTBTreePolicy<BSPointerHandle<TESObjectREFR,B   bsthashmap.h:153
namespace f4m_1405edaa0 {
struct ScratchHeap;

struct PoolBlock {
    std::aligned_storage<0x20, 8>::type header;
    PoolBlock* next;
    std::aligned_storage<0x40, 8>::type records;
    uint32_t count;
    std::aligned_storage<0x14, 4>::type allocationState;
};

struct PoolAllocator {
    ScratchHeap* heap;
    void BSTObjectArenaScrapAllocBase_ctor();
    PoolBlock* BSTObjectArenaScrapAlloc_Allocate(uint32_t bytes);
};

struct BlockPool : PoolAllocator {
    uint32_t count;
    uint32_t blockCapacity;
    PoolBlock* first;
    PoolBlock* freeBlocks;

    BlockPool* BSTHashMapBase_ctor_2();
};

BlockPool* BlockPool::BSTHashMapBase_ctor_2() {
    BSTObjectArenaScrapAllocBase_ctor();
    blockCapacity = 8;
    count = 0;
    first = 0;
    freeBlocks = 0;
    PoolBlock* block = BSTObjectArenaScrapAlloc_Allocate(sizeof(PoolBlock));
    block->count = 0;
    block->next = 0;
    first = block;
    return this;
}
}   // namespace f4m_1405edaa0

// @f4 0x1405edce0
// BSTScrapSet<TESQuest const *>::BSTScrapSet<TESQuest const *>   bstscrapset.h:48
namespace f4m_1405edcf0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405edcf0

// @f4 0x1405edd30
// BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstscrapset.h:49
namespace f4m_1405edd40 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_ctor_2(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1405edd40

// @f4 0x1405edd80
// BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>::BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>   bstsmallarray.inl:129
namespace f4m_1405edd90 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1405edd90

// @f4 0x1405ede60
// ConcreteFormFactory<TESQuest,80>::ConcreteFormFactory<TESQuest,80>   tesform.h:206
namespace f4m_1405ede70 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142cbb948[];

uint64_t ConcreteFormFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbb948);
    IFormFactory_RegisterFormFactory(0x50, arg1);
    return arg1;
}
}   // namespace f4m_1405ede70

// @f4 0x1405ee000
// BGSLocationReferenceIDArray::BGSLocationReferenceIDArray
namespace f4m_1405ee010 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSTArray_ctor(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* BGSLocationReferenceIDArray_ctor(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    BSTArray_ctor(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_1405ee010

// @f4 0x1405ee030
// BGSLocationReferenceIDArray::BGSLocationReferenceIDArray
namespace f4m_1405ee040 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The reference IDs of a location.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSLocationReferenceIDArray {
public:
    BGSLocationReferenceIDArray();

    uint64_t unknown00;
    BSTArray ids;
};

// src: modding community (Buffout 4 PDB)
BGSLocationReferenceIDArray::BGSLocationReferenceIDArray()
{
}
}   // namespace f4m_1405ee040

// @f4 0x1405ee060
// `anonymous namespace'::CheckRefAgainstConditionsFunc::CheckRefAgainstConditionsFunc   tesquest.cpp:2401
namespace f4m_1405ee070 {
extern const unsigned char DAT_142cbba78[];

extern "C" void ConditionCheckParams_ctor(void* paramData);

struct ConditionCheckParams {
    unsigned char data[0x68];
};

struct CheckRefAgainstConditionsFunc {
    const void* vtable;                 // 0x00
    ConditionCheckParams ParamData;     // 0x08
    void* pGoodDataArray;               // 0x70
    void* pTimer;                       // 0x78
    void* pConditions;                  // 0x80
    void* pTimeOutRef;                  // 0x88
    unsigned int uiTimeOutID;           // 0x90
    bool bAllowDead;                    // 0x94
    bool bAllowDisabled;                // 0x95
    bool bAllowReserved;                // 0x96
    bool bAllowDestroyed;               // 0x97
    bool bContinued;                    // 0x98
};

// src: PDB 1.10.155 -- CheckRefAgainstConditionsFunc constructor
CheckRefAgainstConditionsFunc* CheckRefAgainstConditionsFunc_ctor(CheckRefAgainstConditionsFunc* self)
{
    self->vtable = DAT_142cbba78;
    ConditionCheckParams_ctor(&self->ParamData);
    self->pGoodDataArray = nullptr;
    self->pTimer = nullptr;
    self->pConditions = nullptr;
    self->pTimeOutRef = nullptr;
    self->uiTimeOutID = 0;
    self->bAllowDead = false;
    self->bAllowDisabled = false;
    self->bAllowReserved = false;
    self->bAllowDestroyed = false;
    self->bContinued = false;
    return self;
}
}   // namespace f4m_1405ee070

// @f4 0x1405ee1b0
// `anonymous namespace'::FindRefConditionalStateData::FindRefConditionalStateData   tesquest.cpp:2542
namespace f4m_1405ee1c0 {
struct ConditionTarget;

struct FindRefConditionalStateData
{
    void* vftable;
    ConditionTarget* target;
    uint8_t pad[0x60];
    void* m70;
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    uint8_t m98;
    uint8_t pad99[0x7];
    BSTArrayHeapAllocator allocator1;
    uint8_t padb0[8];
    BSTArrayHeapAllocator allocator2;
    uint8_t padc8[0x8];
    void* md0;
    int32_t md8;
};

extern "C" unsigned char DAT_142cbba78[];
extern "C" void ConditionCheckParams_ctor(ConditionTarget*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);

void* FindRefConditionalStateData_ctor(FindRefConditionalStateData* self)
{
    void* zero = 0;
    BSTArrayHeapAllocator* allocator1;
    BSTArrayHeapAllocator* allocator2;

    ((void**)&self->vftable)[0] = DAT_142cbba78;
    ConditionCheckParams_ctor((ConditionTarget *)(&self->target));

    allocator1 = &self->allocator1;
    allocator2 = &self->allocator2;

    self->m70 = zero;
    self->m78 = zero;
    self->m80 = zero;
    self->m88 = zero;
    self->m90 = zero;
    self->m98 = (uint8_t)zero;

    BSTArrayHeapAllocator_ctor(allocator1);
    BSTArrayBase_ctor((uint8_t*)allocator1 + 0x10);
    BSTArrayHeapAllocator_ctor(allocator2);
    BSTArrayBase_ctor((uint8_t*)allocator2 + 0x10);

    self->md0 = zero;
    self->md8 = (int32_t)zero;
    self->m70 = allocator1;
    return self;
}
}   // namespace f4m_1405ee1c0

// @f4 0x1405ee2d0
// `anonymous namespace'::FindUnloadedUniqueNPCRefsForAliasVisitor::FindUnloadedUniqueNPCRefsForAliasVisitor   tesquest.cpp:2282
namespace f4m_1405ee2e0 {
uint8_t* InitializeFields0And8And10And18And20And28And30And64And38And40And48And50And58And60(uint8_t* fields) throw();

struct RefHolder_1405ee2e0
{
    virtual void Dummy0();
    virtual void Destroy() throw();
    volatile long refCount;
};

struct Held_1405ee2e0
{
    uint8_t pad[0x20];
    RefHolder_1405ee2e0 holder;     // 0x20
    uint8_t pad2[0xd0];
    void* field100;
};

struct Held2_1405ee2e0
{
    uint8_t pad[0x100];
    void* field100;
};

Held_1405ee2e0* TESQuest_GetAliasTestCharacter() throw();
void ExtraDataList_SetLocation(void* a, void* b) throw();
void ConditionCheckParams_InitFromForm(void* a, void* b) throw();

struct Obj_1405ee2e0
{
    void* a;                        // 0x00
    void* b;                        // 0x08
    void* d;                        // 0x10
    void* c;                        // 0x18
    Held_1405ee2e0* held;           // 0x20
    uint8_t fields[0x40];           // 0x28
};

Obj_1405ee2e0* FindUnloadedUniqueNPCRefsForAliasVisitor_ctor(Obj_1405ee2e0* self, void* a, void* b, void* c, void* d)
{
    Held_1405ee2e0** h = &self->held;
    self->a = a;
    self->b = b;
    self->c = c;
    self->d = d;
    *h = 0;
    InitializeFields0And8And10And18And20And28And30And64And38And40And48And50And58And60(self->fields);
    Held_1405ee2e0* n = TESQuest_GetAliasTestCharacter();
    Held_1405ee2e0* old = self->held;
    if (old != n)
    {
        if (n)
            _InterlockedIncrement(&n->holder.refCount);
        self->held = n;
        if (old)
        {
            RefHolder_1405ee2e0* h = &old->holder;
            if (((_InterlockedExchangeAdd(&h->refCount, -1) - 1) & 0x3ff) == 0)
                h->Destroy();
        }
    }
    ExtraDataList_SetLocation(self->held->field100, self->c);
    *(void**)self->fields = self->held;
    ConditionCheckParams_InitFromForm(self->fields, self->d);
    return self;
}
}   // namespace f4m_1405ee2e0

// @f4 0x1405ee630
// `anonymous namespace'::SharedConditionCache::SharedConditionCache
namespace f4m_1405ee640 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace  {
// Condition results shared between checks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SharedConditionCache {
public:
    SharedConditionCache();

    uint64_t unknown00;
    BSTArray results;
    BSTArray forms;
};

// src: modding community (Buffout 4 PDB)
SharedConditionCache::SharedConditionCache()
{
}
}
}   // namespace f4m_1405ee640

// @f4 0x1405ee6c0
// BSScrapArray<TESQuest *>::~BSScrapArray<TESQuest *>
namespace f4m_1405ee6d0 {
struct TESQuest;  // TESQuest
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESQuest*, BSScrapArrayAllocator>
struct TESQuestPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESQuestPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1405ee6d0

// @f4 0x1405ee6f0
// BSScrapArray<TESCondition const *>::~BSScrapArray<TESCondition const *>
namespace f4m_1405ee700 {
struct TESCondition;  // TESCondition
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESCondition*, BSScrapArrayAllocator>
struct TESConditionPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESConditionPtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1405ee700

// @f4 0x1405ee720
// BSTArray<`anonymous namespace'::SharedConditionCache *,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::SharedConditionCache *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405ee730 {
struct Anonymous_namespace_SharedConditionCache;  // `anonymous_namespace'::SharedConditionCache
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::SharedConditionCache*, BSTArrayHeapAllocator>
struct Anonymous_namespace_SharedConditionCachePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_SharedConditionCachePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405ee730

// @f4 0x1405ee760
// BSTArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405ee770 {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkQuestStatus_EventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405ee770

// @f4 0x1405ee7a0
// BSTArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405ee7b0 {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESQuestEvent_EventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405ee7b0

// @f4 0x1405ee8e0
// BSTArray<TESQuest *,BSScrapArrayAllocator>::~BSTArray<TESQuest *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1405ee8f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_8();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_8()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1405ee8f0

// @f4 0x1405eea00
// BSTArray<BGSLocationReferenceIDArray,BSTArrayHeapAllocator>::~BSTArray<BGSLocationReferenceIDArray,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405eea10 {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct StoredArray_1405eea10
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_1405eea10() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct Element_1405eea10
{
    uint64_t key;                       // 0x00
    StoredArray_1405eea10 array;        // 0x08
};

struct Table_1405eea10
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void BSTArray_dtor_13();
};

void Table_1405eea10::BSTArray_dtor_13()
{
    Element_1405eea10* data = (Element_1405eea10*)allocator.data;
    if (data)
    {
        uint32_t n = entries.size;
        if (n)
        {
            Element_1405eea10* e = data;
            uint64_t i = n;
            do
            {
                e->array.~StoredArray_1405eea10();
                ++e;
            } while (--i);
        }
        allocator.Deallocate();
        entries.size = 0;
    }
    BSTArrayBase_dtor(&entries);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace f4m_1405eea10

// @f4 0x1405eea90
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405eeaa0 {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_14();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_UNLOADED_NPC_DATAArray::BSTArray_dtor_14()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405eeaa0

// @f4 0x1405eead0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::~BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator   bstarray.inl:155
namespace f4m_1405eeae0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor_15();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor_15()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1405eeae0

// @f4 0x1405eeb10
// BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>,BSTArrayHeapAllocator>::~BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>,B   bstarray.inl:155
namespace f4m_1405eeb20 {
// src: PC_PDB_2019 0x1405eeb20
// BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>,1>, BSTArrayHeapAllocator>::~BSTArray()
// (Shared/TESForms/Character/TESQuest.cpp): destroys the inner handle arrays, frees the heap block, then the
// BSTArrayBase and BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template class BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator>;
}   // namespace f4m_1405eeb20

// @f4 0x1405eed40
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::   bstbtree.h:237
namespace f4m_1405eed50 {
struct Node_1405eed50 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1405eed50* next;
    };
    uint32_t count;
};

struct Tree_1405eed50;
extern "C" void BSTBTreePolicy_ClearNode(Tree_1405eed50* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_1405eed50* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_1405eed50* self);

struct Tree_1405eed50 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1405eed50* root;
    Node_1405eed50* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_1405eed50::BSTBTreePolicy_dtor() {
    Node_1405eed50* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1405eed50* cur = freeList; cur != nullptr; ) {
        Node_1405eed50* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1405eed50

// @f4 0x1405eee20
// BSTEventSource<QuestStatus::Event>::~BSTEventSource<QuestStatus::Event>
namespace f4m_1405eee30 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_1405eee30

// @f4 0x1405eeec0
// BSTEventSource<TESQuestEvent::Event>::~BSTEventSource<TESQuestEvent::Event>
namespace f4m_1405eeed0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_2();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_2()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_1405eeed0

// @f4 0x1405ef1b0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1024
namespace f4m_1405ef1c0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1405ef1c0

// @f4 0x1405ef300
// BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>::~BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>
namespace f4m_1405ef310 {
// src: Fallout 4 BSTArray allocator helper; the high bit of the size dword marks
// an inline (non-heap) buffer, in which case data points at the inline storage.
extern "C" {
    void BSTArrayBase_dtor(void* p);
    void BSTSmallArrayHeapAllocatorCore_Deallocate(void* p);
}

struct SmallBuffer {
    uint32_t flags;     // 0x00 - high bit selects inline storage
    uint32_t pad04;     // 0x04
    void*    data;      // 0x08 - heap pointer or inline storage
    uint32_t count;     // 0x10
};

void BSTSmallArray_dtor(SmallBuffer* a)
{
    void* p = (a->flags & 0x80000000u) ? (void*)&a->data : a->data;
    if (p)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(a);
        a->count = 0;
    }
    BSTArrayBase_dtor(&a->count);
}
}   // namespace f4m_1405ef310

// @f4 0x1405ef370
// ConcreteFormFactory<TESQuest,80>::~ConcreteFormFactory<TESQuest,80>   tesform.h:207
namespace f4m_1405ef380 {
class TESForm;
class TESQuest;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESQuest, 80>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(80);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1405ef380

// @f4 0x1405ef400
// BGSLocationReferenceIDArray::~BGSLocationReferenceIDArray
namespace f4m_1405ef410 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BGSLocationReferenceIDArray_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace f4m_1405ef410

// @f4 0x1405ef490
// `anonymous namespace'::FindRefConditionalStateData::~FindRefConditionalStateData
namespace f4m_1405ef4a0 {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct StoredArray_1405ef4a0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_1405ef4a0() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// src: RTTI (vtable ??_7ILinkedReferenceFunctor@TESObjectREFRDef@@6B@)
struct TESObjectREFRDef
{
    class ILinkedReferenceFunctor
    {
    public:
        virtual ~ILinkedReferenceFunctor() throw() {}
        char pad08[0xa0 - 8];
    };
};

class Functor_1405ef4a0 : public TESObjectREFRDef::ILinkedReferenceFunctor
{
public:
    void FindRefConditionalStateData_dtor();

    StoredArray_1405ef4a0 first;        // 0xa0
    StoredArray_1405ef4a0 second;       // 0xb8
};

void Functor_1405ef4a0::FindRefConditionalStateData_dtor()
{
    second.~StoredArray_1405ef4a0();
    first.~StoredArray_1405ef4a0();
    this->TESObjectREFRDef::ILinkedReferenceFunctor::~ILinkedReferenceFunctor();
}
}   // namespace f4m_1405ef4a0

// @f4 0x1405ef590
// QueuedPromoteQuestTask::~QueuedPromoteQuestTask
namespace f4m_1405ef5a0 {
void BSTArray_dtor_13(uint8_t* object);
void QueuedPromoteReferencesTask_dtor(void* object);

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

void QueuedPromoteQuestTask_dtor(Object* object)
{
    BSTArray_dtor_13(&object->unknown080);
    QueuedPromoteReferencesTask_dtor(object);
}
}   // namespace f4m_1405ef5a0

// @f4 0x1405ef630
// NiPointer<QueuedPromoteQuestTask>::operator=   nismartpointer.h:155
namespace f4m_1405ef640 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1405ef640

// @f4 0x1405efc30
// BSContainer::ArrayElementDeleter<`anonymous namespace'::SharedConditionCache>::operator()   bstarrayalg.h:114
namespace f4m_1405efc40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void SharedConditionCache_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        SharedConditionCache_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_1405efc40

// @f4 0x1405efdd0
// TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor>::operator()   tesquest.h:1047
namespace f4m_1405efde0 {
struct Item_1405efde0;

void TESTopic_ClearSaidOnceInfos(Item_1405efde0* item) throw();

struct ItemList_1405efde0
{
    Item_1405efde0** data;      // 0x00
    char pad08[8];
    uint32_t size;              // 0x10

    Item_1405efde0** begin() { return size == 0 ? 0 : data; }
    Item_1405efde0** end() { return size == 0 ? 0 : data + size; }
};

int TESQuest_ForEachTopicFunctor_op_call(void* unused0, void* unused1, ItemList_1405efde0* list)
{
    if (list)
    {
        Item_1405efde0** it = list->begin();
        Item_1405efde0** last = list->end();
        for (; it != last; ++it)
            TESTopic_ClearSaidOnceInfos(*it);
    }
    return 1;
}
}   // namespace f4m_1405efde0

// @f4 0x1405efe30
// TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>::operator()   tesquest.h:1047
namespace f4m_1405efe40 {
uint64_t BSTArray_ForEach_30(uint64_t, uint64_t);

uint32_t TESQuest_ForEachTopicFunctor_op_call_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    BSTArray_ForEach_30(arg3, value1);
    return 1;
}
}   // namespace f4m_1405efe40

// @f4 0x1405efe50
// TESQuest::ForEachTopicFunctor<`anonymous namespace'::ContainsKeywordDialogueFunctor>::operator()   tesquest.h:1047
namespace f4m_1405efe60 {
extern "C" {
    void BSTArray_ForEach_24(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t TESQuest_ForEachTopicFunctor_op_call_3(TargetObject* self, void* param_rdx, void* param_r8) {
    if (param_r8 != nullptr) {
        BSTArray_ForEach_24(param_r8, self->unk_field_0);
    }

    return 1;
}
}   // namespace f4m_1405efe60

// @f4 0x1405efe70
// TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>::operator()   tesquest.h:1047
namespace f4m_1405efe80 {
extern "C" {
    void BSTArray_ForEach_25(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t TESQuest_ForEachTopicFunctor_op_call_4(TargetObject* self, void* param_rdx, void* param_r8) {
    if (param_r8 != nullptr) {
        BSTArray_ForEach_25(param_r8, self->unk_field_0);
    }

    return 1;
}
}   // namespace f4m_1405efe80

// @f4 0x1405eff30
// `anonymous namespace'::ForEachWorldSpaceFunctor<`anonymous namespace'::CheckRefAgainstConditionsFunc>::operator()   tesquest.cpp:2632
namespace f4m_1405eff40 {
struct StepState {
    int32_t current;
    int32_t next;
    int32_t result;
    uint32_t field0c;
    void* source;
    void* target;
    uint8_t started;
};

int32_t TESWorldSpace_ForEachMobilePersistentRef(void* item, void* source);
int32_t TESWorldSpace_ForEachFixedPersistentRef(void* item, void* source, int32_t index);

// ForEachWorldSpaceFunctor_op_call: advances the step once the target item has been reached.
int32_t ForEachWorldSpaceFunctor_op_call(StepState* self, void* item)
{
    if (!self->started) {
        if (!self->target || self->target == item)
            self->started = 1;
    }
    if (self->started) {
        if (self->current == self->next)
            self->result = TESWorldSpace_ForEachMobilePersistentRef(item, self->source);
        if (self->result == 1) {
            self->result = TESWorldSpace_ForEachFixedPersistentRef(item, self->source, self->current);
            self->current = self->next;
        }
        return self->result;
    }
    return self->result;
}
}   // namespace f4m_1405eff40

// @f4 0x1405effb0
// `anonymous namespace'::TargetsUpdater<TESQuestTarget *,BSScrapArrayAllocator>::operator()   tesquest.cpp:6322
namespace f4m_1405effc0 {
struct BGSKeyword;
struct TESConditionItem;
struct Actor;
struct TESObjectREFR;
struct BGSStoryEvent;
struct BGSPackageDataList;

// src: reasoned
namespace BSContainer
{
enum ForEachResult
{
	kStop = 0,
	kContinue = 1
};
}

// src: PDB 1.10.155
struct TESForm
{
	void* __vftable;  // 00
};

// src: PDB 1.10.155
struct TESQuest : TESForm
{
};

// src: PDB 1.10.155
struct TESCondition
{
	TESConditionItem* pHead;
};

// src: CommonLibF4
class BSScrapArrayAllocator
{
public:
	struct ScrapHeap;

	ScrapHeap* pScrapHeap;    // 00
	void* pData;              // 08
	unsigned int uiCapacity;  // 10
};

// src: PDB 1.10.155
template <class T, class Alloc>
struct BSTArray : Alloc, BSTArrayBase
{
};

// src: PDB 1.10.155
struct TESQuestTarget
{
	struct REF_DATA;

	unsigned char cFlags;        // 00
	TESCondition objConditions;  // 08
	unsigned int uiTargetAlias;  // 10
	BGSKeyword* pKeyword;        // 18
	BSTArray<REF_DATA*, BSTArrayHeapAllocator> TargetA;  // 20
};

// src: PDB 1.10.155
struct BGSQuestObjective
{
	void* pDisplayText;            // 00
	TESQuest* pOwnerQuest;         // 08
	TESQuestTarget** pTargetsA;    // 10
	unsigned int uiNumTargets;     // 18
	unsigned short usIndex;        // 1c
	bool bInitialized;             // 1e
	char cState;                   // 1f
	unsigned int uiFlags;          // 20
};

// src: PDB 1.10.155
struct ConditionCheckParams
{
	TESObjectREFR* pActionRef;                    // 00
	TESObjectREFR* pTargetRef;                    // 08
	const TESQuest* pScopeQuest;                  // 10
	const BGSStoryEvent* pScopeEvent;             // 18
	Actor* pScopeActor;                           // 20
	const BGSPackageDataList* pRunningPackageData;  // 28
	void* pObjectTemplateItem;                    // 30
	const TESForm* pExtraForms[5];                // 38
	unsigned int uiExtraFormCount;                // 60
	bool bOutDispFailure;                         // 64
};

void ConditionCheckParams_ctor(ConditionCheckParams* apParams);  // ConditionCheckParams::ConditionCheckParams  // src: PC_PDB_2019
void ConditionCheckParams_InitFromForm(ConditionCheckParams* apParams, const TESForm* apForm);  // ConditionCheckParams::InitFromForm  // src: PC_PDB_2019

// TESQuestTarget::UpdateTargetArray  // src: PC_PDB_2019
void TESQuestTarget_UpdateTargetArray(TESQuestTarget* apTarget, TESQuest* apQuest, ConditionCheckParams* apParams, bool abForceRepath);

// IsInArray<TESQuestTarget*>, then BSTArray<TESQuestTarget*, BSScrapArrayAllocator>::Add and ::RemoveFast  // src: PC_PDB_2019
bool IsInArray_9(const BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* apTargets, TESQuestTarget* const& arpTarget);
void BSTArray_Add_10(BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* apTargets, TESQuestTarget* const& arpTarget);
void BSTArray_RemoveFast(BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* apTargets, unsigned int aiIndex, unsigned int aiCount);

// src: PDB 1.10.155
struct TargetsUpdater
{
	BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* TargetArray;  // 00
	TESQuest* pQuest;          // 08
	BGSQuestObjective* pObjective;  // 10
	bool bForceRepath;         // 18

	BSContainer::ForEachResult operator()(TESQuestTarget* apTarget);
};

// src: PC_PDB_2019 0x1405effc0
BSContainer::ForEachResult TargetsUpdater::operator()(TESQuestTarget* apTarget)
{
	BSContainer::ForEachResult eResult = BSContainer::kStop;
	TESQuestTarget* pTarget = apTarget;
	if (apTarget != nullptr && this->pObjective != nullptr)
	{
		ConditionCheckParams paramdata;
		ConditionCheckParams_ctor(&paramdata);
		ConditionCheckParams_InitFromForm(&paramdata, this->pQuest);
		// An active objective refreshes the target list and keeps the target when it still has entries.
		if (this->pObjective->cState == 1 &&
			(TESQuestTarget_UpdateTargetArray(pTarget, this->pQuest, &paramdata, this->bForceRepath), pTarget->TargetA.size != 0))
		{
			BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* pTargets = this->TargetArray;
			if (!IsInArray_9(pTargets, apTarget))
				BSTArray_Add_10(pTargets, apTarget);
		}
		else
		{
			BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* pTargets = this->TargetArray;
			unsigned int uiIndex = 0xFFFFFFFF;
			unsigned int uiCount = pTargets->size;
			unsigned int uiPos = 0;

			// Otherwise the target leaves the list; the scan stops at the first match.
			if (uiCount != 0)
			{
				size_t uiOffset = 0;
			scan:
				if (uiIndex != 0xFFFFFFFF)
					goto remove;
				if (*(TESQuestTarget**)((char*)pTargets->pData + uiOffset) == pTarget)
					uiIndex = uiPos;
				++uiPos;
				uiOffset += sizeof(TESQuestTarget*);
				if (uiPos < uiCount)
					goto scan;
			remove:
				if (uiIndex != 0xFFFFFFFF)
					BSTArray_RemoveFast(pTargets, uiIndex, 1);
			}
		}
	}
	eResult = this->pObjective != nullptr ? BSContainer::kContinue : BSContainer::kStop;
	return eResult;
}
}   // namespace f4m_1405effc0

// @f4 0x1405f00b0
// `anonymous namespace'::TargetsUpdater<TESQuestTarget *,BSTArrayHeapAllocator>::operator()   tesquest.cpp:6322
namespace f4m_1405f00c0 {
struct Actor;

struct MovementData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
    uint8_t unk64;

    MovementData* ConditionCheckParams_ctor();
    void ConditionCheckParams_InitFromForm(void* source);
};

struct Actor {
    uint32_t GetMovementState() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x30); }
    void TESQuestTarget_UpdateTargetArray(void* source, MovementData& data, uint8_t flag);
};

struct ActorList : BSTArrayHeapAllocator, BSTArrayBase {
    bool IsInArray_10(Actor* const& actor);
    void BSTArray_Add_11(Actor* const& actor);
    void BSTArray_RemoveFast_2(int index, uint32_t count);
};

struct ActorUpdater {
    ActorList* actors;
    void* source;
    uint8_t* target;
    uint8_t flag;

    bool UpdateMovement(Actor* subject, MovementData& data)
    {
        subject->TESQuestTarget_UpdateTargetArray(source, data, flag);
        return subject->GetMovementState() != 0;
    }
    int TargetsUpdater_op_call(Actor* actor);
};

// Updates the actor from the source; actors left behind are dropped from the list, active ones are added to it.
int ActorUpdater::TargetsUpdater_op_call(Actor* actor)
{
    Actor* subject = actor;
    if (subject && target) {
        MovementData data;
        data.ConditionCheckParams_ctor();
        data.ConditionCheckParams_InitFromForm(source);
        if (target[0x1f] == 1 && UpdateMovement(subject, data)) {
            ActorList* list = actors;
            if (!list->IsInArray_10(actor)) {
                list->BSTArray_Add_11(actor);
            }
        } else {
            ActorList* list = actors;
            int index = -1;
            for (int i = 0; static_cast<uint32_t>(i) < list->size && index == -1; ++i) {
                if (static_cast<Actor**>(list->data)[i] == subject) {
                    index = i;
                }
            }
            if (index != -1) {
                list->BSTArray_RemoveFast_2(index, 1);
            }
        }
    }
    return target != 0;
}
}   // namespace f4m_1405f00c0

// @f4 0x1405f01b0
// `anonymous namespace'::ActorDialogueChecker::operator()   tesquest.cpp:6773
namespace f4m_1405f01c0 {
struct AIProcess;
struct BGSScene;

// src: modding community (handle reference count and deletion slot)
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    enum { kRefCountMask = 0x3FF };
    long refCount;
};

// src: reasoned layout from the reference-count and process accesses
struct Actor {
    uint64_t : 64, : 64, : 64, : 64;
    BSHandleRefObject handleRefObject;

    // The intervening actor members are opaque in this partial layout.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;

    AIProcess* currentProcess;
};

// src: modding community (intrusive ownership for reference objects)
template <class T>
struct NiPointer {
    T* pointer;

    explicit NiPointer(T* adopted) : pointer(adopted) {}
    ~NiPointer()
    {
        if (pointer) {
            BSHandleRefObject& reference = pointer->handleRefObject;
            const long count = _InterlockedExchangeAdd(&reference.refCount, -1) - 1;
            if ((count & BSHandleRefObject::kRefCountMask) == 0) {
                reference.DeleteThis();
            }
        }
    }
};

// src: reasoned layout of the process record consulted by the scene check
struct ProcessSceneState {
    uint64_t : 64, : 64, : 64;
    const void* activePackage;
    uint64_t : 64;
    const BGSScene* scene;
};

// src: reasoned name for the expected scene and cached check result
struct SceneActorCheck {
    const BGSScene* scene;
    uint8_t result;

    int ActorDialogueChecker_op_call(const uint32_t* handle);
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* handle, Actor** actor);
extern "C" ProcessSceneState* AIProcess_GetGreetingInfo(AIProcess* process);

// src: reasoned identity check against the actor's current scene
int SceneActorCheck::ActorDialogueChecker_op_call(const uint32_t* handle)
{
    Actor* resolvedActor = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, &resolvedActor);
    const NiPointer<Actor> reference(resolvedActor);
    Actor* const actor = reference.pointer;
    if (actor) {
        AIProcess* process = actor->currentProcess;
        ProcessSceneState* state;
        result = process && (state = AIProcess_GetGreetingInfo(process)) && state->activePackage
                && state->scene == scene
            ? 0
            : 1;
    }

    return result != 0;
}
}   // namespace f4m_1405f01c0

// @f4 0x1405f0290
// `anonymous namespace'::CheckRefAgainstConditionsFunc::operator()   tesquest.cpp:2454
namespace f4m_1405f02a0 {
// A reference as this visitor reads it: flags at +0x10 and its id at +0x14.
struct F02A0Ref {
    char unk00[0x10];    // 00
    uint32_t flags;      // 10 (bit 5: deleted)
    uint32_t id;         // 14
};

// The visitor's state.
struct F02A0Visitor {
    void* unk00;                 // 00
    F02A0Ref* current;           // 08
    char unk10[0x60];            // 10
    void* collector;             // 70
    void* stopCondition;         // 78
    void* filter;                // 80
    F02A0Ref* awaited;           // 88
    uint32_t foundId;            // 90
    bool option1;                // 94
    bool option2;                // 95
    bool option3;                // 96
    bool option4;                // 97
    bool awaitedSeen;            // 98
};

extern F02A0Ref* pPlayer;  // the player

bool TESCondition_IsTrue(void* filter, F02A0Ref** ref);                                       // whether the filter accepts
bool TESQuest_CanRefBeAlias_2(F02A0Ref* ref, bool option1, bool option2, bool option3, bool option4);  // whether the ref qualifies
void* TESObjectREFR_GetHandle(F02A0Ref* ref, void* handle);                                       // the ref's handle
void BSTArray_Add_12(void* collector, void* handle);                                      // collects a handle
bool PeriodicUpdateTimer_CheckStop(void* condition, uint32_t unk);                                      // whether to stop

inline bool F02A0Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (a reference visitor; the real name is not known yet).
// While waiting for a reference, only notes when it comes by. Otherwise collects every qualifying reference (not
// the player, not deleted, accepted by the filter) and stops at the first one that meets the stop condition,
// keeping its id. Returns 1 to continue, 0 to stop.
uint32_t CheckRefAgainstConditionsFunc_op_call(F02A0Visitor* visitor, F02A0Ref* ref)
{
    uint32_t result = 1;
    if (visitor->awaited) {
        if (ref == visitor->awaited) {
            visitor->foundId = 0;
            visitor->awaited = NULL;
            visitor->awaitedSeen = true;
        }
    } else if (ref && ref != pPlayer && !F02A0Bit(ref->flags, 5)) {
        visitor->current = ref;
        if (!visitor->filter || TESCondition_IsTrue(visitor->filter, &visitor->current)) {
            if (TESQuest_CanRefBeAlias_2(ref, visitor->option1, visitor->option2, visitor->option3, visitor->option4)) {
                void* handle;
                BSTArray_Add_12(visitor->collector, TESObjectREFR_GetHandle(ref, &handle));
            }
        }
        if (visitor->stopCondition && PeriodicUpdateTimer_CheckStop(visitor->stopCondition, 5)) {
            visitor->foundId = ref->id;
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1405f02a0

// @f4 0x1405f0430
// `anonymous namespace'::CheckRefAgainstConditionsFunc::operator()   tesquest.cpp:2447
namespace f4m_1405f0440 {
void CheckRefAgainstConditionsFunc_op_call(void*, void*, void*);

void CheckRefAgainstConditionsFunc_op_call_2(void* apArg1, void* apArg2, void* apArg3)
{
    CheckRefAgainstConditionsFunc_op_call(apArg1, apArg3, apArg3);
}
}   // namespace f4m_1405f0440

// @f4 0x1405f0440
// `anonymous namespace'::CheckUnloadedRefsFunctor::operator()   tesquest.cpp:2786
namespace f4m_1405f0450 {
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm: iFormFlags at 0x10, bit 5 = deleted)
class TESForm
{
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    char cData00[0x10];
    uint32_t iFormFlags;   // 0x10
};

struct UniqueNPCData
{
    char cData[0x18];
};

// src: PC_PDB_2019 (BGSLocation: its unique NPCs at 0x98)
class BGSLocation : public TESForm
{
public:
    template <class Visitor>
    BSContainer::ForEachResult ForEachUniqueNPC(Visitor& arVisitor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        const uint32_t uiCount = uiUniqueNPCCount;
        for (uint32_t i = 0; i < uiCount && eResult == BSContainer::FOR_EACH_CONTINUE; ++i)
        {
            const UniqueNPCData* const pData = pUniqueNPCs;
            eResult = arVisitor(pData[i]);
        }
        return eResult;
    }

    char cData14[0x98 - 0x14];
    UniqueNPCData* pUniqueNPCs;     // 0x98
    uint32_t uiUniqueNPCCapacity;   // 0xa0
    uint32_t uiPadA4;
    uint32_t uiUniqueNPCCount;      // 0xa8
};

class BGSRefAlias;
class TESQuest;
class BSTArrayHeapAllocator;

// src: PC_PDB_2019 (BSTArray: data, capacity, size)
template <class T, class Allocator>
class BSTArray
{
public:
    T* pData;              // 0x00
    uint32_t uiCapacity;   // 0x08
    uint32_t uiPad0c;
    uint32_t uiSize;       // 0x10
    uint32_t uiPad14;
};

// src: PC_PDB_2019 (BSPrecisionTimer)
class BSPrecisionTimer
{
public:
    static __int64 GetTimer() throw();
};

// A time budget: the tick it started at and how many ticks it may run.
struct TimeBudget
{
    __int64 iStart;   // 0x00
    __int64 iLimit;   // 0x08
};

namespace
{
    struct UNLOADED_NPC_DATA;

    // The search for unloaded references: its results, and the location to resume from when it ran out of time.
    struct UnloadedRefSearch
    {
        char cData00[0xb8];
        BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> kResults;   // 0xb8
        BGSLocation* pResumeLocation;                                  // 0xd0
    };

    class FindUnloadedUniqueNPCRefsForAliasVisitor
    {
    public:
        FindUnloadedUniqueNPCRefsForAliasVisitor(BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>* apResults, BGSRefAlias* apAlias,
            BGSLocation* apLocation, const TESQuest* apQuest) throw();
        BSContainer::ForEachResult operator()(const UniqueNPCData& arData) throw();

    private:
        void* pData[4];
        NiPointer<TESObjectREFR> spRef;   // 0x20
        void* pMore[13];
    };

    // src: PC_PDB_2019 (CheckUnloadedRefsFunctor; member names are descriptive)
    struct CheckUnloadedRefsFunctor
    {
        BSContainer::ForEachResult operator()(TESForm* apForm);

        UnloadedRefSearch* pSearch;   // 0x00
        BGSRefAlias* pAlias;          // 0x08
        const TESQuest* pQuest;       // 0x10
        TimeBudget* pBudget;          // 0x18
    };

    // Collects the unloaded unique NPC references of each location; stops when the time budget runs out and
    // remembers the location to resume from.
    // src: PC_PDB_2019 0x1405f0450
    BSContainer::ForEachResult CheckUnloadedRefsFunctor::operator()(TESForm* apForm)
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        if (pSearch->pResumeLocation)
        {
            if (pSearch->pResumeLocation == apForm)
                pSearch->pResumeLocation = 0;
        }
        else if (!apForm->IsDeleted())
        {
            BGSLocation* pLocation = static_cast<BGSLocation*>(apForm);
            FindUnloadedUniqueNPCRefsForAliasVisitor func(&pSearch->kResults, pAlias, pLocation, pQuest);
            pLocation->ForEachUniqueNPC(func);
            const TimeBudget* const pTimeBudget = pBudget;
            if (pTimeBudget && BSPrecisionTimer::GetTimer() - pTimeBudget->iStart > pTimeBudget->iLimit)
            {
                pSearch->pResumeLocation = pLocation;
                eResult = BSContainer::FOR_EACH_STOP;
            }
        }
        return eResult;
    }
}

BSContainer::ForEachResult (CheckUnloadedRefsFunctor::*const pUse)(TESForm*) = &CheckUnloadedRefsFunctor::operator();
}   // namespace f4m_1405f0450

// @f4 0x1405f05b0
// `anonymous namespace'::FindForceIntoFunc::operator()   tesquest.cpp:7865
namespace f4m_1405f05c0 {
uint64_t BGSBaseAlias_QForceToAlias(uint64_t);

bool FindForceIntoFunc_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult171 = BGSBaseAlias_QForceToAlias(arg2);
        const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
        if (!(static_cast<uint32_t>(callResult171) != value221)) {
            *reinterpret_cast<uint8_t*>(arg1) = 1;
        }
    }
    const uint8_t value321 = *reinterpret_cast<const uint8_t*>(arg1);
    return value321 == static_cast<uint8_t>(0);
}
}   // namespace f4m_1405f05c0

// @f4 0x1405f0610
// `anonymous namespace'::FindUnloadedSpecialRefsForRefTypeVisitor::operator()   tesquest.cpp:2359
namespace f4m_1405f0620 {
uint64_t TESQuest_CanRefBeAlias(uint64_t, uint32_t, uint32_t, uint32_t, uint8_t);
uint64_t BSTArray_Add_4(uint64_t, uint64_t);

uint32_t FindUnloadedSpecialRefsForRefTypeVisitor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value2 != value1) {
        return 1;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1b);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(arg1 + 0x19);
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    const uint64_t callResult1 = TESQuest_CanRefBeAlias(arg2, static_cast<uint32_t>(value6), static_cast<uint32_t>(value5), static_cast<uint32_t>(value4), static_cast<uint8_t>(static_cast<uint32_t>(value3)));
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
    BSTArray_Add_4(value8, arg2);
    return 1;
}
}   // namespace f4m_1405f0620

// @f4 0x1405f0670
// `anonymous namespace'::FindUnloadedUniqueActorForAliasVisitor::operator()   tesquest.cpp:2684
namespace f4m_1405f0680 {
struct FindUnloadedUniqueActorForAliasVisitor;
struct Object2;
struct Object3;
struct Object4;

struct FindUnloadedUniqueActorForAliasVisitor
{
    Object4* m0; // +0x0
    Object2* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1c];
    unsigned int m1c; // +0x1c
    unsigned short m20; // +0x20
    uint8_t pad22[0x6];
    void* m28; // +0x28
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x14];
    void* m18; // +0x18
};

extern void* tes_f;
unsigned short TES_GetDeadCount(void*, void*);
unsigned char BGSLocation_IsRefDisabled(int);
unsigned char TESQuest_IsFormReserved(int);

int FindUnloadedUniqueActorForAliasVisitor_op_call(FindUnloadedUniqueActorForAliasVisitor* apThis, Object3* aData)
{
    void* value;
    if (apThis->m8->m20 == 6)
    {
        value = apThis->m8->m28;
    }
    else
    {
        value = 0;
    }
    if ((void*)aData->m0 == (void*)value)
    {
        if ((((uint8_t)(apThis->m8->m1c >> 4) & 1)) != 0 || (TES_GetDeadCount(tes_f, aData->m0)) == 0)
        {
            if ((((uint8_t)(apThis->m8->m1c >> 7) & 1)) != 0 || BGSLocation_IsRefDisabled(aData->m8) == 0)
            {
                if ((((uint8_t)(apThis->m8->m1c >> 9) & 1)) != 0 || TESQuest_IsFormReserved(aData->m8) == 0)
                {
                    apThis->m0->m0 = aData->m8;
                    apThis->m0->m18 = aData->m10;
                }
            }
        }
        apThis->m10 = 1;
    }
    return (apThis->m10 == 0);
}
}   // namespace f4m_1405f0680

// @f4 0x1405f0730
// `anonymous namespace'::FindUnloadedUniqueNPCRefsForAliasVisitor::operator()   tesquest.cpp:2296
namespace f4m_1405f0740 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Adds a copy of the item at the end; returns its index (-1 when the array could not grow).
    uint32_t Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        const uint32_t uiIndex = BSTArrayBase::AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(Allocator::data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

class BGSLocation;

// src: PC_PDB_2019 (TESBoundObject, TESActorBase, TESNPC)
class TESBoundObject : public TESForm
{
};

class TESActorBase : public TESBoundObject
{
};

class TESNPC : public TESActorBase
{
};

// src: PC_PDB_2019 (TESObjectREFR: the virtual functions up to SetObjectReference)
class TESObjectREFR : public TESForm
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void SetEditorLocation(BGSLocation* apLocation);   // slot 79 (+0x278), named from its body
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void SetObjectReference(TESBoundObject* apObject);   // slot 170 (+0x550)
};

// src: PC_PDB_2019 (BGSLocation)
class BGSLocation
{
public:
    static bool IsRefDisabled(unsigned int auiRefID);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    static bool IsFormReserved(unsigned int auiFormID);
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    unsigned short GetDeadCount(TESActorBase* apActorBase);
};

extern TES* tes_f;   // the world

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static void ClearCachedValues();
};

// src: PC_PDB_2019 (ConditionCheckParams)
struct ConditionCheckParams
{
    char cData[0x40];
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;
};

// src: PC_PDB_2019 (BGSRefAlias: the alias flags at 0x1c, the conditions at 0x40)
class BGSRefAlias
{
public:
    enum Flags
    {
        ALLOW_DEAD = 4,       // bit 0x10
        ALLOW_DISABLED = 7,   // bit 0x80
        ALLOW_RESERVED = 9,   // bit 0x200
    };

    bool GetFlag(Flags aeFlag) const { return (uiFlags >> aeFlag) & 1; }

    char cData00[0x1c];
    unsigned int uiFlags;          // 0x1c
    char cData20[0x40 - 0x20];
    TESCondition* pConditions;     // 0x40
};

// src: PC_PDB_2019 (UniqueNPCData: a unique actor's base, its reference and its editor location)
struct UniqueNPCData
{
    TESNPC* pNPC;              // 0x00
    unsigned int iRefID;       // 0x08
    BGSLocation* pEditorLoc;   // 0x10
};

namespace
{
    // src: PC_PDB_2019 (UNLOADED_NPC_DATA, 32 bytes)
    struct UNLOADED_NPC_DATA
    {
        unsigned int uiRefID;      // 0x00
        TESNPC* pNPC;              // 0x08
        void* pContext;            // 0x10 the visitor's context, copied as is
        BGSLocation* pLocation;    // 0x18
    };

    // Collects the unloaded unique actors that can fill an alias.
    // src: PC_PDB_2019 (FindUnloadedUniqueNPCRefsForAliasVisitor)
    class FindUnloadedUniqueNPCRefsForAliasVisitor
    {
    public:
        BSContainer::ForEachResult operator()(const UniqueNPCData& aData);

        BSTArray<UNLOADED_NPC_DATA>* pResults;   // 0x00
        BGSRefAlias* pAlias;                     // 0x08
        char cData10[8];
        void* pContext;                          // 0x18
        TESObjectREFR* pTestRef;                 // 0x20 stands in for the reference while the conditions are checked
        ConditionCheckParams kParams;            // 0x28
    };
}

// Adds the actor when the alias allows it (dead, disabled, reserved) and its conditions pass with the actor in place.
// src: PC_PDB_2019 0x1405f0740
BSContainer::ForEachResult FindUnloadedUniqueNPCRefsForAliasVisitor::operator()(const UniqueNPCData& aData)
{
    if (aData.pNPC
        && (pAlias->GetFlag(BGSRefAlias::ALLOW_DEAD) || !tes_f->GetDeadCount(aData.pNPC))
        && (pAlias->GetFlag(BGSRefAlias::ALLOW_DISABLED) || !BGSLocation::IsRefDisabled(aData.iRefID))
        && (pAlias->GetFlag(BGSRefAlias::ALLOW_RESERVED) || !TESQuest::IsFormReserved(aData.iRefID)))
    {
        pTestRef->SetObjectReference(aData.pNPC);
        pTestRef->SetFormID(aData.iRefID, true);
        pTestRef->SetEditorLocation(aData.pEditorLoc);
        Script::ClearCachedValues();
        if (!pAlias->pConditions || pAlias->pConditions->IsTrue(kParams))
        {
            UNLOADED_NPC_DATA data;
            data.uiRefID = aData.iRefID;
            data.pNPC = aData.pNPC;
            data.pContext = pContext;
            data.pLocation = aData.pEditorLoc;
            pResults->Add(data);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1405f0740

// @f4 0x1405f0ab0
// `anonymous namespace'::LocationUnloadedUniqueActorFunctor::operator()   tesquest.cpp:2758
namespace f4m_1405f0ac0 {
enum VisitResult
{
    Stop,
    Continue
};

struct Entry
{
    void* owner;
    uint32_t id;
    void* value;
};

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    const Entry* GetEntry(uint32_t index) const
    {
        const Entry* entry = entries;
        return entry + index;
    }
};

struct Container
{
    uint8_t state[0x98];
    EntryArray contents;
};

struct FormAction;
struct EntryVisitor
{
    void* result;
    FormAction* action;
    bool found;
};

VisitResult FindUnloadedUniqueActorForAliasVisitor_op_call(EntryVisitor* visitor, const Entry* entry);

struct ContainerVisitor
{
    EntryVisitor* visitor;
    const Container* foundContainer;

    VisitResult LocationUnloadedUniqueActorFunctor_op_call(const Container* container);
};

VisitResult ContainerVisitor::LocationUnloadedUniqueActorFunctor_op_call(const Container* container)
{
    const uint32_t count = container->contents.count;
    EntryVisitor* entryVisitor = visitor;
    VisitResult result = Continue;
    for (uint32_t index = 0; index < count && result == Continue; ++index)
        result = FindUnloadedUniqueActorForAliasVisitor_op_call(entryVisitor, container->contents.GetEntry(index));

    if (visitor->found)
    {
        foundContainer = container;
        return Stop;
    }
    return Continue;
}
}   // namespace f4m_1405f0ac0

// @f4 0x1405f0b70
// `anonymous namespace'::SetForcedIntoFunc::operator()   tesquest.cpp:7884
namespace f4m_1405f0b80 {
extern "C" void BSTArray_ForEach_2(void* self, void* out);

struct Cls_1405f0b80 {
    uint8_t unk00[0x18];
    uint32_t f18;
    uint32_t f1c;
};

extern "C" uint32_t SetForcedIntoFunc_op_call(void** self, Cls_1405f0b80* obj)
{
    uint8_t* base = static_cast<uint8_t*>(*self);
    struct {
        uint8_t flag;
        uint32_t value;
    } out;
    out.flag = 0;
    out.value = obj->f18;
    BSTArray_ForEach_2(base + 0x70, &out);
    if (out.flag != 0) {
        obj->f1c |= 0x800;
    } else {
        obj->f1c &= 0xFFFFF7FF;
    }
    return 1;
}
}   // namespace f4m_1405f0b80

// @f4 0x1405f0bc0
// `anonymous namespace'::TextDataClearFunc::operator()   tesquest.cpp:440
namespace f4m_1405f0bd0 {
// src: PC_PDB_2019 0x1405f0bd0
class BSExtraData;
class ExtraDataList;
struct BGSBaseAlias;
struct TESQuest;
struct SmartPtr_14000ac90;

struct Validated_1405f0bd0 { void* unk00; };

struct Entry_1405f0bd0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        const uint32_t* indirect;
        uint32_t inlineValue;
    };
    uint32_t count;
    uint32_t unk14;
};

struct BSReadWriteLock {
    uint8_t data[0x20];
    void LockForRead();
    void UnlockRead();
};

struct TESQuest {
    uint8_t pad0[0xb8];
    Entry_1405f0bd0* entries;
    uint8_t padc0[0x10];
    BSReadWriteLock state;
private:
    uint32_t GetAliasIndex(uint32_t id) const;
    friend struct TextDataClearFunc;
};

struct AliasVtable {
    void* unk00;
    void* unk08;
    void* unk10;
    Validated_1405f0bd0* (*unk18)(BGSBaseAlias* alias);
};

struct BGSBaseAlias {
    AliasVtable* vtable;
    uint64_t unk08;
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
    uint16_t eFillType;
};

struct RefCounted_1405f0bd0 {
    void** vtable;
    volatile long refCount;
};

struct FoundObject {
    uint8_t pad0[0x20];
    RefCounted_1405f0bd0 counter;
    uint8_t pad30[0xd0];
    ExtraDataList* extraDataList;
};

struct SmartPtr_14000ac90 { FoundObject* ptr; };

extern void* BGSRefAlias_Type;
extern void* BGSRefAlias_CollType;
extern uint32_t BSUntypedPointerHandle_hNull;
extern uint32_t hPlayer;

void* BGSRefAlias_QDisplayName(BGSBaseAlias* alias);
bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);
void AssignStaticFixedString(void* data);

struct TextDataClearFunc {
    int operator()(BGSBaseAlias* apAlias);
};

int TextDataClearFunc::operator()(BGSBaseAlias* apAlias)
{
    if (apAlias == 0)
        return 1;

    Validated_1405f0bd0* validated = apAlias->vtable->unk18(apAlias);
    if (validated->unk00 != BGSRefAlias_Type) {
        validated = apAlias->vtable->unk18(apAlias);
        if (validated->unk00 != BGSRefAlias_CollType)
            return 1;
    }

    unsigned int shifted = apAlias->uiFlags >> 14;
    bool skipCheck = (shifted & 1u) != 0;
    if (!skipCheck && BGSRefAlias_QDisplayName(apAlias) == 0)
        return 1;

    uint32_t aliasID = apAlias->uiAliasID;
    TESQuest* quest = apAlias->pOwningQuest;
    BSReadWriteLock* lock = &quest->state;

    lock->LockForRead();

    uint32_t handle = BSUntypedPointerHandle_hNull;
    if (aliasID == 0xfffffffeu) {
        handle = hPlayer;
    } else {
        uint32_t index = quest->GetAliasIndex(aliasID);
        if (index != 0xffffffffu) {
            const Entry_1405f0bd0& entry = quest->entries[index];
            const uint32_t* valuePtr = (entry.count > 0)
                ? ((entry.flags & 0x80000000u) ? &entry.inlineValue : entry.indirect)
                : &BSUntypedPointerHandle_hNull;
            handle = *valuePtr;
        }
    }

    if (lock != 0)
        lock->UnlockRead();

    SmartPtr_14000ac90 spref = { 0 };
    ResolveHandle_14000ac90(&handle, spref);
    FoundObject* found = spref.ptr;
    if (found == 0)
        return 1;

    BSExtraData* textData = GetTextDisplayDataExtraData(found->extraDataList);
    if (textData != 0)
        AssignStaticFixedString(textData);

    RefCounted_1405f0bd0* counter = &found->counter;
    long remaining = _InterlockedExchangeAdd(&counter->refCount, -1) - 1;
    if ((remaining & 0x3ff) == 0)
        ((void (*)(void*))counter->vtable[1])(counter);

    return 1;
}
}   // namespace f4m_1405f0bd0

// @f4 0x1405f0d20
// BSTArray<TESGlobal *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1405f0d30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor_2(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f0d30

// @f4 0x1405f0da0
// BSTArray<TESTopic *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1405f0db0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f0db0

// @f4 0x1405f0ec0
// BSTScatterTableEntry<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405f0ed0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

struct PooledObject
{
    void* vtable;
    uint64_t unk08;
    void* data;
};

// Clears the data pointer and releases the object's memory when the delete flag is set.
PooledObject* BSTScatterTableEntry_scalar_deleting_destructor_2(PooledObject* object, unsigned int flags)
{
    object->data = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405f0ed0

// @f4 0x1405f0f10
// BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>::`scalar deleting destructor'
namespace f4m_1405f0f20 {
// src: PC_PDB_2019 0x1405f0f20
// BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>::`scalar deleting destructor'
// Shared/TESForms/Character/TESQuest.cpp

extern "C" {
    extern char DAT_1438cc980[];        // cbuffer
    extern unsigned int DAT_1438cce00;  // uiinitFence
    void MemoryManager_UpdateInitState(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void BSTArrayBase_dtor(void*);                  // BSTArrayBase::~BSTArrayBase
}

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};

// The allocator subobject of BSTSmallArray<T,1>: a capacity word whose top bit
// says the elements live in the inline buffer, then the storage itself.
class SmallAllocator
{
public:
    unsigned int m_uiCapacity;
    union {
        void* m_pHeap;
        char  m_pInline[8];
    };

    __forceinline void* Data() const
    {
        return (m_uiCapacity & 0x80000000u) ? (void*)m_pInline : m_pHeap;
    }
};

// The array object: the allocator sits at offset 0 and the element count follows it.
class SmallArrayOfHandle : public SmallAllocator
{
public:
    unsigned int m_uiSize;
};

extern "C" void* BSTSmallArray_scalar_deleting_destructor(SmallArrayOfHandle* pArray, unsigned int uiFlags)
{
    if (pArray->Data() != 0) {
        ((BSTSmallArrayHeapAllocatorCore*)pArray)->Deallocate();
        pArray->m_uiSize = 0;
    }
    BSTArrayBase_dtor(&pArray->m_uiSize);

    if (uiFlags & 1) {
        MemoryManager* pManager = (MemoryManager*)DAT_1438cc980;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        pManager->Deallocate(pArray, false);
    }
    return pArray;
}
}   // namespace f4m_1405f0f20

// @f4 0x1405f0f90
// ConcreteFormFactory<TESQuest,80>::`scalar deleting destructor'
namespace f4m_1405f0fa0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cbb948[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESQuest; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESQuest(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbb948;
    IFormFactory_UnregisterFormFactory(80);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405f0fa0

// @f4 0x1405f1000
// ConcreteObjectFormFactory<TESQuest,80,46,5>::`scalar deleting destructor'
namespace f4m_1405f1010 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cbb948[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESQuest; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESQuest(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbb948;
    IFormFactory_UnregisterFormFactory(80);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405f1010

// @f4 0x1405f1070
// BGSLocationReferenceIDArray::`scalar deleting destructor'
namespace f4m_1405f1080 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1405f1080 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1405f1080() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_1405f1080
{
public:
    void* BGSLocationReferenceIDArray_scalar_deleting_destructor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_1405f1080<void*> items;    // 0x08
};

void* Holder_1405f1080::BGSLocationReferenceIDArray_scalar_deleting_destructor(uint32_t flags)
{
    this->Holder_1405f1080::~Holder_1405f1080();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1405f1080

// @f4 0x1405f11c0
// `anonymous namespace'::CheckRefAgainstConditionsFunc::`scalar deleting destructor'
namespace f4m_1405f11d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c51f90;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* CheckRefAgainstConditionsFunc_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c51f90;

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
}   // namespace f4m_1405f11d0

// @f4 0x1405f1210
// BSTScrapSet<TESQuest const *>::Entry::`scalar deleting destructor'
namespace f4m_1405f1220 {
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: reasoned name (scalar deleting destructor of a pooled object with an empty destructor)
void* PooledObject1405f1220_DeletingDestructor(void* object, unsigned int flags)
{
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f1220

// @f4 0x1405f1260
// QueuedPromoteQuestTask::`scalar deleting destructor'
namespace f4m_1405f1270 {
void BSTArray_dtor_13(void* subobject);
void QueuedPromoteReferencesTask_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI QueuedPromoteQuestTask; REASONED; destroys the object and conditionally releases its storage.
void* DeleteQueuedPromoteQuestTask(void* object, uint32_t flags) {
    BSTArray_dtor_13(static_cast<unsigned char*>(object) + 0x80);
    QueuedPromoteReferencesTask_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405f1270

// @f4 0x1405f12d0
// `anonymous namespace'::SharedConditionCache::`scalar deleting destructor'
namespace f4m_1405f12e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void SharedConditionCache_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* SharedConditionCache_scalar_deleting_destructor(void* object, uint32_t flags)
{
    SharedConditionCache_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f12e0

// @f4 0x1405f1330
// TESQuest::`scalar deleting destructor'
namespace f4m_1405f1340 {
// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class TESQuest
{
public:
    void* TESQuest_scalar_deleting_destructor(uint32_t flags);
};

void TESQuest_dtor(TESQuest* object); // the destructor proper

// The deleting destructor (vtable slot 0), written out by hand.
void* TESQuest::TESQuest_scalar_deleting_destructor(uint32_t flags)
{
    TESQuest_dtor(this);
    if (flags & 1)
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    return this;
}
}   // namespace f4m_1405f1340

// @f4 0x1405f1400
// BSTArray<`anonymous namespace'::SharedConditionCache *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405f1410 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_13(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405f1410

// @f4 0x1405f1460
// BSTArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405f1470 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_14(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405f1470

// @f4 0x1405f14c0
// BSTArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405f14d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_15(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405f14d0

// @f4 0x1405f1700
// BSTArray<TESQuest *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1405f1710 {
// A scrap-heap array of pointers, laid out as the engine's dynamic array.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_21(void* const& item);
};

// Appends the item and returns its index, or -1 when the array could not grow.
uint32_t ScrapPointerArray::BSTArray_Add_21(void* const& item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<void**>(data)[index]) void*(item);
    }
    return index;
}
}   // namespace f4m_1405f1710

// @f4 0x1405f1820
// BSTArray<BGSLocationReferenceIDArray,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405f1830 {
extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c4a948;
uint8_t BSTArray_ctor(uint8_t *, uint8_t *);
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);

uint32_t BSTArray_Add_24(uint8_t *self, uint8_t *a1)
{
    uint32_t v1;
    uint64_t *v2;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&DAT_142c4a948);
    m_s18.f1 = self;
    v1 = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x10),(uint8_t *)&m_s18.f0, *(uint32_t *)(self + 8),0x20);
    m_s18.f0 = (uint8_t **)(&DAT_142c496c8);
    if ((v1 != 0xffffffff) && (v2 = (uint64_t *)((uint64_t)v1 * 0x20 + *(int64_t *)self), v2 != (uint64_t *)0x0)) {
        *v2 = *(uint64_t *)a1;
        BSTArray_ctor((uint8_t *)(v2 + 1),(uint8_t *)(a1 + 8));
    }
    return v1;
}
}   // namespace f4m_1405f1830

// @f4 0x1405f18b0
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405f18c0 {
// `anonymous_namespace'::UNLOADED_NPC_DATA
struct Anonymous_namespace_UNLOADED_NPC_DATA {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t value3;
};

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const Anonymous_namespace_UNLOADED_NPC_DATA& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Anonymous_namespace_UNLOADED_NPC_DATAArray::Add(const Anonymous_namespace_UNLOADED_NPC_DATA& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_UNLOADED_NPC_DATA));
    if (index != (uint32_t)-1) {
        new (&static_cast<Anonymous_namespace_UNLOADED_NPC_DATA*>(data)[index]) Anonymous_namespace_UNLOADED_NPC_DATA(item);
    }
    return index;
}
}   // namespace f4m_1405f18c0

// @f4 0x1405f1930
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::Add   bstarray.inl:584
namespace f4m_1405f1940 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray1405f1940 {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t BSTArray_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray1405f1940::BSTArray_Add(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_1405f1940

// @f4 0x1405f1a10
// TESQuest::AddAliasedRefAt   tesquest.cpp:623
namespace f4m_1405f1a20 {
struct Object;

struct Object
{
	char pad00[0xb8];
	unsigned __int64 ub8;
	char padc0[0x1f0];
	unsigned int u2b0;
};

void BSTArray_Add(unsigned __int64, unsigned __int64);

void TESQuest_AddAliasedRefAt(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	BSTArray_Add(apThis->ub8 + (((unsigned __int64)((unsigned int)auiArg1) * 3) * 8), auiArg2);
	++apThis->u2b0;
}
}   // namespace f4m_1405f1a20

// @f4 0x1405f1a50
// BSSimpleList<TESQuestStageItem *>::AddHead   bssimplelist.inl:93
namespace f4m_1405f1a60 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1405f1a60

// @f4 0x1405f1c90
// BSSimpleList<TESQuestStageItem *>::AddTail   bssimplelist.inl:237
namespace f4m_1405f1ca0 {
struct ListItem;
struct NodeFactoryContext;
struct MemoryManager;

struct ListNode
{
    ListItem* item;
    ListNode* next;

    explicit ListNode(ListItem* const& value) : item(value), next(0)
    {
    }
};

typedef ListNode* (*CreateNode)(ListItem* item, NodeFactoryContext* context);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void BSSimpleList_AddTail(ListNode* node, ListItem* const& value, CreateNode create,
                   NodeFactoryContext* context)
{
    ListItem* item = value;
    if (item)
    {
        while (node->next)
            node = node->next;

        if (node->item)
        {
            if (create)
            {
                node->next = create(item, context);
            }
            else
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ListNode), 0, false);
                node->next = memory ? new (memory) ListNode(value) : 0;
            }
        }
        else
        {
            node->item = item;
        }
    }
}
}   // namespace f4m_1405f1ca0

// @f4 0x1405f1d60
// BSTArray<`anonymous namespace'::SharedConditionCache *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405f1d70 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1405f1d70

// @f4 0x1405f1da0
// BSTArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405f1db0 {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkQuestStatus_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkQuestStatus_Event*));
}
}   // namespace f4m_1405f1db0

// @f4 0x1405f1de0
// BSTArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405f1df0 {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESQuestEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESQuestEvent_Event*));
}
}   // namespace f4m_1405f1df0

// @f4 0x1405f1f20
// BSTArray<TESQuest *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405f1f30 {
struct TESQuest;  // TESQuest
class ScrapHeap;

// BSTArray<TESQuest*, BSScrapArrayAllocator>
struct TESQuestPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuest*));
}
}   // namespace f4m_1405f1f30

// @f4 0x1405f2060
// BSTArray<BGSLocationReferenceIDArray,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405f2070 {
struct BGSLocationReferenceIDArray;  // BGSLocationReferenceIDArray

// BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>
struct BGSLocationReferenceIDArrayArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocationReferenceIDArrayArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BGSLocationReferenceIDArray) */);
}
}   // namespace f4m_1405f2070

// @f4 0x1405f20a0
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405f20b0 {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_UNLOADED_NPC_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
}
}   // namespace f4m_1405f20b0

// @f4 0x1405f20e0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::AddUninitialized   bstarray.inl:731
namespace f4m_1405f20f0 {
extern const void* const DAT_142cbbb98[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142cbbb98, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace f4m_1405f20f0

// @f4 0x1405f2120
// TESQuest::AddUniqueAliasedRefAt   tesquest.cpp:638
namespace f4m_1405f2130 {
struct Record_1405f2130
{
    uint32_t flags;              
    uint32_t unk04;              
    uint32_t* data;              
    uint32_t count;              
    uint32_t unk14;              
};

struct Object_1405f2130
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    uint64_t unk80;              
    uint64_t unk88;              
    uint64_t unk90;              
    uint64_t unk98;              
    uint64_t unkA0;              
    uint64_t unkA8;              
    uint64_t unkB0;              
    Record_1405f2130* records;   
    uint64_t unkC0;              
    uint64_t unkC8;              
    uint64_t unkD0;              
    uint64_t unkD8;              
    uint64_t unkE0;              
    uint64_t unkE8;              
    uint64_t unkF0;              
    uint64_t unkF8;              
    uint64_t unk100;             
    uint64_t unk108;             
    uint64_t unk110;             
    uint64_t unk118;             
    uint64_t unk120;             
    uint64_t unk128;             
    uint64_t unk130;             
    uint64_t unk138;             
    uint64_t unk140;             
    uint64_t unk148;             
    uint64_t unk150;             
    uint64_t unk158;             
    uint64_t unk160;             
    uint64_t unk168;             
    uint64_t unk170;             
    uint64_t unk178;             
    uint64_t unk180;             
    uint64_t unk188;             
    uint64_t unk190;             
    uint64_t unk198;             
    uint64_t unk1A0;             
    uint64_t unk1A8;             
    uint64_t unk1B0;             
    uint64_t unk1B8;             
    uint64_t unk1C0;             
    uint64_t unk1C8;             
    uint64_t unk1D0;             
    uint64_t unk1D8;             
    uint64_t unk1E0;             
    uint64_t unk1E8;             
    uint64_t unk1F0;             
    uint64_t unk1F8;             
    uint64_t unk200;             
    uint64_t unk208;             
    uint64_t unk210;             
    uint64_t unk218;             
    uint64_t unk220;             
    uint64_t unk228;             
    uint64_t unk230;             
    uint64_t unk238;             
    uint64_t unk240;             
    uint64_t unk248;             
    uint64_t unk250;             
    uint64_t unk258;             
    uint64_t unk260;             
    uint64_t unk268;             
    uint64_t unk270;             
    uint64_t unk278;             
    uint64_t unk280;             
    uint64_t unk288;             
    uint64_t unk290;             
    uint64_t unk298;             
    uint64_t unk2A0;             
    uint64_t unk2A8;             
    uint32_t counter;            
    uint32_t unk2B4;             
};

void BSTArray_Add(Record_1405f2130* record, uint32_t* value);

bool TESQuest_AddUniqueAliasedRefAt(Object_1405f2130* object, uint32_t index, uint32_t* value)
{
    Record_1405f2130* record = &object->records[index];
    uint32_t count = record->count;
    uint32_t found = UINT32_MAX;

    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i)
    {
        uint32_t* entries = (record->flags & 0x80000000)
            ? (uint32_t*)&record->data
            : record->data;
        if (entries[i] == *value)
            found = i;
    }

    bool notFound = (found == UINT32_MAX);
    if (notFound)
    {
        BSTArray_Add(record, value);
        ++object->counter;
    }
    return notFound;
}
}   // namespace f4m_1405f2130

// @f4 0x1405f21b0
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1405f21c0 {
struct EntryTable {
    uint64_t keys[6];
    void* values[7];
};

struct Entry {
    uint64_t key;
    void* next;
};

// Copies the key at index into entry and links it to the value that follows it.
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Entry* entry, EntryTable* table, uint32_t index) {
    memcpy_s(entry, sizeof(entry->key), &table->keys[index], sizeof(entry->key));
    entry->next = table->values[index + 1];
}
}   // namespace f4m_1405f21c0

// @f4 0x1405f22b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1405f22c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405f22c0

// @f4 0x1405f2310
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>,TESQuest::AliasesAccess> >::BaseInsert   bstsmallindexscattertable.h:115
namespace f4m_1405f2320 {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

class TESQuest
{
public:
    struct AliasesAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>& aliases, unsigned int index) { return aliases[index]->unk18; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x1405f2320
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int index, const Container& container)
{
    uint32_t hash = Access::GetHash(container, index) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (index << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(container, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (index << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (index << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>, TESQuest::AliasesAccess> > AliasScatterTable;

template bool AliasScatterTable::BaseInsert(unsigned int, const BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>&);
}   // namespace f4m_1405f2320

// @f4 0x1405f2480
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *,BSTArrayHeapAllocator>,TESQuest::ListObjectivesAccess> >::BaseInsert   bstsmallindexscattertable.h:115
namespace f4m_1405f2490 {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class BGSQuestObjective
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
};

class TESQuest
{
public:
    struct ListObjectivesAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& objectives, unsigned int index) { return objectives[index]->unk1C; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x1405f2490
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int index, const Container& container)
{
    uint32_t hash = Access::GetHash(container, index) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (index << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(container, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (index << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (index << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess> > ObjectiveScatterTable;

template bool ObjectiveScatterTable::BaseInsert(unsigned int, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>&);
}   // namespace f4m_1405f2490

// @f4 0x1405f25f0
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *,BSTArrayHeapAllocator>,TESQuest::ListStagesAccess> >::BaseInsert   bstsmallindexscattertable.h:115
namespace f4m_1405f2600 {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class TESQuestStage
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
};

class TESQuest
{
public:
    struct ListStagesAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>& stages, unsigned int index) { return stages[index]->unk18; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x1405f2600
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int index, const Container& container)
{
    uint32_t hash = Access::GetHash(container, index) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (index << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(container, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (index << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (index << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess> > StageScatterTable;

template bool StageScatterTable::BaseInsert(unsigned int, const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>&);
}   // namespace f4m_1405f2600

// @f4 0x1405f28d0
// BSTArray<`anonymous namespace'::SharedConditionCache *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405f28e0 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_1405f28e0

// @f4 0x1405f2900
// BSTArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405f2910 {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkQuestStatus_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2910

// @f4 0x1405f2930
// BSTArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405f2940 {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTESQuestEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2940

// @f4 0x1405f2a20
// BSTArray<TESQuest *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405f2a30 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1405f2a30

// @f4 0x1405f2b40
// BSTArray<BGSLocationReferenceIDArray,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405f2b50 {
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_Clear_5(int64_t *argument1,char argument2)

{
  int64_t *value1;
  uint64_t value2;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value1 = (int64_t *)(*argument1 + 8);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        if (*value1 != 0) {
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value1));
        value1 = value1 + 4;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1405f2b50

// @f4 0x1405f2bd0
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405f2be0 {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_UNLOADED_NPC_DATAArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2be0

// @f4 0x1405f2c00
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::Clear   bstarray.inl:1188
namespace f4m_1405f2c10 {
// BSTArray_Clear_6: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1405f2c10 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_1405f2c10 {
    void BSTArray_Clear_6(bool a_freeMemory);

    SmallArrayAllocator_1405f2c10 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_1405f2c10::BSTArray_Clear_6(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1405f2c10

// @f4 0x1405f2c40
// BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405f2c50 {
struct Elem {
    uint32_t flags;
    uint8_t pad4[0x4];
    void* ptr;
    uint32_t len;
};

class ElemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear(bool freeMem);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* p);
void BSTArrayBase_dtor(void* p);

void ElemArray::Clear(bool freeMem)
{
    Elem* e = (Elem*)data;
    if (e) {
        uint32_t count = size;
        if (count) {
            uint64_t n = count;
            do {
                void* p = (e->flags & 0x80000000) ? (void*)&e->ptr : e->ptr;
                if (p) {
                    BSTSmallArrayHeapAllocatorCore_Deallocate(e);
                    e->len = 0;
                }
                BSTArrayBase_dtor(&e->len);
                ++e;
                --n;
            } while (n != 0);
        }
        if (freeMem) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2c50

// @f4 0x1405f2e70
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>,TESQuest::AliasesAccess> >::Clear   bstsmallindexscattertable.h:226
namespace f4m_1405f2e80 {
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned char* pointer);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void BSTSmallIndexScatterTable_Clear(Object* object, bool flag)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        return;

    if (flag)
    {
        BSTSmallIndexScatterTableUtil_DeleteTable(pointer);
        object->unknown008 = BSTSmallIndexScatterTableUtil_uiInvalidTableA;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace f4m_1405f2e80

// @f4 0x1405f2ee0
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *,BSTArrayHeapAllocator>,TESQuest::ListObjectivesAccess> >::Clear   bstsmallindexscattertable.h:226
namespace f4m_1405f2ef0 {
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned char* pointer);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void BSTSmallIndexScatterTable_Clear_2(Object* object, bool flag)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        return;

    if (flag)
    {
        BSTSmallIndexScatterTableUtil_DeleteTable(pointer);
        object->unknown008 = BSTSmallIndexScatterTableUtil_uiInvalidTableA;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace f4m_1405f2ef0

// @f4 0x1405f2f50
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *,BSTArrayHeapAllocator>,TESQuest::ListStagesAccess> >::Clear   bstsmallindexscattertable.h:226
namespace f4m_1405f2f60 {
struct HashEntry;
extern HashEntry BSTSmallIndexScatterTableUtil_uiInvalidTableA;
void BSTSmallIndexScatterTableUtil_DeleteTable(HashEntry* entries);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(HashEntry* entries, uint32_t capacity);

struct HashTable
{
    void* allocator;
    HashEntry* entries;
    uint32_t capacity;
    uint32_t indexMask;
    uint32_t freeCount;
    uint32_t freeHint;

    void BSTSmallIndexScatterTable_Clear_3(bool releaseStorage);
};

void HashTable::BSTSmallIndexScatterTable_Clear_3(bool releaseStorage)
{
    if (entries != &BSTSmallIndexScatterTableUtil_uiInvalidTableA)
    {
        if (releaseStorage)
        {
            BSTSmallIndexScatterTableUtil_DeleteTable(entries);
            entries = &BSTSmallIndexScatterTableUtil_uiInvalidTableA;
            indexMask = 1;
            capacity = 2;
            freeCount = 0;
            freeHint = 1;
        }
        else
        {
            BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(entries, capacity);
            freeCount = capacity;
            freeHint = capacity - 1;
        }
    }
}
}   // namespace f4m_1405f2f60

// @f4 0x1405f2fc0
// `anonymous namespace'::CheckRefAgainstConditionsFunc::Clear   tesquest.cpp:2499
namespace f4m_1405f2fd0 {
struct Member8
{
	char data[0x70];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned char u98;
};
void ConditionCheckParams_Clear(void* apThis);

void CheckRefAgainstConditionsFunc_Clear(Object* apThis)
{
	ConditionCheckParams_Clear(&apThis->k8);
	apThis->u80 = 0;
	apThis->u78 = 0;
	apThis->u90 = 0;
	apThis->u88 = 0;
	apThis->u98 = 0;
}
}   // namespace f4m_1405f2fd0

// @f4 0x1405f3000
// `anonymous namespace'::FindRefConditionalStateData::Clear   tesquest.cpp:2558
namespace f4m_1405f3010 {
struct Object;

struct Member8_Object
{
	char data[0x70];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned char u98;
	char pad99[0x37];
	unsigned __int64 ud0;
};

unsigned __int64 ConditionCheckParams_Clear(void*);
unsigned __int64 FindRefConditionalStateData_Reset(Object*);

void FindRefConditionalStateData_Clear(Object* apThis)
{
	unsigned __int64 r0 = ConditionCheckParams_Clear(&apThis->k8);
	apThis->u80 = 0;
	apThis->u78 = 0;
	apThis->u90 = 0;
	apThis->u88 = 0;
	apThis->u98 = 0;
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FindRefConditionalStateData_Reset(apThis);
	unsigned __int64 v1 = r1;
	apThis->ud0 = 0;
}
}   // namespace f4m_1405f3010

// @f4 0x1405f3060
// TESQuest::ClearAliasAtIndex   tesquest.cpp:669
namespace f4m_1405f3070 {
// src: PC_PDB_2019 0x1405f3070

extern "C" uint64_t BGSRefAlias_Type;
extern "C" uint64_t BGSRefAlias_CollType;

template <uint32_t Bits = 21, uint32_t Gen = 5>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis(); // +0x08
    volatile long m_uiRefCount; // +0x08

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject m_refObj; // +0x20
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
};

class HandleManager;

template <class T, class Mgr = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& out);
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void vfn1();
    virtual void vfn2();
    virtual const uint64_t* GetAliasType() const; // +0x18

    void UpdateLinkedAliases() const;
};

class BGSRefAlias : public BGSBaseAlias {
};

struct SmallHandleArray {
    uint32_t capacity; // +0x00 (bit 31 = inline)
    uint32_t pad04;
    union {
        uint32_t inlineData[2]; // +0x08
        uint32_t* heapData;     // +0x08
    };
    BSTArrayBase base; // +0x10

    uint32_t* Data() {
        return (capacity & 0x80000000u) ? inlineData : heapData;
    }
};

class TESQuest {
public:
    uint8_t pad00[0x70];
    BGSBaseAlias** m_aliases;       // +0x70
    uint8_t pad78[0x40];
    SmallHandleArray* m_aliasRefs;  // +0xB8
    uint8_t padC0[0x1F0];
    uint32_t m_activeRefCount;      // +0x2B0

protected:
    void ClearAliasFromRef(const BGSRefAlias& alias, TESObjectREFR& ref);

private:
    void ClearAliasAtIndex(uint32_t index);
};

void TESQuest::ClearAliasAtIndex(uint32_t index) {
    BGSBaseAlias* alias = m_aliases[index];
    BGSRefAlias* refAlias = 0;
    if (alias) {
        if (*alias->GetAliasType() == BGSRefAlias_Type || *alias->GetAliasType() == BGSRefAlias_CollType) {
            refAlias = static_cast<BGSRefAlias*>(alias);
        }
    }

    SmallHandleArray* arr = &m_aliasRefs[index];
    uint32_t sz = arr->base.size;
    if (sz) {
        BSPointerHandle<TESObjectREFR> h;
        h.handle.handle = (sz > 0 ? arr->Data()[0] : 0);
        NiPointer<TESObjectREFR> tmp;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(h, tmp);
        TESObjectREFR* refObj = tmp.m_pObject;
        if (refObj) {
            ClearAliasFromRef(*refAlias, *refObj);
        }

        SmallHandleArray& a = m_aliasRefs[index];
        uint32_t n = a.base.size;
        if (n == 1) {
            if (a.Data()) {
                a.base.size = 0;
            }
        } else {
            uint32_t count = n - 1;
            a.base.MoveItems(a.Data(), 0, 1, count, 4);
            a.base.size--;
        }

        m_activeRefCount--;
        refAlias->UpdateLinkedAliases();

        if (refObj) {
            refObj->m_refObj.DecRefCount();
        }
    }
}
}   // namespace f4m_1405f3070

// @f4 0x1405f31f0
// BSTObjectArena<BGSRefAlias *,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_1405f3200 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1405f3200

// @f4 0x1405f3280
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_1405f3290 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1405f3290

// @f4 0x1405f3320
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1405f3330 {
struct Element_1405f3330
{
    uint32_t unk00;   
    uint32_t unk04;   
    void* unk08;      
    void* unk10;      
    void* unk18;      
};

struct Container_1405f3330
{
    Element_1405f3330* data;   
};

void BSTArray_ConstructDefaultItems(Container_1405f3330* container, uint32_t index, uint32_t count)
{
    Element_1405f3330* element = &container->data[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (element != 0)
        {
            element->unk00 = 0;
            element->unk08 = 0;
            element->unk10 = 0;
            element->unk18 = 0;
        }
        ++element;
    }
}
}   // namespace f4m_1405f3330

// @f4 0x1405f3360
// BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1405f3370 {
class TESObjectREFR;
template <unsigned int FreeListBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
    Handle handle;
};

extern void BSTArrayBase_ctor(BSTArrayBase* array) throw();

template <class T, unsigned int N> class BSTSmallArray {
    unsigned int capacityAndLocalFlag;
    union {
        T* heapStorage;
        unsigned char localStorage[sizeof(T) * N];
    };
    BSTArrayBase array;

public:
    BSTSmallArray() : capacityAndLocalFlag(0x80000000u) {
        BSTArrayBase_ctor(&array);
    }
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1405f3370
void BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1> Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++item)
        new (item) Item;
}
}   // namespace f4m_1405f3370

// @f4 0x1405f3410
// ConcreteFormFactory<TESQuest,80>::Create   tesform.h:210
namespace f4m_1405f3420 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

class TESForm;

// TESQuest: a form class (0x2F0 bytes).
class TESQuest {
public:
    // TESQuest::TESQuest  // src: modding community (Buffout 4 PDB)
    TESForm* TESQuest_ctor();
};

// ConcreteFormFactory<TESQuest, 80>: makes the forms of type 80.
class TESQuestFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESQuest.
TESForm* TESQuestFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x2F0, 0, false);  // sizeof(TESQuest)
    if (memory) {
        return static_cast<TESQuest*>(memory)->TESQuest_ctor();
    }
    return nullptr;
}
}   // namespace f4m_1405f3420

// @f4 0x1405f34b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405f34c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405f34c0

// @f4 0x1405f3500
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_1405f3510 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1405f3510

// @f4 0x1405f3540
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::Destroy   bspointerhandlemanager.h:383
namespace f4m_1405f3550 {
// Handle table entry: 16 bytes. The first word chains the free entries in bits 0-20, holds
// the generation of the handle that owns the entry in bits 21-25 and an in-use bit.
struct HandleEntry
{
    union
    {
        struct
        {
            uint32_t index : 21;
            uint32_t generation : 5;
            uint32_t allocated : 1;
            uint32_t reserved : 5;
        };
        uint32_t packed;
    };
    uint32_t unk04;     // 04
    void* object;       // 08
};

// Object a handle refers to: a virtual interface and a reference count word.
class HandleObject
{
public:
    virtual void Unused();
    virtual void DeleteThis();

    long refcount;  // 08
};

// The table the handles index into.
struct HandleTable
{
    volatile uint32_t lastFreed;        // 00
    volatile uint32_t freeListHead;     // 04
    BSSpinLock lock;            // 08
    HandleEntry entries[1];     // 10
};

extern HandleTable BSPointerHandleManager_iFreeListHead;

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);
extern "C" long _InterlockedDecrement(long* value);

void BSPointerHandleManagerInterface_Destroy(uint32_t* handle)
{
    if (*handle == 0)
        return;

    BSReadWriteLock_LockForWrite(&BSPointerHandleManager_iFreeListHead.lock);

    uint32_t id = *handle;
    uint32_t index = id & 0x1FFFFF;
    HandleEntry* entry = &BSPointerHandleManager_iFreeListHead.entries[index];

    if ((entry->packed & 0x04000000) != 0 && ((entry->packed ^ id) & 0x03E00000) == 0)
    {
        ((HandleObject*)entry->object)->refcount &= 0x3FF;

        HandleObject* object = (HandleObject*)entry->object;
        if (object != 0)
        {
            entry->object = 0;
            if ((_InterlockedDecrement(&object->refcount) & 0x3FF) == 0)
                object->DeleteThis();
        }

        uint32_t head = BSPointerHandleManager_iFreeListHead.freeListHead;
        entry->allocated = 0;
        if (head == 0xFFFFFFFF)
        {
            BSPointerHandleManager_iFreeListHead.lastFreed = index;
        }
        else
        {
            BSPointerHandleManager_iFreeListHead.entries[BSPointerHandleManager_iFreeListHead.freeListHead].index = index;
        }

        entry->index = index;
        BSPointerHandleManager_iFreeListHead.freeListHead = index;
    }

    *handle = 0;
    BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_iFreeListHead.lock);
}
}   // namespace f4m_1405f3550

// @f4 0x1405f3660
// BSTArray<`anonymous namespace'::SharedConditionCache *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1405f3670 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1405f3670

// @f4 0x1405f3670
// BSTArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1405f3680 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1405f3680

// @f4 0x1405f3680
// BSTArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1405f3690 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1405f3690

// @f4 0x1405f36d0
// BSTArray<TESQuest *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1405f36e0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_8()
{
}
}   // namespace f4m_1405f36e0

// @f4 0x1405f3720
// BSTArray<BGSLocationReferenceIDArray,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1405f3730 {
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class BGSLocation;
struct BGSLocationReferenceIDArray {
    BGSLocation* location;
    BSTArray<unsigned, BSTArrayHeapAllocator> referenceIDs;
};

template <>
// src: PC_PDB_2019 0x1405f3730
void BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    BGSLocationReferenceIDArray* next = static_cast<BGSLocationReferenceIDArray*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BGSLocationReferenceIDArray();
}
}   // namespace f4m_1405f3730

// @f4 0x1405f37b0
// BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1405f37c0 {
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArrayBase_dtor(void* arrayBase);

struct ArrayItem_1405f37c0
{
    uint32_t flags;          
    uint32_t unk04;          
    void* data;              
    uint32_t size;           
    uint32_t unk14;          
};

struct ArrayOwner_1405f37c0
{
    ArrayItem_1405f37c0* items;  
};

void BSTArray_DestructItems_13(ArrayOwner_1405f37c0* owner, uint32_t index, uint32_t count)
{
    ArrayItem_1405f37c0* item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        void* data;
        if (item->flags & 0x80000000)
            data = &item->data;
        else
            data = item->data;

        if (data != 0)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(item);
            item->size = 0;
        }
        BSTArrayBase_dtor(&item->size);
        ++item;
    }
}
}   // namespace f4m_1405f37c0

// @f4 0x1405f3830
// TESQuest::DoGetAliasedRef   tesquest.cpp:516
namespace f4m_1405f3840 {
struct SmallU32Arr {
    uint32_t capacity;
    uint32_t pad04;
    union {
        uint32_t* ptr;
        uint32_t inlineData[2];
    };
    uint32_t size;

    const uint32_t& GetFirst() const {
        return (capacity & 0x80000000u) ? inlineData[0] : ptr[0];
    }
};

class TESQuest;
extern "C" uint32_t* TESQuest_DoGetAliasedRef(const TESQuest* self, uint32_t* out, uint32_t aliasID);

class TESQuest {
    uint32_t GetAliasIndex(uint32_t aliasID) const;
public:
    uint8_t pad00[0xB8];
    SmallU32Arr* aliasHandles;

    friend struct HandleOut;
    friend uint32_t* TESQuest_DoGetAliasedRef(const TESQuest* self, uint32_t* out, uint32_t aliasID);
};

extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" uint32_t hPlayer;

extern "C" uint32_t* TESQuest_DoGetAliasedRef(const TESQuest* self, uint32_t* out, uint32_t aliasID) {
    *out = BSUntypedPointerHandle_hNull;
    if (aliasID == 0xFFFFFFFEu) {
        *out = hPlayer;
        return out;
    }
    uint32_t idx = self->GetAliasIndex(aliasID);
    if (idx != 0xFFFFFFFFu) {
        const SmallU32Arr& arr = self->aliasHandles[idx];
        const uint32_t& ref = (arr.size > 0) ? arr.GetFirst() : BSUntypedPointerHandle_hNull;
        *out = ref;
    }
    return out;
}
}   // namespace f4m_1405f3840

// @f4 0x1405f39b0
// QueuedPromoteQuestTask::Finish   tesquest.cpp:909
namespace f4m_1405f39c0 {
extern void* pIOManager;
void QueuedPromoteReferencesTask_Finish(void*);
void IOManager_AddPostProcessTask(void*, void*);

void QueuedPromoteQuestTask_Finish(void* apArg1)
{
    QueuedPromoteReferencesTask_Finish(apArg1);
    IOManager_AddPostProcessTask(pIOManager, apArg1);
}
}   // namespace f4m_1405f39c0

// @f4 0x1405f3ba0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:301
namespace f4m_1405f3bb0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_7(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405f3bb0

// @f4 0x1405f3dc0
// QueuedPromoteQuestTask::GetDescription   tesquest.cpp:824
namespace f4m_1405f3dd0 {
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" char DAT_142cbba48;

struct Cls_1405f3dd0 {
    uint8_t unk00[0x78];
    void* ptr78;
};

extern "C" bool QueuedPromoteQuestTask_GetDescription(Cls_1405f3dd0* self, char* buffer, uint32_t size, uint32_t id)
{
    void* obj = self->ptr78;
    void** vtable = *reinterpret_cast<void***>(obj);
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x14);
    typedef const char* (__fastcall *GetNameFn)(void*);
    const char* name = reinterpret_cast<GetNameFn>(vtable[0x1d0 / 8])(obj);
    BSsprintf(buffer, size, &DAT_142cbba48, name, value);
    return true;
}
}   // namespace f4m_1405f3dd0

// @f4 0x1405f3e90
// TESQuest::GetFormEditorID   tesquest.h:728
namespace f4m_1405f3ea0 {
extern "C" {
    extern uint64_t DAT_142c4bb83;
}

struct TargetStruct {
    uint8_t unk00[0x2b8];
    uint64_t unk2b8;
};

uint64_t TESQuest_GetFormEditorID(TargetStruct* self) {
    uint64_t rdx = self->unk2b8;
    uint64_t rax = (uint64_t)&DAT_142c4bb83;

    if (rdx >= 1) {
        rax = rdx;
    }

    return rax;
}
}   // namespace f4m_1405f3ea0

// @f4 0x1405f3eb0
// TESQuest::GetFormEditorIDLength   tesquest.h:726
namespace f4m_1405f3ec0 {
struct Object
{
    uint8_t unknown000[0x2b8];
    const char* text;
    uint16_t wideChar;
};

uint64_t TESQuest_GetFormEditorIDLength(Object* object)
{
    uint16_t character = object->wideChar;
    if (character == 0xffff)
        return strlen(object->text);
    return character;
}
}   // namespace f4m_1405f3ec0

// @f4 0x1405f3ee0
// ConcreteFormFactory<TESQuest,80>::GetFormID   tesform.h:219
namespace f4m_1405f3ef0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESQuest;

const ENUM_FORM_ID kQUST = static_cast<ENUM_FORM_ID>(0x50);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESQuest, kQUST>*)
{
    return kQUST;
}
}   // namespace f4m_1405f3ef0

// @f4 0x1405f3ef0
// ConcreteFormFactory<TESQuest,80>::GetFormName   tesform.h:215
namespace f4m_1405f3f00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405f3f00

// @f4 0x1405f3ff0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:236
namespace f4m_1405f4000 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_3(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405f4000

// @f4 0x1405f4080
// ConcreteObjectFormFactory<TESQuest,80,46,5>::GetObjectCategory   tesform.h:235
namespace f4m_1405f4090 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESQuest;

const OBJECT_CATEGORY_TYPE kTESQuestObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESQuest, static_cast<ENUM_FORM_ID>(0x50),
    static_cast<OBJECT_TYPE>(46), kTESQuestObjectCategory> TESQuestObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESQuestObjectFactory*)
{
    return kTESQuestObjectCategory;
}
}   // namespace f4m_1405f4090

// @f4 0x1405f4090
// ConcreteObjectFormFactory<TESQuest,80,46,5>::GetObjectName   tesform.h:233
namespace f4m_1405f40a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405f40a0

// @f4 0x1405f40a0
// ConcreteObjectFormFactory<TESQuest,80,46,5>::GetObjectType   tesform.h:234
namespace f4m_1405f40b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESQuest;

const OBJECT_TYPE kTESQuestObjectType = static_cast<OBJECT_TYPE>(46);
typedef ConcreteObjectFormFactory<
    TESQuest, static_cast<ENUM_FORM_ID>(0x50),
    kTESQuestObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESQuestObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESQuestObjectFactory*)
{
    return kTESQuestObjectType;
}
}   // namespace f4m_1405f40b0

// @f4 0x1405f40f0
// PlayerCharacter::GetQuestLog   playercharacter.h:755
namespace f4m_1405f4100 {
struct Obj { char m_pad[1]; };
Obj* PlayerCharacter_GetQuestLog(Obj* self) { return (Obj*)((char*)self + 0x7c8); }
}   // namespace f4m_1405f4100

// @f4 0x1405f4100
// TESQuest::GetRefAliasAt   tesquest.cpp:542
namespace f4m_1405f4110 {
struct BSFixedString
{
    const char* data;

    bool operator==(const BSFixedString& other) const
    {
        return data == other.data;
    }
};

extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void Save();
    virtual void Load();
    virtual const BSFixedString& GetTypeString() const;
};

class BGSRefAlias : public BGSBaseAlias
{
};

class TESQuest
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BGSBaseAlias** pAliasesA;

    BGSRefAlias* GetRefAliasAt(unsigned int auiAliasIndex) const;
};

// src: PC_PDB_2019 0x1405f4110
BGSRefAlias* TESQuest::GetRefAliasAt(unsigned int auiAliasIndex) const
{
    BGSRefAlias* result = 0;
    BGSBaseAlias* alias = pAliasesA[auiAliasIndex];
    if (alias) {
        if (alias->GetTypeString() == BGSRefAlias_Type || alias->GetTypeString() == BGSRefAlias_CollType) {
            result = static_cast<BGSRefAlias*>(alias);
        }
    }
    return result;
}
}   // namespace f4m_1405f4110

// @f4 0x1405f42b0
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>,TESQuest::AliasesAccess> >::InitFrom   bstsmallindexscattertable.h:271
namespace f4m_1405f42c0 {
// src: PC_PDB_2019 0x1405f42c0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// src: RTTI
class TESQuest {
public:
    struct AliasesAccess; // src: PC_PDB_2019 0x1405f42c0
};

// src: RTTI and reasoned field names
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();

    const char* aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
};

// src: PC_PDB_2019 0x1405f42c0
struct BSTSmallIndexScatterTableUtil {
    static uint32_t ResizeTable(uint32_t*& table, uint32_t capacity, uint32_t requested);
    static void InitializeToUnoccupied(uint32_t* table, uint32_t capacity);
};

extern uint32_t BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits {
    typedef Container ContainerType;
};

// src: PC_PDB_2019 0x1405f42c0 and reasoned field names
template <class Traits>
class BSTSmallIndexScatterTable {
public:
    void InitFrom(const typename Traits::ContainerType& arContainer, unsigned short ausContainerSize);

private:
    const typename Traits::ContainerType* container;
    uint32_t* entries;
    uint32_t capacity;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeIndex;
};

typedef BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> AliasArray;
typedef BSTSmallIndexScatterTableTraits<AliasArray, TESQuest::AliasesAccess> AliasTableTraits;

// src: PC_PDB_2019 0x1405f42c0
template <>
void BSTSmallIndexScatterTable<AliasTableTraits>::InitFrom(const AliasArray& arContainer, unsigned short ausContainerSize)
{
    if (ausContainerSize) {
        capacity = BSTSmallIndexScatterTableUtil::ResizeTable(entries, capacity, ausContainerSize);
        freeCount = capacity;
        mask = capacity - 1;
        freeIndex = mask;
        for (uint32_t i = 0; i < ausContainerSize; ++i) {
            const BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>& aliases = arContainer;
            const uint32_t bucketMask = mask;
            uint32_t hash = aliases[i]->aliasID & bucketMask;
            uint32_t* slot = &entries[hash];
            if (entries[hash] == 0xFFFFFFFF) {
                *slot = (i << 16) | 0xFFFF;
                --freeCount;
            } else if (freeCount) {
                do {
                    freeIndex = (freeIndex - 1) & bucketMask;
                } while (entries[freeIndex] != 0xFFFFFFFF);
                uint32_t freeIdx = freeIndex;
                uint32_t other = *slot;
                uint32_t otherHash = aliases[other >> 16]->aliasID & bucketMask;
                if (otherHash == hash) {
                    entries[freeIdx] = (i << 16) | (other & 0xFFFF);
                    entries[hash] = (entries[hash] & 0xFFFF0000) | freeIdx;
                } else {
                    uint32_t prev = otherHash;
                    uint32_t next = entries[prev] & 0xFFFF;
                    while (next != hash) {
                        prev = next;
                        next = entries[next] & 0xFFFF;
                    }
                    entries[freeIdx] = other;
                    entries[prev] = (entries[prev] & 0xFFFF0000) | freeIdx;
                    entries[hash] = (i << 16) | 0xFFFF;
                }
                --freeCount;
            }
        }
    } else if (entries != BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(entries, capacity);
    }
}
}   // namespace f4m_1405f42c0

// @f4 0x1405f4470
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *,BSTArrayHeapAllocator>,TESQuest::ListObjectivesAccess> >::InitFrom   bstsmallindexscattertable.h:271
namespace f4m_1405f4480 {
struct Objective {
    uint8_t pad0[0x1c];
    uint16_t hashKey;
};

struct ObjectiveArray {
    Objective** data;
};

extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];
extern "C" {
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(uint32_t*, uint32_t);
uint32_t BSTSmallIndexScatterTableUtil_ResizeTable(uint32_t**, uint32_t, uint32_t);
}

struct ScatterTable {
    uint8_t pad0[0x8];
    uint32_t* pTable;
    uint32_t uiSize;
    uint32_t uiMask;
    uint32_t uiFree;
    uint32_t uiLastFree;

    void BSTSmallIndexScatterTable_InitFrom_2(const ObjectiveArray& arContainer, uint16_t ausContainerSize);
};

void ScatterTable::BSTSmallIndexScatterTable_InitFrom_2(const ObjectiveArray& arContainer, uint16_t ausContainerSize) {
    if (ausContainerSize != 0) {
        uint32_t newSize = BSTSmallIndexScatterTableUtil_ResizeTable(&pTable, uiSize, ausContainerSize);
        uiSize = newSize;
        uiFree = newSize;
        uiMask = newSize - 1;
        uiLastFree = newSize - 1;

        for (uint32_t i = 0; i < ausContainerSize; ++i) {
            uint32_t bucket = arContainer.data[i]->hashKey & uiMask;
            if (pTable[bucket] == 0xffffffff) {
                pTable[bucket] = (i << 16) | 0xffff;
                --uiFree;
            } else if (uiFree != 0) {
                do {
                    uiLastFree = (uiLastFree - 1) & uiMask;
                } while (pTable[uiLastFree] != 0xffffffff);

                uint32_t freeIdx = uiLastFree;
                uint32_t existing = pTable[bucket];
                uint32_t existingBucket = arContainer.data[existing >> 16]->hashKey & uiMask;
                if (existingBucket == bucket) {
                    pTable[freeIdx] = (existing & 0xffff) | (i << 16);
                    pTable[bucket] = (pTable[bucket] & 0xffff0000) | freeIdx;
                } else {
                    uint32_t cur = existingBucket;
                    uint32_t next = pTable[cur] & 0xffff;
                    while (next != bucket) {
                        cur = next;
                        next = pTable[cur] & 0xffff;
                    }
                    pTable[freeIdx] = existing;
                    pTable[cur] = (pTable[cur] & 0xffff0000) | freeIdx;
                    pTable[bucket] = (i << 16) | 0xffff;
                }
                --uiFree;
            }
        }
    } else if (pTable != (uint32_t*)BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pTable, uiSize);
    }
}
}   // namespace f4m_1405f4480

// @f4 0x1405f4630
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *,BSTArrayHeapAllocator>,TESQuest::ListStagesAccess> >::InitFrom   bstsmallindexscattertable.h:271
namespace f4m_1405f4640 {
// src: PC_PDB_2019 0x1405f4640
// void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*,BSTArrayHeapAllocator>,
//     TESQuest::ListStagesAccess> >::InitFrom(const BSTArray<TESQuestStage*,BSTArrayHeapAllocator>& arContainer,
//     unsigned short ausContainerSize) (Shared/TESForms/Character/TESQuest.cpp): rebuilds the quest's stage lookup
// table for the first ausContainerSize stages, or clears it when there are none.

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return ((T*)this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (TESQuestStage, reduced)
class TESQuestStage
{
public:
    char unk00[0x18];
    unsigned short usIndex;   // 18 (reasoned name: the stage number)
};

class TESQuest
{
public:
    // src: PC_PDB_2019 (TESQuest::ListStagesAccess): reads a stage's key out of the quest's stage list.
    struct ListStagesAccess
    {
        static unsigned int GetKey(const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>& arContainer, unsigned int auiIndex)
        {
            return arContainer[auiIndex]->usIndex;
        }
    };
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTableUtil)
struct BSTSmallIndexScatterTableUtil
{
    static void InitializeToUnoccupied(unsigned int* apTable, unsigned int auiSize);
    static unsigned int ResizeTable(unsigned int*& arpTable, unsigned int auiOldSize, unsigned int auiNewSize);
};

// The shared table every empty BSTSmallIndexScatterTable points at.
extern unsigned int BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

// src: PC_PDB_2019 (BSTSmallIndexScatterTableTraits<Container, Access>)
template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<Traits>): buckets hold the item index in the high 16 bits and the
// next bucket of the chain in the low 16 bits; 0xffffffff marks an unoccupied bucket.
template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType ContainerType;
    typedef typename Traits::AccessType AccessType;

    enum
    {
        UNOCCUPIED = 0xffffffff,
        INDEX_END = 0xffff
    };

    // InitFrom (named by its address here)
    void BSTSmallIndexScatterTable_InitFrom(const ContainerType& arContainer, unsigned short ausContainerSize);

private:
    bool BaseInsert(unsigned int auiIndex, const ContainerType& arContainer)
    {
        unsigned int uiMask = this->uiMask;
        unsigned int uiBucket = AccessType::GetKey(arContainer, auiIndex) & uiMask;
        unsigned int* pEntry = &pTable[uiBucket];
        if (*pEntry == UNOCCUPIED) {
            *pEntry = (auiIndex << 16) | INDEX_END;
            --uiFree;
            return true;
        }
        if (uiFree == 0)
            return false;

        do {
            uiLastFree = (uiLastFree - 1) & uiMask;
        } while (pTable[uiLastFree] != UNOCCUPIED);
        unsigned int uiFreeBucket = uiLastFree;

        unsigned int uiOccupant = *pEntry;
        unsigned int uiOccupantBucket = AccessType::GetKey(arContainer, uiOccupant >> 16) & uiMask;
        if (uiOccupantBucket == uiBucket) {
            pTable[uiFreeBucket] = (auiIndex << 16) | (uiOccupant & INDEX_END);
            pTable[uiBucket] = (pTable[uiBucket] & 0xffff0000) | uiFreeBucket;
        } else {
            unsigned int uiPrev = uiOccupantBucket;
            unsigned int uiNext;
            while ((uiNext = pTable[uiPrev] & INDEX_END) != uiBucket)
                uiPrev = uiNext;
            pTable[uiFreeBucket] = uiOccupant;
            pTable[uiPrev] = (pTable[uiPrev] & 0xffff0000) | uiFreeBucket;
            pTable[uiBucket] = (auiIndex << 16) | INDEX_END;
        }
        --uiFree;
        return true;
    }

    void* pTraits;              // 00
    unsigned int* pTable;       // 08
    unsigned int uiSize;        // 10
    unsigned int uiMask;        // 14
    unsigned int uiFree;        // 18
    unsigned int uiLastFree;    // 1c
};

template <class Traits>
void BSTSmallIndexScatterTable<Traits>::BSTSmallIndexScatterTable_InitFrom(const ContainerType& arContainer, unsigned short ausContainerSize)
{
    if (ausContainerSize) {
        uiSize = BSTSmallIndexScatterTableUtil::ResizeTable(pTable, uiSize, ausContainerSize);
        uiFree = uiSize;
        uiMask = uiSize - 1;
        uiLastFree = uiSize - 1;
        for (unsigned int i = 0; i < ausContainerSize; ++i)
            BaseInsert(i, arContainer);
    } else if (pTable != BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(pTable, uiSize);
    }
}

template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*, BSTArrayHeapAllocator>,
                                                                       TESQuest::ListStagesAccess> >::BSTSmallIndexScatterTable_InitFrom(
    const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>& arContainer, unsigned short ausContainerSize);
}   // namespace f4m_1405f4640

// @f4 0x1405f4940
// BGSLocAlias::IsLocAlias   bgslocalias.h:52
namespace f4m_1405f4950 {
extern "C" void* BGSLocAlias_Type;

struct VTable_1402ac990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*getType)(void*);
};

struct Object_1402ac990 {
    VTable_1402ac990* vtable;
};

extern "C" void* BGSLocAlias_IsLocAlias(Object_1402ac990* obj)
{
    void* result = nullptr;
    if (obj != nullptr) {
        void* type = obj->vtable->getType(obj);
        if (*reinterpret_cast<void**>(type) == BGSLocAlias_Type) {
            result = obj;
        }
    }
    return result;
}
}   // namespace f4m_1405f4950

// @f4 0x1405f4980
// BGSRefCollectionAlias::IsRefCollectionAlias   bgsrefcollectionalias.h:45
namespace f4m_1405f4990 {
extern "C" void* BGSRefAlias_CollType;

struct VTable_1402ac990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*getType)(void*);
};

struct Object_1402ac990 {
    VTable_1402ac990* vtable;
};

extern "C" void* BGSRefCollectionAlias_IsRefCollectionAlias(Object_1402ac990* obj)
{
    void* result = nullptr;
    if (obj != nullptr) {
        void* type = obj->vtable->getType(obj);
        if (*reinterpret_cast<void**>(type) == BGSRefAlias_CollType) {
            result = obj;
        }
    }
    return result;
}
}   // namespace f4m_1405f4990

// @f4 0x1405f4b50
// BSTArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405f4b60 {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkQuestStatus_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkQuestStatus_Event*));
}
}   // namespace f4m_1405f4b60

// @f4 0x1405f4b80
// BSTArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405f4b90 {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTESQuestEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkTESQuestEvent_Event*));
}
}   // namespace f4m_1405f4b90

// @f4 0x1405f4ca0
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405f4cb0 {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_UNLOADED_NPC_DATAArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
}
}   // namespace f4m_1405f4cb0

// @f4 0x1405f4cd0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::MoveItems   bstarray.inl:1478
namespace f4m_1405f4ce0 {
extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_1405f4ce0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void BSTArray_MoveItems_2(Array_1405f4ce0* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->base, items, destIndex, srcIndex, count, 4);
}
}   // namespace f4m_1405f4ce0

// @f4 0x1405f4d10
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1405f4d20 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_1405f4d20

// @f4 0x1405f4d90
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1405f4da0 {
// BSTObjectArenaScrapAlloc::Allocate  // src: PDB 1.10.155
void* BSTObjectArenaScrapAlloc_Allocate(void* arena, unsigned int size);

// BSTScrapSet<TESQuest const *>::Entry  // src: PDB 1.10.155
struct QuestScrapEntry
{
    const void* Elem;
};

// BSTBTreePolicy<...>::Node  // src: PDB 1.10.155
struct QuestBTreeNode
{
    QuestScrapEntry Entries[6];
    QuestBTreeNode* pNodes[7];
    unsigned int uiUsedEntries;
};

// BSTBTreePolicy<...>  // src: PDB 1.10.155
struct QuestBTreePolicy
{
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    QuestBTreeNode* pRoot;
    QuestBTreeNode* pAvailNodes;
};

// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode  // src: PDB 1.10.155
QuestBTreeNode* BSTBTreePolicy_NewNode(QuestBTreePolicy* apPolicy)
{
    QuestBTreeNode* result = apPolicy->pAvailNodes;
    if (result != nullptr)
    {
        apPolicy->pAvailNodes = result->pNodes[0];
    }
    else
    {
        result = (QuestBTreeNode*)BSTObjectArenaScrapAlloc_Allocate(apPolicy, 0x80);
        apPolicy->uiAllocatedSize += 6;
    }
    result->pNodes[0] = nullptr;
    result->uiUsedEntries = 0;
    return result;
}
}   // namespace f4m_1405f4da0

// @f4 0x1405f4df0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:148
namespace f4m_1405f4e00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1405f4e00

// @f4 0x1405f4e00
// BSTEventSource<QuestStatus::Event>::Notify   bstevent.h:207
namespace f4m_1405f4e10 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405f4e10Functor {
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
        Unknown1405f4e10Functor functor;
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

class UnknownEvent1405f4e10;
class Unknown1405f4e10;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1405f4e10 {
public:
    virtual ~UnknownSink1405f4e10();
    virtual int ProcessEvent(const UnknownEvent1405f4e10* event, Unknown1405f4e10* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1405f4e10 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1405f4e10*> sinks;
    BSTArray<UnknownSink1405f4e10*> pendingRegisters;
    BSTArray<UnknownSink1405f4e10*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1405f4e10* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1405f4e10::BSTEventSource_Notify(const UnknownEvent1405f4e10* event)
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
}   // namespace f4m_1405f4e10

// @f4 0x1405f5100
// BSTEventSource<TESQuestEvent::Event>::Notify   bstevent.h:207
namespace f4m_1405f5110 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405f5110Functor {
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
        Unknown1405f5110Functor functor;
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

class UnknownEvent1405f5110;
class Unknown1405f5110;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1405f5110 {
public:
    virtual ~UnknownSink1405f5110();
    virtual int ProcessEvent(const UnknownEvent1405f5110* event, Unknown1405f5110* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1405f5110 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1405f5110*> sinks;
    BSTArray<UnknownSink1405f5110*> pendingRegisters;
    BSTArray<UnknownSink1405f5110*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent1405f5110* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1405f5110::BSTEventSource_Notify_2(const UnknownEvent1405f5110* event)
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
}   // namespace f4m_1405f5110

// @f4 0x1405f5400
// TESQuest::OnLocAliasRemoved   tesquest.cpp:690
namespace f4m_1405f5410 {
class BGSLocation
{
public:
    uint64_t unk00; 
    uint64_t unk08; 
    uint32_t unk10; 
    uint32_t formID; 
};

class BGSLocAlias
{
public:
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t unk0c; 
    uint32_t unk10; 
    uint32_t unk14; 
    uint32_t unk18; 
    uint32_t flags; 
};

struct Entry_1405f5410
{
    uint32_t key; 
    uint32_t value; 
    Entry_1405f5410* next; 
};

struct ScatterTable_1405f5410;

extern Entry_1405f5410* DAT_143715a48;

class TESQuest
{
private:
    // src: PC_PDB_2019 0x1405f5410
    void OnLocAliasRemoved(BGSLocation* apLoc, BGSLocAlias const& arAlias);
};

extern uint32_t DAT_143715a2c;
extern uint32_t DAT_143715a30;
extern Entry_1405f5410* DAT_143715a38;
extern ScatterTable_1405f5410 DAT_143715a28;

void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt(ScatterTable_1405f5410* table, Entry_1405f5410* entries,
                   uint32_t hash, uint32_t* key, uint32_t* value, uint32_t* crc);
void BSTScatterTableBase_Rehash_2(ScatterTable_1405f5410* table);
void BGSBaseAlias_UpdateLinkedAliases(BGSLocAlias* alias);


void TESQuest::OnLocAliasRemoved(BGSLocation* location,
                                 BGSLocAlias const& alias)
{
    if ((alias.flags & 1) != 0 && location != 0)
    {
        uint32_t formID = location->formID;
        uint32_t crcFirst;
        uint32_t count = 0;
        uint32_t adjusted;
        uint32_t key[1];
        uint32_t crcSecond[1];

        BSCRC32_GenerateCRC(crcFirst, formID, 0);

        Entry_1405f5410* entries = DAT_143715a48;
        if (entries != 0)
        {
            Entry_1405f5410* entry = entries + ((DAT_143715a2c - 1) & crcFirst);
            if (entry != 0 && entry->next != 0)
            {
                Entry_1405f5410* sentinel = DAT_143715a38;
                while (entry->key != formID)
                {
                    entry = entry->next;
                    if (entry == 0)
                        break;
                    if (entry != sentinel)
                        continue;
                    entry = 0;
                    break;
                }
                Entry_1405f5410* matched = entry;
                if (matched != 0)
                    count = (&matched->value)[0];
            }
        }
        --count;
        adjusted = count;

        if (count == 0)
        {
            formID = location->formID;
            BSCRC32_GenerateCRC(crcFirst, formID, 0);
            Entry_1405f5410* entries = DAT_143715a48;
            if (entries != 0)
            {
                Entry_1405f5410* entry = entries + ((DAT_143715a2c - 1) & crcFirst);
                if (entry->next != 0)
                {
                    Entry_1405f5410* sentinel = DAT_143715a38;
                    Entry_1405f5410* previous = 0;
                    while (entry->key != formID)
                    {
                        previous = entry;
                        entry = entry->next;
                        if (entry != sentinel)
                            continue;
                        goto done;
                    }
                    Entry_1405f5410* next = entry->next;
                    if (next == sentinel)
                    {
                        if (previous != 0)
                            (&previous->next)[0] = sentinel;
                        (&entry->next)[0] = 0;
                        ++DAT_143715a30;
                    }
                    else
                    {
                        (&entry->next)[0] = 0;
                        memcpy_s(entry, sizeof(Entry_1405f5410), next,
                                 sizeof(Entry_1405f5410));
                        (&next->next)[0] = 0;
                        ++DAT_143715a30;
                    }
                }
                done: ;
            }
        }
        else
        {
            key[0] = location->formID;
            BSCRC32_GenerateCRC(crcSecond[0], key[0], 0);
            uint32_t hash = crcSecond[0];
            for (;;)
            {
                if (BSTScatterTableKernel_SetAt(&DAT_143715a28, DAT_143715a48, hash, key, &adjusted, &crcFirst))
                    break;
                BSTScatterTableBase_Rehash_2(&DAT_143715a28);
            }
        }
    }
    BGSBaseAlias_UpdateLinkedAliases(const_cast<BGSLocAlias*>(&alias));
}
}   // namespace f4m_1405f5410

// @f4 0x1405f5620
// QueuedPromoteQuestTask::PostProcess   tesquest.cpp:917
namespace f4m_1405f5630 {
class TESQuest;

void TESQuest_FinishedLoadingQuestReferences(TESQuest* quest);  // promotes the quest's queued data

// src: RTTI .?AVQueuedPromoteQuestTask@@; slot 6 of its vtable runs the task. Its real name is not known yet.
class QueuedPromoteQuestTask {
public:
    virtual void QueuedPromoteQuestTask_PostProcess();  // vtable slot 6

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t state;  // 34
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    TESQuest* quest;  // 78
};

// Promotes the quest unless the task is in state 6.
void QueuedPromoteQuestTask::QueuedPromoteQuestTask_PostProcess()
{
    if (state != 6) {
        TESQuest_FinishedLoadingQuestReferences(quest);
    }
}
}   // namespace f4m_1405f5630

// @f4 0x1405f5650
// TESQuest::QAddIdleToHello   tesquest.h:326
namespace f4m_1405f5660 {
// An object with packed flags at +0xf4.  src: reasoned name
struct Flags {
    char unknown000[0xf4];
    uint16_t bits;

    uint32_t TESQuest_QAddIdleToHello() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::TESQuest_QAddIdleToHello() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_1405f5660

// @f4 0x1405f5670
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1405f5680 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1405f5680 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize(Owner_1405f5680* p) { return p->value; }
}   // namespace f4m_1405f5680

// @f4 0x1405f5680
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::QAllocSize   bstarray.inl:367
namespace f4m_1405f5690 {
unsigned int BSTArray_QAllocSize_2(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1405f5690

// @f4 0x1405f56a0
// BGSBaseAlias::QAllowCleared   bgsbasealias.h:98
namespace f4m_1405f56b0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt1EBy1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[15]) & 0x1;
}
}   // namespace f4m_1405f56b0

// @f4 0x1405f5730
// BGSRefAlias::QClosestToAlias   bgsrefalias.h:224
namespace f4m_1405f5740 {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x28 for type 0, else -1.
struct FUN_1405f5740_Value
{
    int32_t BGSRefAlias_QClosestToAlias() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[6];
    int32_t  value; // 0x28
};

int32_t FUN_1405f5740_Value::BGSRefAlias_QClosestToAlias() const
{
    return type == 0 ? value : -1;
}
}   // namespace f4m_1405f5740

// @f4 0x1405f5740
// BGSRefAlias::QConditionalFillData   bgsrefalias.h:465
namespace f4m_1405f5750 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals0_1405f5750(uint16_t* fields) {
    if (fields[16] == 0x0) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1405f5750

// @f4 0x1405f5760
// TESQuest::QConditions   tesquest.h:364
namespace f4m_1405f5770 {
struct Obj { char m_pad[1]; };
Obj* TESQuest_QConditions(Obj* self) { return (Obj*)((char*)self + 0x190); }
}   // namespace f4m_1405f5770

// @f4 0x1405f5770
// BSTHashMapBase<BSTHashMapTraits<TESQuest const *,TESFile *,BSTDefaultScatterTable<TESQuest const *,TESFile *> > >::QContainsKey   bsthashmap.h:216
namespace f4m_1405f5780 {
struct KeyObject;

struct Entry
{
    const KeyObject* key;
    void* value;
    Entry* next;
};

struct ScatterTable
{
    const void* dispatch;
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTHashMapBase_QContainsKey(const KeyObject* const& key) const;
};

bool ScatterTable::BSTHashMapBase_QContainsKey(const KeyObject* const& key) const
{
    Entry* result = 0;
    if (entries)
    {
        const KeyObject* wanted = key;
        const uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(wanted) >> 3);
        const size_t bucket = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
        Entry* entry = entries + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == wanted)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != chainEnd);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_1405f5780

// @f4 0x1405f57d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:360
namespace f4m_1405f57e0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1405f57e0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_1405f57e0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1405f57e0

// @f4 0x1405f58b0
// BGSRefAlias::QCreateAtAlias   bgsrefalias.h:194
namespace f4m_1405f58c0 {
struct TargetStruct_1405f58c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint16_t unk22;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

extern "C" int32_t BGSRefAlias_QCreateAtAlias(TargetStruct_1405f58c0* self)
{
    if (self->unk20 == 4)
    {
        int32_t val = (int32_t)self->unk30;
        return val & 0x7FFFFFFF;
    }

    return -1;
}
}   // namespace f4m_1405f58c0

// @f4 0x1405f58d0
// BGSRefAlias::QCreateLevelMod   bgsrefalias.h:203
namespace f4m_1405f58e0 {
struct Obj {
    char m_pad_0x0[0x20];
    unsigned short m_type;
    char m_pad_0x22[0x16];
    int m_value;
};

int BGSRefAlias_QCreateLevelMod(Obj* self) { return self->m_type == 4 ? self->m_value : 0; }
}   // namespace f4m_1405f58e0

// @f4 0x1405f58f0
// TESTopic::QDialogueType   testopic.h:225
namespace f4m_1405f5900 {
struct FUN_1405f5900_Info
{
    uint32_t value;
    uint8_t  unk04[0x24];
};

extern const FUN_1405f5900_Info DAT_143716438[]; // per-type information (40 bytes each)

// Reasoned: the value from the information of this object's type (0x32).
struct FUN_1405f5900_Object
{
    uint32_t TESTopic_QDialogueType() const;

    uint8_t  unk00[0x32];
    uint16_t type; // 0x32
};

uint32_t FUN_1405f5900_Object::TESTopic_QDialogueType() const
{
    return DAT_143716438[type].value;
}
}   // namespace f4m_1405f5900

// @f4 0x1405f5950
// BGSBaseAlias::QForceToAlias   bgsbasealias.h:107
namespace f4m_1405f5960 {
// src: RTTI (class key)
class BGSBaseAlias;


// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_2(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the force-to-alias hash table.  src: reasoned (key, value, next: 24 bytes)
struct ForceToAliasEntry {
    const BGSBaseAlias* key;
    uint32_t value;
    ForceToAliasEntry* next;
};

// A hash table from base alias to force to alias.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ForceToAliasMap {
    ForceToAliasEntry* Find(const BGSBaseAlias* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_2(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ForceToAliasEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ForceToAliasEntry* sentinel;
    uint64_t pad20;
    ForceToAliasEntry* entries;
};

// The force to alias of each base alias.  src: reasoned (read by QForceToAlias)
extern ForceToAliasMap BGSBaseAlias_AllForceIntoMap;

// src: RTTI
class BGSBaseAlias {
public:
    uint32_t QForceToAlias() const;
};

// The force to alias of this base alias, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t BGSBaseAlias::QForceToAlias() const
{
    uint32_t result = 0xFFFFFFFF;
    ForceToAliasEntry* entry = BGSBaseAlias_AllForceIntoMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1405f5960

// @f4 0x1405f5d80
// `anonymous namespace'::CheckRefAgainstConditionsFunc::ReGetTimedOutRef   tesquest.cpp:2513
namespace f4m_1405f5d90 {
struct HandleObject {
    virtual ~HandleObject();
    virtual void DeleteThis();
    long references;

    void Release()
    {
        const uint32_t remaining = _InterlockedExchangeAdd(&references, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

struct Form;
struct ObjectReference;
struct FormMethods {
    void* baseMethods[51];
    ObjectReference* (*AsReference)(Form*);
};
struct Form {
    const FormMethods* methods;
};
struct ObjectReference : Form {
    unsigned char formState[0x18];
    HandleObject handle;
};
struct ReferencePointer {
    ObjectReference* reference;

    void Reset(ObjectReference* resolved)
    {
        ObjectReference* previous = reference;
        if (previous != resolved) {
            if (resolved)
                _InterlockedIncrement(&resolved->handle.references);
            reference = resolved;
            if (previous)
                previous->handle.Release();
        }
    }
};
struct ReferenceResolver {
    unsigned char resolverState[0x88];
    ObjectReference* cached;
    uint32_t formId;

    void CheckRefAgainstConditionsFunc_ReGetTimedOutRef(ReferencePointer& result);
};

Form* TESForm_GetFormByNumericID(uint32_t formId);

void ReferenceResolver::CheckRefAgainstConditionsFunc_ReGetTimedOutRef(ReferencePointer& result)
{
    Form* form = TESForm_GetFormByNumericID(formId);
    ObjectReference* resolved = form ? form->methods->AsReference(form) : 0;
    result.Reset(resolved);
    cached = result.reference;
}
}   // namespace f4m_1405f5d90

// @f4 0x1405f5e70
// BSTEventSource<QuestStatus::Event>::RegisterSink   bstevent.h:131
namespace f4m_1405f5e80 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_1405f5e80

// @f4 0x1405f6020
// BSTEventSource<TESQuestEvent::Event>::RegisterSink   bstevent.h:131
namespace f4m_1405f6030 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_1405f6030

// @f4 0x1405f63f0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:916
namespace f4m_1405f6400 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): scatter table cells — 24 bytes, the chain
// link at +0x10, the entry stored tagged in the first word.
struct ScatterCell {
    unsigned long long entry;    // 0x00
    char pad0008[0x08];
    ScatterCell* next;           // 0x10
};

// Private stand-in (Q5 debt): scatter table header.
struct ScatterMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    ScatterCell* buckets;       // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_7(ScatterMap* self, ScatterCell* table,
                    unsigned long long key, ScatterCell* cell);

// Doubles the bucket table (minimum 8 cells of 24 bytes), taking it from the
// guarded pool, clears the chain links, re-inserts the still-linked cells of
// the old table under their untagged key, then hands the old block back.
void BSTScatterTableBase_Rehash(ScatterMap* self)
{
    unsigned int oldCount = self->bucketCount;
    ScatterCell* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    ScatterCell* newTable = (ScatterCell*)MemoryManager_Allocate(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) * 0x18,
        NULL, NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        ScatterCell* cell = newTable;
        do {
            cell->next = NULL;
            ++cell;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        ScatterCell* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_7(self, self->buckets, s->entry >> 3, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_1405f6400

// @f4 0x1405f66a0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::Remove   bstarray.inl:1040
namespace f4m_1405f66b0 {
extern "C" void BSTArrayBase_MoveItems(void* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_1405f66b0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t size;
};

extern "C" void BSTArray_Remove_2(Array_1405f66b0* self, uint32_t destIndex, uint32_t count)
{
    uint32_t size = self->size;
    if (count == size) {
        void* data;
        if ((self->flags & 0x80000000U) != 0) {
            data = &self->data;
        } else {
            data = self->data;
        }
        if (data != nullptr) {
            self->size = 0;
        }
        return;
    }

    uint32_t remaining = size - destIndex - count;
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->size, items, destIndex, destIndex + count, remaining, 4);
    self->size -= count;
}
}   // namespace f4m_1405f66b0

// @f4 0x1405f6720
// BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTDefaultScatterTable<unsigned int,unsigned int> > >::Remove   bsthashmap.h:238
namespace f4m_1405f6730 {
struct UnkMap_1405f6730
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1405f6730
{
    uint64_t unk00;
    UnkMap_1405f6730 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1405f6730* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_1405f6730* a_this, const uint32_t* a_key)
{
    UnkMap_1405f6730* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1405f6730

// @f4 0x1405f6770
// BSTHashMapBase<BSTHashMapTraits<TESQuest const *,TESFile *,BSTDefaultScatterTable<TESQuest const *,TESFile *> > >::Remove   bsthashmap.h:238
namespace f4m_1405f6780 {
void BSTScatterTableKernel_ConditionalRemoveAt_2(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_2(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_2(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405f6780

// @f4 0x1405f67a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:691
namespace f4m_1405f67b0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1405f67b0

// @f4 0x1405f67c0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:691
namespace f4m_1405f67d0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_1405f67d0

// @f4 0x1405f67e0
// TESQuest::RemoveAliasedRefAt   tesquest.cpp:580
namespace f4m_1405f67f0 {
struct Entry_1405f67f0 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
};

struct Owner_1405f67f0 {
    uint8_t unk00[0xb8];         
    Entry_1405f67f0* entries;    
    uint8_t unkC0[0x2b0 - 0xc0]; 
    int32_t pendingCount;        
};

void BSTArray_Remove_2(Entry_1405f67f0* entry, uint32_t value, int flag);

void TESQuest_RemoveAliasedRefAt(Owner_1405f67f0* owner, uint32_t index, uint32_t value)
{
    BSTArray_Remove_2(&owner->entries[index], value, 1);
    owner->pendingCount--;
}
}   // namespace f4m_1405f67f0

// @f4 0x1405f6820
// TESQuest::RemoveAliasedRefAtFast   tesquest.cpp:594
namespace f4m_1405f6830 {
struct SmallArray_1405f6830
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[8];
    };
    BSTArrayBase base;          // 0x10
};

class Owner_1405f6830
{
public:
    void TESQuest_RemoveAliasedRefAtFast(uint32_t listIndex, uint32_t index);

    char pad000[0xb8];
    SmallArray_1405f6830* lists;    // 0xb8
    char padc0[0x2b0 - 0xc0];
    uint32_t total;                 // 0x2b0
};

void Owner_1405f6830::TESQuest_RemoveAliasedRefAtFast(uint32_t listIndex, uint32_t index)
{
    SmallArray_1405f6830& list = lists[listIndex];
    uint32_t count = 1;
    uint32_t tail = list.base.size - index - 1;
    if (tail < count) count = tail;
    uint32_t newEnd = list.base.size - count;
    void* data = (list.flags & 0x80000000) ? (void*)list.inlineData : list.heapData;
    list.base.MoveItems(data, index, newEnd, count, 4);
    --list.base.size;
    --total;
}
}   // namespace f4m_1405f6830

// @f4 0x1405f68a0
// TESQuest::RemoveAliasedRefAtIfExist   tesquest.cpp:609
namespace f4m_1405f68b0 {
// Runs the per-element check and returns its result.  src: traced callee
extern "C" bool RemoveFirstEqual_f(void* pElement, void* pArgument);

// The array element.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x18];
};

// The object holding the element array and the counter.  src: reasoned name
struct Self {
    uint8_t m_pad000[0xb8];
    Element* m_pArrayB8;    // +0xb8
    uint8_t m_pad0c0[0x1f0];
    int32_t m_iCounter2b0;  // +0x2b0
};

// Checks one element and decrements the counter by the result.
// src: reasoned name
//
// Returning the same bool that is subtracted keeps the result in eax for the
// return and makes cl zero-extend it into edx for the subtraction.
bool TESQuest_RemoveAliasedRefAtIfExist(Self* self, uint32_t uIndex, void* pArgument)
{
    Element* pArray = self->m_pArrayB8;

    bool bResult = RemoveFirstEqual_f(pArray + uIndex, pArgument);
    self->m_iCounter2b0 -= bResult;

    return bResult;
}
}   // namespace f4m_1405f68b0

// @f4 0x1405f6b60
// BSTArray<BSTEventSink<QuestStatus::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1405f6b70 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405f6b70

// @f4 0x1405f6bc0
// BSTArray<BSTEventSink<TESQuestEvent::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1405f6bd0 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405f6bd0

// @f4 0x1405f6dd0
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1405f6de0 {
void BSTArray_RemoveFast_9(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 32);
    array->elements.size -= count;
}
}   // namespace f4m_1405f6de0

// @f4 0x1405f6e30
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::RemoveFast   bstarray.inl:1146
namespace f4m_1405f6e40 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize4(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x4);
    entries->size -= count;
}
}   // namespace f4m_1405f6e40

// @f4 0x1405f6e90
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1405f6ea0 {
void BSTArray_RemoveFast_10(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x4);
    base->size -= count;
}
}   // namespace f4m_1405f6ea0

// @f4 0x1405f6f70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1159
namespace f4m_1405f6f80 {
struct UnkMap_1405f6f80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1405f6f80* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_1405f6f80* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1405f6f80

// @f4 0x1405f6fc0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1159
namespace f4m_1405f6fd0 {
void BSTScatterTableKernel_ConditionalRemoveAt_2(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_2(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_2(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405f6fd0

// @f4 0x1405f7150
// `anonymous namespace'::FindRefConditionalStateData::Reset   tesquest.cpp:2547
namespace f4m_1405f7160 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    inline void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct FindRefConditionalStateData
{
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    BSTArray<uint32_t> refsA; // 0xa0
    BSTArray<uint32_t> refsB; // 0xb8
    uint64_t unkD0;
    bool bFlagD8;
    bool bFlagD9;
    bool bFlagDA;
    bool bFlagDB;

    void Reset();
};

// src: PC_PDB_2019 0x1405f7160
void FindRefConditionalStateData::Reset()
{
    bFlagD9 = false;
    bFlagDA = false;
    bFlagD8 = false;
    bFlagDB = false;
    refsA.Clear();
    refsB.Clear();
}
}   // namespace f4m_1405f7160

// @f4 0x1405f7440
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1405f7450 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_1405f7450

// @f4 0x1405f7480
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::SetAllocSize   bstarray.inl:451
namespace f4m_1405f7490 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmallArrayHeapAllocator<4>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArraySmall4 : BSTSmallArrayHeapAllocator<4>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArraySmall4::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_1405f7490

// @f4 0x1405f77a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:370
namespace f4m_1405f77b0 {
struct Item_1405f77b0 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_1405f77b0 {
    uint64_t key;
    uint64_t val;
    Entry_1405f77b0* next;
};

extern "C" {
    Entry_1405f77b0* BSTScatterTableKernel_GetNewEntry_3(void* table, Entry_1405f77b0* entries);
}

struct Table_1405f77b0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_1405f77b0* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_1405f77b0(Entry_1405f77b0* entries, uint32_t hash, const Item_1405f77b0& item);
};

bool Table_1405f77b0::Insert_1405f77b0(Entry_1405f77b0* entries, uint32_t hash, const Item_1405f77b0& item) {
    bool inserted = false;
    if (entries) {
        Entry_1405f77b0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_1405f77b0), &item, sizeof(Item_1405f77b0));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_1405f77b0* spare = BSTScatterTableKernel_GetNewEntry_3(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_1405f77b0* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_1405f77b0), &item, sizeof(Item_1405f77b0));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_1405f77b0* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_1405f77b0), slot, sizeof(Entry_1405f77b0));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_1405f77b0), &item, sizeof(Item_1405f77b0));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1405f77b0

// @f4 0x1405f7900
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl   bstbtree.h:291
namespace f4m_1405f7910 {
struct TreeNode_1405f7910 {
    uint64_t keys[6];
    TreeNode_1405f7910* children[7];
    uint32_t keyCount;
};

struct TreeSplit_1405f7910 {
    uint64_t key;
    TreeNode_1405f7910* right;
    TreeSplit_1405f7910() : right(0) {}
};

struct TreePosition_1405f7910 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1405f7910(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1405f7910;
void* BSTObjectArenaScrapAlloc_Allocate(Tree_1405f7910* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry(Tree_1405f7910* tree, TreeNode_1405f7910* node, uint32_t& splitNeeded,
                   TreeSplit_1405f7910& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_1405f7910& position, bool replace);

struct Tree_1405f7910 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_1405f7910* root;
    TreeNode_1405f7910* freeList;

    TreeNode_1405f7910* AllocNode() {
        TreeNode_1405f7910* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1405f7910*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl(Tree_1405f7910* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1405f7910* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1405f7910* oldRoot = tree->root;
    TreeSplit_1405f7910 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1405f7910 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_1405f7910* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1405f7910

// @f4 0x1405f7b40
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1077
namespace f4m_1405f7b50 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_4(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_6(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1405f7b50

// @f4 0x1405f7c00
// `anonymous namespace'::CheckRefAgainstConditionsFunc::SetEvalData   tesquest.cpp:2414
namespace f4m_1405f7c10 {
struct Object;

struct Member8_Object
{
	char data[0x78];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned int u90;
	unsigned char u94;
	unsigned char u95;
	unsigned char u96;
	unsigned char u97;
	unsigned char u98;
};

void ConditionCheckParams_InitFromForm(void*, unsigned __int64);

void CheckRefAgainstConditionsFunc_SetEvalData(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned char auiArg4, unsigned char auiArg5, unsigned char auiArg6)
{
	apThis->u80 = auiArg1;
	apThis->u94 = (unsigned char)auiArg3;
	apThis->u95 = (unsigned char)((unsigned char)auiArg4);
	apThis->u96 = (unsigned char)((unsigned char)auiArg5);
	apThis->u97 = (unsigned char)((unsigned char)auiArg6);
	apThis->u90 = 0;
	apThis->u88 = 0;
	apThis->u98 = 0;
	ConditionCheckParams_InitFromForm(&apThis->k8, auiArg2);
}
}   // namespace f4m_1405f7c10

// @f4 0x1405f7c60
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::SetFromAccum   bstbtree.h:188
namespace f4m_1405f7c70 {
struct ValuePair
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Container
{
    uint64_t unknown000[1];
    uint8_t unknown008[0x28];
    uint64_t unknown030[1];
};

void BSTBTreePolicy_Node_SetFromAccum(Container* container, uint32_t index, const ValuePair* pair)
{
    uint64_t* slot = container->unknown000 + index;
    if (slot != nullptr)
    {
        *slot = pair->unknown000;
    }
    uint64_t value = pair->unknown008;
    ++index;
    container->unknown030[index] = value;
}
}   // namespace f4m_1405f7c70

// @f4 0x1405f7ca0
// BGSBaseAlias::SetIsForcedFromAlias   bgsbasealias.h:105
namespace f4m_1405f7cb0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt1CMask800(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[7] |= 0x800;
    } else {
        fields[7] &= ~0x800;
    }
}
}   // namespace f4m_1405f7cb0

// @f4 0x1405f7cc0
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::SetLeftEntryNode   bstbtree.h:182
namespace f4m_1405f7cd0 {
// The owning class is not identified yet: six 8-byte fields, then an inline
// array of 8-byte elements.
class Unk1405f7cd0Array
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30[1];

    void BSTBTreePolicy_Node_SetLeftEntryNode(uint32_t index, uint64_t value);
};

static_assert(offsetof(Unk1405f7cd0Array, unk30) == 0x30, "");

void Unk1405f7cd0Array::BSTBTreePolicy_Node_SetLeftEntryNode(uint32_t index, uint64_t value)
{
    unk30[index] = value;
}
}   // namespace f4m_1405f7cd0

// @f4 0x1405f7cd0
// TESObjectREFR::SetLocationOnReferenceSimple   tesobjectrefr.h:1867
namespace f4m_1405f7ce0 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToD0And4ToD4And8ToD8(uint32_t* dest, const uint32_t* src) {
    dest[52] = src[0];
    dest[53] = src[1];
    dest[54] = src[2];
}
}   // namespace f4m_1405f7ce0

// @f4 0x1405f7cf0
// TESObjectREFR::SetLocationOnReferenceSimple   tesobjectrefr.h:1866
namespace f4m_1405f7d00 {
class bhkCharRigidBodyControllerCinfo;

// src: RTTI (slot 1 of bhkCharRigidBodyControllerCinfo's vtable); the function's name is not known. Stores the 16-byte
// vector it is given at +0xD0.
void TESObjectREFR_SetLocationOnReferenceSimple(bhkCharRigidBodyControllerCinfo* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(object) + 0xD0) = *value;
}
}   // namespace f4m_1405f7d00

// @f4 0x1405f7d00
// BGSBaseAlias::SetName   bgsbasealias.h:80
namespace f4m_1405f7d10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_op_assign(void*);

void BGSBaseAlias_SetName(Object* apArg1)
{
    BSFixedString_op_assign(&apArg1->m8);
}
}   // namespace f4m_1405f7d10

// @f4 0x1405f7d10
// `anonymous namespace'::CheckRefAgainstConditionsFunc::SetOutputArray   tesquest.cpp:2517
namespace f4m_1405f7d20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void CheckRefAgainstConditionsFunc_SetOutputArray(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_1405f7d20

// @f4 0x1405f7d30
// TESQuest::SetRepeatsConditions   tesquest.h:352
namespace f4m_1405f7d40 {
// TESQuest_SetRepeatsConditions: sets or clears flag 0x1000 of the 16-bit flags at +0xF4.
// src: reasoned (name unknown)
struct Object_1405f7d40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint32_t unkF0;  // F0
    uint16_t flags;  // F4

    void TESQuest_SetRepeatsConditions(bool a_set);
};

void Object_1405f7d40::TESQuest_SetRepeatsConditions(bool a_set)
{
    if (a_set) {
        flags |= 0x1000;
    } else {
        flags &= ~0x1000;
    }
}
}   // namespace f4m_1405f7d40

// @f4 0x1405f7d50
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::SetRightEntryNode   bstbtree.h:186
namespace f4m_1405f7d60 {
void BSTBTreePolicy_Node_SetRightEntryNode(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index + 1u) + 6] = value;
}
}   // namespace f4m_1405f7d60

// @f4 0x1405f7d60
// TESQuest::SetRunOnce   tesquest.h:357
namespace f4m_1405f7d70 {
// TESQuest_SetRunOnce: sets or clears flag 0x100 of the 16-bit flags at +0xF4.
// src: reasoned (name unknown)
struct Object_1405f7d70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint32_t unkF0;  // F0
    uint16_t flags;  // F4

    void TESQuest_SetRunOnce(bool a_set);
};

void Object_1405f7d70::TESQuest_SetRunOnce(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace f4m_1405f7d70

// @f4 0x1405f7e10
// BSTArray<`anonymous namespace'::UNLOADED_NPC_DATA,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1405f7e20 {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool Anonymous_namespace_UNLOADED_NPC_DATAArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1405f7e20

// @f4 0x1405f8090
// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1405f80a0 {
struct PairedSlots
{
    void* keys[7];
    void* values[7];
};

void BSTBTreePolicy_ShiftRight(PairedSlots* slots, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count)
    {
        const size_t index = first;
        const size_t bytes = static_cast<size_t>(count) * sizeof(void*);
        void** keys = slots->keys + index;
        memmove_s(keys + 1, bytes, keys, bytes);
        memmove_s(slots->values + (index + 1), bytes, slots->values + index, bytes);
    }
}
}   // namespace f4m_1405f80a0

// @f4 0x1405f8190
// TESQuest::SwapAliasedRefsAt   tesquest.cpp:730
namespace f4m_1405f81a0 {
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

inline bool operator==(const ObjectRefHandle& a, const ObjectRefHandle& b) { return a.iBits == b.iBits; }

// BSTSmallArray<BSPointerHandle<TESObjectREFR>,1>: one handle kept inline, more on the heap.
class AliasedHandleArray {
public:
    ObjectRefHandle* QBuffer() { return uiUsingInternalBuffer ? reinterpret_cast<ObjectRefHandle*>(&Buffer) : static_cast<ObjectRefHandle*>(Buffer.pExternalBuffer); }
    ObjectRefHandle& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }

    unsigned int uiAllocSize : 31;            // 0x00
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalBuffer[8];
        void* pExternalBuffer;
    } Buffer;                                 // 0x08
    unsigned int uiSize;                      // 0x10
};

class TESQuest {
public:
    void SwapAliasedRefsAt(unsigned int auiAliasIndex, const ObjectRefHandle& ahOldRef, const ObjectRefHandle& ahNewRef);

    unsigned char ucUnk000[0xb8];
    AliasedHandleArray* hAliasedHandlesA;     // 0xb8: BSTArray<BSTSmallArray<ObjectRefHandle,1>> data
    unsigned int uiAliasedHandlesCapacity;    // 0xc0
    unsigned int uiAliasedHandlesSize;        // 0xc8
};

// src: PC_PDB_2019 0x1405f81a0
void TESQuest::SwapAliasedRefsAt(unsigned int auiAliasIndex, const ObjectRefHandle& ahOldRef, const ObjectRefHandle& ahNewRef)
{
    AliasedHandleArray& kHandles = hAliasedHandlesA[auiAliasIndex];
    unsigned int uiFound = 0xFFFFFFFF;
    for (unsigned int i = 0; i < kHandles.uiSize && uiFound == 0xFFFFFFFF; ++i) {
        if (kHandles[i] == ahOldRef)
            uiFound = i;
    }
    if (uiFound != 0xFFFFFFFF) {
        const ObjectRefHandle kNew = ahNewRef;
        kHandles[uiFound] = kNew;
    }
}
}   // namespace f4m_1405f81a0

// @f4 0x1405f8230
// BSTEventSource<QuestStatus::Event>::UnregisterSink   bstevent.h:166
namespace f4m_1405f8240 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_3(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1405f8240

// @f4 0x1405f83d0
// BSTEventSource<TESQuestEvent::Event>::UnregisterSink   bstevent.h:166
namespace f4m_1405f83e0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_2(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_4(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1405f83e0

// @f4 0x1405f8570
// BGSBaseAlias::UpdateLinkedAliases   bgsbasealias.h:160
namespace f4m_1405f8580 {
// src: PC_PDB_2019 0x141b10830
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

// src: PC_PDB_2019, alias load and owning quest types
class TESFile;
class TESForm;
class TESQuest;

// src: PC_PDB_2019, alias name field
class BSFixedString {
    const char* data;
};

// src: PC_PDB_2019 0x1405f8580
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* file) = 0;
    virtual void InitItem(TESForm* owner) = 0;
    // src: reasoned names for the base alias virtual slots
    virtual unsigned int GetVMTypeID() const = 0;
    virtual const char* GetTypeString() const = 0;
    virtual void Clear() = 0;
    // src: PC_PDB_2019 0x14057e0f0, reference alias override
    virtual void UpdateFromExternalAlias() const = 0;

    void UpdateLinkedAliases() const;

private:
    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    unsigned int uiAliasID;
    unsigned int uiFlags;
    unsigned short eFillType;
};

// src: PC_PDB_2019 0x140026fa0
template <class T>
struct BSTArrayConstIterator {
    const T& operator*() const { return *element; }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }

    const T* element;
};

// src: PC_PDB_2019, linked alias value type
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        BSTArrayConstIterator<T> iterator = { nullptr };
        if (size) {
            iterator.element = static_cast<const T*>(this->data);
        }
        return iterator;
    }

    BSTArrayConstIterator<T> end() const
    {
        BSTArrayConstIterator<T> iterator = { nullptr };
        if (size) {
            iterator.element = static_cast<const T*>(this->data) + size;
        }
        return iterator;
    }
};

// src: PC_PDB_2019, linked alias map entry type
typedef BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> LinkedAliases;

struct LinkedAliasEntry {
    const BGSBaseAlias* source;
    LinkedAliases* aliases;
    LinkedAliasEntry* next;
};

// src: reasoned roles in the linked alias table, bucket count, chain terminator, and buckets
extern unsigned int DAT_14371416c;
extern LinkedAliasEntry* DAT_143714178;
extern LinkedAliasEntry* DAT_143714188;

namespace {

// src: reasoned name, pointer hash for the linked alias map
inline unsigned int HashAlias(const BGSBaseAlias* const& alias)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(alias), 0);
    return hash;
}

// src: reasoned name, kernel lookup in the linked alias map
// Q14: Keep the scatter-table kernel lookup inline.
__forceinline const LinkedAliasEntry* FindLinkedAliasEntry(const LinkedAliasEntry* buckets,
    unsigned int bucketCount, unsigned int hash, const BGSBaseAlias* const& alias)
{
    if (!buckets) {
        return nullptr;
    }

    const LinkedAliasEntry* entry = buckets + (static_cast<uint64_t>(bucketCount - 1) & hash);
    if (!entry || !entry->next) {
        return nullptr;
    }

    const LinkedAliasEntry* sentinel = DAT_143714178;
    do {
        if (entry->source == alias) {
            break;
        }

        // Q14: The lookup shares the result path for a null link and a matching entry.
        entry = entry->next;
        if (entry && entry == sentinel) {
            return nullptr;
        }
    } while (entry);

    return entry;
}

// src: reasoned name, retrieves the mapped alias array
inline bool GetLinkedAliases(const BGSBaseAlias* const& alias, LinkedAliases*& aliases)
{
    const unsigned int hash = HashAlias(alias);
    const LinkedAliasEntry* entry = FindLinkedAliasEntry(DAT_143714188, DAT_14371416c, hash, alias);
    if (!entry) {
        return false;
    }
    aliases = entry->aliases;
    return true;
}

} // namespace

// src: PC_PDB_2019 0x1405f8580
void BGSBaseAlias::UpdateLinkedAliases() const
{
    LinkedAliases* aliases;
    if (!GetLinkedAliases(this, aliases) || !aliases) {
        return;
    }

    for (BGSBaseAlias* alias : *aliases) {
        if (alias) {
            alias->UpdateFromExternalAlias();
        }
    }
}
}   // namespace f4m_1405f8580

// @f4 0x1429d7020
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d7030 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429d7030

// @f4 0x1429d7050
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d7060 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d7060

// @f4 0x1429d7060
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_1429d7070 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d7070()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429d7070

// @f4 0x1429d70b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d70c0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d70c0

// @f4 0x1429d70c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d70d0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d70d0

// @f4 0x1429d70d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d70e0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d70e0

// @f4 0x1429d70e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d70f0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d70f0

// @f4 0x1429d70f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d7100 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d7100

// @f4 0x1429d7100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d7110 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429d7110

// @f4 0x1429d7110
// `dynamic initializer for 'TESQuest::ReservedFormMap''   tesquest.cpp:102
namespace f4m_1429d7120 {
extern uint8_t destroy_ReservedFormMap;
void* atexit_f(void*);

void* init_ReservedFormMap(void) {
    return atexit_f(&destroy_ReservedFormMap);
}
}   // namespace f4m_1429d7120

// @f4 0x1429d7120
// `dynamic initializer for 'TESQuest::hAliasTestCharacter''   tesquest.cpp:105
namespace f4m_1429d7130 {
extern int BSUntypedPointerHandle_hNull;
extern int TESQuest_hAliasTestCharacter;

void init_hAliasTestCharacter()
{
	TESQuest_hAliasTestCharacter = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429d7130

// @f4 0x1429d7130
// `dynamic initializer for 'TESQuest::pLocationsTestCharacter''   tesquest.cpp:104
namespace f4m_1429d7140 {
extern uint8_t destroy_pLocationsTestCharacter;
void* atexit_f(void*);

void* init_pLocationsTestCharacter(void) {
    return atexit_f(&destroy_pLocationsTestCharacter);
}
}   // namespace f4m_1429d7140

// @f4 0x1429d7140
// `anonymous namespace'::`dynamic initializer for 'AliasAccessLock''   tesquest.cpp:191
namespace f4m_1429d7150 {
extern uint8_t DAT_1459db060;
void* BSReadWriteLock_ctor(void*);

void* init_AliasAccessLock(void) {
    return BSReadWriteLock_ctor(&DAT_1459db060);
}
}   // namespace f4m_1429d7150

// @f4 0x1429d7150
// `anonymous namespace'::`dynamic initializer for 'ConditionCacheA''   tesquest.cpp:1108
namespace f4m_1429d7160 {
extern unsigned char DAT_1459db068[];
extern unsigned char DAT_1459db078[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_ConditionCacheA();

void init_ConditionCacheA()
{
    BSTArrayHeapAllocator_ctor(DAT_1459db068);
    BSTArrayBase_ctor(DAT_1459db078);
    atexit_f(destroy_ConditionCacheA);
}
}   // namespace f4m_1429d7160

// @f4 0x1429d71c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d71d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d71d0

// @f4 0x1429d71d0
// `dynamic initializer for 'HelloTopicSubtypeKeyword_DO''   tesquest.cpp:118
namespace f4m_1429d71e0 {
extern unsigned char HelloTopicSubtypeKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HelloTopicSubtypeKeyword_DO();

void init_HelloTopicSubtypeKeyword_DO()
{
    BGSDefaultObject_ctor(HelloTopicSubtypeKeyword_DO_f, "HelloTopicSubtypeKeyword_DO", 4, "Keyword indicating infos should be extracted from the hello topic.");
    atexit_f(destroy_HelloTopicSubtypeKeyword_DO);
}
}   // namespace f4m_1429d71e0

// @f4 0x1429d7210
// `dynamic initializer for 'IdleSubtypeKeyword_DO''   tesquest.cpp:119
namespace f4m_1429d7220 {
extern unsigned char IdleSubtypeKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IdleSubtypeKeyword_DO();

void init_IdleSubtypeKeyword_DO()
{
    BGSDefaultObject_ctor(IdleSubtypeKeyword_DO_f, "IdleSubtypeKeyword_DO", 4, "Keyword indicating infos should be extracted from the idle topic.");
    atexit_f(destroy_IdleSubtypeKeyword_DO);
}
}   // namespace f4m_1429d7220

// @f4 0x1429d7250
// `anonymous namespace'::`dynamic initializer for 'LocalStateData''   tesquest.cpp:2577
namespace f4m_1429d7260 {
extern uint8_t DAT_143715bc8;
extern __declspec(align(16)) __m128i DAT_143715c30;
extern __declspec(align(16)) __m128i DAT_143715c40;
extern uint64_t DAT_143715c50;
extern uint8_t DAT_143715c58;
extern uint8_t DAT_143715c60;
extern uint8_t DAT_143715c70;
extern uint8_t DAT_143715c78;
extern uint8_t DAT_143715c88;
extern uint64_t DAT_143715c90;
extern uint32_t DAT_143715c98;
extern uint8_t destroy_LocalStateData;

uint8_t* ConditionCheckParams_ctor(uint8_t* fields);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* array);
void atexit_f(void* function);

// src: PC_PDB_2019 0x1429d7260
void anonymous_namespace_dynamic_initializer_for_LocalStateData()
{
    ConditionCheckParams_ctor(&DAT_143715bc8);
    uint8_t* allocator = &DAT_143715c60;
    DAT_143715c50 = 0;
    __m128i zeroA = _mm_setzero_si128();
    __m128i zeroB = _mm_set1_epi32(0);
    _mm_store_si128(&DAT_143715c30, zeroA);
    _mm_store_si128(&DAT_143715c40, zeroB);
    DAT_143715c58 = 0;
    BSTArrayHeapAllocator_ctor(allocator);
    BSTArrayBase_ctor(&DAT_143715c70);
    BSTArrayHeapAllocator_ctor(&DAT_143715c78);
    BSTArrayBase_ctor(&DAT_143715c88);
    DAT_143715c90 = 0;
    DAT_143715c98 = 0;
    *(uint8_t**)&DAT_143715c30 = (uint8_t*)allocator;
    atexit_f(&destroy_LocalStateData);
}
}   // namespace f4m_1429d7260

// @f4 0x1429d72f0
// `anonymous namespace'::`dynamic initializer for 'PartialQuestDataFileMap''   tesquest.cpp:216
namespace f4m_1429d7300 {
extern uint8_t destroy_PartialQuestDataFileMap;
void* atexit_f(void*);

void* init_PartialQuestDataFileMap(void) {
    return atexit_f(&destroy_PartialQuestDataFileMap);
}
}   // namespace f4m_1429d7300

// @f4 0x1429d7300
// `anonymous namespace'::`dynamic initializer for 'TimedStateData''   tesquest.cpp:2576
namespace f4m_1429d7310 {
// src: PC_PDB_2019 0x1429d7310 (static initialiser of a file-scope object); hand-written, callees by address.


union Block_1429d7310 {
    __m128i quad;
    struct {
        void* first;
        uint64_t second;
    };
};

extern uint8_t DAT_143715ae8;
extern Block_1429d7310 DAT_143715b50;
extern Block_1429d7310 DAT_143715b60;
extern uint64_t DAT_143715b70;
extern uint8_t DAT_143715b78;
extern uint8_t DAT_143715b80;
extern uint8_t DAT_143715b90;
extern uint8_t DAT_143715b98;
extern uint8_t DAT_143715ba8;
extern uint64_t DAT_143715bb0;
extern uint32_t DAT_143715bb8;

void ConditionCheckParams_ctor(void* params);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);
void destroy_TimedStateData();

void init_TimedStateData()
{
    ConditionCheckParams_ctor(&DAT_143715ae8);
    DAT_143715b70 = 0;
    DAT_143715b50.quad = _mm_set1_epi32(0);
    DAT_143715b60.quad = _mm_setzero_si128();
    DAT_143715b78 = 0;
    BSTArrayHeapAllocator_ctor(&DAT_143715b80);
    BSTArrayBase_ctor(&DAT_143715b90);
    BSTArrayHeapAllocator_ctor(&DAT_143715b98);
    BSTArrayBase_ctor(&DAT_143715ba8);
    DAT_143715bb0 = 0;
    DAT_143715bb8 = 0;
    DAT_143715b50.first = &DAT_143715b80;
    atexit(destroy_TimedStateData);
}
}   // namespace f4m_1429d7310

// @f4 0x1429d73a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d73b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d73b0

// @f4 0x1429d73c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d73d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d73d0

// @f4 0x1429d73e0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429d73f0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429d73f0

// @f4 0x1429d7400
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d7410 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d7410

// @f4 0x1429d7420
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d7430 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d7430

// @f4 0x1429d74a0
// `anonymous namespace'::`dynamic initializer for 'sQuestFactory''   tesquest.cpp:189
namespace f4m_1429d74b0 {
extern void* sQuestFactory_f;
extern void* DAT_142cbb998[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sQuestFactory();
int atexit_f(void (*apFunc)());

void init_sQuestFactory()
{
	IFormFactory_RegisterFormFactory(0x50, &sQuestFactory_f);
	sQuestFactory_f = DAT_142cbb998;
	atexit_f(destroy_sQuestFactory);
}
}   // namespace f4m_1429d74b0

// @f4 0x1429d74d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d74e0 {
// Fills a three-float global (x, y, z) with one value from another global.
// src: reasoned name unknown; kept as the placeholder.

extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db094;
extern float DAT_1459db098;

void bhkConvert_init_vBS2HkScaleSC()
{
    float value = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = value;
    DAT_1459db094 = value;
    DAT_1459db098 = value;
}
}   // namespace f4m_1429d74e0

// @f4 0x1429d7500
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d7510 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db084;
extern float DAT_1459db088;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db084 = fHk2BSScaleSC;
	DAT_1459db088 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d7510

// @f4 0x142b6ee30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6ee40 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b6ee40() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6ee40

// @f4 0x142b6ee90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6eea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6eea0

// @f4 0x142b6eea0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b6eeb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6eeb0

// @f4 0x142b6eeb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6eec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b6eec0

// @f4 0x142b6eec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6eed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b6eed0

// @f4 0x142b6eed0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b6eee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b6eee0

// @f4 0x142b6eee0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6eef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b6eef0

// @f4 0x142b6eef0
// `dynamic atexit destructor for 'TESQuest::ReservedFormMap''
namespace f4m_142b6ef00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715a28;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_ReservedFormMap_2() { BSTScatterTableBase_dtor_3(&DAT_143715a28); }
}   // namespace f4m_142b6ef00

// @f4 0x142b6ef00
// `dynamic atexit destructor for 'TESQuest::pLocationsTestCharacter''
namespace f4m_142b6ef10 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> TESQuest_pLocationsTestCharacter;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_pLocationsTestCharacter_2()
{
    TESQuest_pLocationsTestCharacter.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142b6ef10

// @f4 0x142b6ef30
// `anonymous namespace'::`dynamic atexit destructor for 'ConditionCacheA''
namespace f4m_142b6ef40 {
struct StaticArray_142b6ef40 : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern StaticArray_142b6ef40 DAT_1459db068;

void BSTArray_DestructItems(StaticArray_142b6ef40* array, uint32_t first, uint32_t count); // destroys a range of items
void BSTArrayBase_dtor(BSTArrayBase* base);                                           // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);                             // destructor

// Runs at exit: destroys the static array.
void destroy_ConditionCacheA()
{
    if (DAT_1459db068.data)
    {
        BSTArray_DestructItems(&DAT_1459db068, 0, DAT_1459db068.size);
        DAT_1459db068.Deallocate();
        DAT_1459db068.size = 0;
    }
    BSTArrayBase_dtor(&DAT_1459db068);
    BSTArrayHeapAllocator_dtor(&DAT_1459db068);
}
}   // namespace f4m_142b6ef40

// @f4 0x142b6ef90
// `dynamic atexit destructor for 'HelloTopicSubtypeKeyword_DO''
namespace f4m_142b6efa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HelloTopicSubtypeKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HelloTopicSubtypeKeyword_DO() { BGSDefaultObject_dtor(&HelloTopicSubtypeKeyword_DO_f); }
}   // namespace f4m_142b6efa0

// @f4 0x142b6efa0
// `dynamic atexit destructor for 'IdleSubtypeKeyword_DO''
namespace f4m_142b6efb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IdleSubtypeKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IdleSubtypeKeyword_DO() { BGSDefaultObject_dtor(&IdleSubtypeKeyword_DO_f); }
}   // namespace f4m_142b6efb0

// @f4 0x142b6efb0
// `anonymous namespace'::`dynamic atexit destructor for 'LocalStateData''
namespace f4m_142b6efc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715bc0;
void FindRefConditionalStateData_dtor(void *object);

void destroy_LocalStateData_2() { FindRefConditionalStateData_dtor(&DAT_143715bc0); }
}   // namespace f4m_142b6efc0

// @f4 0x142b6efc0
// `anonymous namespace'::`dynamic atexit destructor for 'PartialQuestDataFileMap''
namespace f4m_142b6efd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715ab8;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_PartialQuestDataFileMap_2() { BSTScatterTableBase_dtor_2(&DAT_143715ab8); }
}   // namespace f4m_142b6efd0

// @f4 0x142b6efd0
// `anonymous namespace'::`dynamic atexit destructor for 'TimedStateData''
namespace f4m_142b6efe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715ae0;
void FindRefConditionalStateData_dtor(void *object);

void destroy_TimedStateData() { FindRefConditionalStateData_dtor(&DAT_143715ae0); }
}   // namespace f4m_142b6efe0

// @f4 0x142b6efe0
// `QuestStatus::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b6eff0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459db0d8;
extern ElementArray DAT_1459db0c0;
extern ElementArray DAT_1459db0a8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_2(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_1459db0d8);
    DestroyArray(&DAT_1459db0c0);
    DestroyArray(&DAT_1459db0a8);
}
}   // namespace f4m_142b6eff0

// @f4 0x142b6f0d0
// `TESQuestEvent::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b6f0e0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_3(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459db138;
extern ElementArray DAT_1459db120;
extern ElementArray DAT_1459db108;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_3(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource_2() {
    DestroyArray(&DAT_1459db138);
    DestroyArray(&DAT_1459db120);
    DestroyArray(&DAT_1459db108);
}
}   // namespace f4m_142b6f0e0
