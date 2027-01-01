#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include "BSSpinLock.h"

// @f4 0x1404c1990
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404c19a0 {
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
}   // namespace f4m_1404c19a0

// @f4 0x1404c19e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404c19f0 {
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
}   // namespace f4m_1404c19f0

// @f4 0x1404c1ab0
// BGSStandardSoundDef::~BGSStandardSoundDef   bgsstandardsounddef.cpp:95
namespace f4m_1404c1ac0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x8];
    void* m40; // +0x40
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c92ae8[];
extern unsigned char DAT_142c92b58[];
extern unsigned char DAT_1438cc980[];
void BGSSoundDescriptor_dtor(Object*);
void* TESCondition_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void BGSStandardSoundDef_dtor(Object* apArg1)
{
    void* value = apArg1->m40;
    apArg1->m0 = DAT_142c92b58;
    if (0 != value)
    {
        TESCondition_dtor(value);
        if (2 != DAT_1438cce00)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
    apArg1->m40 = 0;
    apArg1->m30 = DAT_142c92ae8;
    if ((&apArg1->m18)[0])
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m18);
        apArg1->m28 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m28);
    BSTArrayHeapAllocator_dtor(&apArg1->m18);
    BGSSoundDescriptor_dtor(apArg1);
}
}   // namespace f4m_1404c1ac0

// @f4 0x1404c1b60
// BGSStandardSoundDef::InitItem   bgsstandardsounddef.cpp:104
namespace f4m_1404c1b70 {
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d14b0[];
extern uint64_t TESForm_GetFormByNumericID(uint32_t);
extern uint64_t TESForm_GetFile(uint64_t, uint32_t);
extern void TESForm_AddCompileIndex(uint64_t, uint64_t);
extern void BGSSoundDescriptor_InitItem(void);
extern void TESCondition_InitItem(uint64_t, uint64_t);

void BGSStandardSoundDef_InitItem(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  int buffer8 [2];

  BGSSoundDescriptor_InitItem();
  buffer8[0] = 0;
  if (((*(int64_t *)(argument1 + 0x48) != 0) &&
      (buffer8[0] = *(int *)(argument1 + 0x48), buffer8[0] != 0)) && (argument2 != 0)) {
    value1 = TESForm_GetFile((uint64_t)(argument2), (uint32_t)(0xffffffff));
    TESForm_AddCompileIndex((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = TESForm_GetFormByNumericID((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d14b0), (int)(0));
    *(uint64_t *)(argument1 + 0x48) = value1;
  }
  if (*(int64_t *)(argument1 + 0x40) != 0) {
    TESCondition_InitItem((uint64_t)(*(int64_t *)(argument1 + 0x40)), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1404c1b70

// @f4 0x1404c1ef0
// BGSStandardSoundDef::GetTypeS   bgsstandardsounddef.cpp:75
namespace f4m_1404c1f00 {
extern int DAT_1459d9c30;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSStandardSoundDef_GetTypeS()
{
    if (DAT_1459d9c30 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9c30, "BGSStandardSoundDef", 0, 0);
    }
    return DAT_1459d9c30;
}
}   // namespace f4m_1404c1f00

// @f4 0x1404c1f30
// BGSStandardSoundDef::SoundPlaybackCharacteristics::GetFrequencyShift   bgsstandardsounddef.cpp:305
namespace f4m_1404c1f40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyShift(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c1f40

// @f4 0x1404c1f40
// BGSStandardSoundDef::SoundPlaybackCharacteristics::GetFrequencyVariance   bgsstandardsounddef.cpp:306
namespace f4m_1404c1f50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyVariance(UnkObject* self) {
    return self->unk09;
}
}   // namespace f4m_1404c1f50

// @f4 0x1404c1f50
// BGSStandardSoundDef::SoundPlaybackCharacteristics::GetPriority   bgsstandardsounddef.cpp:307
namespace f4m_1404c1f60 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t unk0A;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetPriority(UnkObject* self) {
    return self->unk0A;
}
}   // namespace f4m_1404c1f60

// @f4 0x1404c1f60
// BGSStandardSoundDef::SoundPlaybackCharacteristics::GetStaticAttenuationVariancedB   bgsstandardsounddef.cpp:308
namespace f4m_1404c1f70 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t unk0A;
    uint8_t unk0B;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuationVariancedB(UnkObject* self) {
    return self->unk0B;
}
}   // namespace f4m_1404c1f70

// @f4 0x1404c1f70
// BGSStandardSoundDef::SoundPlaybackCharacteristics::GetStaticAttenuation   bgsstandardsounddef.cpp:309
namespace f4m_1404c1f80 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuation(UnkObject* self) {
    return self->unk0C;
}
}   // namespace f4m_1404c1f80

// @f4 0x1404c1f80
// BGSStandardSoundDef::DoGetMaxAudibleDistance   bgsstandardsounddef.cpp:318
namespace f4m_1404c1f90 {
extern float DAT_142c48d68;

struct VirtualObject
{
    virtual void unknown000();
    virtual float unknown008();
};

struct Inner
{
    uint8_t unknown000[0x28];
    VirtualObject* unknown028;
    uint8_t unknown030[0x10];
    uint8_t unknown040;
};

struct Outer
{
    uint8_t unknown000[0x48];
    Inner* unknown048;
};

float BGSStandardSoundDef_DoGetMaxAudibleDistance(Outer* outer)
{
    Inner* inner = outer->unknown048;
    float result = DAT_142c48d68;
    if (inner != NULL && (inner->unknown040 & 1) != 0)
    {
        VirtualObject* object = inner->unknown028;
        if (object != NULL)
            result = object->unknown008();
    }
    return result;
}
}   // namespace f4m_1404c1f90

// @f4 0x1404c1fb0
// BGSStandardSoundDef::DoGetIsLoop   bgsstandardsounddef.cpp:327
namespace f4m_1404c1fc0 {
struct ObjectState_1404c1fc0 {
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
    uint32_t flags;
};

bool BGSStandardSoundDef_DoGetIsLoop(const ObjectState_1404c1fc0* state) {
    return (state->flags & 0x3800) != 0;
}
}   // namespace f4m_1404c1fc0

// @f4 0x1404c1fd0
// BGSStandardSoundDef::DoGetType   bgsstandardsounddef.cpp:286
namespace f4m_1404c1fe0 {
extern int DAT_1459d9c30;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSStandardSoundDef_DoGetType()
{
    if (DAT_1459d9c30 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9c30, "BGSStandardSoundDef", 0, 0);
    }
    return DAT_1459d9c30;
}
}   // namespace f4m_1404c1fe0

// @f4 0x1404c2010
// BGSStandardSoundDef::DoAudibilityTest   bgsstandardsounddef.cpp:294
namespace f4m_1404c2020 {
struct SoundSub_1404c2020 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool v7();
};

struct SoundRef_1404c2020 {
    char pad[0x20];
    SoundSub_1404c2020 sub;
};

extern void* pPlayer;
bool TESCondition_IsTrue(void* self, void* a, void* b);

class BGSStandardSoundDef {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool BGSStandardSoundDef_DoAudibilityTest();
    char pad[0x40 - 8];
    void* ref40;
    SoundRef_1404c2020* ref48;
};

bool BGSStandardSoundDef::BGSStandardSoundDef_DoAudibilityTest()
{
    if (ref48 && ref48->sub.v7()) {
        if (ref40 && !TESCondition_IsTrue(ref40, pPlayer, pPlayer))
            return false;
        return true;
    }
    return false;
}
}   // namespace f4m_1404c2020

// @f4 0x1404c23e0
// BGSStandardSoundDef::DoMultiResolve   bgsstandardsounddef.cpp:277
namespace f4m_1404c23f0 {
// The argument reset.  src: traced callee
extern "C" void BSTArray_SetSize(void* a1, int a2);

// The sound argument.  src: reasoned name
struct SoundArg {
    uint8_t m_pad000[8];
    void* m_pField8;   // +0x08
};

// The sound definition's virtual table; slot 1 starts the sound.  src: reasoned name
struct SoundDefVTable {
    void* m_pad000;
    bool (*m_pMethod1)(void* self, void* a2, float a3, void* a4);   // +0x08
};

// The sound definition.  src: RTTI (BGSStandardSoundDef)
struct SoundDef {
    SoundDefVTable* m_pVTable;   // +0x00
};

// Resets the argument and starts the sound.  src: reasoned name
bool BGSStandardSoundDef_DoMultiResolve(SoundDef* self, SoundArg* arg, void* a3)
{
    BSTArray_SetSize(arg, 1);

    void* field8 = arg->m_pField8;
    return self->m_pVTable->m_pMethod1(self, field8, 0.0f, a3);
}
}   // namespace f4m_1404c23f0

// @f4 0x1404c2430
// BGSStandardSoundDef::DoGetMultiResolves   bgsstandardsounddef.cpp:300
namespace f4m_1404c2440 {
class BGSStandardSoundDef;

bool BGSStandardSoundDef_DoGetMultiResolves(const BGSStandardSoundDef*)
{
    return false;
}
}   // namespace f4m_1404c2440

// @f4 0x1404c2440
// `anonymous namespace'::TestConditions   bgsstandardsounddef.cpp:42
namespace f4m_1404c2450 {
extern unsigned __int64 pPlayer;
unsigned char TESCondition_IsTrue(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned char TestConditions_f(unsigned __int64 auiArg0)
{
	if (auiArg0)
	{
	unsigned char r0 = TESCondition_IsTrue(auiArg0, pPlayer, pPlayer);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace f4m_1404c2450

// @f4 0x1404c24f0
// <lambda_3489ad1b179a5d44bf70580138f705ae>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404c2500 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3489ad1b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c2500

// @f4 0x1404c2570
// <lambda_a2b94432ef6bd8546307137fb8bd33f2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404c2580 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a2b94432_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c2580

// @f4 0x1404c2600
// <lambda_1d9efc7617cd378be793bc8485496473>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404c2610 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_1d9efc76_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404c2610

// @f4 0x1404c2620
// <lambda_1d9efc7617cd378be793bc8485496473>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404c2630 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_1d9efc76(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404c2630

// @f4 0x1404c2670
// <lambda_38ec23ed31c5a4f1b50c6341c1301c54>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404c2680 {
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

bool lambda_38ec23ed_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c2680

// @f4 0x1404c26c0
// <lambda_38ec23ed31c5a4f1b50c6341c1301c54>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404c26d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_38ec23ed(ManagedObject* const& object)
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
}   // namespace f4m_1404c26d0

// @f4 0x1404c2750
// AutoRegisterCreator<BGSStandardSoundDef,BSTCreateFactoryManager<unsigned int,BGSSoundDescriptor,8> >::AutoRegisterCreator<BGSStandardSoundDef,BSTCreateFactoryManager<unsigned int,BGSSoundDescriptor,8>   bstcreatefactory.h:124
namespace f4m_1404c2760 {
struct SoundCreatorMethods;
struct SoundCreator
{
    const SoundCreatorMethods* methods;
};

struct FactoryTable
{
    void* storage;
};

struct FactoryRegistry
{
    uint64_t registrationState;
    FactoryTable soundFactories;
};

extern const SoundCreatorMethods DAT_142c92bd8; // Base factory methods.
extern const SoundCreatorMethods DAT_142c92bf8; // Standard sound creator methods.

FactoryRegistry* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(FactoryTable* factories, const uint32_t* key, SoundCreator* const* creator);

SoundCreator* AutoRegisterCreator_ctor(SoundCreator* creator, const uint32_t& key)
{
    creator->methods = &DAT_142c92bd8;
    SoundCreator* factory = creator;
    FactoryRegistry* registry = BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl(&registry->soundFactories, &key, &factory);
    creator->methods = &DAT_142c92bf8;
    return creator;
}
}   // namespace f4m_1404c2760

// @f4 0x1404c27a0
// AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef,BGSSoundDescriptor>,BSTCreateFactoryManager<unsigned int,BGSSoundDescriptor,8> >::AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef,BG   bstfactory.h:205
namespace f4m_1404c27b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
extern const void* const DAT_142c92bd8;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// (constructor): registers the creator under its key with the BGSSoundDescriptor factory manager.
const void** AutoRegisterFactory_BGSStandardSoundDef(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c92bd8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1404c27b0

// @f4 0x1404c28d0
// AutoRegisterCreator<BGSStandardSoundDef,BSTCreateFactoryManager<unsigned int,BGSSoundDescriptor,8> >::`scalar deleting destructor'
namespace f4m_1404c28e0 {
struct MemoryManager;
class BGSSoundDescriptor;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Creator interface for a record type.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterCreator_scalar_deleting_destructor(IBSTCreator<BGSSoundDescriptor>* creator, uint8_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1)
    {
        FreeMemory(creator);
    }
    return creator;
}
}   // namespace f4m_1404c28e0

// @f4 0x1404c2920
// AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef,BGSSoundDescriptor>,BSTCreateFactoryManager<unsigned int,BGSSoundDescriptor,8> >::`scalar deleting destructor'
namespace f4m_1404c2930 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BGSSoundDescriptor>* StandardSoundDefCreator_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1404c2930

// @f4 0x1404c2970
// BSTDerivedCreator<BGSStandardSoundDef,BGSSoundDescriptor>::`scalar deleting destructor'
namespace f4m_1404c2980 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BGSSoundDescriptor>* BSTDerivedCreator_BGSStandardSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1404c2980

// @f4 0x1404c29c0
// BGSStandardSoundDef::`scalar deleting destructor'
namespace f4m_1404c29d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class BGSStandardSoundDef
{
public:
    BGSStandardSoundDef* BGSStandardSoundDef_scalar_deleting_destructor(uint32_t flags);
};

void BGSStandardSoundDef_dtor(BGSStandardSoundDef* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BGSStandardSoundDef* BGSStandardSoundDef::BGSStandardSoundDef_scalar_deleting_destructor(uint32_t flags)
{
    BGSStandardSoundDef_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1404c29d0

// @f4 0x1404c2a20
// BSISoundDescriptor::BSIPlaybackCharacteristics::`scalar deleting destructor'
namespace f4m_1404c2a30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c92ae8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSISoundDescriptor_BSIPlaybackCharacteristics_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c92ae8;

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
}   // namespace f4m_1404c2a30

// @f4 0x1404c2a70
// BGSStandardSoundDef::SoundPlaybackCharacteristics::`scalar deleting destructor'
namespace f4m_1404c2a80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c92ae8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSStandardSoundDef_SoundPlaybackCharacteristics_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c92ae8;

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
}   // namespace f4m_1404c2a80

// @f4 0x1404c2ac0
// BSTArray<BSResource::ID,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1404c2ad0 {
// vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// An entry of a resource identifier list: file, extension and directory indices.
// BSResource::ID  src: PDB 1.10.155
namespace BSResource {
    struct ID {
        unsigned int uiFile;   // +0x00
        unsigned int uiExt;    // +0x04
        unsigned int uiDir;    // +0x08
    };
}

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>  src: PDB 1.10.155
struct IDArray : BSTArrayHeapAllocator {
    BSTArrayBase base;  // size and the shared add logic
};

// The allocator callback value BSTArrayBase::AddUninitialized works through; it points
// back at the array whose element block it grows.  src: PDB 1.10.155
struct IDArrayFunctor {
    const void* vftable;
    IDArray* allocator;
};

// Appends one entry at the end of the array and returns its index.
// BSTArray<BSResource::ID, BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add(IDArray* array, BSResource::ID* amValue)
{
    unsigned int iAllocSize = array->capacity;

    IDArrayFunctor arFunctor;
    arFunctor.allocator = array;
    arFunctor.vftable = DAT_142c4a948;

    uint32_t result = array->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), iAllocSize,
        sizeof(BSResource::ID));

    BSResource::ID* entry = static_cast<BSResource::ID*>(array->data) + result;
    if (entry != nullptr) {
        entry->uiFile = amValue->uiFile;
        entry->uiExt = amValue->uiExt;
        entry->uiDir = amValue->uiDir;
    }
    return result;
}
}   // namespace f4m_1404c2ad0

// @f4 0x1404c2b30
// BSTArray<BSAudioMonitor::Request,BSTSmallArrayHeapAllocator<24> >::Add   bstarray.inl:602
namespace f4m_1404c2b40 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* Data() {
        return (capacityFlags & 0x80000000) ? static_cast<void*>(&storage) : storage.heap;
    }

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[Size];
    } storage;
};

class TESForm;

struct FormSmallArray : BSTSmallArrayHeapAllocator<0x18>, BSTArrayBase {
    uint32_t BSTArray_Add_2(TESForm* const& form);
};

// Appends form; returns its index.
uint32_t FormSmallArray::BSTArray_Add_2(TESForm* const& form) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    uint32_t index = AddUninitialized(functor, capacityFlags & 0x7fffffff, sizeof(TESForm*));
    new (&static_cast<TESForm**>(Data())[index]) TESForm*(form);
    return index;
}
}   // namespace f4m_1404c2b40

// @f4 0x1404c2ba0
// BSTDerivedCreator<BGSStandardSoundDef,BGSSoundDescriptor>::Create   bstcreatefactory.h:110
namespace f4m_1404c2bb0 {
class MemoryManager;
class BGSStandardSoundDef;
class BGSSoundDescriptor;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSStandardSoundDef* BGSStandardSoundDef_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSStandardSoundDef* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSStandardSoundDef* BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x58;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSStandardSoundDef_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404c2bb0

// @f4 0x1404c2bf0
// BSTDerivedCreator<BGSStandardSoundDef,BGSSoundDescriptor>::Destroy   bstcreatefactory.h:111
namespace f4m_1404c2c00 {
class BGSStandardSoundDef
{
public:
    virtual ~BGSStandardSoundDef();
};

class BGSStandardSoundDefCreator
{
public:
    void BSTDerivedCreator_Destroy(BGSStandardSoundDef* item);
};

void BGSStandardSoundDefCreator::BSTDerivedCreator_Destroy(BGSStandardSoundDef* item)
{
    delete item;
}
}   // namespace f4m_1404c2c00

// @f4 0x1404c2c10
// BSISoundOutputModel::GetAudibility   bsisoundoutputmodel.h:66
namespace f4m_1404c2c20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void BSISoundOutputModel_GetAudibility(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace f4m_1404c2c20

// @f4 0x1404c2c20
// BGSSoundOutput::GetMaxAudibleDistance   bgssoundoutput.h:242
namespace f4m_1404c2c30 {
struct Child
{
    virtual void unknown000();
    virtual float unknown008();
};

struct Holder
{
    uint8_t unknown000[0x28];
    Child* unknown028;
};

extern float DAT_142c48d68;

float BGSSoundOutput_GetMaxAudibleDistance(Holder* object)
{
    Child* child = object->unknown028;
    if (child != 0)
        return child->unknown008();
    return DAT_142c48d68;
}
}   // namespace f4m_1404c2c30

// @f4 0x1404c2c40
// BGSStandardSoundDef::IsLoop   bgsstandardsounddef.h:78
namespace f4m_1404c2c50 {
struct ObjectState_1404c2c50 {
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
    uint32_t flags;
};

bool BGSStandardSoundDef_IsLoop(const ObjectState_1404c2c50* state) {
    return (state->flags & 0x3800) != 0;
}
}   // namespace f4m_1404c2c50

// @f4 0x1404c2c50
// BGSStandardSoundDef::QBigRumbleSend   bgsstandardsounddef.h:224
namespace f4m_1404c2c60 {
struct Object {
    uint8_t pad0[0x50];
    uint32_t field;
};

uint32_t BGSStandardSoundDef_QBigRumbleSend(Object* obj)
{
    uint8_t high = (uint8_t)(obj->field >> 28);
    return high & 0xf;
}
}   // namespace f4m_1404c2c60

// @f4 0x1404c2c60
// BGSSoundDescriptor::QCategory   bgssounddescriptor.h:105
namespace f4m_1404c2c70 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSSoundDescriptor_QCategory(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c2c70

// @f4 0x1404c2c70
// BGSStandardSoundDef::QFlags   bgsstandardsounddef.h:72
namespace f4m_1404c2c80 {
struct Object_1404c2c80
{
    uint8_t unk00[0x50];
    uint32_t value; // 0x50
};

// Returns the 32-bit field at offset 0x50.
uint32_t BGSStandardSoundDef_QFlags(const Object_1404c2c80* object)
{
    return object->value;
}
}   // namespace f4m_1404c2c80

// @f4 0x1404c2c80
// BGSStandardSoundDef::QOutputModel   bgsstandardsounddef.h:51
namespace f4m_1404c2c90 {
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
    void* unk48;
};

void* BGSStandardSoundDef_QOutputModel(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1404c2c90

// @f4 0x1404c2c90
// BGSStandardSoundDef::QSidechainSend   bgsstandardsounddef.h:226
namespace f4m_1404c2ca0 {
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
    uint16_t unk50;
    uint8_t unk52;
};

unsigned int BGSStandardSoundDef_QSidechainSend(UnkObject* self) {
    return self->unk52;
}
}   // namespace f4m_1404c2ca0

// @f4 0x1404c2ca0
// BGSStandardSoundDef::QSmallRumbleSend   bgsstandardsounddef.h:225
namespace f4m_1404c2cb0 {
struct Record_1404c2cb0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned short unk50;
    unsigned char unk52;
    unsigned char flags;
};

unsigned int BGSStandardSoundDef_QSmallRumbleSend(const Record_1404c2cb0* record)
{
    return record->flags & 0x0fu;
}
}   // namespace f4m_1404c2cb0

// @f4 0x1429d0930
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d0940 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d0940

// @f4 0x1429d0950
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d0960 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d0960

// @f4 0x1429d0970
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d0980 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d0980

// @f4 0x1429d0980
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d0990 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d0990

// @f4 0x1429d09a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d09b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d09b0

// @f4 0x1429d09c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d09d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d09d0

// @f4 0x1429d09e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d09f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d09f0

// @f4 0x1429d0a00
// `anonymous namespace'::`dynamic initializer for 'registerBGSSoundDescriptorStandard''   bgsstandardsounddef.cpp:35
namespace f4m_1429d0a10 {
extern uint32_t DAT_1459d9c30;
extern void* DAT_1459d9c58;
extern char DAT_142c92bd8;
extern char DAT_142c92bf8;
extern char destroy_registerBGSSoundDescriptorStandard;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash(Registry* registry);
int atexit_f(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSSoundDescriptorStandard() {
    if (DAT_1459d9c30 == 0) {
        BSCRC32_GenerateCRC(&DAT_1459d9c30, "BGSStandardSoundDef", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1459d9c30;
        DAT_1459d9c58 = &DAT_142c92bd8;
        void* factory = &DAT_1459d9c58;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash(registry);
        }
    }
    DAT_1459d9c58 = &DAT_142c92bf8;
    return atexit_f(&destroy_registerBGSSoundDescriptorStandard);
}
}   // namespace f4m_1429d0a10

// @f4 0x1429d0b00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d0b10 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d9c74;
extern "C" float DAT_1459d9c78;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d9c74 = v;
    DAT_1459d9c78 = v;
}
}   // namespace f4m_1429d0b10

// @f4 0x1429d0b30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d0b40 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d9c64;
extern "C" float DAT_1459d9c68;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d9c64 = v;
    DAT_1459d9c68 = v;
}
}   // namespace f4m_1429d0b40

// @f4 0x142b6bfe0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6bff0 {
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
void DestroyNiPtrArray_142b6bff0() {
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
}   // namespace f4m_142b6bff0

// @f4 0x142b6c070
// `anonymous namespace'::`dynamic atexit destructor for 'registerBGSSoundDescriptorStandard''
namespace f4m_142b6c080 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c6c318;
extern void* DAT_1459d9c58;

void destroy_registerBGSSoundDescriptorStandard_2()
{
    DAT_1459d9c58 = &DAT_142c6c318;
}
}   // namespace f4m_142b6c080
