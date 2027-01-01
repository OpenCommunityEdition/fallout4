#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"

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
