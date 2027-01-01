#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416ab530
// AnimationStanceDataSingleton::InitSDM   animationstancedatasingleton.cpp:191
namespace f4m_1416ab540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02fb8;
extern SingletonSource DAT_145b030c0;
Singleton* AnimationStanceDataHelperSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void AnimationStanceDataSingleton_InitSDM()
{
    if (!DAT_145b02fb8)
        DAT_145b02fb8 = AnimationStanceDataHelperSingleton_ctor(&DAT_145b030c0);
}
}   // namespace f4m_1416ab540

// @f4 0x1416ab560
// AnimationStanceDataSingleton::KillSDM   animationstancedatasingleton.cpp:197
namespace f4m_1416ab570 {
extern char* DAT_145b02fb8;
extern char BSTScatterTableKernel_NoOpFunctor;

void BSTScatterTableBase_KillTable(void* list, void* callback, bool flag);

// src: reasoned; unregisters the global object callback (+0x10 list) and clears the global. Name unknown.
void AnimationStanceDataSingleton_KillSDM()
{
    if (DAT_145b02fb8) {
        BSTScatterTableBase_KillTable(DAT_145b02fb8 + 0x10, &BSTScatterTableKernel_NoOpFunctor, true);
        DAT_145b02fb8 = 0;
    }
}
}   // namespace f4m_1416ab570

// @f4 0x1416ab5a0
// AnimationStanceDataSingleton::GetStanceDataTypeName   animationstancedatasingleton.cpp:203
namespace f4m_1416ab5b0 {
extern char AnimationStanceDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceDataSingleton_GetStanceDataTypeName() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceDataSingleton_GetStanceDataTypeName() const
{
    return &AnimationStanceDBDataNameSC_f;
}
}   // namespace f4m_1416ab5b0

// @f4 0x1416ab5b0
// AnimationStanceDataSingleton::GetAnimationStanceDataRelativePath   animationstancedatasingleton.cpp:211
namespace f4m_1416ab5c0 {
// Returns the string "Meshes\\AnimTextData\\AnimationStanceData".  src: STRING "Meshes\\AnimTextData\\AnimationStanceData"
const char* GetMeshesAnimTextDataAnimationStanceDataPath()
{
    return "Meshes\\AnimTextData\\AnimationStanceData";
}
}   // namespace f4m_1416ab5c0

// @f4 0x1416ab5c0
// AnimationStanceDataSingleton::GetStanceDataForSubgraph   animationstancedatasingleton.cpp:222
namespace f4m_1416ab5d0 {
struct Manager;

extern Manager* DAT_145b02fb8;

void AnimationStanceDataHelperSingleton_GetStanceDataForSubgraph(Manager* manager, void* first, void* second);

// Forwards both arguments to the global manager.
void AnimationStanceDataSingleton_GetStanceDataForSubgraph(void* first, void* second)
{
    AnimationStanceDataHelperSingleton_GetStanceDataForSubgraph(DAT_145b02fb8, first, second);
}
}   // namespace f4m_1416ab5d0

// @f4 0x1416ab5e0
// AnimationStanceDataSingleton::QueueStanceDataForSubgraph   animationstancedatasingleton.cpp:231
namespace f4m_1416ab5f0 {
struct FixedStringBuffer260_1416ab5f0 {
    char m_o00[0x108];
    const char* m_o108;
    uint32_t m_o110;
    uint32_t m_o114;
};

extern char DAT_142c4bb83;
extern uint8_t AnimationStanceDBDataNameSC_f;
extern int BSStringT_SPrintF(FixedStringBuffer260_1416ab5f0*, const char*, ...);
extern void FilePathUtilities_Join(const char*, const char*, FixedStringBuffer260_1416ab5f0*);
extern void* BShkbHkxDB_QueuedHandles_AddRequest(void*, const char*, uint32_t, void*);

void* AnimationStanceDataSingleton_QueueStanceDataForSubgraph(uint64_t* a1, void* a2) {
    FixedStringBuffer260_1416ab5f0 buf1;
    buf1.m_o108 = nullptr;
    buf1.m_o110 = 0;

    FixedStringBuffer260_1416ab5f0 buf2;
    buf2.m_o108 = nullptr;
    buf2.m_o110 = 0;

    BSStringT_SPrintF(&buf1, "%llu.txt", *a1);
    const char* s1 = buf1.m_o108 ? buf1.m_o108 : &DAT_142c4bb83;
    FilePathUtilities_Join("Meshes\\AnimTextData\\AnimationStanceData", s1, &buf2);
    const char* s2 = buf2.m_o108 ? buf2.m_o108 : &DAT_142c4bb83;
    return BShkbHkxDB_QueuedHandles_AddRequest(a2, s2, 0, &AnimationStanceDBDataNameSC_f);
}
}   // namespace f4m_1416ab5f0

// @f4 0x1416ab6a0
// <lambda_b422edfda53be11aba03e6c6dff999b8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1416ab6b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b422edfd_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1416ab6b0

// @f4 0x1416ab730
// <lambda_3b9aff89546ae48bee2979d85490f554>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1416ab740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b9aff89_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1416ab740

// @f4 0x1416ab780
// <lambda_3b9aff89546ae48bee2979d85490f554>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1416ab790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b9aff89(ManagedObject* const& object)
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
}   // namespace f4m_1416ab790

// @f4 0x1416ab7e0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:606
namespace f4m_1416ab7f0 {
struct RefObj_1416ab7f0 {
    virtual ~RefObj_1416ab7f0();
    volatile long refCount;
};

struct SmartPtr_1416ab7f0 {
    RefObj_1416ab7f0* ptr;

    __forceinline ~SmartPtr_1416ab7f0() {
        RefObj_1416ab7f0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }

    __forceinline SmartPtr_1416ab7f0& operator=(const SmartPtr_1416ab7f0& o) {
        RefObj_1416ab7f0* np = o.ptr;
        RefObj_1416ab7f0* old = ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
};

struct ScatterEntry_1416ab7f0 {
    uint64_t key;
    SmartPtr_1416ab7f0 value;
    ScatterEntry_1416ab7f0* next;

    __forceinline ~ScatterEntry_1416ab7f0() {
        next = 0;
    }
};

struct ExtractFunctor_1416ab7f0 {
    SmartPtr_1416ab7f0* outValue;
};

struct ScatterTable_1416ab7f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1416ab7f0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1416ab7f0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_1416ab7f0* pred);
};

// src: PC_PDB_2019 0x1416ab7f0
bool ScatterTable_1416ab7f0::ConditionalRemoveAt(ScatterEntry_1416ab7f0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_1416ab7f0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1416ab7f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1416ab7f0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1416ab7f0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1416ab7f0();
                    } else {
                        cur->~ScatterEntry_1416ab7f0();
                        memcpy_s(cur, sizeof(ScatterEntry_1416ab7f0), next, sizeof(ScatterEntry_1416ab7f0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1416ab7f0

// @f4 0x1416ab9b0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:342
namespace f4m_1416ab9c0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1416ab9c0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_2(HashTableHeader_1416ab9c0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_1416ab9c0

// @f4 0x1416ac210
// AnimationStanceDataHelperSingleton::AnimationStanceDataHelperSingleton   animationstancedatasingleton.cpp:32
namespace f4m_1416ac220 {
struct SubgraphIdentifier { uint64_t ulIdentifier; };
class IAnimationStanceData;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class P> class BSTSmartPointer {
public:
    T* pPtr;
};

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

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> StanceArena;
namespace AnimationSystemUtils {
    void RetrieveStanceInfoSubgraphsWithFiles(StanceArena&) throw();
}
namespace BSCRC32 {
    void GenerateCRC(unsigned int&, uint64_t, unsigned int) throw();
}

extern unsigned char DAT_14382c0c8;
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
        pTerminator(reinterpret_cast<typename Traits::Entry*>(&DAT_14382c0c8)) {}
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

class AnimationStanceDataHelperSingleton;
extern AnimationStanceDataHelperSingleton* DAT_145b02fb8;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    BSTSingletonSDM() throw() { DAT_145b02fb8 = static_cast<T*>(this); }
};

class AnimationStanceDataHelperSingleton :
    public BSTSingletonSDM<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer> {
public:
    AnimationStanceDataHelperSingleton() throw();
private:
    typedef BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount> StancePtr;
    BSTHashMap<SubgraphIdentifier,StancePtr,BSTDefaultScatterTable> StanceDataMap;
    BSReadWriteLock InternalsLock;
};

// src: PC_PDB_2019 0x1416ac220
AnimationStanceDataHelperSingleton::AnimationStanceDataHelperSingleton() throw()
{
    StanceArena StanceInfoSubgraphsWithFileA;
    AnimationSystemUtils::RetrieveStanceInfoSubgraphsWithFiles(StanceInfoSubgraphsWithFileA);
    BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> lock(InternalsLock);
    StanceArena::Iterator it = StanceInfoSubgraphsWithFileA.begin();
    StanceArena::Iterator end = StanceInfoSubgraphsWithFileA.end();
    StancePtr empty;
    if (it != end) {
        empty.pPtr = 0;
        do {
            StanceDataMap.SetAtImpl(*it, empty);
            ++it;
        } while (it != end);
    }
}
}   // namespace f4m_1416ac220

// @f4 0x1416ac410
// AnimationStanceDataSingletonDBData::AnimationStanceDataSingletonDBData   animationstancedatasingleton.cpp:133
namespace f4m_1416ac420 {
extern void* DAT_142dc08c0[];
void SubgraphIdentifier_ctor(void* apThis);

void** AnimationStanceDataSingletonDBData_ctor(void** apThis)
{
	*apThis = DAT_142dc08c0;
	SubgraphIdentifier_ctor(apThis + 1);
	return apThis;
}
}   // namespace f4m_1416ac420

// @f4 0x1416ac6c0
// AnimationStanceDataHelperSingleton::~AnimationStanceDataHelperSingleton   animationstancedatasingleton.cpp:43
namespace f4m_1416ac6d0 {
extern uint8_t BSTScatterTableKernel_NoOpFunctor;
extern void* DAT_145b02fb8;

void BSTScatterTableBase_KillTable(void* arg0, void* arg1, bool arg2);

void AnimationStanceDataHelperSingleton_dtor(uint8_t* object)
{
    BSTScatterTableBase_KillTable(object + 0x10, &BSTScatterTableKernel_NoOpFunctor, true);
    DAT_145b02fb8 = 0;
}
}   // namespace f4m_1416ac6d0

// @f4 0x1416ac6f0
// AnimationStanceDataSingletonDBData::~AnimationStanceDataSingletonDBData   animationstancedatasingleton.cpp:135
namespace f4m_1416ac700 {
// The base animation database object.  src: RTTI (base of the class, placeholder name binds the destructor)
class _FUN_1414a5c20
{
public:
    virtual ~_FUN_1414a5c20();
};

// The singleton stance database.  src: RTTI (class key)
class AnimationStanceDataSingletonDBData : public _FUN_1414a5c20
{
public:
    virtual ~AnimationStanceDataSingletonDBData();

    void* m_pUnk008;  // 0x08
};

// The global stance database registry.  src: reasoned name
extern "C" uint8_t* DAT_145b02fb8;

// Removes a registered stance database entry.  src: reasoned name
extern "C" void AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(void* pRegistry, void** ppEntry);

AnimationStanceDataSingletonDBData::~AnimationStanceDataSingletonDBData()
{
    if (DAT_145b02fb8 != NULL && m_pUnk008 != NULL)
        AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(DAT_145b02fb8, &m_pUnk008);
}
}   // namespace f4m_1416ac700

// @f4 0x1416ac950
// AnimationStanceDataHelperSingleton::`scalar deleting destructor'
namespace f4m_1416ac960 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b02fb8;
void* BSTScatterTableBase_KillTable(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_3();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* AnimationStanceDataHelperSingleton_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_KillTable(&apArg1->m10, BSTScatterTableKernel_NoOpFunctor_3, 1);
    DAT_145b02fb8 = 0;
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
}   // namespace f4m_1416ac960

// @f4 0x1416ac9c0
// AnimationStanceDataSingletonDBData::`scalar deleting destructor'
namespace f4m_1416ac9d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142dc08c0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b02fb8;
void* BSAnimationDBData_dtor(void*);
void* AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* AnimationStanceDataSingletonDBData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dc08c0;
    if (DAT_145b02fb8 != 0 && apArg1->m8 != 0)
    {
        AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(DAT_145b02fb8, &apArg1->m8);
    }
    BSAnimationDBData_dtor(apArg1);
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
}   // namespace f4m_1416ac9d0

// @f4 0x1416acbf0
// BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4>::Create   bstcreatefactory.h:79
namespace f4m_1416acc00 {
class BSFixedString;
class FactoryManager_1416acc00;

class FactoryCreator_1416acc00
{
public:
    virtual ~FactoryCreator_1416acc00();
    virtual void* Create();
};

FactoryManager_1416acc00* BSTSingletonImplicit_QInstance_2();
FactoryCreator_1416acc00* BSTFactoryManager_GetFactory(FactoryManager_1416acc00* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1416acc00(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1416acc00* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance_2(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1416acc00

// @f4 0x1416acc30
// BSTDerivedCreator<AnimationStanceDataSingletonDBData,BSAnimationDBData>::Create   bstcreatefactory.h:110
namespace f4m_1416acc40 {
struct Result1;

struct Member8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	Member8_Result1 k8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142dc08c0[];
void MemoryManager_UpdateInitState(void*, void*);
void SubgraphIdentifier_ctor(void*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->pVtable = DAT_142dc08c0;
	SubgraphIdentifier_ctor(&r1->k8);
	return r1;
	}
	return r1;
}
}   // namespace f4m_1416acc40

// @f4 0x1416acd20
// BSTSingletonSDMOpStaticBuffer<AnimationStanceDataHelperSingleton>::Destroy   bstsingleton.h:225
namespace f4m_1416acd30 {
extern uint8_t BSTScatterTableKernel_NoOpFunctor;
extern void* DAT_145b02fb8;

void BSTScatterTableBase_KillTable(void* arg0, void* arg1, bool arg2);

void BSTSingletonSDMOpStaticBuffer_Destroy(uint8_t* object)
{
    BSTScatterTableBase_KillTable(object + 0x10, &BSTScatterTableKernel_NoOpFunctor, true);
    DAT_145b02fb8 = 0;
}
}   // namespace f4m_1416acd30

// @f4 0x1416acd90
// BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData   bsthashmap.h:211
namespace f4m_1416acda0 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1416acda0

// @f4 0x1416acfc0
// AnimationStanceDataSingletonDBData::GetDBDataTypeImpl   animationstancedatasingleton.cpp:144
namespace f4m_1416acfd0 {
extern char AnimationStanceDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceDataSingletonDBData_GetDBDataTypeImpl() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceDataSingletonDBData_GetDBDataTypeImpl() const
{
    return &AnimationStanceDBDataNameSC_f;
}
}   // namespace f4m_1416acfd0

// @f4 0x1416ad250
// BSTSingletonSDM<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1416ad260 {
extern char* DAT_145b02fb8;
extern char BSTScatterTableKernel_NoOpFunctor;

void BSTScatterTableBase_KillTable(void* list, void* callback, bool flag);

// src: reasoned; unregisters the global object callback (+0x10 list) and clears the global (a second copy). Name unknown.
void BSTSingletonSDM_KillSDM()
{
    if (DAT_145b02fb8) {
        BSTScatterTableBase_KillTable(DAT_145b02fb8 + 0x10, &BSTScatterTableKernel_NoOpFunctor, true);
        DAT_145b02fb8 = 0;
    }
}
}   // namespace f4m_1416ad260

// @f4 0x1416ad290
// BSTSingletonSDMBase<BSTSDMTraits<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer<AnimationStanceDataHelperSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_1416ad2a0 {
struct Holder_1416ad2a0
{
    char pad[0x10];
    char member[8];
};

extern Holder_1416ad2a0* DAT_145b02fb8;
extern char BSTScatterTableKernel_NoOpFunctor;

void BSTScatterTableBase_KillTable(void* member, void* arg, bool flag);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145b02fb8)
    {
        BSTScatterTableBase_KillTable(DAT_145b02fb8->member, &BSTScatterTableKernel_NoOpFunctor, true);
        DAT_145b02fb8 = 0;
    }
}
}   // namespace f4m_1416ad2a0

// @f4 0x1416ad2d0
// AnimationStanceDataSingletonDBData::LoadImpl   animationstancedatasingleton.cpp:152
namespace f4m_1416ad2e0 {
// ---------------------------------------------------------------------------
// Types used by the animation stance data loading code.
// ---------------------------------------------------------------------------

namespace BSStringPool {
	struct Entry;
}

// A string with its own fixed-size buffer.  src: PDB 1.10.155
template <unsigned short N>
class BSStaticStringT
{
public:
	char pMemberString[N];
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

// A node of the animation graph; the value that names a subgraph.  src: PDB 1.10.155
struct SubgraphIdentifier
{
	SubgraphIdentifier(unsigned __int64 aulIdentifier);

	unsigned __int64 ulIdentifier;
};

namespace BSResource {
	class Stream;
}

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155
template <class T, template <class> class RefPolicy>
class BSTSmartPointer
{
public:
	T* pPtr;
};

// src: PDB 1.10.155
class NiBinaryStream
{
public:
	void* pVtbl;
	unsigned __int64 m_uiAbsoluteCurrentPos;
};

// A stream over a resource file; its storage sits at 0x10.  src: PDB 1.10.155
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
	BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
	void* pBuffer;
	unsigned __int64 uiStreamPos;
	int eLastError;
};

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	unsigned int uiRefCount;
};

class AnimationBoneTransformData;
class NiAVObject;

// src: PDB 1.10.155
class IAnimationStanceData : public BSIntrusiveRefCounted
{
public:
	virtual ~IAnimationStanceData();
	virtual void AddNodeLocationData(unsigned int auiNodeIndex, const AnimationBoneTransformData* apTransformData);
	virtual void AddFireLocationData(unsigned int auiNodeIndex, const void* apLocationPoint, const AnimationBoneTransformData* apTransformData);
	virtual void AddFireLocationData(const void* apTransformData, unsigned int auiNodeIndex, const void* apLocationPoint, const void* apLocationPoint2);
	virtual void GenerateNodeLocationDataArray(const NiAVObject* apRoot, void* apOut);
	virtual void GenerateFireLocationDataArray(unsigned int auiNodeIndex, const NiAVObject* apRoot, const void* apLocationPoint, void* apOut);
	virtual const BSFixedString* GetType();
	virtual bool LoadBinary(NiBinaryStream* apStream);
};

// src: PDB 1.10.155
template <class T>
struct IBSTCreator
{
	virtual ~IBSTCreator();
	virtual T* Create();
	virtual void Destroy(const T* apObject);
};

// src: PDB 1.10.155
template <class KeyT, class ValueT>
struct BSTScatterTableDefaultKVStorage
{
	KeyT Key;
	ValueT Value;
};

// src: PDB 1.10.155
template <class KeyT, class ValueT>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<KeyT, ValueT>
{
	BSTScatterTableEntry* pNext;
};

// The open-addressing table that backs a static hash map.  src: PDB 1.10.155
template <class EntryT>
struct BSTScatterTableKernel
{
	unsigned char pAllocatorStorage[0xc];
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	EntryT* pTerminator;
	unsigned char pTableStorage[0xc0];
	EntryT* pTable;
};

// src: PDB 1.10.155
template <class T>
class BSTSingletonImplicit
{
public:
	static T& QInstance();
};

// src: PDB 1.10.155
template <class KeyT, class ValueT, unsigned int N, template <class> class SingletonPolicy>
class BSTFactoryManager : public BSTSingletonImplicit<BSTFactoryManager<KeyT, ValueT, N, SingletonPolicy> >
{
public:
	typedef BSTScatterTableEntry<KeyT, ValueT*> TableEntry;

	BSTScatterTableKernel<TableEntry> Factories;
};

// src: PDB 1.10.155
class AnimationStanceDataHelperSingleton
{
public:
	bool AddStanceDataForSubgraph(const SubgraphIdentifier& arIdentifier, const BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& arStanceData);
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, BSTSingletonImplicit> AnimationStanceDataFactoryManager;
typedef AnimationStanceDataFactoryManager::TableEntry AnimationStanceDataFactoryEntry;

// src: PDB 1.10.155
class BSAnimationDBData
{
public:
	virtual ~BSAnimationDBData();          // vtable slot 0
	virtual bool GetDBDataTypeImpl();      // vtable slot 1
};

// src: PDB 1.10.155
struct AnimationStanceDataSingletonDBData : BSAnimationDBData
{
private:
	virtual bool LoadImpl(const char* apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream);  // vtable slot 2

public:
	SubgraphIdentifier IdentifierForData;
};

// ---------------------------------------------------------------------------
// External routines and data.  The constructors and destructors below keep the
// names the executable binds them to; the two objects they build are released
// by explicit calls, so the function carries no exception cleanup for them.
// ---------------------------------------------------------------------------

void BSResourceNiBinaryStream_ctor(BSResourceNiBinaryStream* apStream, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, bool abTakeOwnership, bool abSync);
void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream* apStream);
void BSFixedString_ctor(BSFixedString* apString);   // BSFixedString::BSFixedString  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apString);   // BSFixedString::~BSFixedString  // src: PDB 1.10.155
void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream& arStream, BSFixedString& arString);  // SaveLoadBinaryHelpers  // src: PDB 1.10.155

namespace BSCRC32 {
	void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aullData, unsigned int auiLen);
}

namespace FilePathUtilities {
	bool SplitPath(const char* apPath, BSStaticStringT<260>& arFileName, BSStaticStringT<260>& arExtension);
	bool SplitExt(const char* apPath, BSStaticStringT<260>& arFileName, BSStaticStringT<260>& arExtension);
}

extern "C" {
extern unsigned __int64 DAT_145b02fb8;
extern const char DAT_142c4bb83[];
extern unsigned __int64 (*imp_strtoui64)(const char* apString, char** appEnd, int aiRadix);
}

// The lookup of the factory table: the entry whose key matches, or null.
inline AnimationStanceDataFactoryEntry* FindStanceDataFactory(const BSTScatterTableKernel<AnimationStanceDataFactoryEntry>& arTable, unsigned int auiCRC, const BSFixedString& arKey)
{
	if (arTable.pTable == nullptr)
	{
		return nullptr;
	}

	AnimationStanceDataFactoryEntry* pEntry = &arTable.pTable[auiCRC & (arTable.uiSize - 1)];
	if (pEntry == nullptr || pEntry->pNext == nullptr)
	{
		return nullptr;
	}

	for (; pEntry->Key.pData != arKey.pData; pEntry = pEntry->pNext)
	{
		AnimationStanceDataFactoryEntry* pNext = pEntry->pNext;
		if (pNext == nullptr || pNext == arTable.pTerminator)
		{
			return nullptr;
		}
	}

	return pEntry;
}

// ---------------------------------------------------------------------------
// AnimationStanceDataSingletonDBData::LoadImpl
// ---------------------------------------------------------------------------

// src: PC_PDB_2019 0x1416ad2e0
bool AnimationStanceDataSingletonDBData::LoadImpl(const char* apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream)
{
	bool result = false;

	BSResourceNiBinaryStream stanceDataFile;
	BSResourceNiBinaryStream_ctor(&stanceDataFile, arpStream, true, false);

	BSFixedString stanceDataType;
	BSFixedString_ctor(&stanceDataType);
	SaveLoadBinaryHelpers_LoadFixedString(stanceDataFile, stanceDataType);

	IAnimationStanceData* pStanceData = nullptr;

	AnimationStanceDataFactoryManager* pFactoryManager = &AnimationStanceDataFactoryManager::QInstance();

	unsigned int aiCRC;
	BSCRC32::GenerateCRC(aiCRC, reinterpret_cast<unsigned __int64>(stanceDataType.pData), 0);

	AnimationStanceDataFactoryEntry* pEntry = nullptr;
	if (pFactoryManager->Factories.pTable != nullptr)
	{
		AnimationStanceDataFactoryEntry* pCursor = &pFactoryManager->Factories.pTable[aiCRC & (pFactoryManager->Factories.uiSize - 1)];
		if (pCursor != nullptr && pCursor->pNext != nullptr)
		{
			while (pCursor->Key.pData != stanceDataType.pData)
			{
				pCursor = pCursor->pNext;
				if (pCursor != nullptr && pCursor != pFactoryManager->Factories.pTerminator) continue;
				pCursor = nullptr;
				break;
			}
			pEntry = pCursor;
		}
	}

	if (pEntry != nullptr)
	{
		IBSTCreator<IAnimationStanceData>* pCreator = pEntry->Value;
		if (pCreator != nullptr)
		{
			pStanceData = pCreator->Create();
		}
	}

	BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> spstanceData;
	spstanceData.pPtr = pStanceData;

	if (pStanceData != nullptr)
	{
		_InterlockedIncrement(reinterpret_cast<long*>(&pStanceData->uiRefCount));

		if (pStanceData->LoadBinary(&stanceDataFile))
		{
			BSStaticStringT<260> identifier;
			BSStaticStringT<260> unusedPath;
			BSStaticStringT<260> unusedExt;

			unusedPath.pString = nullptr;
			unusedPath.sLen = 0;
			unusedPath.sMaxLen = 0;
			identifier.pString = nullptr;
			identifier.sLen = 0;
			identifier.sMaxLen = 0;
			unusedExt.pString = nullptr;
			unusedExt.sLen = 0;
			unusedExt.sMaxLen = 0;

			FilePathUtilities::SplitPath(apAssetName, unusedPath, identifier);

			const char* pIdentifier = identifier.pString != nullptr ? identifier.pString : DAT_142c4bb83;
			FilePathUtilities::SplitExt(pIdentifier, identifier, unusedExt);

			const char* pNumber = identifier.pString != nullptr ? identifier.pString : DAT_142c4bb83;
			unsigned __int64 uiIdentifier = imp_strtoui64(pNumber, nullptr, 10);

			this->IdentifierForData = SubgraphIdentifier(uiIdentifier);

			AnimationStanceDataHelperSingleton* pHelper = reinterpret_cast<AnimationStanceDataHelperSingleton*>(DAT_145b02fb8);
			result = pHelper->AddStanceDataForSubgraph(this->IdentifierForData, spstanceData);
		}

		if (_InterlockedDecrement(reinterpret_cast<long*>(&pStanceData->uiRefCount)) == 0)
		{
			delete pStanceData;
		}
	}

	BSFixedString_dtor(&stanceDataType);
	BSResourceNiBinaryStream_dtor(&stanceDataFile);

	return result;
}
}   // namespace f4m_1416ad2e0

// @f4 0x1416ad500
// BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData   bsthashmap.h:216
namespace f4m_1416ad510 {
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
}   // namespace f4m_1416ad510

// @f4 0x1416ad8e0
// BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData   bsthashmap.h:228
namespace f4m_1416ad8f0 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1416ad8f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1416ad8f0
{
	void*           vtbl;   // 00
	Table_1416ad8f0 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_1416ad8f0::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_1416ad8f0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1416ad8f0

// @f4 0x142ae0a60
// `anonymous namespace'::`dynamic initializer for 'AnimationStanceDBDataNameSC''   animationstancedatasingleton.cpp:25
namespace f4m_142ae0a70 {
class BSFixedString;
extern BSFixedString AnimationStanceDBDataNameSC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_AnimationStanceDBDataNameSC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "AnimationStanceDBData" string literal.
void InitializeAnimationStanceDBDataFixedString()
{
    BSFixedString_ctor_2(&AnimationStanceDBDataNameSC_f, "AnimationStanceDBData");
    atexit_f(destroy_AnimationStanceDBDataNameSC);
}
}   // namespace f4m_142ae0a70

// @f4 0x142ae0ae0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ae0af0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ae0af0

// @f4 0x142ae0b00
// `anonymous namespace'::`dynamic initializer for 'registerAnimationStanceDataSingletonDBData''   animationstancedatasingleton.cpp:185
namespace f4m_142ae0b10 {
extern unsigned char destroy_registerAnimationStanceDataSingletonDBData[];
extern unsigned char DAT_142dc0920[];
extern unsigned char registerAnimationStanceDataSingletonDBData_f[];
extern unsigned char AnimationStanceDBDataNameSC_f[];
unsigned char BSTScatterTableKernel_SetAt_3(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_Rehash_2(__int64);
void BSCRC32_GenerateCRC(__int64, __int64, int);

void init_registerAnimationStanceDataSingletonDBData(void)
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
        v1003 = (__int64)((__int64)registerAnimationStanceDataSingletonDBData_f);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance();
        v1017 = (__int64)((__int64)(*(__int64*)AnimationStanceDBDataNameSC_f));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)AnimationStanceDBDataNameSC_f);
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
                v1071 = (__int64)((__int64)AnimationStanceDBDataNameSC_f);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_3((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142dc0920);
    __int64 v1088 = (__int64)((__int64)destroy_registerAnimationStanceDataSingletonDBData);
    *(__int64*)registerAnimationStanceDataSingletonDBData_f = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142ae0b10

// @f4 0x142bfc670
// `anonymous namespace'::`dynamic atexit destructor for 'AnimationStanceDBDataNameSC''
namespace f4m_142bfc680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AnimationStanceDBDataNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_AnimationStanceDBDataNameSC() { BSFixedString_dtor(&AnimationStanceDBDataNameSC_f); }
}   // namespace f4m_142bfc680

// @f4 0x142bfc690
// `anonymous namespace'::`dynamic atexit destructor for 'registerAnimationStanceDataSingletonDBData''
namespace f4m_142bfc6a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* registerAnimationStanceDataSingletonDBData_f;

void destroy_registerAnimationStanceDataSingletonDBData_2()
{
    registerAnimationStanceDataSingletonDBData_f = &DAT_142db9b48;
}
}   // namespace f4m_142bfc6a0
