#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include "TESObjectREFR.h"
#include <new>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <intrin.h>

// @f4 0x14013fda0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14013fdb0 {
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
}   // namespace f4m_14013fdb0

// @f4 0x14013fdf0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14013fe00 {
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
}   // namespace f4m_14013fe00

// @f4 0x14013fe40
// BGSIdleCollection::BGSIdleCollection   bgsidlecollection.cpp:54
namespace f4m_14013fe50 {
// Constructs an empty idle collection.
// Written after the matched Skyrim SE source of the same constructor (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESForm;
class TESIdleForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (BGSIdleCollection), members after CommonLibF4 FormComponents.h
class BGSIdleCollection : public BaseFormComponent
{
public:
    BGSIdleCollection();

    void InitializeDataComponent();
    void ClearDataComponent();

    int8_t idleFlags;             // 08
    int8_t idleCount;             // 09
    TESIdleForm** idleArray;      // 10
    float timerCheckForIdle;      // 18
};

BGSIdleCollection::BGSIdleCollection() :
    idleFlags(0),
    idleCount(0),
    idleArray(NULL),
    timerCheckForIdle(0.0f)
{
}
}   // namespace f4m_14013fe50

// @f4 0x14013fe70
// BGSIdleCollection::~BGSIdleCollection   bgsidlecollection.cpp:60
namespace f4m_14013fe80 {
// BGSIdleCollection destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct BGSIdleCollection;

void BGSIdleCollection_ClearDataComponent(BGSIdleCollection* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct BGSIdleCollection : BaseFormComponent
{
    ~BGSIdleCollection();
};

BGSIdleCollection::~BGSIdleCollection()
{
    BGSIdleCollection_ClearDataComponent(this);
}
}   // namespace f4m_14013fe80

// @f4 0x14013fea0
// BGSIdleCollection::InitializeDataComponent   bgsidlecollection.cpp:66
namespace f4m_14013feb0 {
// BGSIdleCollection virtual slot 2: resets the collection to empty. // src: RTTI

struct BGSIdleCollection {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();

    unsigned short unk08 : 8;
    unsigned short unk09 : 8;
    void* entries;
    unsigned int extra;
};

void BGSIdleCollection::Unk10()
{
    unk08 = 0;
    unk09 = 0;
    entries = 0;
    extra = 0;
}
}   // namespace f4m_14013feb0

// @f4 0x140140510
// BGSIdleCollection::GetPickType   bgsidlecollection.cpp:256
namespace f4m_140140520 {
struct Object_140140520
{
    bool BGSIdleCollection_GetPickType() const;

    uint8_t unk00[0x8];
    uint8_t flags; // 0x08
};

// Whether flag bit 0 is set.
bool Object_140140520::BGSIdleCollection_GetPickType() const
{
    return (flags & 1) != 0;
}
}   // namespace f4m_140140520

// @f4 0x140140520
// BGSIdleCollection::SetPickType   bgsidlecollection.cpp:265
namespace f4m_140140530 {
// Object whose two selectable state bits live in the byte at offset 8.
// Bits 0 and 1 are cleared first, then bit 0 is set for state 1.
struct StateFlags {
    uint64_t reserved;
    uint8_t flags;
};

void BGSIdleCollection_SetPickType(StateFlags* self, int state) {
    self->flags &= 0xFC;
    uint8_t flags = self->flags;
    switch (state) {
    case 1:
        flags |= 1;
        self->flags = flags;
        break;
    default:
        break;
    }
}
}   // namespace f4m_140140530

// @f4 0x140140890
// BGSIdleCollection::HasIdleForActor   bgsidlecollection.cpp:819
namespace f4m_1401408a0 {
class TESIdleForm
{
public:
	bool CheckConditions(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool abForceTest) const;
};

class Actor : public TESObjectREFR
{
public:
	bool CanUseIdle(TESIdleForm* apIdle) const;
};

class BaseFormComponent
{
public:
	virtual ~BaseFormComponent();
};

class BGSIdleCollection : public BaseFormComponent
{
public:
	bool HasIdleForActor(Actor* apActor, TESObjectREFR* apTargetRef);

	unsigned char cIdleFlags;
	unsigned char cIdleCount;
	TESIdleForm** pIdleArray;
	float fTimerCheckForIdle;
};

// src: PC_PDB_2019 0x1401408a0
bool BGSIdleCollection::HasIdleForActor(Actor* apActor, TESObjectREFR* apTargetRef)
{
	bool bFound = (cIdleCount == 0);
	if (apActor)
	{
		for (int i = 0; i < cIdleCount && !bFound; ++i)
		{
			TESIdleForm* idle = pIdleArray[i];
			if (idle && apActor->CanUseIdle(idle))
			{
				if (idle->CheckConditions(apActor, apTargetRef, true))
				{
					bFound = true;
				}
			}
		}
	}
	return bFound;
}
}   // namespace f4m_1401408a0

// @f4 0x140140980
// BGSIdleCollection::GetIdlesForActor   bgsidlecollection.cpp:847
namespace f4m_140140990 {
// addr: 0x140140990
// src: reasoned from PC_PDB_2019 0x140140990

class Actor;
class TESObjectREFR;

struct TESIdleForm_140140990 {
    char dummy;
};

struct Actor_140140990 {
    char dummy;
};

extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142c496c8[];

extern "C" bool Actor_CanUseIdle(void* aActor, TESIdleForm_140140990* aIdle);
extern "C" bool TESIdleForm_CheckConditions(TESIdleForm_140140990* aIdle, void* aTarget, TESObjectREFR* aSelf, bool aBool);

struct AllocatorFunctor_140140990 {
    void* vtbl;
    void* allocator;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, AllocatorFunctor_140140990& allocator, uint32_t capacity, uint32_t itemSize);

struct ScrapArray_140140990 {
    void* allocator;
    TESIdleForm_140140990** data;
    uint32_t capacity;
    uint32_t pad014;
    uint32_t size;
};

struct BGSIdleCollection_140140990 {
    char pad00[8];
    unsigned char cIdleFlags;
    unsigned char cIdleCount;
    char pad0a[6];
    TESIdleForm_140140990** pIdleArray;
    float fTimerCheckForIdle;
    char pad1c[4];
};

unsigned int BGSIdleCollection_GetIdlesForActor(BGSIdleCollection_140140990* apCollection, void* apActor,
    TESObjectREFR* apTargetRef, ScrapArray_140140990* apOutIdleArray)
{
    unsigned int count = 0;
    while (true) {
        if (!apActor)
            break;
        for (int i = 0; i < apCollection->cIdleCount; ++i) {
            TESIdleForm_140140990* idle = apCollection->pIdleArray[i];
            if (!idle)
                continue;
            if (!Actor_CanUseIdle(apActor, idle))
                continue;
            if (!TESIdleForm_CheckConditions(idle, apActor, apTargetRef, true))
                continue;
            if (apOutIdleArray) {
                uint32_t capacity = apOutIdleArray->capacity;
                AllocatorFunctor_140140990 functor;
                functor.vtbl = DAT_142c49db8;
                functor.allocator = apOutIdleArray;
                uint32_t index = BSTArrayBase_AddUninitialized(&apOutIdleArray->size, functor, capacity, sizeof(TESIdleForm_140140990*));
                functor.vtbl = DAT_142c496c8;
                if (index != 0xffffffff) {
                    TESIdleForm_140140990** slot = &apOutIdleArray->data[index];
                    if (slot)
                        *slot = idle;
                }
            }
            ++count;
        }
        break;
    }
    return count;
}
}   // namespace f4m_140140990

// @f4 0x140140aa0
// LoadBGSIdleCollectionHelper::LoadIdleArray   bgsidlecollection.cpp:36
namespace f4m_140140ab0 {
class TESIdleForm;

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t size, size_t alignment) throw();
        ~AutoScrapBuffer() throw();

        void* GetBuffer() const throw() { return buffer; }

    private:
        void* buffer;
    };
};

class TESFile
{
public:
    bool GetChunkData(void* buffer, uint32_t size) throw();

    char pad00[0x2b8];
    uint32_t m_actualChunkSize;     // 0x2b8
};

namespace LoadBGSIdleCollectionHelper
{
    void LoadIdleArray(TESFile* apFile, unsigned char acIdleCountC, TESIdleForm**& arpIdleArray);
}

// src: PC_PDB_2019 0x140140ab0
void LoadBGSIdleCollectionHelper::LoadIdleArray(TESFile* apFile, unsigned char acIdleCountC, TESIdleForm**& arpIdleArray)
{
    if (!arpIdleArray)
        return;
    MemoryManager::AutoScrapBuffer buf((size_t)acIdleCountC * 4, 8);
    uint32_t* ids = (uint32_t*)buf.GetBuffer();
    if (apFile->m_actualChunkSize == (uint32_t)acIdleCountC * 4)
    {
        apFile->GetChunkData(ids, (uint32_t)acIdleCountC * 4);
        for (uint32_t i = 0; i < acIdleCountC; ++i)
            arpIdleArray[i] = (TESIdleForm*)(uint64_t)ids[i];
    }
}
}   // namespace f4m_140140ab0

// @f4 0x140140b60
// <lambda_65e6845da3467276c904a47181aa5ee7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140140b70 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_65e6845d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140140b70

// @f4 0x140140be0
// <lambda_de11cc674e55abf82c0de41948ce9fad>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140140bf0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_de11cc67_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140140bf0

// @f4 0x140140c70
// <lambda_63b9d3bb3cf31c67259c51565d312baf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140140c80 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_63b9d3bb_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140140c80

// @f4 0x140140c90
// <lambda_63b9d3bb3cf31c67259c51565d312baf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140140ca0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_63b9d3bb(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140140ca0

// @f4 0x140140ce0
// <lambda_b04e91e72d2bf98b82a5c4c23312bfc3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140140cf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b04e91e7_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140140cf0

// @f4 0x140140d30
// <lambda_b04e91e72d2bf98b82a5c4c23312bfc3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140140d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b04e91e7(ManagedObject* const& object)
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
}   // namespace f4m_140140d40

// @f4 0x140140dc0
// BGSIdleCollection::`scalar deleting destructor'
namespace f4m_140140dd0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c581d8[];
    extern char DAT_142c4bf38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void BGSIdleCollection_ClearDataComponent(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSIdleCollection_scalar_deleting_destructor {
    void* vptr;

    BGSIdleCollection_scalar_deleting_destructor(int flag);
};

BGSIdleCollection_scalar_deleting_destructor::BGSIdleCollection_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142c581d8;
    BGSIdleCollection_ClearDataComponent(this);
    vptr = DAT_142c4bf38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_140140dd0

// @f4 0x140140e30
// BSTArray<TESIdleForm *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140140e40 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140140e40

// @f4 0x140140e90
// BSTArray<TESIdleForm *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140140ea0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140140ea0

// @f4 0x1429aab60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429aab70 {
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
}   // namespace f4m_1429aab70

// @f4 0x1429aab90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429aaba0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429aaba0

// @f4 0x1429aaba0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429aabb0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429aabb0

// @f4 0x1429aabb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429aabc0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429aabc0

// @f4 0x1429aabc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429aabd0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429aabd0

// @f4 0x1429aabd0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429aabe0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429aabe0

// @f4 0x1429aabf0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429aac00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429aac00

// @f4 0x1429aac10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429aac20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429aac20

// @f4 0x1429aac20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429aac30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429aac30

// @f4 0x1429aac40
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429aac50 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429aac50

// @f4 0x1429aac60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429aac70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429aac70

// @f4 0x1429aac80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429aac90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429aac90

// @f4 0x1429aaca0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429aacb0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d34b4;
extern "C" float DAT_1458d34b8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d34b4 = v;
    DAT_1458d34b8 = v;
}
}   // namespace f4m_1429aacb0

// @f4 0x1429aacd0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429aace0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d34a4;
extern "C" float DAT_1458d34a8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d34a4 = v;
    DAT_1458d34a8 = v;
}
}   // namespace f4m_1429aace0

// @f4 0x142b572c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b572d0 {
class BSHandleRefObject142b572d0 {
public:
    virtual ~BSHandleRefObject142b572d0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b572d0 {
    BSHandleRefObject142b572d0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b572d0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b572d0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b572d0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b572d0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b572d0

// @f4 0x142b57320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b57330

// @f4 0x142b57330
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b57340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b57340

// @f4 0x142b57340
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b57350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b57350
