#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include <new>

// @f4 0x140fa1050
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa1060 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140fa1060

// @f4 0x140fa10a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa10b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fa10b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fa10b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fa10b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140fa10b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140fa10b0** item)
{
    EntryManager140fa10b0* manager = DAT_1458cd0a0;
    Entry140fa10b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fa10b0

// @f4 0x140fa1660
// FootIKUtils::SetPositionUsingCastResults   footikutils.cpp:268
namespace f4m_140fa1670 {
struct FUN_140fa1670_Point {
    float x;
    float y;
    float z;
};

struct FUN_140fa1670_Reference {
    char unknown0[0x300];
    uint32_t flags;
};

struct FUN_140fa1670_Object {
    char unknown0[0xd8];
    float height;

    void FootIKUtils_SetPositionUsingCastResults(const FUN_140fa1670_Point* position);
};

FUN_140fa1670_Reference* Actor_GetCharController(FUN_140fa1670_Object* object);
void BGSFootIkRaycastInterfaceDB_GetCastResults(void* manager, FUN_140fa1670_Object* object, bool* result);
void TESObjectREFR_SetLocationOnReference(FUN_140fa1670_Object* object, FUN_140fa1670_Point* position);

extern void* DAT_1459d7600;

// Applies the position, replacing its height with the object's own unless the reference opts out.
void FUN_140fa1670_Object::FootIKUtils_SetPositionUsingCastResults(const FUN_140fa1670_Point* position)
{
    FUN_140fa1670_Point point;
    point.x = position->x;
    point.y = position->y;
    point.z = position->z;
    FUN_140fa1670_Reference* reference = Actor_GetCharController(this);
    bool opted = reference ? ((reference->flags >> 0x11) & 1) != 0 : false;
    if (!opted) {
        bool found = false;
        BGSFootIkRaycastInterfaceDB_GetCastResults(DAT_1459d7600, this, &found);
        if (found) {
            point.z = height;
        }
    }
    TESObjectREFR_SetLocationOnReference(this, &point);
}
}   // namespace f4m_140fa1670

// @f4 0x140fa1700
// <lambda_00973156bc92917fe57a4944f6280dd0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa1710 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_00973156_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa1710

// @f4 0x140fa1780
// <lambda_0405c5394d14ea121cbea66434b2040d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa1790 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0405c539_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa1790

// @f4 0x140fa1810
// <lambda_b4af17876ee6282d90848eb0d88fab93>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa1820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b4af1787_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa1820

// @f4 0x140fa1860
// <lambda_b4af17876ee6282d90848eb0d88fab93>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa1870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b4af1787(ManagedObject* const& object)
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
}   // namespace f4m_140fa1870

// @f4 0x140fa18e0
// <lambda_0ef3ee0aa1584220c96fa9ee09f6cb36>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa18f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0ef3ee0a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fa18f0

// @f4 0x140fa1900
// <lambda_0ef3ee0aa1584220c96fa9ee09f6cb36>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa1910 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_0ef3ee0a(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fa1910

// @f4 0x140fa1970
// BSAnimationGraphManager::VisitActiveGraph<AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor> >   bsanimationgraphmanager.h:183
namespace f4m_140fa1980 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();
void** BShkbAnimationGraph_GetGraphTypeImpl(void* entry) throw();
void FootIKUtils_FootIKUtilFunctor_op_call(void* target, void* entry) throw();

extern void* BShkbAnimationGraph_GraphTypeName;

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedThreadContext() { etMemContextS = saved; }
    uint32_t saved;
};

// A one-slot small array of entry pointers (inline storage while the top capacity bit is set).
struct EntrySmallArray140fa1980 {
    uint32_t capacity;
    union {
        void** heapData;
        void* localData[1];
    };
    BSTArrayBase count;

    void** GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct EntryQueue140fa1980 {
    char pad00[0x40];
    EntrySmallArray140fa1980 entries;
    char pad58[0xc8 - 0x58];
    BSSpinLock lock;
    char padD0[0x8];
    uint32_t currentIndex;
};

// src: reasoned name (passes the current queue entry to the target when it is of the expected type)
void ProcessCurrentEntry_140fa1980(EntryQueue140fa1980* queue, void** target)
{
    ScopedThreadContext context(0x73);
    BSAutoLock guard(&queue->lock);
    uint32_t index = queue->currentIndex;
    if (index < queue->entries.count.size) {
        void** slot = &queue->entries.GetData()[index];
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            FootIKUtils_FootIKUtilFunctor_op_call(*target, *slot);
    }
}
}   // namespace f4m_140fa1980

// @f4 0x140fa1b10
// AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor>::operator()   animationsystemutils_visitor.h:38
namespace f4m_140fa1b20 {
struct UnkTyped_140fa1b20
{
    void* type;  // 00
};

struct UnkOwner_140fa1b20
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140fa1b20* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int FootIKUtils_FootIKUtilFunctor_op_call(void* handler, void* object, UnkTyped_140fa1b20* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call(UnkOwner_140fa1b20* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140fa1b20* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = FootIKUtils_FootIKUtilFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140fa1b20

// @f4 0x142ab42b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab42c0 {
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
}   // namespace f4m_142ab42c0

// @f4 0x142ab42e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab42f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab42f0

// @f4 0x142ab42f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab4300 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab4300

// @f4 0x142ab4300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab4310 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab4310

// @f4 0x142ab4310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab4320 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab4320

// @f4 0x142ab4320
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab4330 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab4330

// @f4 0x142ab4340
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab4350 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab4350

// @f4 0x142ab4360
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab4370 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab4370

// @f4 0x142ab4370
// FootIKUtils::`dynamic initializer for 'WorldFromModelFeedbackGainSC''   footikutils.cpp:34
namespace f4m_142ab4380 {
class BSFixedString;

extern BSFixedString WorldFromModelFeedbackGainSC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void FootIKUtils_destroy_WorldFromModelFeedbackGainSC();

// src: The initializer's string literal supplies the name.
void InitializeMWorldFromModelFeedbackGainFixedString()
{
    BSFixedString_ctor(&WorldFromModelFeedbackGainSC_f, "m_worldFromModelFeedbackGain");
    atexit_f(FootIKUtils_destroy_WorldFromModelFeedbackGainSC);
}
}   // namespace f4m_142ab4380

// @f4 0x142ab43a0
// FootIKUtils::`dynamic initializer for 'alignWithGroundRotationNameSC''   footikutils.cpp:30
namespace f4m_142ab43b0 {
class BSFixedString;

extern BSFixedString alignWithGroundRotationNameSC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void FootIKUtils_destroy_alignWithGroundRotationNameSC();

// src: The initializer's string literal supplies the name.
void InitializeMAlignWithGroundRotationFixedString()
{
    BSFixedString_ctor(&alignWithGroundRotationNameSC_f, "m_alignWithGroundRotation");
    atexit_f(FootIKUtils_destroy_alignWithGroundRotationNameSC);
}
}   // namespace f4m_142ab43b0

// @f4 0x142ab43d0
// FootIKUtils::`dynamic initializer for 'bFootIKFeedback''   footikutils.cpp:147
namespace f4m_142ab43e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting FootIKUtils_bFootIKFeedback;   // INISetting "bFootIKFeedback:Animation"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void FootIKUtils_destroy_bFootIKFeedback();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFootIKFeedback:Animation": registers it with the INISettingCollection.
// src: STRING "bFootIKFeedback:Animation" (the key of the setting at FootIKUtils_bFootIKFeedback)
void InitINISetting_bFootIKFeedback_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&FootIKUtils_bFootIKFeedback);
    etMemContextS = uiSaved;
    atexit_f(FootIKUtils_destroy_bFootIKFeedback);
}
}   // namespace f4m_142ab43e0

// @f4 0x142ab4430
// FootIKUtils::`dynamic initializer for 'errorOutTranslationNameSC''   footikutils.cpp:31
namespace f4m_142ab4440 {
class BSFixedString;

extern BSFixedString errorOutTranslationNameSC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void FootIKUtils_destroy_errorOutTranslationNameSC();

// src: The initializer's string literal supplies the name.
void InitializeMErrorOutTranslationFixedString()
{
    BSFixedString_ctor(&errorOutTranslationNameSC_f, "m_errorOutTranslation");
    atexit_f(FootIKUtils_destroy_errorOutTranslationNameSC);
}
}   // namespace f4m_142ab4440

// @f4 0x142ab4460
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab4470 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab4470

// @f4 0x142ab4480
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab4490 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab4490

// @f4 0x142ab44a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab44b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab44b0

// @f4 0x142ab44c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab44d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab44d0

// @f4 0x142ab44e0
// FootIKUtils::`dynamic initializer for 'footIKPlantedGainSC''   footikutils.cpp:33
namespace f4m_142ab44f0 {
class BSFixedString;

extern BSFixedString footIKPlantedGainSC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void FootIKUtils_destroy_footIKPlantedGainSC();

// src: The initializer's string literal supplies the name.
void InitializeFikFootplantedgainFixedString()
{
    BSFixedString_ctor(&footIKPlantedGainSC_f, "fik_footplantedgain");
    atexit_f(FootIKUtils_destroy_footIKPlantedGainSC);
}
}   // namespace f4m_142ab44f0

// @f4 0x142ab4510
// FootIKUtils::`dynamic initializer for 'humanoidFootIKDisableNameSC''   footikutils.cpp:32
namespace f4m_142ab4520 {
class BSFixedString;

extern BSFixedString humanoidFootIKDisableNameSC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void FootIKUtils_destroy_humanoidFootIKDisableNameSC();

// src: The initializer's string literal supplies the name.
void InitializeBHumanoidFootIKDisableFixedString()
{
    BSFixedString_ctor(&humanoidFootIKDisableNameSC_f, "bHumanoidFootIKDisable");
    atexit_f(FootIKUtils_destroy_humanoidFootIKDisableNameSC);
}
}   // namespace f4m_142ab4520

// @f4 0x142ab4540
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab4550 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6b84;
extern float DAT_145ad6b88;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6b84 = fBS2HkScaleSC_f;
    DAT_145ad6b88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab4550

// @f4 0x142ab4570
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab4580 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6b74;
extern float DAT_145ad6b78;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6b74 = fHk2BSScaleSC;
    DAT_145ad6b78 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab4580

// @f4 0x142be8140
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8150 {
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
void DestroyNiPtrArray_142be8150() {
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
}   // namespace f4m_142be8150

// @f4 0x142be81a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be81b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be81b0

// @f4 0x142be81b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be81c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be81c0

// @f4 0x142be81c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be81d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be81d0

// @f4 0x142be81d0
// FootIKUtils::`dynamic atexit destructor for 'WorldFromModelFeedbackGainSC''
namespace f4m_142be81e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorldFromModelFeedbackGainSC_f;
void BSFixedString_dtor(void *object);

void FootIKUtils_destroy_WorldFromModelFeedbackGainSC() { BSFixedString_dtor(&WorldFromModelFeedbackGainSC_f); }
}   // namespace f4m_142be81e0

// @f4 0x142be81e0
// FootIKUtils::`dynamic atexit destructor for 'alignWithGroundRotationNameSC''
namespace f4m_142be81f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char alignWithGroundRotationNameSC_f;
void BSFixedString_dtor(void *object);

void FootIKUtils_destroy_alignWithGroundRotationNameSC() { BSFixedString_dtor(&alignWithGroundRotationNameSC_f); }
}   // namespace f4m_142be81f0

// @f4 0x142be81f0
// FootIKUtils::`dynamic atexit destructor for 'bFootIKFeedback''
namespace f4m_142be8200 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* FootIKUtils_bFootIKFeedback;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bFootIKFeedback:Animation" (the key of the setting at FootIKUtils_bFootIKFeedback)
void DestroyINISetting_bFootIKFeedback_Animation()
{
	FootIKUtils_bFootIKFeedback = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&FootIKUtils_bFootIKFeedback));
	Setting_dtor(&FootIKUtils_bFootIKFeedback);
}
}   // namespace f4m_142be8200

// @f4 0x142be8230
// FootIKUtils::`dynamic atexit destructor for 'errorOutTranslationNameSC''
namespace f4m_142be8240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char errorOutTranslationNameSC_f;
void BSFixedString_dtor(void *object);

void FootIKUtils_destroy_errorOutTranslationNameSC() { BSFixedString_dtor(&errorOutTranslationNameSC_f); }
}   // namespace f4m_142be8240

// @f4 0x142be8240
// FootIKUtils::`dynamic atexit destructor for 'footIKPlantedGainSC''
namespace f4m_142be8250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char footIKPlantedGainSC_f;
void BSFixedString_dtor(void *object);

void FootIKUtils_destroy_footIKPlantedGainSC() { BSFixedString_dtor(&footIKPlantedGainSC_f); }
}   // namespace f4m_142be8250

// @f4 0x142be8250
// FootIKUtils::`dynamic atexit destructor for 'humanoidFootIKDisableNameSC''
namespace f4m_142be8260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char humanoidFootIKDisableNameSC_f;
void BSFixedString_dtor(void *object);

void FootIKUtils_destroy_humanoidFootIKDisableNameSC() { BSFixedString_dtor(&humanoidFootIKDisableNameSC_f); }
}   // namespace f4m_142be8260
