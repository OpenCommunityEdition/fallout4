#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140cd7ad0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cd7ae0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cd7ae0

// @f4 0x140cd7b20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cd7b30 {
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
}   // namespace f4m_140cd7b30

// @f4 0x140cd7b70
// BGSReconstructFormsInAllFilesMap::BGSReconstructFormsInAllFilesMap   bgsreconstructformsinallfilesmap.cpp:20
namespace f4m_140cd7b80 {
void BGSConstructFormsInAllFilesMap_ctor(void* apThis);

void* BGSReconstructFormsInAllFilesMap_ctor(void* apThis)
{
	BGSConstructFormsInAllFilesMap_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140cd7b80

// @f4 0x140cd7b90
// BGSReconstructFormsInAllFilesMap::~BGSReconstructFormsInAllFilesMap   bgsreconstructformsinallfilesmap.cpp:24
namespace f4m_140cd7ba0 {
void BGSConstructFormsInAllFilesMap_dtor();

void BGSReconstructFormsInAllFilesMap_dtor(void)
{
    BGSConstructFormsInAllFilesMap_dtor();
    return;
}
}   // namespace f4m_140cd7ba0

// @f4 0x140cd7ba0
// BGSReconstructFormsInAllFilesMap::ReconstructForms   bgsreconstructformsinallfilesmap.cpp:30
namespace f4m_140cd7bb0 {
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;   // thread flags

struct ScopedThreadFlag_140cd7bb0
{
    ScopedThreadFlag_140cd7bb0() throw() { BGSSaveLoadGame_iThreadSpecificFlags |= 4; }
    ~ScopedThreadFlag_140cd7bb0() throw() { BGSSaveLoadGame_iThreadSpecificFlags &= ~4u; }
};

struct Owner_140cd7bb0
{
    void BGSReconstructFormsInAllFilesMap_ReconstructForms(void* arg) throw();
    char pad00[0x30];
    char member[1];     // 0x30
};

void BGSConstructFormsInAllFilesMap_ConstructForms(Owner_140cd7bb0* owner, void* arg) throw();
void BGSConstructedForms_ForEach(void* member, void (*callback)()) throw();
void BGSReconstructFormsInAllFilesMap_InitReconstructedForm() throw();

void Owner_140cd7bb0::BGSReconstructFormsInAllFilesMap_ReconstructForms(void* arg) throw()
{
    ScopedThreadFlag_140cd7bb0 scope;
    BGSConstructFormsInAllFilesMap_ConstructForms(this, arg);
    BGSConstructedForms_ForEach(member, BGSReconstructFormsInAllFilesMap_InitReconstructedForm);
}
}   // namespace f4m_140cd7bb0

// @f4 0x140cd7c00
// BGSReconstructFormsInAllFilesMap::InitReconstructedForm   bgsreconstructformsinallfilesmap.cpp:47
namespace f4m_140cd7c10 {
class Actor;
class TESForm;
class TESObjectREFR;
struct FormMethods {
    void* baseSlots[51];
    TESObjectREFR* (*getReference)(TESForm*);
    void* refSlots[88];
    void* (*getEquipment)(TESObjectREFR*);
};
class TESForm { public: FormMethods* methods; char formData[18]; unsigned char formType; };
class TESObjectREFR : public TESForm { public: void InitDefaultWorn(bool, bool); };
class Actor : public TESObjectREFR {};
class BGSReconstructFormsInAllFilesMap;
class BGSSaveLoadGame { friend class BGSReconstructFormsInAllFilesMap; protected: void QueueInitPackageLocations(Actor*); };
extern BGSSaveLoadGame* pSaveLoadGame;
struct ConstructFormData { TESForm* pForm; unsigned lowFlags : 16; unsigned initializeWorn : 1; unsigned highFlags : 15; };
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BGSReconstructFormsInAllFilesMap { public: static BSContainer::ForEachResult InitReconstructedForm(const ConstructFormData&); };
// src: PC_PDB_2019 0x140cd7c10
BSContainer::ForEachResult BGSReconstructFormsInAllFilesMap::InitReconstructedForm(const ConstructFormData& data) {
    TESObjectREFR* ref = data.pForm->methods->getReference(data.pForm);
    if (ref) {
        Actor* actor = ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            pSaveLoadGame->QueueInitPackageLocations(actor);
            if (data.initializeWorn && actor->methods->getEquipment(actor))
                actor->InitDefaultWorn(true, true);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140cd7c10

// @f4 0x140cd7ca0
// <lambda_692d05bb3093d60e37d9770471e933d7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cd7cb0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_692d05bb_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cd7cb0

// @f4 0x140cd7d20
// <lambda_b66ae4f9f0effd5377fc302df76d8872>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cd7d30 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b66ae4f9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cd7d30

// @f4 0x140cd7db0
// <lambda_124a8dfec976ec8719b3554657022404>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cd7dc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_124a8dfe_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cd7dc0

// @f4 0x140cd7dd0
// <lambda_124a8dfec976ec8719b3554657022404>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cd7de0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_124a8dfe(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cd7de0

// @f4 0x140cd7e20
// <lambda_647960737b293932822275f7503a3a8c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cd7e30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cd7e30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cd7e30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cd7e30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140cd7e30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_64796073_op_call(void* context, Entry140cd7e30** item)
{
    EntryManager140cd7e30* manager = DAT_1438ccfd0;
    Entry140cd7e30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cd7e30

// @f4 0x140cd7e70
// <lambda_647960737b293932822275f7503a3a8c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cd7e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_64796073(ManagedObject* const& object)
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
}   // namespace f4m_140cd7e80

// @f4 0x142a9c140
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9c150 {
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
}   // namespace f4m_142a9c150

// @f4 0x142a9c170
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9c180 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9c180

// @f4 0x142a9c180
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9c190 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9c190

// @f4 0x142a9c190
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9c1a0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9c1a0

// @f4 0x142a9c1a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9c1b0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9c1b0

// @f4 0x142a9c1b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9c1c0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9c1c0

// @f4 0x142a9c1c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9c1d0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9c1d0

// @f4 0x142a9c1d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9c1e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9c1e0

// @f4 0x142a9c1f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9c200 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9c200

// @f4 0x142a9c210
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9c220 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9c220

// @f4 0x142a9c220
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9c230 {
extern float fHk2BSScaleSC; // the divisor setting
extern float fBS2HkScaleSC_f;

// Static initialiser: the reciprocal of the setting.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9c230

// @f4 0x142a9c240
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9c250 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9c250

// @f4 0x142a9c260
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9c270 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9c270

// @f4 0x142a9c280
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9c290 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9c290

// @f4 0x142a9c2a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9c2b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a73354;
extern float DAT_145a73358;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a73354 = fBS2HkScaleSC_f;
	DAT_145a73358 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9c2b0

// @f4 0x142a9c2d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9c2e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a73344;
extern float DAT_145a73348;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a73344 = fHk2BSScaleSC;
	DAT_145a73348 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9c2e0

// @f4 0x142bd7e00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd7e10 {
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
void DestroyNiPtrArray_142bd7e10() {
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
}   // namespace f4m_142bd7e10

// @f4 0x142bd7e60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd7e70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd7e70

// @f4 0x142bd7e70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd7e80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd7e80

// @f4 0x142bd7e80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd7e90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd7e90

// @f4 0x142bd7e90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd7ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd7ea0

// @f4 0x142bd7ea0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd7eb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd7eb0
