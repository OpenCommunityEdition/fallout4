#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1400371b0
// BGSRetargetOnDeleteExtraData::BGSRetargetOnDeleteExtraData   bgsretargetondeleteextradata.cpp:17
namespace f4m_1400371b0 {
extern "C" void NiExtraData_ctor(void* a);

class BGSRetargetOnDeleteExtraData {
public:
    virtual void dummy() {}
    char pad[0x1d];
};

BGSRetargetOnDeleteExtraData* BGSRetargetOnDeleteExtraData_ctor(BGSRetargetOnDeleteExtraData* self, uint32_t* src)
{
    NiExtraData_ctor(self);
    self->BGSRetargetOnDeleteExtraData::BGSRetargetOnDeleteExtraData();
    *(uint32_t*)((char*)self + 0x18) = *src;
    *(uint8_t*)((char*)self + 0x1c) = 1;
    return self;
}
}   // namespace f4m_1400371b0

// @f4 0x140037270
// BGSRetargetOnDeleteExtraData::IsStreamable   bgsretargetondeleteextradata.cpp:33
namespace f4m_140037270 {
// Always false (a trivial override).
bool BGSRetargetOnDeleteExtraData_IsStreamable()
{
    return false;
}
}   // namespace f4m_140037270

// @f4 0x140037280
// BGSRetargetOnDeleteExtraData::IsCloneable   bgsretargetondeleteextradata.cpp:39
namespace f4m_140037280 {
// Always false (a trivial override).
bool BGSRetargetOnDeleteExtraData_IsCloneable()
{
    return false;
}
}   // namespace f4m_140037280

// @f4 0x140037290
// BGSRetargetOnDeleteExtraData::SkipRetarget   bgsretargetondeleteextradata.cpp:44
namespace f4m_140037290 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1C;
};

void BGSRetargetOnDeleteExtraData_SkipRetarget(UnkObject* self) {
    self->unk1C = 0;
}
}   // namespace f4m_140037290

// @f4 0x1400372a0
// <lambda_2e980f48073e521cd1e9b0575326aa97>::<lambda_2e980f48073e521cd1e9b0575326aa97>   bsqueuedresourcecollection.h:216
namespace f4m_1400372a0 {
// Copies one 32-bit value into another and hands back the destination.
uint32_t* lambda_2e980f48_ctor(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}
}   // namespace f4m_1400372a0

// @f4 0x1400372b0
// <lambda_2e980f48073e521cd1e9b0575326aa97>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400372b0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_2e980f48_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400372b0

// @f4 0x140037330
// <lambda_82cea1b7a886aa017acfceee940f69aa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140037330 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_82cea1b7_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140037330

// @f4 0x1400373c0
// <lambda_592140a07846ca3e5f128d9b97b04ab8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400373c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_592140a0_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400373c0

// @f4 0x140037410
// <lambda_592140a07846ca3e5f128d9b97b04ab8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140037410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_592140a0(ManagedObject* const& object)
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
}   // namespace f4m_140037410

// @f4 0x140037490
// <lambda_f082f16a35512ba1732e27e576c2491a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140037490 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_f082f16a_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140037490

// @f4 0x1400374b0
// <lambda_f082f16a35512ba1732e27e576c2491a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400374b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f082f16a(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400374b0

// @f4 0x1400374e0
// BGSRetargetOnDeleteExtraData::`scalar deleting destructor'
namespace f4m_1400374e0 {
class BGSRetargetOnDeleteExtraData {
public:
    void* BGSRetargetOnDeleteExtraData_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSRetargetOnDeleteExtraData_dtor(void* object);

void* BGSRetargetOnDeleteExtraData::BGSRetargetOnDeleteExtraData_scalar_deleting_destructor(unsigned int flags)
{
    BGSRetargetOnDeleteExtraData_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400374e0

// @f4 0x140037540
// NiExtraData::GetRTTI   niextradata.h:36
namespace f4m_140037540 {
extern uint8_t NiExtraData_ms_RTTI[];

// Returns the address of a static object.
void* NiExtraData_GetRTTI()
{
    return NiExtraData_ms_RTTI;
}
}   // namespace f4m_140037540

// @f4 0x140037550
// NiObject::IsBhkBlendCollisionObject   niobject.h:152
namespace f4m_140037550 {
// Default for slot 22 of the NiObject vtable (shared by many Ni classes that do not override it):
// returns a null result.
// Real name unknown: the slot's name is not confirmed, so the address name is kept.
void* NiObject_IsBhkBlendCollisionObject()
{
    return 0;
}
}   // namespace f4m_140037550

// @f4 0x140037560
// NiObject::IsBhkLimitedHingeConstraint   niobject.h:152
namespace f4m_140037560 {
// Default for slot 24 of the NiObject vtable (shared by many Ni classes that do not override it):
// returns a null result.
// Real name unknown: the slot's name is not confirmed, so the address name is kept.
void* NiObject_IsBhkLimitedHingeConstraint()
{
    return 0;
}
}   // namespace f4m_140037560

// @f4 0x140037570
// NiObject::IsBhkNiCollisionObject   niobject.h:152
namespace f4m_140037570 {
// BGSRetargetOnDeleteExtraData virtual slot 21: returns zero. // src: RTTI (owner in pack.json)

int ReturnZero()
{
    return 0;
}
}   // namespace f4m_140037570

// @f4 0x140037580
// NiObject::IsBhkRigidBody   niobject.h:152
namespace f4m_140037580 {
// BGSRetargetOnDeleteExtraData virtual slot 23: returns zero. // src: RTTI (owner in pack.json)

int ReturnZero_140037580()
{
    return 0;
}
}   // namespace f4m_140037580

// @f4 0x140037590
// NiObject::IsDynamicTriShape   niobject.h:152
namespace f4m_140037590 {
// BGSRetargetOnDeleteExtraData virtual slot 11: returns zero. // src: RTTI (owner in pack.json)

int ReturnZero_140037590()
{
    return 0;
}
}   // namespace f4m_140037590

// @f4 0x1400375a0
// NiObject::IsFadeNode   niobject.h:152
namespace f4m_1400375a0 {
// Reports no inherited value for the retarget-on-delete extra data.
int NiObject_IsFadeNode() { return 0; }
}   // namespace f4m_1400375a0

// @f4 0x1400375b0
// NiObject::IsGeometry   niobject.h:152
namespace f4m_1400375b0 {
// Returns zero.
int NiObject_IsGeometry() { return 0; }
}   // namespace f4m_1400375b0

// @f4 0x1400375c0
// NiObject::IsLight   niobject.h:152
namespace f4m_1400375c0 {
// Returns zero.
int NiObject_IsLight() { return 0; }
}   // namespace f4m_1400375c0

// @f4 0x1400375d0
// NiObject::IsLinesGeom   niobject.h:152
namespace f4m_1400375d0 {
// src: RTTI. BGSRetargetOnDeleteExtraData is not in the shared headers yet;
// declare only the virtual this unit defines.
class BGSRetargetOnDeleteExtraData {
public:
    virtual int NiObject_IsLinesGeom();
};

// Default stub: returns zero.
int BGSRetargetOnDeleteExtraData::NiObject_IsLinesGeom()
{
    return 0;
}
}   // namespace f4m_1400375d0

// @f4 0x1400375e0
// NiObject::IsMultiBoundNode   niobject.h:152
namespace f4m_1400375e0 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot 7 of BGSRetargetOnDeleteExtraData: the data has nothing to release
// when it is deleted.
uint32_t NiObject_IsMultiBoundNode(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_1400375e0

// @f4 0x1400375f0
// NiObject::IsNiGeometry   niobject.h:152
namespace f4m_1400375f0 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot 14 of BGSRetargetOnDeleteExtraData: no extra data is attached to
// this object.
uint32_t NiObject_IsNiGeometry(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_1400375f0

// @f4 0x140037600
// NiObject::IsNiTriBasedGeom   niobject.h:152
namespace f4m_140037600 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t NiObject_IsNiTriBasedGeom(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_140037600

// @f4 0x140037610
// NiObject::IsNiTriShape   niobject.h:152
namespace f4m_140037610 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t NiObject_IsNiTriShape(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_140037610

// @f4 0x140037620
// NiObject::IsNode   niobject.h:152
namespace f4m_140037620 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t NiObject_IsNode(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_140037620

// @f4 0x140037630
// NiObject::IsNode   niobject.h:152
namespace f4m_140037630 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t NiObject_IsNode_2(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_140037630

// @f4 0x140037640
// NiObject::IsParticleSystem   niobject.h:152
namespace f4m_140037640 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t NiObject_IsParticleSystem(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_140037640

// @f4 0x140037650
// NiObject::IsParticlesGeom   niobject.h:152
namespace f4m_140037650 {
// Returns zero.
int NiObject_IsParticlesGeom() { return 0; }
}   // namespace f4m_140037650

// @f4 0x140037660
// NiObject::IsSegmentedTriShape   niobject.h:152
namespace f4m_140037660 {
// Returns zero.
int NiObject_IsSegmentedTriShape() { return 0; }
}   // namespace f4m_140037660

// @f4 0x140037670
// NiObject::IsSubIndexTriShape   niobject.h:152
namespace f4m_140037670 {
// Returns zero.
int NiObject_IsSubIndexTriShape() { return 0; }
}   // namespace f4m_140037670

// @f4 0x140037680
// NiObject::IsSwitchNode   niobject.h:152
namespace f4m_140037680 {
// Returns zero.
int NiObject_IsSwitchNode() { return 0; }
}   // namespace f4m_140037680

// @f4 0x140037690
// NiObject::IsTriShape   niobject.h:152
namespace f4m_140037690 {
// Returns zero.
int NiObject_IsTriShape() { return 0; }
}   // namespace f4m_140037690

// @f4 0x1400376a0
// NiObject::IsTriStrips   niobject.h:152
namespace f4m_1400376a0 {
// Returns zero.
int NiObject_IsTriStrips() { return 0; }
}   // namespace f4m_1400376a0

// @f4 0x1400376b0
// NiObject::IsbhkNPCollisionObject   niobject.h:152
namespace f4m_1400376b0 {
// Returns zero.
int NiObject_IsbhkNPCollisionObject() { return 0; }
}   // namespace f4m_1400376b0

// @f4 0x1400376c0
// NiExtraData::KeepForExport   niextradata.h:56
namespace f4m_1400376c0 {
// Always false (a trivial override).
bool NiExtraData_KeepForExport()
{
    return false;
}
}   // namespace f4m_1400376c0

// @f4 0x1400376d0
// NiExtraData::KeepForExporterOnly   niextradata.h:62
namespace f4m_1400376d0 {
class NiExtraData;

// src: RTTI and CommonLibF4 declaration order, NiExtraData::KeepForExporterOnly, slot 0x29.
extern "C" bool NiExtraData_KeepForExporterOnly(const NiExtraData*)
{
    return false;
}
}   // namespace f4m_1400376d0

// @f4 0x1429a2280
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a2290 {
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
}   // namespace f4m_1429a2290

// @f4 0x1429a22b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a22c0 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a22c0

// @f4 0x1429a22c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a22d0 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a22d0

// @f4 0x1429a22d0
// `dynamic initializer for 'BGSRetargetOnDeleteExtraData::RetargetExtraName''   bgsretargetondeleteextradata.cpp:13
namespace f4m_1429a22e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BSFixedString_ctor(void* object, const char* name);
int atexit_f(void* destructor);

extern unsigned char BGSRetargetOnDeleteExtraData_RetargetExtraName[];
extern unsigned char destroy_RetargetExtraName[];

void init_RetargetExtraName()
{
    BSFixedString_ctor(BGSRetargetOnDeleteExtraData_RetargetExtraName, "BGSRetargetOnDeleteExtra");
    atexit_f(destroy_RetargetExtraName);
}
}   // namespace f4m_1429a22e0

// @f4 0x1429a2300
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a2310 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a2310

// @f4 0x142b52500
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b52510 {
// The destructor of a static array of handle entries, written out as the function the compiler generates,
// because the checker binds only placeholders: it releases the entries from the last to the first.


class BSHandleRefObject  // src: RTTI
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;  // low 10 bits: references; bit 10: a handle is active
};

class HandleEntry
{
public:
    ~HandleEntry()
    {
        BSHandleRefObject* released = object;
        if (released && (_InterlockedDecrement(&released->refCount) & 0x3FF) == 0)
            released->DeleteThis();
    }

    unsigned int bits;
    unsigned char unknown004[4];
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[0x200000];

void destroy_HandleEntries()
{
    HandleEntry* entry = BSPointerHandleManager_HandleEntries + 0x200000;
    for (int count = 0x1FFFFF; count >= 0; --count)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142b52510

// @f4 0x142b52560
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b52570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b52570

// @f4 0x142b52570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b52580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b52580

// @f4 0x142b52580
// `dynamic atexit destructor for 'BGSRetargetOnDeleteExtraData::RetargetExtraName''
namespace f4m_142b52590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRetargetOnDeleteExtraData_RetargetExtraName;
void BSFixedString_dtor(void *object);

void destroy_RetargetExtraName_2() { BSFixedString_dtor(&BGSRetargetOnDeleteExtraData_RetargetExtraName); }
}   // namespace f4m_142b52590
