#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x14080ae40
// BGSGamebryoSequenceGeneratorHolderSingleton::BGSGamebryoSequenceGeneratorHolderSingleton   bgsgamebryosequencegeneratorholdersingleton.cpp:28
namespace f4m_14080ae50 {
extern "C" void* DAT_142d05860;
extern "C" void* DAT_145a58618;

struct BGSGamebryoSequenceGeneratorHolderSingleton_14080ae50 {
    void* vtable;
    uint64_t unk08;
};

extern "C" BGSGamebryoSequenceGeneratorHolderSingleton_14080ae50* BGSGamebryoSequenceGeneratorHolderSingleton_ctor(BGSGamebryoSequenceGeneratorHolderSingleton_14080ae50* self)
{
    uint8_t* inner = reinterpret_cast<uint8_t*>(self) + 8;
    if (inner != nullptr) {
        DAT_145a58618 = inner - 8;
    } else {
        DAT_145a58618 = nullptr;
    }
    self->vtable = &DAT_142d05860;
    return self;
}
}   // namespace f4m_14080ae50

// @f4 0x14080ae90
// BGSGamebryoSequenceGeneratorHolderSingleton::~BGSGamebryoSequenceGeneratorHolderSingleton   bgsgamebryosequencegeneratorholdersingleton.cpp:33
namespace f4m_14080aea0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a58618;
extern void* DAT_142d05838[];

void BGSGamebryoSequenceGeneratorHolderSingleton_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d05838;
	DAT_145a58618 = 0;
}
}   // namespace f4m_14080aea0

// @f4 0x14080aeb0
// BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl   bgsgamebryosequencegeneratorholdersingleton.cpp:42
namespace f4m_14080aec0 {
extern "C" unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;       // per-thread traversal tag
extern "C" const unsigned char BSAnimationConstants_IgnorePrefixSC[];        // BSAnimationConstants::IgnorePrefixSC

class NiAVObject;                                      // src: PC_PDB_2019 0x14080aec0
class BShkbAnimationGraph;                             // src: PC_PDB_2019 0x14080aec0
class BGSGamebryoSequenceTrigger;                      // src: PC_PDB_2019 0x14080aec0
struct hkContainerHeapAllocator;                       // src: PC_PDB_2019 0x14080aec0
template<typename T, typename A> class hkArray;

// hkbBehaviorGraph, as far as this function reads it.  src: PC_PDB_2019 0x14080aec0
class hkbBehaviorGraph
{
public:
    char pad_00[0x30];                                 // +0x00 hkbGenerator part
    BShkbAnimationGraph* m_userData;                   // +0x30
};

// BGSGamebryoSequenceGenerator, as far as this function reads it.  src: PC_PDB_2019 0x14080aec0
class BGSGamebryoSequenceGenerator
{
public:
    char pad_00[0x88];                                 // +0x00 hkbGenerator part and settings
    char* m_pSequence;                                 // +0x88
};

typedef hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> SequenceTriggerArray;

class BGSGamebryoSequenceGeneratorHolderSingleton
{
public:
    virtual bool ActivateSequenceImpl(const hkbBehaviorGraph& arRootGraph,
                                      BGSGamebryoSequenceGenerator& arGamebryoSequenceGenerator,
                                      float& arfSequenceLength,
                                      SequenceTriggerArray& arEventA);
};

// What the scenegraph traversal calls for each node.  src: PC_PDB_2019 0x14080aec0
struct SequenceVisitor
{
    BGSGamebryoSequenceGenerator* arGamebryoSequenceGenerator;               // +0x00
    BShkbAnimationGraph** panimGraph;                                       // +0x08
    float* arfSequenceLength;                                               // +0x10
    const BGSGamebryoSequenceGeneratorHolderSingleton* __this;              // +0x18
    SequenceTriggerArray* arEventA;                                         // +0x20
    bool* breturnVal;                                                       // +0x28
};

// Saves and restores the thread-local traversal tag.
struct TagGuard
{
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x74; }
    ~TagGuard() { etMemContextS = saved; }
};

extern "C" BShkbAnimationGraph* BShkbAnimationGraph_GetTargetImpl(BShkbAnimationGraph* animGraph);   // BShkbAnimationGraph::GetTargetImpl  // src: PC_PDB_2019 0x14080aec0
extern "C" const char* BSFixedString_QString(const void* strFixed);                      // BSFixedString::QString  // src: PC_PDB_2019 0x14080aec0
extern "C" unsigned int BSFixedString_QLength(const void* strFixed);                     // BSFixedString::QLength  // src: PC_PDB_2019 0x14080aec0
extern "C" void BSVisit_TraverseScenegraphAVObjects(NiAVObject* target, const SequenceVisitor* visitor);   // BSVisit::TraverseScenegraphAVObjects<lambda>  // src: PC_PDB_2019 0x14080aec0

// BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl  // src: PC_PDB_2019 0x14080aec0
bool BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl(const hkbBehaviorGraph& arRootGraph,
                                                                       BGSGamebryoSequenceGenerator& arGamebryoSequenceGenerator,
                                                                       float& arfSequenceLength,
                                                                       SequenceTriggerArray& arEventA)
{
    bool breturnVal = false;
    TagGuard guard;

    BShkbAnimationGraph* pUserData = arRootGraph.m_userData;
    BShkbAnimationGraph* panimGraph = pUserData;
    if (pUserData != nullptr)
        pUserData = BShkbAnimationGraph_GetTargetImpl(pUserData);

    SequenceVisitor visitor;
    visitor.arGamebryoSequenceGenerator = &arGamebryoSequenceGenerator;
    visitor.panimGraph = &panimGraph;
    visitor.arfSequenceLength = &arfSequenceLength;
    visitor.arEventA = &arEventA;
    visitor.__this = this;
    visitor.breturnVal = &breturnVal;

    BSVisit_TraverseScenegraphAVObjects((NiAVObject*)pUserData, &visitor);

    bool result = breturnVal;
    if (!breturnVal)
    {
        // The sequence name has to carry the ignore prefix the animation system expects.
        const char* pPrefix = BSFixedString_QString(BSAnimationConstants_IgnorePrefixSC);
        unsigned int prefixLength = BSFixedString_QLength(BSAnimationConstants_IgnorePrefixSC);
        _strnicmp(arGamebryoSequenceGenerator.m_pSequence, pPrefix, prefixLength);
        result = breturnVal;
    }

    return result;
}
}   // namespace f4m_14080aec0

// @f4 0x14080afa0
// BGSGamebryoSequenceGeneratorHolderSingleton::DeactivateSequenceImpl   bgsgamebryosequencegeneratorholdersingleton.cpp:103
namespace f4m_14080afb0 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiAVObject_14080afb0
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1
    virtual void unk02(); virtual void unk03(); virtual void unk04(); virtual void unk05(); virtual void unk06();
    virtual void unk07(); virtual void unk08(); virtual void unk09(); virtual void unk0A(); virtual void unk0B();
    virtual void unk0C(); virtual void unk0D(); virtual void unk0E(); virtual void unk0F(); virtual void unk10();
    virtual void unk11(); virtual void unk12(); virtual void unk13(); virtual void unk14(); virtual void unk15();
    virtual void unk16(); virtual void unk17(); virtual void unk18(); virtual void unk19(); virtual void unk1A();
    virtual void unk1B(); virtual void unk1C(); virtual void unk1D(); virtual void unk1E(); virtual void unk1F();
    virtual void unk20(); virtual void unk21(); virtual void unk22(); virtual void unk23(); virtual void unk24();
    virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void Update(float time, void* data); // slot 40

    volatile long refCount; // 0x08
};

struct Holder_14080afb0
{
    uint8_t               unk00[0x30];
    NiAVObject_14080afb0* object; // 0x30
};

struct Visitor_14080afb0
{
    bool BGSGamebryoSequenceGeneratorHolderSingleton_DeactivateSequenceImpl(Holder_14080afb0* holder);
};

// Updates the holder's object and drops the reference it carried; false when there is none.
bool Visitor_14080afb0::BGSGamebryoSequenceGeneratorHolderSingleton_DeactivateSequenceImpl(Holder_14080afb0* holder)
{
    NiAVObject_14080afb0* object = holder->object;
    if (object)
    {
        object->Update(0.0f, NULL);
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14080afb0

// @f4 0x14080aff0
// BGSGamebryoSequenceGeneratorHolderSingleton::UpdateSequenceImpl   bgsgamebryosequencegeneratorholdersingleton.cpp:126
namespace f4m_14080b000 {
// The fade entity the alpha is applied to.  src: reasoned name
struct Entity {
    char pad00[0x30];
    float field30;    // +0x30
    char pad34[0x10];
    float field44;    // +0x44
    float field48;    // +0x48
    float field4c;    // +0x4c
};

// The fade state passed in.  src: RTTI (FadeState14171e100)
struct FadeState14171e100 {
    char pad00[0x30];
    Entity* field30;  // +0x30
    char pad38[0x78];
    float fieldb0;    // +0xb0
};

extern "C" void NiControllerSequence_Update(Entity* entity, float value, bool flag);

// The fade alpha accessor, bound in the shared symbol map.  src: RTTI
float GetFadeAlpha(const FadeState14171e100* state);

// Applies the fade alpha and reports the fade progress.  src: reasoned name
bool BGSGamebryoSequenceGeneratorHolderSingleton_UpdateSequenceImpl(void* self, const FadeState14171e100* state, float* progress)
{
    Entity* entity = state->field30;
    if (entity != NULL) {
        float alpha = GetFadeAlpha(state);
        entity->field30 = alpha;
        if (!(alpha >= 0.0f))
            entity->field30 = 0.0f;

        NiControllerSequence_Update(entity, state->fieldb0, true);

        *progress = (entity->field4c - entity->field48) / entity->field44;
        return true;
    }

    return false;
}
}   // namespace f4m_14080b000

// @f4 0x14080b5b0
// <lambda_97264c73d0e5f4bd404d96b662ce4d61>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14080b5c0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_97264c73_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14080b5c0

// @f4 0x14080b640
// <lambda_b7de11aa6c1f018cae55f291884e7384>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14080b650 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b7de11aa_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14080b650

// @f4 0x14080b690
// <lambda_b7de11aa6c1f018cae55f291884e7384>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14080b6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b7de11aa(ManagedObject* const& object)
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
}   // namespace f4m_14080b6a0

// @f4 0x14080b6f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedS   bstscattertable.h:342
namespace f4m_14080b700 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_14080b700

// @f4 0x14080b760
// BSVisit::TraverseScenegraphAVObjects<<lambda_bbf62e761b8e92127c7df6217642ac47> >   bsnodevisitation.h:431
namespace f4m_14080b770 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_bbf62e76_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_bbf62e76_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14080b770

// @f4 0x14080b830
// hkArrayUtil::constructWithCopy<BGSGamebryoSequenceTrigger>   hkarrayutil.inl:33
namespace f4m_14080b840 {
// src: reasoned name. What each item is built from.
struct ItemSource18;

void BGSGamebryoSequenceTrigger_ctor(void* item, const ItemSource18* source) throw();  // the item's constructor

// src: reasoned name. One 0x18-byte item built from a source.
struct BuiltItem18 {
    explicit BuiltItem18(const ItemSource18* source) { BGSGamebryoSequenceTrigger_ctor(this, source); }

    char unk[0x18];
};

// src: reasoned name (one instance of an uninitialized-fill template). Constructs count items in place from the source.
void hkArrayUtil_constructWithCopy(BuiltItem18* items, int32_t count, const ItemSource18* source)
{
    if (count > 0) {
        BuiltItem18* item = items;
        uint64_t left = static_cast<uint32_t>(count);
        do {
            new (item) BuiltItem18(source);
            ++item;
        } while (--left);
    }
}
}   // namespace f4m_14080b840

// @f4 0x14080b940
// BGSGamebryoSequenceTrigger::~BGSGamebryoSequenceTrigger
namespace f4m_14080b950 {
// src: reasoned name. An object with a 16-bit use count in the low half of the word at +8 (the high half at +0xA
// says whether counting is live); virtual slot 3 deletes it.
class HalfCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // 03 (reasoned name)

    union {
        volatile long countWord;  // 08
        struct {
            uint16_t count;       // 08
            uint16_t live;        // 0A
        };
    };
};

// src: reasoned name. An owner holding a counted object at +0x10.
struct HalfCountedHolder10 {
    char unk00[0x10];
    HalfCountedObject* object;  // 10
};

// src: reasoned name (one instance of a template). Drops the holder's use of the object (deleting it with the last
// use) and forgets it.
void BGSGamebryoSequenceTrigger_dtor(HalfCountedHolder10* holder)
{
    HalfCountedObject* object = holder->object;
    if (object && object->live) {
        long old;
        long updated;
        do {
            old = object->countWord;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->countWord, updated, old) != old);
        if ((updated & 0xffff) == 0) {
            object->DeleteThis();
        }
    }
    holder->object = 0;
}
}   // namespace f4m_14080b950

// @f4 0x14080b9c0
// hkbEventProperty::~hkbEventProperty   hkbevent.inl:169
namespace f4m_14080b9d0 {
// src: reasoned name. An object with a 16-bit use count in the low half of the word at +8 (the high half at +0xA
// says whether counting is live); virtual slot 3 deletes it.
class HalfCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // 03 (reasoned name)

    union {
        volatile long countWord;  // 08
        struct {
            uint16_t count;       // 08
            uint16_t live;        // 0A
        };
    };
};

// src: reasoned name. An owner holding a counted object at +0x8.
struct HalfCountedHolder8 {
    char unk00[0x8];
    HalfCountedObject* object;  // 8
};

// src: reasoned name (one instance of a template). Drops the holder's use of the object (deleting it with the last
// use) and forgets it.
void hkbEventProperty_dtor(HalfCountedHolder8* holder)
{
    HalfCountedObject* object = holder->object;
    if (object && object->live) {
        long old;
        long updated;
        do {
            old = object->countWord;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->countWord, updated, old) != old);
        if ((updated & 0xffff) == 0) {
            object->DeleteThis();
        }
    }
    holder->object = 0;
}
}   // namespace f4m_14080b9d0

// @f4 0x14080ba30
// BGSGamebryoSequenceGeneratorHolderSingleton::`scalar deleting destructor'
namespace f4m_14080ba40 {
extern "C" void* DAT_142d05838;
extern "C" void* DAT_145a58618;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct IGamebryoSequenceGeneratorHolderSingleton_14080ba40 {
    void* vtable;
};

extern "C" IGamebryoSequenceGeneratorHolderSingleton_14080ba40* BGSGamebryoSequenceGeneratorHolderSingleton_scalar_deleting_destructor(IGamebryoSequenceGeneratorHolderSingleton_14080ba40* self, uint32_t flags)
{
    self->vtable = &DAT_142d05838;
    DAT_145a58618 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14080ba40

// @f4 0x14080ba90
// IGamebryoSequenceGeneratorHolderSingleton::`scalar deleting destructor'
namespace f4m_14080baa0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d05838;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IGamebryoSequenceGeneratorHolderSingleton_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d05838;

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
}   // namespace f4m_14080baa0

// @f4 0x14080baf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedS   bstscattertable.h:301
namespace f4m_14080bb00 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14080bb00

// @f4 0x14080bb50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStr   bstscattertable.h:1133
namespace f4m_14080bb60 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the CRC32 of an eight-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU64V32 {
    uint64_t key;            // 00
    uint32_t value;          // 08
    uint32_t pad0C;          // 0C
    ScatterEntryU64V32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with eight-byte keys and four-byte values).
struct ScatterTableU64V32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU64V32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU64V32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool BSTScatterTableBase_GetAtImpl(ScatterTableU64V32* table, const uint64_t* key, uint32_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    ScatterEntryU64V32* found = 0;
    if (table->entries) {
        ScatterEntryU64V32* entry = &table->entries[hash & (table->capacity - 1)];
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
    bool ok = found != 0;
    if (ok) {
        *value = found->value;
    }
    return ok;
}
}   // namespace f4m_14080bb60

// @f4 0x14080bd10
// hkArray<BGSGamebryoSequenceTrigger,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14080bd20 {
// src: reasoned name. What each item is built from.
struct ItemSource18;

void BGSGamebryoSequenceTrigger_ctor(void* item, const ItemSource18* source) throw();  // the item's constructor

// src: reasoned name. One 0x18-byte item built from a source.
struct BuiltItem18 {
    explicit BuiltItem18(const ItemSource18* source) { BGSGamebryoSequenceTrigger_ctor(this, source); }

    char unk[0x18];
};

// src: reasoned name. A growable array of built items: the block, the count and the capacity (top two bits are
// flags).
struct BuiltItemArray {
    BuiltItem18* items;         // 00
    int32_t count;              // 08
    uint32_t capacityAndFlags;  // 0C
};

struct ArrayHeapGlobal;
extern ArrayHeapGlobal hkContainerHeapAllocator_s_alloc;  // the heap the array grows on

void hkArrayUtil_reserveMore(ArrayHeapGlobal* heap, BuiltItemArray* array, uint32_t itemSize);  // grows the array

// src: reasoned name (push_back, one instance of the template). Grows the array when full, builds the new item from
// the source and counts it.
void hkArray_pushBack(BuiltItemArray* array, const ItemSource18* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(BuiltItem18));
    }
    new (&array->items[array->count]) BuiltItem18(source);
    ++array->count;
}
}   // namespace f4m_14080bd20

// @f4 0x14080bd70
// hkbEventProperty::setPayload   hkbevent.inl:119
namespace f4m_14080bd80 {
// Havok object model types, layouts from the PDB. // src: PDB 1.10.155

struct hkbEventPayload;

struct hkbEventPayloadVTable
{
    void* reserved[3];
    void (__fastcall* deleteThisReferencedObject)(hkbEventPayload* self);
};

struct RefCountBits
{
    uint16_t m_refCount;
    uint16_t m_memSize;
};

union hkRefCount
{
    volatile long m_memSizeAndRefCount;
    RefCountBits m_bits;
};

// hkbEventPayload : hkReferencedObject // src: PDB 1.10.155
struct hkbEventPayload
{
    hkbEventPayloadVTable* vtable; // 0x00
    hkRefCount m_count;            // 0x08
};

// hkbEventBase // src: PDB 1.10.155
struct hkbEventBase
{
    int m_id;                    // 0x00
    hkbEventPayload* m_payload;  // 0x08
};

// hkbEventProperty : hkbEventBase // src: PDB 1.10.155
struct hkbEventProperty : hkbEventBase
{
};

// hkbEventProperty::setPayload // src: PDB 1.10.155
void hkbEventProperty_setPayload(hkbEventProperty* self, hkbEventPayload* payload)
{
    if (payload != nullptr && payload->m_count.m_bits.m_memSize != 0)
    {
        long previous;
        long updated;
        do
        {
            previous = payload->m_count.m_memSizeAndRefCount;
            updated = previous ^ (((previous + 1) ^ previous) & 0xffff);
        } while (_InterlockedCompareExchange(&payload->m_count.m_memSizeAndRefCount, updated, previous) !=
                 previous);
    }

    hkbEventPayload* oldPayload = self->m_payload;
    if (oldPayload != nullptr && oldPayload->m_count.m_bits.m_memSize != 0)
    {
        long previous;
        long updated;
        do
        {
            previous = oldPayload->m_count.m_memSizeAndRefCount;
            updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
        } while (_InterlockedCompareExchange(&oldPayload->m_count.m_memSizeAndRefCount, updated, previous) !=
                 previous);
        if ((uint16_t)updated == 0)
            oldPayload->vtable->deleteThisReferencedObject(oldPayload);
    }

    self->m_payload = payload;
}
}   // namespace f4m_14080bd80

// @f4 0x142a6c550
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6c560 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6c560

// @f4 0x142a6c560
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6c570 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6c570

// @f4 0x142bc2840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc2850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc2850
