#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <locale.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x14164ae80
// AnimationSpeedInformationSingleton::InitSDM   animationspeedinformationsingleton.cpp:161
namespace f4m_14164ae90 {
extern unsigned char DAT_145b02ed0[];
extern void* DAT_145b02ec0;
void* AnimationSpeedInformationHelperSingleton_ctor(void*);

void AnimationSpeedInformationSingleton_InitSDM()
{
    if (DAT_145b02ec0 == 0)
    {
        DAT_145b02ec0 = AnimationSpeedInformationHelperSingleton_ctor(DAT_145b02ed0);
    }
}
}   // namespace f4m_14164ae90

// @f4 0x14164aeb0
// AnimationSpeedInformationSingleton::KillSDM   animationspeedinformationsingleton.cpp:166
namespace f4m_14164aec0 {
extern void* DAT_145b02ec0;

void BSTScatterTableBase_dtor(void* ptr);

void AnimationSpeedInformationSingleton_KillSDM()
{
    if (DAT_145b02ec0)
    {
        BSTScatterTableBase_dtor((char*)DAT_145b02ec0 + 0x10);
        DAT_145b02ec0 = NULL;
    }
}
}   // namespace f4m_14164aec0

// @f4 0x14164aee0
// AnimationSpeedInformationSingleton::GetAnimationSpeedInformationDataRelativePath   animationspeedinformationsingleton.cpp:172
namespace f4m_14164aef0 {
// src: reasoned name

extern unsigned char AnimationSpeedInformationRelativePathSC[];

void* AnimationSpeedInformationSingleton_GetAnimationSpeedInformationDataRelativePath()
{
    return AnimationSpeedInformationRelativePathSC;
}
}   // namespace f4m_14164aef0

// @f4 0x14164aef0
// AnimationSpeedInformationSingleton::AnimationSpeedInformationDBDataType   animationspeedinformationsingleton.cpp:179
namespace f4m_14164af00 {
extern char AnimationSpeedInformationDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationSpeedInformationSingleton_AnimationSpeedInformationDBDataType() const;
};

const void* BGSProcedureRangeExecState::AnimationSpeedInformationSingleton_AnimationSpeedInformationDBDataType() const
{
    return &AnimationSpeedInformationDBDataNameSC_f;
}
}   // namespace f4m_14164af00

// @f4 0x14164af00
// AnimationSpeedInformationSingleton::GetSpeedInformationForSubgraph   animationspeedinformationsingleton.cpp:186
namespace f4m_14164af10 {
extern void* DAT_145b02ec0;
void* AnimationSpeedInformationHelperSingleton_GetSpeedInformationForSubgraph(void* manager, void* argument);

void* AnimationSpeedInformationSingleton_GetSpeedInformationForSubgraph(void* argument)
{
    void* manager = DAT_145b02ec0;
    if (manager != NULL)
    {
        return AnimationSpeedInformationHelperSingleton_GetSpeedInformationForSubgraph(manager, argument);
    }
    return NULL;
}
}   // namespace f4m_14164af10

// @f4 0x14164af20
// AnimationSpeedInformationSingleton::QueueSpeedInformationForSubgraph   animationspeedinformationsingleton.cpp:194
namespace f4m_14164af30 {
extern char DAT_142c4bb83;
extern char AnimationSpeedInformationDBDataNameSC_f;

// Fixed-size text buffer used to build the animation speed info path.
class FixedStringBuffer260
{
public:
    FixedStringBuffer260() : m_text(0), m_length(0) {}

    const char* c_str() const { return m_text ? m_text : &DAT_142c4bb83; }

    char m_buffer[260];    // 0x000 inline character storage
    char* m_text;          // 0x108 formatted text, null while empty
    uint32_t m_length;     // 0x110
    uint32_t m_capacity;   // 0x114
    void* m_allocator;     // 0x118
};

int FormatFixedString260(FixedStringBuffer260* buffer, const char* format, ...);

int FilePathUtilities_Join(const char* directory, const char* fileName, FixedStringBuffer260* path);

int BShkbHkxDB_QueuedHandles_AddRequest(void* object, const char* path, uint32_t flags, void* param);

// AnimationSpeedInformationSingleton_QueueSpeedInformationForSubgraph: builds Meshes\AnimTextData\AnimationSpeedInfo\<id>.txt and loads it.
void AnimationSpeedInformationSingleton_QueueSpeedInformationForSubgraph(const uint64_t* formID, void* object)
{
    FixedStringBuffer260 name;
    FixedStringBuffer260 path;

    FormatFixedString260(&name, "%llu.txt", *formID);
    FilePathUtilities_Join("Meshes\\AnimTextData\\AnimationSpeedInfo", name.c_str(), &path);
    BShkbHkxDB_QueuedHandles_AddRequest(object, path.c_str(), 0, &AnimationSpeedInformationDBDataNameSC_f);
}
}   // namespace f4m_14164af30

// @f4 0x14164afe0
// <lambda_b83431ba2a7e7e4dcb89964fac124dc7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14164aff0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_b83431ba_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14164aff0

// @f4 0x14164b070
// <lambda_319ea9fa89333d332d012e157c6a3efa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14164b080 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_319ea9fa_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14164b080

// @f4 0x14164b0c0
// <lambda_319ea9fa89333d332d012e157c6a3efa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14164b0d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_319ea9fa(ManagedObject* const& object)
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
}   // namespace f4m_14164b0d0

// @f4 0x14164b120
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHea   bstscattertable.h:342
namespace f4m_14164b130 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_14164b130

// @f4 0x14164b190
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHea   bstscattertable.h:342
namespace f4m_14164b1a0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14164b1a0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_2(HashTableHeader_14164b1a0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_14164b1a0

// @f4 0x14164b200
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapA   bstscattertable.h:962
namespace f4m_14164b210 {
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

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_14164b210

// @f4 0x14164b2c0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHea   bstscattertable.h:438
namespace f4m_14164b2d0 {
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
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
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
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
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
}   // namespace f4m_14164b2d0

// @f4 0x14164b430
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapA   bstscattertable.h:1058
namespace f4m_14164b440 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_14164b440

// @f4 0x14164b4c0
// AutoRegisterCreator<AnimationSpeedInformationDBData,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::AutoRegisterCreator<AnimationSpeedInformationDBData,BSTCreateFactoryManager<BSFixedSt   bstcreatefactory.h:124
namespace f4m_14164b4d0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142dbf330[];
extern const void* const DAT_142dbf350[];

struct FixedString14164b4d0 {
    const char* data;
};

struct FactoryManager14164b4d0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14164b4d0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const FixedString14164b4d0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14164b4d0 {
    const void* const* vftable;

    AutoRegisterCreator14164b4d0* AutoRegisterCreator_ctor(const FixedString14164b4d0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14164b4d0* AutoRegisterCreator14164b4d0::AutoRegisterCreator_ctor(const FixedString14164b4d0& name)
{
    vftable = DAT_142dbf330;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142dbf350;
    return this;
}
}   // namespace f4m_14164b4d0

// @f4 0x14164b510
// AutoRegisterFactory<BSTDerivedCreator<AnimationSpeedInformationDBData,BSAnimationDBData>,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::AutoRegisterFactory<BSTDerivedCreator<AnimationS   bstfactory.h:205
namespace f4m_14164b520 {
class AnimationSpeedInformationDBData;
class BSAnimationDBData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationSpeedInformationDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAnimationDBData>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_14164b520

// @f4 0x14164b6b0
// AnimationSpeedInformationDBData::AnimationSpeedInformationDBData   animationspeedinformationsingleton.cpp:112
namespace f4m_14164b6c0 {
struct Member8
{
	char data[0x30];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	Member38 k38;
};
void AnimationSpeedInformation_ctor(void* apThis);
extern void* DAT_142dbf2f0[];
void SubgraphIdentifier_ctor(void* apThis);

Object* AnimationSpeedInformationDBData_ctor(Object* apThis)
{
	AnimationSpeedInformation_ctor(&apThis->k8);
	apThis->pVtable = DAT_142dbf2f0;
	SubgraphIdentifier_ctor(&apThis->k38);
	return apThis;
}
}   // namespace f4m_14164b6c0

// @f4 0x14164b6e0
// AnimationSpeedInformationHelperSingleton::AnimationSpeedInformationHelperSingleton   animationspeedinformationsingleton.cpp:34
namespace f4m_14164b6f0 {
struct SubgraphIdentifier { uint64_t ulIdentifier; };
class AnimationSpeedInformation;

struct BSTObjectArenaHeapAlloc {};
template<class T, class A, unsigned N> class BSTObjectArena : public A {
public:
    struct Page {
        T Items[N]; // element storage for one arena page
        Page* pNext;
    };

    struct Iterator {
        Iterator(char* pos, Page* page) : pPos(pos), pPage(page) {}
        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
        bool operator!=(const Iterator& other) const { return pPos != other.pPos; }
        Iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= reinterpret_cast<char*>(pPage->Items + N)) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<char*>(pPage->Items);
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Iterator end() const
    {
        char* pos = pCurrAddPos;
        if (pCurr && pos >= reinterpret_cast<char*>(pCurr->Items + N) && pCurr->pNext)
            pos = reinterpret_cast<char*>(pCurr->pNext->Items);
        return Iterator(pos, 0);
    }

    BSTObjectArena() throw() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0),
        pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() throw();
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> SubgraphArena;
// AnimationSystemUtils::RetrieveSpeedInfoSubgraphsWithFiles (not bound by name in the symbol map)
void AnimationSystemUtils_RetrieveSpeedInfoSubgraphsWithFiles(SubgraphArena&) throw();
namespace BSCRC32 {
    void GenerateCRC(unsigned int&, uint64_t, unsigned int) throw();
}

extern unsigned char DAT_14382bae0;
template<class K, class V> struct BSTScatterTableDefaultKVStorage;
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry;
template<class K> struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& key) const throw() {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key.ulIdentifier, 0);
        return crc;
    }
};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V, template<class, class> class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K,V,S> Entry;
    typedef A Allocator;
    typedef H Hash;
};
template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::Hash {
public:
    struct NoOpPreviousValueFunctor {};
    template<class F> bool SetAt(typename Traits::Entry*, unsigned int,
        const typename Traits::Key&, const typename Traits::Value&, F&) throw();
    BSTScatterTableKernel() throw() : uiSize(0), uiFree(0), uiLastFree(0),
        pTerminator(reinterpret_cast<typename Traits::Entry*>(&DAT_14382bae0)) {}
    unsigned int uiSize, uiFree, uiLastFree;
    typename Traits::Entry* pTerminator;
};
template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator {
public:
    BSTScatterTableBase() throw() : pTable(0) {}
    void SetAtImpl(const typename Traits::Key& key, const typename Traits::Value& value) throw() {
        NoOpPreviousValueFunctor previous;
        const unsigned int hash = this->Hash::operator()(key);
        while (!this->SetAt(pTable, hash, key, value, previous))
            Rehash();
    }
private:
    void Rehash() throw();
    typename Traits::Entry* pTable;
};
template<class K, class V> struct BSTDefaultScatterTable {
    typedef BSTScatterTableEntry<K,V,BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K,V,BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,BSTScatterTableHeapAllocator<Entry>,8> > Table;
};
template<class K,class V, template<class,class> class T> struct BSTHashMapTraits {};
template<class K,class V, template<class,class> class T> class BSTHashMap :
    public BSTHashMapTraits<K,V,T>, public T<K,V>::Table {};

class BSReadWriteLock {
public:
    BSReadWriteLock() throw();
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread; // inferred name
    volatile unsigned int uiLockCount; // inferred name
};
template<class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) throw() { lock.LockForWrite(); }
    static void Unlock(T& lock) throw() { lock.UnlockWrite(); }
};

class AnimationSpeedInformationHelperSingleton;
extern AnimationSpeedInformationHelperSingleton* DAT_145b02ec0;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    BSTSingletonSDM() throw() { DAT_145b02ec0 = static_cast<T*>(this); }
};

class AnimationSpeedInformationHelperSingleton :
    public BSTSingletonSDM<AnimationSpeedInformationHelperSingleton,BSTSingletonSDMOpStaticBuffer> {
public:
    AnimationSpeedInformationHelperSingleton() throw();
private:
    typedef const AnimationSpeedInformation* SpeedInfoPtr;
    BSTHashMap<SubgraphIdentifier,SpeedInfoPtr,BSTDefaultScatterTable> SpeedInfoMap;
    BSReadWriteLock InternalsLock;
};

// src: PC_PDB_2019 0x14164b6f0
AnimationSpeedInformationHelperSingleton::AnimationSpeedInformationHelperSingleton() throw()
{
    SubgraphArena SpeedInfoSubgraphsWithFileA;
    AnimationSystemUtils_RetrieveSpeedInfoSubgraphsWithFiles(SpeedInfoSubgraphsWithFileA);
    BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> lock(InternalsLock);
    SubgraphArena::Iterator it = SpeedInfoSubgraphsWithFileA.begin();
    SubgraphArena::Iterator end = SpeedInfoSubgraphsWithFileA.end();
    SpeedInfoPtr empty;
    if (it != end) {
        empty = 0;
        do {
            SpeedInfoMap.SetAtImpl(*it, empty);
            ++it;
        } while (it != end);
    }
}
}   // namespace f4m_14164b6f0

// @f4 0x14164b950
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapA   bstscattertable.h:1024
namespace f4m_14164b960 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct ScatterEntry
{
    uint32_t key;
    void* value;
    ScatterEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor(ScatterEntry* entry, void** value);


inline void ReleaseStorage(void* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
}

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor();
};

void ScatterTable::BSTScatterTableBase_dtor()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = 0;
    }
        }
        ReleaseStorage(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeSlotHint = 0;
        return;
    }
    capacity = 0;
    freeCount = 0;
    freeSlotHint = 0;
}
}   // namespace f4m_14164b960

// @f4 0x14164ba70
// AnimationSpeedInformationDBData::~AnimationSpeedInformationDBData   animationspeedinformationsingleton.cpp:114
namespace f4m_14164ba80 {
struct Object2_14164ba80;

extern void* DAT_145b02ec0;
extern void* DAT_142dbf2f0[];
void AnimationSpeedInformationHelperSingleton_RemoveSpeedInformationForSubgraph(void* registry, void* key);
void BSAnimationDBData_dtor(Object2_14164ba80* self);
void* AnimationSpeedInformation_dtor(void* member);

struct Object2_14164ba80 {
    void* vtable;
    uint8_t unk08[0x30];
    void* registryKey;
};

void* AnimationSpeedInformationDBData_dtor(Object2_14164ba80* self)
{
    self->vtable = DAT_142dbf2f0;
    if (DAT_145b02ec0 != 0 && self->registryKey != 0)
        AnimationSpeedInformationHelperSingleton_RemoveSpeedInformationForSubgraph(DAT_145b02ec0, &self->registryKey);
    BSAnimationDBData_dtor(self);
    return AnimationSpeedInformation_dtor(&self->unk08);
}
}   // namespace f4m_14164ba80

// @f4 0x14164bac0
// AnimationSpeedInformationHelperSingleton::~AnimationSpeedInformationHelperSingleton   animationspeedinformationsingleton.cpp:44
namespace f4m_14164bad0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145b02ec0;
unsigned __int64 BSTScatterTableBase_dtor(void*);

void AnimationSpeedInformationHelperSingleton_dtor(Object* apThis)
{
	unsigned __int64 r0 = BSTScatterTableBase_dtor(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145b02ec0 = 0;
}
}   // namespace f4m_14164bad0

// @f4 0x14164baf0
// AutoRegisterCreator<AnimationSpeedInformationDBData,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::`scalar deleting destructor'
namespace f4m_14164bb00 {
class BSAnimationDBData;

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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<AnimationSpeedInformationDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* AutoRegisterCreator_AnimationSpeedInformationDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14164bb00

// @f4 0x14164bb40
// AutoRegisterFactory<BSTDerivedCreator<AnimationSpeedInformationDBData,BSAnimationDBData>,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::`scalar deleting destructor'
namespace f4m_14164bb50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14164bb50

// @f4 0x14164bb90
// BSTDerivedCreator<AnimationSpeedInformationDBData,BSAnimationDBData>::`scalar deleting destructor'
namespace f4m_14164bba0 {
class BSAnimationDBData;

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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<AnimationSpeedInformationDBData, BSAnimationDBData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* BSTDerivedCreator_AnimationSpeedInformationDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14164bba0

// @f4 0x14164bbe0
// BSTScatterTableEntry<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14164bbf0 {
struct MemoryManager;

struct LinkedObject
{
    void* dispatch;
    void* owner;
    void* link;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

LinkedObject* BSTScatterTableEntry_scalar_deleting_destructor(LinkedObject* object, uint32_t flags)
{
    object->link = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14164bbf0

// @f4 0x14164bc30
// AnimationSpeedInformationDBData::`scalar deleting destructor'
namespace f4m_14164bc40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    void* m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_142dbf2f0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b02ec0;
void* BSAnimationDBData_dtor(void*);
void* AnimationSpeedInformationHelperSingleton_RemoveSpeedInformationForSubgraph(void*, void*);
void* AnimationSpeedInformation_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* AnimationSpeedInformationDBData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dbf2f0;
    if (DAT_145b02ec0 != 0 && apArg1->m38 != 0)
    {
        AnimationSpeedInformationHelperSingleton_RemoveSpeedInformationForSubgraph(DAT_145b02ec0, &apArg1->m38);
    }
    BSAnimationDBData_dtor(apArg1);
    AnimationSpeedInformation_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14164bc40

// @f4 0x14164bcc0
// AnimationSpeedInformationHelperSingleton::`scalar deleting destructor'
namespace f4m_14164bcd0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The singleton pointer.
extern void* DAT_145b02ec0;

struct Singleton14164bcd0 {
    void* vftable;       // 00
    char pad08[8];
    char source[0x50];   // 10

    Singleton14164bcd0* AnimationSpeedInformationHelperSingleton_scalar_deleting_destructor(uint32_t flags);
};
// Destructor of the member at +0x10.
void BSTScatterTableBase_dtor(void* source);

// Scalar deleting destructor of a singleton: destroy the member, clear the singleton pointer, free when asked.
Singleton14164bcd0* Singleton14164bcd0::AnimationSpeedInformationHelperSingleton_scalar_deleting_destructor(uint32_t flags)
{
    BSTScatterTableBase_dtor(source);
    DAT_145b02ec0 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14164bcd0

// @f4 0x14164bed0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14164bee0 {
struct MemoryManager;
struct ArrayAllocator
{
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void* ArrayAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    const size_t elementSize = 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, elementSize * count, 0, false);
}
}   // namespace f4m_14164bee0

// @f4 0x14164bf40
// BSTDerivedCreator<AnimationSpeedInformationDBData,BSAnimationDBData>::Create   bstcreatefactory.h:110
namespace f4m_14164bf50 {
struct Result1;

struct Member8_Result1
{
	char data[0x30];
};

struct Member38_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	Member8_Result1 k8;
	Member38_Result1 k38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142dbf2f0[];
void MemoryManager_UpdateInitState(void*, void*);
void AnimationSpeedInformation_ctor(void*);
void SubgraphIdentifier_ctor(void*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x40, 0, false));
	if (r1)
	{
	AnimationSpeedInformation_ctor(&r1->k8);
	r1->pVtable = DAT_142dbf2f0;
	SubgraphIdentifier_ctor(&r1->k38);
	return r1;
	}
	return r1;
}
}   // namespace f4m_14164bf50

// @f4 0x14164bfc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14164bfd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14164bfd0

// @f4 0x14164c000
// BSTDerivedCreator<AnimationSpeedInformationDBData,BSAnimationDBData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
namespace f4m_14164c010 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSAnimationDBData* product)
{
    delete product;
}
}   // namespace f4m_14164c010
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x14164c020
// BSTSingletonSDMOpStaticBuffer<AnimationSpeedInformationHelperSingleton>::Destroy   bstsingleton.h:225
namespace f4m_14164c030 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145b02ec0;
unsigned __int64 BSTScatterTableBase_dtor(void*);

void BSTSingletonSDMOpStaticBuffer_Destroy(Object* apThis)
{
	unsigned __int64 r0 = BSTScatterTableBase_dtor(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145b02ec0 = 0;
}
}   // namespace f4m_14164c030

// @f4 0x14164c060
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHea   bstscattertable.h:301
namespace f4m_14164c070 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_3(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14164c070

// @f4 0x14164c0c0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapA   bstscattertable.h:1133
namespace f4m_14164c0d0 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_14164c0d0

// @f4 0x14164c160
// AnimationSpeedInformationDBData::GetDBDataTypeImpl   animationspeedinformationsingleton.cpp:123
namespace f4m_14164c170 {
extern char AnimationSpeedInformationDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationSpeedInformationDBData_GetDBDataTypeImpl() const;
};

const void* BGSProcedureRangeExecState::AnimationSpeedInformationDBData_GetDBDataTypeImpl() const
{
    return &AnimationSpeedInformationDBDataNameSC_f;
}
}   // namespace f4m_14164c170

// @f4 0x14164c170
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHea   bstscattertable.h:236
namespace f4m_14164c180 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14164c180

// @f4 0x14164c1d0
// AnimationSpeedInformationHelperSingleton::GetSpeedInformationForSubgraph   animationspeedinformationsingleton.cpp:49
namespace f4m_14164c1e0 {
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, void* text, uint32_t seed);

// An interned-string key.  src: reasoned name
struct StringKey
{
    void* m_pData;  // 0x00
};

// One chained map entry: key, value, next.  src: reasoned name
struct MapNode
{
    uint64_t m_uiKey;    // 0x00
    uint64_t m_uiValue;  // 0x08
    MapNode* m_pNext;    // 0x10
};

// The locked map the lookup walks.  src: reasoned name
struct LockedMap
{
    uint8_t m_auGap00[0x14];
    uint32_t m_uiCount;      // 0x14
    uint8_t m_auGap18[8];
    MapNode* m_pSentinel;    // 0x20
    uint8_t m_auGap28[8];
    MapNode* m_pTable;       // 0x30
    BSSpinLock m_kLock;      // 0x38
};

// Holds the map's spin lock for the duration of the lookup.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock)
        : m_pLock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock() throw()
    {
        if (m_pLock != NULL)
            BSReadWriteLock_UnlockRead(m_pLock);
    }

    BSSpinLock* m_pLock;
};

// src: reasoned name — looks the key up under the map's lock and returns its value.
uint64_t AnimationSpeedInformationHelperSingleton_GetSpeedInformationForSubgraph(LockedMap* self, const StringKey* key)
{
    ScopedLock guard(&self->m_kLock);

    uint64_t result = 0;

    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key->m_pData, 0);

    MapNode* found = NULL;
    MapNode* table = self->m_pTable;
    if (table != NULL)
    {
        MapNode* entry = &table[hash & (self->m_uiCount - 1)];
        if (entry != NULL && entry->m_pNext != NULL)
        {
            do
            {
                if (entry->m_uiKey == (uint64_t)key->m_pData)
                {
                    found = entry;
                    break;
                }
                entry = entry->m_pNext;
            } while (entry != NULL && entry != self->m_pSentinel);
        }
    }

    if (found > (MapNode*)0)
        result = found->m_uiValue;

    return result;
}
}   // namespace f4m_14164c1e0

// @f4 0x14164c2d0
// BSTSingletonSDM<AnimationSpeedInformationHelperSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14164c2e0 {
extern unsigned char DAT_145b02ed0[];
extern void* DAT_145b02ec0;
void* AnimationSpeedInformationHelperSingleton_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145b02ec0 == 0)
    {
        DAT_145b02ec0 = AnimationSpeedInformationHelperSingleton_ctor(DAT_145b02ed0);
    }
}
}   // namespace f4m_14164c2e0

// @f4 0x14164c300
// BSTSingletonSDMBase<BSTSDMTraits<AnimationSpeedInformationHelperSingleton,BSTSingletonSDMOpStaticBuffer<AnimationSpeedInformationHelperSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_14164c310 {
extern unsigned char DAT_145b02ed0[];
extern void* DAT_145b02ec0;
void* AnimationSpeedInformationHelperSingleton_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145b02ec0 == 0)
    {
        DAT_145b02ec0 = AnimationSpeedInformationHelperSingleton_ctor(DAT_145b02ed0);
    }
}
}   // namespace f4m_14164c310

// @f4 0x14164c350
// BSTSingletonSDM<AnimationSpeedInformationHelperSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14164c360 {
struct Part_14164c360
{
    void BSTScatterTableBase_dtor() throw();
    char pad[8];
};

struct Singleton_14164c360
{
    char pad00[0x10];
    Part_14164c360 part;        // 0x10
};

extern Singleton_14164c360* DAT_145b02ec0;

void BSTSingletonSDM_KillSDM()
{
    if (DAT_145b02ec0)
    {
        DAT_145b02ec0->part.BSTScatterTableBase_dtor();
        DAT_145b02ec0 = 0;
    }
}
}   // namespace f4m_14164c360

// @f4 0x14164c380
// BSTSingletonSDMBase<BSTSDMTraits<AnimationSpeedInformationHelperSingleton,BSTSingletonSDMOpStaticBuffer<AnimationSpeedInformationHelperSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_14164c390 {
extern void* DAT_145b02ec0;

void BSTScatterTableBase_dtor(void* ptr);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145b02ec0)
    {
        BSTScatterTableBase_dtor((char*)DAT_145b02ec0 + 0x10);
        DAT_145b02ec0 = NULL;
    }
}
}   // namespace f4m_14164c390

// @f4 0x14164c4e0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHea   bstscattertable.h:148
namespace f4m_14164c4f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14164c4f0

// @f4 0x14164c4f0
// BSTSingletonSDMOpStaticBuffer<AnimationSpeedInformationHelperSingleton>::QBuffer   bstsingleton.h:212
namespace f4m_14164c500 {
extern char DAT_145b02ed0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer() const
{
    return &DAT_145b02ed0;
}
}   // namespace f4m_14164c500

// @f4 0x14164c500
// BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTDefaultScatterTable<SubgraphIdentifier,AnimationSpeedInformation const *> > >::QContainsKey   bsthashmap.h:216
namespace f4m_14164c510 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_14164c510

// @f4 0x14164c510
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHea   bstscattertable.h:360
namespace f4m_14164c520 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14164c520
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_14164c520* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_14164c520

// @f4 0x14164c580
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapA   bstscattertable.h:1138
namespace f4m_14164c590 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_14164c590 { uint64_t key; void* value; ScatterEntry_14164c590* next; };

struct ScatterTable_14164c590 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14164c590* sentinel;
    uint8_t pad18[8];
    ScatterEntry_14164c590* entries;

    __forceinline ScatterEntry_14164c590* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_14164c590* result = 0;
        if (entries) {
            ScatterEntry_14164c590* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_14164c590(ScatterTable_14164c590* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_14164c590

// @f4 0x14164c6a0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapA   bstscattertable.h:916
namespace f4m_14164c6b0 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14164c6b0

// @f4 0x14164c880
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHea   bstscattertable.h:370
namespace f4m_14164c890 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14164c890

// @f4 0x14164c9d0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,AnimationSpeedInformation const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapA   bstscattertable.h:1077
namespace f4m_14164c9e0 {
// The chained bucket table the insert helpers work on: a power-of-two bucket array at
// +0x20 plus the free-entry list and the counters that track it.  The entries themselves
// are 0x18 bytes: key at +0, value at +8, chain link at +0x10.
// src: reasoned name (the neighbouring find, grow and remove routines use the same layout)
struct HashContainer {
    uint32_t unk00;
    uint32_t bucketCount;
    int32_t freeCount;
    uint32_t nextFree;
    void* chainEnd;
    uint64_t unk18;
    void* buckets;
};

// Hashes a key and stores the 32-bit result at the given address.
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// Puts a key/value pair into the bucket the hash selects.  The trailing flag is
// unused on this insert path.
bool BSTScatterTableKernel_SetAt(HashContainer* self, void* buckets, uint32_t hash, const uint64_t* key,
                   const uint64_t* value, bool* inserted);

// Grows the bucket array and rehashes the entries already stored.
void BSTScatterTableBase_Rehash(HashContainer* self);

// Adds one key/value pair, growing the table until the pair fits.
void BSTScatterTableBase_SetAtImpl_3(HashContainer* self, const uint64_t* key, const uint64_t* value)
{
    uint32_t hash;
    bool inserted;

    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint32_t bucketHash = hash;
    while (!BSTScatterTableKernel_SetAt(self, self->buckets, bucketHash, key, value, &inserted))
        BSTScatterTableBase_Rehash(self);
}
}   // namespace f4m_14164c9e0

// @f4 0x142ae07b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ae07c0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ae07c0

// @f4 0x142ae07c0
// `anonymous namespace'::`dynamic initializer for 'AnimationSpeedInformationDBDataNameSC''   animationspeedinformationsingleton.cpp:28
namespace f4m_142ae07d0 {
class BSFixedString;
extern BSFixedString AnimationSpeedInformationDBDataNameSC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_AnimationSpeedInformationDBDataNameSC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "AnimationSpeedInformationDBData" string literal.
void InitializeAnimationSpeedInformationDBDataFixedString()
{
    BSFixedString_ctor(&AnimationSpeedInformationDBDataNameSC_f, "AnimationSpeedInformationDBData");
    atexit_f(destroy_AnimationSpeedInformationDBDataNameSC);
}
}   // namespace f4m_142ae07d0

// @f4 0x142ae07f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ae0800 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ae0800

// @f4 0x142ae0810
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ae0820 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ae0820

// @f4 0x142ae0830
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae0840 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae0840

// @f4 0x142ae0840
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ae0850 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ae0850

// @f4 0x142ae0860
// `anonymous namespace'::`dynamic initializer for 'registerAnimationSpeedInformationDBData''   animationspeedinformationsingleton.cpp:156
namespace f4m_142ae0870 {
extern unsigned char destroy_registerAnimationSpeedInformationDBData[];
extern unsigned char DAT_142dbf350[];
extern unsigned char registerAnimationSpeedInformationDBData_f[];
extern unsigned char AnimationSpeedInformationDBDataNameSC_f[];
unsigned char BSTScatterTableKernel_SetAt_3(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_Rehash_2(__int64);
void BSCRC32_GenerateCRC(__int64, __int64, int);

void init_registerAnimationSpeedInformationDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)registerAnimationSpeedInformationDBData_f);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance();
        v1017 = (__int64)((__int64)(*(__int64*)AnimationSpeedInformationDBDataNameSC_f));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)AnimationSpeedInformationDBDataNameSC_f);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)BSTScatterTableKernel_SetAt_3((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_2((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)AnimationSpeedInformationDBDataNameSC_f);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_3((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142dbf350);
    __int64 v1088 = (__int64)((__int64)destroy_registerAnimationSpeedInformationDBData);
    *(__int64*)registerAnimationSpeedInformationDBData_f = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142ae0870

// @f4 0x142bfc460
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfc470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfc470

// @f4 0x142bfc470
// `anonymous namespace'::`dynamic atexit destructor for 'AnimationSpeedInformationDBDataNameSC''
namespace f4m_142bfc480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AnimationSpeedInformationDBDataNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_AnimationSpeedInformationDBDataNameSC() { BSFixedString_dtor(&AnimationSpeedInformationDBDataNameSC_f); }
}   // namespace f4m_142bfc480

// @f4 0x142bfc480
// `anonymous namespace'::`dynamic atexit destructor for 'registerAnimationSpeedInformationDBData''
namespace f4m_142bfc490 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* registerAnimationSpeedInformationDBData_f;

void destroy_registerAnimationSpeedInformationDBData_2()
{
    registerAnimationSpeedInformationDBData_f = &DAT_142db9b48;
}
}   // namespace f4m_142bfc490
