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
