#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1404ba0f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404ba100 {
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
}   // namespace f4m_1404ba100

// @f4 0x1404ba140
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404ba150 {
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
}   // namespace f4m_1404ba150

// @f4 0x1404ba190
// BGSMusicTrack::TestCanPlay   bgsmusictrack.cpp:45
namespace f4m_1404ba1a0 {
// Tells whether the music track may play: true without conditions; else its conditions evaluated on the player,
// false when there is no player.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESObjectREFR;
class PlayerCharacter;
extern PlayerCharacter* pPlayer;   // PlayerCharacter::singleton (src: CommonLibF4 PlayerCharacter.h, id 303410)

class PlayerCharacter
{
public:
    static PlayerCharacter* GetSingleton() { return pPlayer; }   // src: CommonLibF4 PlayerCharacter.h
};

class TESCondition
{
public:
    bool TESCondition_IsTrue(PlayerCharacter* actionRef, PlayerCharacter* targetRef);   // TESCondition::IsTrue (src: CommonLibF4 id 1275731)
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack
{
public:
    bool BGSMusicTrack_TestCanPlay();

    unsigned char unknown000[0x10];
    TESCondition* conditions;
};

bool BGSMusicTrack::BGSMusicTrack_TestCanPlay()
{
    if (conditions)
    {
        PlayerCharacter* player = PlayerCharacter::GetSingleton();
        if (player)
            return conditions->TESCondition_IsTrue(player, player);
        return false;
    }
    return true;
}
}   // namespace f4m_1404ba1a0

// @f4 0x1404ba1c0
// BGSMusicTrack::BGSMusicTrack   bgsmusictrack.cpp:33
namespace f4m_1404ba1d0 {
struct RC { virtual ~RC(); unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct BGSMusicTrack : RC { virtual ~BGSMusicTrack(); void* m10; BGSMusicTrack(); };
// src: RTTI
BGSMusicTrack::BGSMusicTrack() : m10(0) {}
}   // namespace f4m_1404ba1d0

// @f4 0x1404ba1e0
// BGSMusicTrack::~BGSMusicTrack   bgsmusictrack.cpp:38
namespace f4m_1404ba1f0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c91158[];
extern void* DAT_142c910f8[];
void TESCondition_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

void BGSMusicTrack_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u10;
	apThis->pVtable = DAT_142c91158;
	if (v0)
	{
	TESCondition_dtor(v0);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->pVtable = DAT_142c910f8;
	return;
	}
	apThis->pVtable = DAT_142c910f8;
}
}   // namespace f4m_1404ba1f0

// @f4 0x1404ba270
// BGSMusicTrack::InitItem   bgsmusictrack.cpp:64
namespace f4m_1404ba280 {
struct Part;
void TESCondition_InitItem(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSMusicTrack_InitItem();
};

// Hands the part on when there is one.
void Owner::BGSMusicTrack_InitItem()
{
    if (part)
        TESCondition_InitItem(part);
}
}   // namespace f4m_1404ba280

// @f4 0x1404ba290
// BGSMusicTrack::IsConditionChunk   bgsmusictrack.cpp:73
namespace f4m_1404ba2a0 {
bool BGSMusicTrack_IsConditionChunk(void*, uint32_t value2)
{
    return value2 == 0x43544943;
}
}   // namespace f4m_1404ba2a0

// @f4 0x1404ba2a0
// BGSMusicTrack::LoadConditions   bgsmusictrack.cpp:80
namespace f4m_1404ba2b0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void TESCondition_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 TESCondition_ctor(unsigned __int64);
void TESCondition_LoadCompact(unsigned __int64, unsigned __int64);

void BGSMusicTrack_LoadConditions(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	TESCondition_dtor(v0);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(8, 0, false);
	unsigned __int64 v1;
	v1 = r4;
	if (r4)
	{
	unsigned __int64 r5 = TESCondition_ctor(r4);
	v1 = r5;
	}
	apThis->u10 = v1;
	TESCondition_LoadCompact(v1, auiArg1);
}
}   // namespace f4m_1404ba2b0

// @f4 0x1404ba370
// <lambda_766b035d9fac26fe50d46206a1f39811>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404ba380 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_766b035d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404ba380

// @f4 0x1404ba3f0
// <lambda_7f5159c2d97b9c9f78d0a2eb62b01900>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404ba400 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7f5159c2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404ba400

// @f4 0x1404ba480
// <lambda_a4c23fed8f181eae0b9f90158d90ff9b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404ba490 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_a4c23fed_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404ba490

// @f4 0x1404ba4a0
// <lambda_a4c23fed8f181eae0b9f90158d90ff9b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404ba4b0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_a4c23fed(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404ba4b0

// @f4 0x1404ba4f0
// <lambda_fed41dad5186aead85ffd89d76f7d6a7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404ba500 {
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

bool lambda_fed41dad_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404ba500

// @f4 0x1404ba540
// <lambda_fed41dad5186aead85ffd89d76f7d6a7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404ba550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fed41dad(ManagedObject* const& object)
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
}   // namespace f4m_1404ba550

// @f4 0x1404ba5d0
// BGSMusicTrack::`scalar deleting destructor'
namespace f4m_1404ba5e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSMusicTrack_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMusicTrack_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSMusicTrack_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404ba5e0

// @f4 0x1404ba630
// BSIMusicTrack::`scalar deleting destructor'
namespace f4m_1404ba640 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c910f8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSIMusicTrack_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c910f8;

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
}   // namespace f4m_1404ba640

// @f4 0x1404ba680
// BSIMusicTrack::TestCanPlay   bsimusictrack.h:77
namespace f4m_1404ba690 {
class BSIMusicTrack;

bool BSIMusicTrack_TestCanPlay(const BSIMusicTrack*)
{
    return true;
}
}   // namespace f4m_1404ba690

// @f4 0x1429d04f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d0500 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d0500

// @f4 0x1429d0510
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d0520 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d0520

// @f4 0x1429d0530
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d0540 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d0540

// @f4 0x1429d0540
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d0550 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d0550

// @f4 0x1429d0560
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d0570 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d0570

// @f4 0x1429d0580
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d0590 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d0590

// @f4 0x1429d05a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d05b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d05b0

// @f4 0x1429d05c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d05d0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d9bc4;
extern "C" float DAT_1459d9bc8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d9bc4 = v;
    DAT_1459d9bc8 = v;
}
}   // namespace f4m_1429d05d0

// @f4 0x1429d05f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d0600 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d9bb4;
extern "C" float DAT_1459d9bb8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d9bb4 = v;
    DAT_1459d9bb8 = v;
}
}   // namespace f4m_1429d0600

// @f4 0x142b6bd80
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6bd90 {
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
void DestroyNiPtrArray_142b6bd90() {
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
}   // namespace f4m_142b6bd90
