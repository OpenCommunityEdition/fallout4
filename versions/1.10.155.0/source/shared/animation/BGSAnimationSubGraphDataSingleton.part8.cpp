#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <new>
#include "BSTSmallArrayHeapAllocator_8.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x1400301a0
// BGSAnimationSubGraphDataSingleton::~BGSAnimationSubGraphDataSingleton   bgsanimationsubgraphdatasingleton.cpp:108
namespace f4m_1400301a0 {
extern void* DAT_1458ced70;
void BSTArray_dtor(void*);
void BSTScatterTableBase_dtor(void*);

void BGSAnimationSubGraphDataSingleton_dtor(char* self)
{
    BSTArray_dtor(self + 0x38);
    BSTScatterTableBase_dtor(self + 0x10);
    DAT_1458ced70 = nullptr;
}
}   // namespace f4m_1400301a0

// @f4 0x140030320
// BGSAnimationSubGraphDataSingleton::RemoveSubGraphData   bgsanimationsubgraphdatasingleton.cpp:143
namespace f4m_140030320 {
// src: PC_PDB_2019 0x140030320 (BGSAnimationSubGraphDataSingleton::RemoveSubGraphData,
// Shared/Animation/BGSAnimationSubGraphDataSingleton.cpp)
// In the animation memory context and under the data lock, finds the race's sub-graph data and removes the given
// sub-graph data that the adding race contributed.

extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSReadWriteLock, reduced to what this function uses)
class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned int, unsigned int>)
struct RaceIndexMapEntry
{
    unsigned int key;           // 00
    unsigned int value;         // 04
    RaceIndexMapEntry* next;    // 08
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable>, reduced)
struct RaceIndexMap
{
    bool GetAt(unsigned int auiKey, unsigned int& arValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, auiKey, 0);
        RaceIndexMapEntry* found = 0;
        if (pEntries)
        {
            RaceIndexMapEntry* entry = &pEntries[hash & (uiCapacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == auiKey)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != pSentinel);
            }
        }
        bool result = found != 0;
        if (result)
            arValue = found->value;
        return result;
    }

    unsigned __int64 uiPad00;       // 00
    unsigned int uiPad08;           // 08
    unsigned int uiCapacity;        // 0C
    unsigned int uiFree;            // 10
    unsigned int uiGood;            // 14
    RaceIndexMapEntry* pSentinel;   // 18
    unsigned __int64 uiAllocPad;    // 20
    RaceIndexMapEntry* pEntries;    // 28
};

struct SubGraphData;

// src: PC_PDB_2019 (RaceSubGraphData, reduced)
class RaceSubGraphData
{
public:
    void RemoveData(unsigned int aAddingRaceFormID, const SubGraphData& arSubGraphData) throw();

    char unk000[0x200];
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
};

// src: PC_PDB_2019
class BGSAnimationSubGraphDataSingleton
{
public:
    void RemoveSubGraphData(unsigned int aRaceFormID, unsigned int aAddingRaceFormIDC, const SubGraphData& arSubGraphData);

    void* pSingletonPad;                                            // 00
    RaceIndexMap RaceToSubGraphDataIndexMap;                        // 08
    BSTArray<RaceSubGraphData, BSTArrayHeapAllocator> RaceSubGraphDataA;   // 38
    BSReadWriteLock DataLock;                                       // 50
};

void BGSAnimationSubGraphDataSingleton::RemoveSubGraphData(unsigned int aRaceFormID, unsigned int aAddingRaceFormIDC,
    const SubGraphData& arSubGraphData)
{
    MemoryContextScope scope(0x73);
    BSAutoWriteLock locker(&DataLock);
    unsigned int uiIndex;
    if (RaceToSubGraphDataIndexMap.GetAt(aRaceFormID, uiIndex) && uiIndex < RaceSubGraphDataA.size)
        RaceSubGraphDataA[uiIndex].RemoveData(aAddingRaceFormIDC, arSubGraphData);
}
}   // namespace f4m_140030320

// @f4 0x140030760
// BGSAnimationSubGraphDataSingleton::InitializeSubGraphData   bgsanimationsubgraphdatasingleton.cpp:214
namespace f4m_140030760 {
void RaceSubGraphData_InitializeData(void* item);

struct BlockContainer_140030760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t* blocks;     
    uint32_t blockCount; 
    uint32_t unk44;      
    uint32_t count;      
};

void BGSAnimationSubGraphDataSingleton_InitializeSubGraphData(BlockContainer_140030760* container)
{
    uint8_t* end = 0;
    uint8_t* begin = end;
    if (container->count != 0)
    {
        begin = container->blocks;
        end = begin + ((uint64_t)container->count << 9);
    }
    for (uint8_t* block = begin; block != end; block += 0x200)
        RaceSubGraphData_InitializeData(block);
}
}   // namespace f4m_140030760

// @f4 0x1400308d0
// BGSAnimationSubGraphDataSingleton::HasSubgraphData   bgsanimationsubgraphdatasingleton.cpp:252
namespace f4m_1400308d0 {
// addr: 0x1400308d0
// src: public symbol PC_PDB_2019 0x1400308d0
// BGSAnimationSubGraphDataSingleton::HasSubgraphData(auiRaceFormID, areRole, arRefr, arTargetA, abFirst)

class IKeywordFormBase_1400308d0;
class BSReadWriteLock_1400308d0;
class RaceSubGraphData_1400308d0;

template <class T>
class BSScrapArray_1400308d0;

// BSReadWriteLock::LockForRead, UnlockRead, BSCRC32::GenerateCRC, RaceSubGraphData::HasSubGraphData
extern void BSReadWriteLock_LockForRead(BSReadWriteLock_1400308d0* self) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock_1400308d0* self) throw();
extern void BSCRC32_GenerateCRC(uint32_t& result, uint32_t value, uint32_t seed) throw();
extern bool RaceSubGraphData_HasSubGraphData(const RaceSubGraphData_1400308d0* self, const uint32_t& areRole,
    const IKeywordFormBase_1400308d0& arRefr,
    const BSScrapArray_1400308d0<const IKeywordFormBase_1400308d0*>& arTargetA, bool abFirst) throw();

class BSReadWriteLock_1400308d0 {
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }

    uint32_t m_writerThreadId;
    uint32_t m_lock;
};

class RaceSubGraphData_1400308d0 {
public:
    bool HasSubGraphData(const uint32_t& areRole, const IKeywordFormBase_1400308d0& arRefr,
        const BSScrapArray_1400308d0<const IKeywordFormBase_1400308d0*>& arTargetA, bool abFirst) const
    {
        return RaceSubGraphData_HasSubGraphData(this, areRole, arRefr, arTargetA, abFirst);
    }

    char m_data[0x200];
};

struct BSTScatterTableEntry_1400308d0 {
    uint32_t key;
    uint32_t value;
    BSTScatterTableEntry_1400308d0* next;
};

struct BSTHashMap_1400308d0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t unk10;
    uint32_t unk14;
    BSTScatterTableEntry_1400308d0* sentinel;
    uint32_t unk20;
    uint32_t unk24;
    BSTScatterTableEntry_1400308d0* entries;

    BSTScatterTableEntry_1400308d0* Find(const uint32_t& key) const {
        uint32_t crc;
        BSCRC32_GenerateCRC(crc, key, 0);
        BSTScatterTableEntry_1400308d0* table = entries;
        BSTScatterTableEntry_1400308d0* result = nullptr;
        if (table) {
            BSTScatterTableEntry_1400308d0* entry = &table[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    bool GetAt(const uint32_t& key, uint32_t& out) const {
        BSTScatterTableEntry_1400308d0* entry = Find(key);
        bool found = entry != nullptr;
        if (found) {
            out = entry->value;
        }
        return found;
    }
};

template <class T>
struct BSTArray_1400308d0 {
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t count;
    uint32_t pad14;
};

class BSAutoReadLock_1400308d0 {
public:
    BSAutoReadLock_1400308d0(BSReadWriteLock_1400308d0* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_1400308d0() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock_1400308d0* lock;
};

class BGSAnimationSubGraphDataSingleton_1400308d0 {
public:
    bool BGSAnimationSubGraphDataSingleton_HasSubgraphData(uint32_t auiRaceFormID, const uint32_t& areRole, const IKeywordFormBase_1400308d0& arRefr,
        const BSScrapArray_1400308d0<const IKeywordFormBase_1400308d0*>& arTargetA, bool abFirst);

private:
    void* m_vtbl;
    BSTHashMap_1400308d0 RaceToSubGraphDataIndexMap;
    BSTArray_1400308d0<RaceSubGraphData_1400308d0> RaceSubGraphDataA;
    BSReadWriteLock_1400308d0 DataLock;
};

bool BGSAnimationSubGraphDataSingleton_1400308d0::BGSAnimationSubGraphDataSingleton_HasSubgraphData(uint32_t auiRaceFormID, const uint32_t& areRole,
    const IKeywordFormBase_1400308d0& arRefr,
    const BSScrapArray_1400308d0<const IKeywordFormBase_1400308d0*>& arTargetA, bool abFirst)
{
    bool result = false;
    BSAutoReadLock_1400308d0 guard(&DataLock);
    uint32_t index;
    if (RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, index)) {
        if (index < RaceSubGraphDataA.count) {
            result = RaceSubGraphDataA.data[index].HasSubGraphData(areRole, arRefr, arTargetA, abFirst);
        }
    }
    return result;
}
}   // namespace f4m_1400308d0

// @f4 0x140030ab0
// BGSAnimationSubGraphDataSingleton::RetrieveSubGraphData   bgsanimationsubgraphdatasingleton.cpp:295
namespace f4m_140030ab0 {
struct Registration;
struct LookupContext;
struct ReferenceQueue;

struct SharedReference
{
    Registration* registration;
};

struct ReadLock
{
    uint32_t writerThread;
    uint32_t state;
};

struct RegistrationTable
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    ReadLock lock;
};

struct ReferenceList
{
    uint32_t capacityFlags;
    uint32_t reserved04;
    Registration** storage;
    uint32_t count;
    uint32_t reserved14;
};

struct RegistrationEntry
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    ReferenceList references;
    uint64_t reserved50;
    SharedReference value;
};

void BSReadWriteLock_LockForRead(ReadLock* lock);
void BSReadWriteLock_UnlockRead(ReadLock* lock);
RegistrationEntry* BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(RegistrationTable* table, uint32_t id, const LookupContext* context);
SharedReference& BSFixedString_op_assign(SharedReference* destination, const SharedReference& source);
void BSTArray_AppendTo(const ReferenceList* references, ReferenceQueue* output);

struct ReadGuard
{
    ReadLock* lock;

    void Enter(ReadLock& readLock)
    {
        lock = &readLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

bool BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData(RegistrationTable* table, uint32_t id, const LookupContext* context,
                  SharedReference* output, ReferenceQueue* references)
{
    bool found = false;
    ReadGuard guard;
    guard.Enter(table->lock);
    RegistrationEntry* entry = BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(table, id, context);
    if (entry)
    {
        found = true;
        BSFixedString_op_assign(output, entry->value);
        BSTArray_AppendTo(&entry->references, references);
    }
    guard.Leave();
    return found;
}
}   // namespace f4m_140030ab0

// @f4 0x1400311f0
// BGSAnimationSubGraphDataSingleton::RemoveRaceSubGraphDataUse   bgsanimationsubgraphdatasingleton.cpp:426
namespace f4m_1400311f0 {
extern void RaceSubGraphData_RemoveDataForRace(void*, uint32_t);
extern void RaceSubGraphData_DecrementUseCount(void*);
struct S { char pad[0x38]; char* arr; char pad2[8]; uint32_t count; };
void BGSAnimationSubGraphDataSingleton_RemoveRaceSubGraphDataUse(S* self, uint32_t idx, uint32_t arg)
{
    char* base = (char*)self;
    if (idx >= *(uint32_t*)(base + 0x48)) return;
    char* p = *(char**)(base + 0x38) + ((uint64_t)idx << 9);
    RaceSubGraphData_RemoveDataForRace(p, arg);
    char* q = *(char**)(base + 0x38) + ((uint64_t)idx << 9);
    RaceSubGraphData_DecrementUseCount(q);
}
}   // namespace f4m_1400311f0

// @f4 0x140031240
// BGSAnimationSubGraphDataSingleton::RetrieveSubGraphDataHelper   bgsanimationsubgraphdatasingleton.cpp:440
namespace f4m_140031240 {
struct Object;
struct Blob1;

void BSCRC32_GenerateCRC(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x8];
	HashTable0 k8;
	unsigned __int64 u38;
	char pad40[0x8];
	unsigned int u48;
};
#pragma pack(pop)

unsigned int RaceSubGraphData_RetrieveDataFromIdentifier(Blob1*, unsigned __int64);

unsigned int BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	unsigned int hv0;
	bool r0 = Get(apThis->k8, (unsigned int)auiArg1, hv0);
	if (r0)
	{
	if (hv0 < apThis->u48)
	{
	unsigned int r1 = RaceSubGraphData_RetrieveDataFromIdentifier((Blob1*)((char*)apThis->u38 + ((unsigned __int64)(hv0) << 9)), auiArg2);
	return (unsigned int)r1;
	}
	}
	return 0;
}
}   // namespace f4m_140031240

// @f4 0x140031300
// SubGraphData::SubGraphData   bgsanimationsubgraphdatasingleton.cpp:849
namespace f4m_140031300 {
// The 8-byte identifier of a subgraph record.
void SubgraphIdentifier_ctor(void* identifier);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSFixedString_ctor(void* text);

// The header of a small array whose first element-sized slots live inside it.  src: reasoned
struct SmallArrayHeader {
    uint32_t capacityAndFlags;
    union {
        uint8_t inlineBytes[8];
        void* external;
    } buffer;
    BSTArrayBase base;
};

// One subgraph record: an identifier, three inline small arrays, a role, a graph
// name and the ordering fields.  src: reasoned
struct SubGraphRecord {
    uint64_t identifier;
    SmallArrayHeader actorKeywords;
    SmallArrayHeader targetKeywords;
    SmallArrayHeader animationPaths;
    uint32_t role;
    void* graphName;
    uint32_t rank;
    uint32_t order;
    uint16_t raceIndex;
    bool first;
};

// Builds an empty subgraph record.
SubGraphRecord* SubGraphData_ctor(SubGraphRecord* record)
{
    SubgraphIdentifier_ctor(&record->identifier);

    record->actorKeywords.capacityAndFlags = 0x80000000u;
    BSTArrayBase_ctor(&record->actorKeywords.base);

    record->targetKeywords.capacityAndFlags = 0x80000000u;
    BSTArrayBase_ctor(&record->targetKeywords.base);

    record->animationPaths.capacityAndFlags = 0x80000000u;
    BSTArrayBase_ctor(&record->animationPaths.base);

    // 5 is the "no role" value of the role enumeration.
    record->role = 5;
    BSFixedString_ctor(&record->graphName);

    record->rank = 0;
    record->order = 0;
    record->raceIndex = 0xffff;
    record->first = false;
    return record;
}
}   // namespace f4m_140031300

// @f4 0x140031370
// SubGraphData::SubGraphData   bgsanimationsubgraphdatasingleton.cpp:865
namespace f4m_140031370 {
void BSTArray_ctor(void* dst, const void* src);
void BSTArray_ctor_2(void* dst, const void* src);
void BSFixedString_ctor_2(void* dst, const void* src);

struct SubObjA {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    SubObjA& operator=(const SubObjA& rhs) {
        BSTArray_ctor(this, &rhs);
        return *this;
    }
};

struct SubObjB {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    SubObjB& operator=(const SubObjB& rhs) {
        BSTArray_ctor_2(this, &rhs);
        return *this;
    }
};

struct SubObjC {  // src: reasoned
    uint64_t unk00;

    SubObjC& operator=(const SubObjC& rhs) {
        BSFixedString_ctor_2(this, &rhs);
        return *this;
    }
};

struct CopyTarget {  // src: reasoned
    uint64_t unk00;
    SubObjA sub08;
    SubObjA sub20;
    SubObjB sub38;
    uint32_t unk50;
    SubObjC sub58;
    uint32_t unk60;
    uint32_t unk64;
    uint16_t unk68;
    uint8_t unk6a;

    CopyTarget& SubGraphData_ctor_2(const CopyTarget& rhs);  // src: reasoned
};

CopyTarget& CopyTarget::SubGraphData_ctor_2(const CopyTarget& rhs) {
    unk00 = rhs.unk00;
    sub08 = rhs.sub08;
    sub20 = rhs.sub20;
    sub38 = rhs.sub38;
    unk50 = rhs.unk50;
    sub58 = rhs.sub58;
    unk60 = rhs.unk60;
    unk64 = rhs.unk64;
    unk68 = rhs.unk68;
    unk6a = rhs.unk6a;
    return *this;
}
}   // namespace f4m_140031370

// @f4 0x1400313f0
// SubGraphData::SubGraphData   bgsanimationsubgraphdatasingleton.cpp:906
namespace f4m_1400313f0 {
struct SubgraphIdentifier
{
    uint64_t val;
    SubgraphIdentifier();
};

struct BSTSmallArrayKW
{
    uint8_t data[0x18];
    BSTSmallArrayKW(const void*);
};

struct BSTSmallArrayFS
{
    uint8_t data[0x18];
    BSTSmallArrayFS(const void*);
};

struct BSFixedString
{
    void* data;
    BSFixedString(const void*);
    const char* QString() const;
};

struct Object2
{
    int m0;
};

int CalculateKeywordArrayRank_f(void*);
void* BSTArray_ctor_3(void*, const void*);
void* BSTArray_ctor_4(void*, const void*);
void* SubgraphIdentifier_ctor(void*);
bool BSSubBehaviorUtils_CreateID(const char*, const void*, void*);
void* BSFixedString_ctor_2(void*, const void*);
const char* BSFixedString_QString(const void*);

inline SubgraphIdentifier::SubgraphIdentifier() { SubgraphIdentifier_ctor(this); }
inline BSTSmallArrayKW::BSTSmallArrayKW(const void* a) { BSTArray_ctor_3(this, a); }
inline BSTSmallArrayFS::BSTSmallArrayFS(const void* a) { BSTArray_ctor_4(this, a); }
inline BSFixedString::BSFixedString(const void* a) { BSFixedString_ctor_2(this, a); }
inline const char* BSFixedString::QString() const { return BSFixedString_QString(this); }

struct SubGraphData
{
    SubgraphIdentifier Identifier;
    BSTSmallArrayKW ActorKeywordA;
    BSTSmallArrayKW TargetKeywordA;
    BSTSmallArrayFS AnimationPathA;
    int eRole;
    BSFixedString GraphName;
    uint32_t uiRank;
    uint32_t uiOrder;
    uint16_t OwnedRaceIndex;
    bool bFirst;

    SubGraphData(const Object2& areRole, const void* arActorKeywordA, const void* arTargetKeywordA, const void* arGraphName, const void* arAnimationPathA);
};

SubGraphData::SubGraphData(const Object2& areRole, const void* arActorKeywordA, const void* arTargetKeywordA, const void* arGraphName, const void* arAnimationPathA)
    : Identifier()
    , ActorKeywordA(arActorKeywordA)
    , TargetKeywordA(arTargetKeywordA)
    , AnimationPathA(arAnimationPathA)
    , eRole(areRole.m0)
    , GraphName(arGraphName)
    , uiRank(0)
    , uiOrder(0)
    , bFirst(false)
{
    BSSubBehaviorUtils_CreateID(GraphName.QString(), arAnimationPathA, &Identifier);
    uiRank = CalculateKeywordArrayRank_f(&ActorKeywordA);
}
}   // namespace f4m_1400313f0

// @f4 0x1400314b0
// SubGraphData::operator=   bgsanimationsubgraphdatasingleton.cpp:914
#pragma push_macro("BGSKeyword_1400314b0")
#pragma push_macro("BSFixedString_1400314b0")
#pragma push_macro("BSTArray_1400314b0")
#pragma push_macro("BSTSmallArrayHeapAllocator_1400314b0")
#pragma push_macro("Role_1400314b0")
#pragma push_macro("SubGraphData_1400314b0")
#pragma push_macro("SubgraphIdentifier_1400314b0")
namespace f4m_1400314b0 {
// addr: 0x1400314b0
// src: public symbols, PC_PDB_2019 0x1400314b0 (SubGraphData::operator=)

#define BGSKeyword_1400314b0 BGSKeyword
#define BSFixedString_1400314b0 BSFixedString
#define BSTSmallArrayHeapAllocator_1400314b0 BSTSmallArrayHeapAllocator
#define BSTArray_1400314b0 BSTArray
#define SubgraphIdentifier_1400314b0 SubgraphIdentifier
#define SubGraphData_1400314b0 SubGraphData
#define Role_1400314b0 Role

class BGSKeyword_1400314b0;

class BSFixedString_1400314b0 {
public:
    BSFixedString_1400314b0& operator=(const BSFixedString_1400314b0& arOther);
    ~BSFixedString_1400314b0();

    void* m_pData;
};

// Inline storage for a small array: N bytes of element storage, or a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator_1400314b0 {
public:
    uint32_t m_uiCapacity;   // bit 31 set: the elements live in m_inline
    uint32_t m_uiUnused;
    union {
        void* m_pHeap;
        uint8_t m_inline[N];
    };
};

template <class T, class Allocator>
class BSTArray_1400314b0 : public Allocator {
public:
    uint32_t m_uiSize;

    T* data /* array pointer */ () {
        return (this->m_uiCapacity >> 31) ? reinterpret_cast<T*>(this->m_inline) : reinterpret_cast<T*>(this->m_pHeap);
    }

    void clear /* remove elements */ () {
        if (data()) {
            T* pData = data();
            for (uint32_t i = m_uiSize; i; --i) {
                pData->~T();
                ++pData;
            }
            m_uiSize = 0;
        }
    }

    BSTArray_1400314b0& operator=(const BSTArray_1400314b0& arOther) {
        clear();
        arOther.AppendTo(*this);
        return *this;
    }

    template <class U, class V>
    bool AppendTo(BSTArray_1400314b0<U, V>& arDest) const;
};

struct SubgraphIdentifier_1400314b0 {
    uint32_t m_uiCRC;
    uint32_t m_uiIndex;
};

struct SubGraphData_1400314b0 {
    enum Role_1400314b0 {
        kRole_None
    };

    SubgraphIdentifier_1400314b0 Identifier;                                                 // 0x00
    BSTArray_1400314b0<BGSKeyword_1400314b0 const*, BSTSmallArrayHeapAllocator_1400314b0<8> > ActorKeywordA;    // 0x08
    BSTArray_1400314b0<BGSKeyword_1400314b0 const*, BSTSmallArrayHeapAllocator_1400314b0<8> > TargetKeywordA;   // 0x20
    BSTArray_1400314b0<BSFixedString_1400314b0, BSTSmallArrayHeapAllocator_1400314b0<8> > AnimationPathA;       // 0x38
    Role_1400314b0 eRole;                                                                   // 0x50
    uint32_t m_uiUnused54;                                                                  // 0x54
    BSFixedString_1400314b0 GraphName;                                                      // 0x58
    uint32_t uiRank;                                                                          // 0x60
    uint32_t uiOrder;                                                                         // 0x64
    uint16_t OwnedRaceIndex;                                                                  // 0x68
    bool bFirst;                                                                              // 0x6a

    SubGraphData_1400314b0& SubGraphData_op_assign(const SubGraphData_1400314b0& arCopyData);
};

static void clearStrings /* string array cleanup */ (BSTArray_1400314b0<BSFixedString_1400314b0, BSTSmallArrayHeapAllocator_1400314b0<8> >& a) {
    if (a.data()) {
        uint32_t n = a.m_uiSize;
        BSFixedString_1400314b0* pData = a.data();
        for (uint32_t i = 0; i < n; ++i) {
            pData[i].~BSFixedString_1400314b0();
        }
        a.m_uiSize = 0;
    }
}

SubGraphData_1400314b0& SubGraphData_1400314b0::SubGraphData_op_assign(const SubGraphData_1400314b0& arCopyData)
{
    Identifier = arCopyData.Identifier;

    ActorKeywordA.clear();
    arCopyData.ActorKeywordA.AppendTo(ActorKeywordA);

    TargetKeywordA.clear();
    arCopyData.TargetKeywordA.AppendTo(TargetKeywordA);

    clearStrings(AnimationPathA);
    arCopyData.AnimationPathA.AppendTo(AnimationPathA);

    eRole = arCopyData.eRole;
    GraphName = arCopyData.GraphName;
    uiRank = arCopyData.uiRank;
    uiOrder = arCopyData.uiOrder;
    bFirst = arCopyData.bFirst;
    return *this;
}
}   // namespace f4m_1400314b0
#pragma pop_macro("BGSKeyword_1400314b0")
#pragma pop_macro("BSFixedString_1400314b0")
#pragma pop_macro("BSTArray_1400314b0")
#pragma pop_macro("BSTSmallArrayHeapAllocator_1400314b0")
#pragma pop_macro("Role_1400314b0")
#pragma pop_macro("SubGraphData_1400314b0")
#pragma pop_macro("SubgraphIdentifier_1400314b0")

// @f4 0x1400315d0
// SubGraphDataUtils::GetAllKeywordsMatch   bgsanimationsubgraphdatasingleton.cpp:460
namespace f4m_1400315d0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void* owner;
};

struct InlinePointerArray {
    uint32_t flags;
    union {
        void* inlineItem;
        void** heapItems;
    };
    uint32_t size;
};

bool FUN_00000000(const void* self, const InlinePointerArray* other)
{
    const BSTArrayHeapAllocator* allocator =
        static_cast<const BSTArrayHeapAllocator*>(
            static_cast<const void*>(static_cast<const char*>(self) + sizeof(void*)));
    const BSTArrayBase* base = reinterpret_cast<const BSTArrayBase*>(allocator + 1);
    const uint32_t otherSize = other->size;
    const uint32_t size = base->size;
    bool found = size >= otherSize;

    for (uint32_t i = 0; i < otherSize; ++i) {
        if (!found)
            break;

        void* const* items = (other->flags & 0x80000000u)
            ? &other->inlineItem
            : other->heapItems;
        uint32_t index = UINT32_MAX;
        for (uint32_t j = 0; j < size && index == UINT32_MAX; ++j) {
            if (static_cast<void* const*>(allocator->data)[j] == items[i])
                index = j;
        }

        found = index != UINT32_MAX;
    }

    return found;
}
}   // namespace f4m_1400315d0

// @f4 0x140031680
// SubGraphDataUtils::GetAllKeywordsMatch   bgsanimationsubgraphdatasingleton.cpp:473
namespace f4m_140031680 {
struct MatchCandidate {
    virtual void Slot0() = 0;
    virtual bool Matches(const void* item, uint32_t flags) = 0;
};

struct MatchCollection {
    void* vtable;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
};

struct MatchInput {
    uint32_t flags;
    union {
        const void* inlineItems[1];
        const void* const* heapItems;
    };
    uint32_t size;
};

bool FUN_0(const MatchCollection* self, const MatchInput* input)
{
    bool matched = true;
    for (uint32_t i = 0; i < input->size && matched; ++i) {
        const void* const* items = (input->flags & 0x80000000u)
            ? input->inlineItems
            : input->heapItems;
        const void* item = items[i];

        matched = false;
        for (uint32_t j = 0; j < self->entries.size && !matched && item; ++j) {
            MatchCandidate* candidate =
                static_cast<MatchCandidate* const*>(self->allocator.data)[j];
            matched = candidate && candidate->Matches(item, 0);
        }
    }
    return matched;
}
}   // namespace f4m_140031680

// @f4 0x140031750
// RaceSubGraphData::RaceSubGraphData   bgsanimationsubgraphdatasingleton.cpp:492
namespace f4m_140031750 {
// src: RTTI
struct BSTArrayBase {
    // src: RTTI
    struct IAllocatorFunctor {
        virtual bool Allocate(uint32_t count, uint32_t elemSize) = 0;
    };

    uint32_t size;
};

// src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[N];
    };

    // src: reasoned
    uint32_t* GetData() {
        return (capacity & 0x80000000)
            ? reinterpret_cast<uint32_t*>(local)
            : static_cast<uint32_t*>(heap);
    }
};

// src: RTTI
template <typename Allocator>
struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
    Allocator* allocator;

    // src: reasoned
    explicit BSTArrayAllocatorFunctor(Allocator* alloc) : allocator(alloc) {}

    // src: reasoned
    virtual bool Allocate(uint32_t count, uint32_t elemSize) {
        return false;
    }
};

// src: reasoned
struct ArrayAlloc16 {
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
};

// src: reasoned
extern ArrayAlloc16* BSTArrayHeapAllocator_ctor(ArrayAlloc16* self);
// src: reasoned
extern BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* self);
// src: reasoned
extern uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base,
                              BSTArrayBase::IAllocatorFunctor* functor,
                              uint32_t capacity,
                              uint32_t elemSize);

// src: reasoned
struct SubArrayPair {
    ArrayAlloc16 alloc;
    BSTArrayBase base;

    // src: reasoned
    void Init() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

// src: reasoned
struct TargetSlotEntry {
    SubArrayPair primary;
    SubArrayPair secondary;

    // src: reasoned
    void Init() {
        primary.Init();
        secondary.Init();
    }
};

// src: reasoned
struct SmallUint32Array {
    BSTSmallArrayHeapAllocator<8> alloc;
    BSTArrayBase base;

    // src: reasoned
    void Init() {
        alloc.capacity = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    // src: reasoned
    void PushBack(uint32_t value) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > functor(&alloc);
        uint32_t idx = BSTArrayBase_AddUninitialized(
            &base, &functor, alloc.capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (idx != static_cast<uint32_t>(-1)) {
            uint32_t* slot = &alloc.GetData()[idx];
            if (slot) {
                *slot = value;
            }
        }
    }
};

// src: reasoned
class TargetContainer {
public:
    TargetSlotEntry slots[10];
    SmallUint32Array ids;
    bool initialized;

    // src: reasoned
    TargetContainer* RaceSubGraphData_ctor(uint32_t initialId);
};

// src: reasoned
TargetContainer* TargetContainer::RaceSubGraphData_ctor(uint32_t initialId) {
    TargetSlotEntry* slot = slots;
    for (int32_t remaining = 9; remaining >= 0; --remaining, ++slot) {
        slot->Init();
    }
    ids.Init();
    initialized = false;
    ids.PushBack(initialId);
    return this;
}
}   // namespace f4m_140031750

// @f4 0x140031900
// RaceSubGraphData::AddData   bgsanimationsubgraphdatasingleton.cpp:509
namespace f4m_140031900 {
class BGSKeyword : public TESForm {};
extern void TESForm_SetInGameFormFlags(TESForm* self, unsigned short ausFlags, bool abBool);

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    struct Iterator {
        const T* ptr;
        explicit Iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const Iterator& rhs) const { return ptr != rhs.ptr; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return Iterator(empty() ? 0 : static_cast<const T*>(data)); }
    Iterator end() const { return Iterator(empty() ? 0 : static_cast<const T*>(data) + size); }
};

typedef BSScrapArray<const BGSKeyword*> KeywordScrapArray;
typedef BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> > SmallKeywordArray;
struct BSTObjectArenaScrapAlloc;
template<class T, class Alloc, int N> class BSTObjectArena;
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> AnimationPaths;

namespace BGSAnimationSubGraphDataSingleton {
    enum Role { ROLE_2 = 2 };
}
using BGSAnimationSubGraphDataSingleton::Role;

struct SubGraphData {
    uint64_t Identifier;
    SmallKeywordArray ActorKeywordA;
    SmallKeywordArray TargetKeywordA;
    BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> > AnimationPathA;
    Role eRole;
    BSFixedString GraphName;
    unsigned int uiRank;
    unsigned int uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};

struct SubGraphDataArray : BSTArray<SubGraphData, BSTArrayHeapAllocator> {
    SubGraphData* buffer() { return static_cast<SubGraphData*>(data); }
    SubGraphData& operator[](unsigned int index) { return buffer()[index]; }
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
};

template<class T, class A, class B>
bool CompareArraysIgnoreOrder(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray);

extern unsigned int BSTArray_Add(BSTArray<SubGraphData, BSTArrayHeapAllocator>* self, const Role& role,
    const KeywordScrapArray& actor, const KeywordScrapArray& target, const BSFixedString& graph, const AnimationPaths& paths);

class RaceSubGraphData {
public:
    bool AddData(unsigned int aAddingRaceFormIDC, const Role& areRole,
        const KeywordScrapArray& arActorKeywordA, const KeywordScrapArray& arTargetKeywordA,
        bool abFirst, const BSFixedString& arGraphName, const AnimationPaths& arAnimationPathA);
    unsigned short GetOrCreateAddingRaceIndex(unsigned int aAddingRaceIDC);
    SubGraphDataArray SubGraphDataArrayA[10];
};

// src: PC_PDB_2019 0x140031900
bool RaceSubGraphData::AddData(unsigned int aAddingRaceFormIDC, const Role& areRole,
    const KeywordScrapArray& arActorKeywordA, const KeywordScrapArray& arTargetKeywordA,
    bool abFirst, const BSFixedString& arGraphName, const AnimationPaths& arAnimationPathA)
{
    bool bAdd = true;
    if (areRole == BGSAnimationSubGraphDataSingleton::ROLE_2 && arTargetKeywordA.empty()) {
        bAdd = false;
    }
    SubGraphDataArray& rArray = SubGraphDataArrayA[(areRole * 2) | static_cast<unsigned int>(abFirst)];
    unsigned int i = 0;
    if (bAdd) {
        const unsigned int uiCount = rArray.size;
        for (; bAdd && i < uiCount; ++i) {
            SubGraphData* data = rArray.buffer();
            if (CompareArraysIgnoreOrder(arActorKeywordA, data[i].ActorKeywordA) &&
                CompareArraysIgnoreOrder(arTargetKeywordA, data[i].TargetKeywordA)) {
                bAdd = false;
            }
        }
        if (bAdd) {
            unsigned int uiIndex = BSTArray_Add(&rArray, areRole, arActorKeywordA, arTargetKeywordA, arGraphName, arAnimationPathA);
            rArray[uiIndex].uiOrder = uiIndex;
            rArray[uiIndex].OwnedRaceIndex = GetOrCreateAddingRaceIndex(aAddingRaceFormIDC);
            rArray[uiIndex].bFirst = abFirst;
            for (const BGSKeyword* keyword : arActorKeywordA) {
                TESForm_SetInGameFormFlags(const_cast<BGSKeyword*>(keyword), 1, true);
            }
        }
    }
    return bAdd;
}
}   // namespace f4m_140031900

// @f4 0x140031a80
// RaceSubGraphData::RemoveData   bgsanimationsubgraphdatasingleton.cpp:549
namespace f4m_140031a80 {
template <size_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetBuffer() const
    {
        return uiUsingInternalBuffer ? static_cast<const void*>(Data.cBuffer) : Data.pHeap;
    }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->GetBuffer())[auiIndex];
    }
};

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }

    // Removes one item at auiIndex; auiSize is the array's element count
    void Remove(uint32_t auiIndex, uint32_t auiSize)
    {
        const uint32_t uiRemaining = auiSize - auiIndex - 1;
        const uint32_t uiMoveCount = uiRemaining < 1u ? uiRemaining : 1u;
        DestructItems(auiIndex, 1);
        MoveItems(data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        --size;
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount);
};

template <class T, size_t Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Count> > {};

class BGSKeyword;

template <class T, class U>
struct ArrayEqualFunctor {};

template <class T, class F, class Allocator1, class Allocator2>
bool CompareArraysIgnoreOrder(const BSTArray<T, Allocator1>& arFirst,
                              const BSTArray<T, Allocator2>& arSecond, const F& arEqual);

struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : uint32_t;
};

struct SubGraphData {
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA;
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    uint32_t uiRank;
    uint32_t uiOrder;
    uint16_t OwnedRaceIndex;
    bool bFirst;
};

struct SubGraphDataArray : BSTArray<SubGraphData, BSTArrayHeapAllocator> {
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
};

class RaceSubGraphData {
public:
    void RemoveData(uint32_t aAddingRaceFormIDC, const SubGraphData& arData);

private:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTSmallArray<uint32_t, 2> OwnedRaceA;
    uint8_t ucUseCount;
};

// src: PC_PDB_2019 0x140031a80
void RaceSubGraphData::RemoveData(uint32_t aAddingRaceFormIDC, const SubGraphData& arData)
{
    const uint32_t uiInvalid = uint32_t(-1);
    SubGraphDataArray& rArray = SubGraphDataArrayA[uint32_t(arData.eRole) * 2 | uint32_t(arData.bFirst)];
    uint32_t uiEntry = 0;
    uint32_t uiRaceIndex = uiInvalid;
    const uint32_t uiRaceCount = OwnedRaceA.size;
    for (uint32_t i = 0; i < uiRaceCount; ++i) {
        if (uiRaceIndex != uiInvalid)
            break;
        if (OwnedRaceA[i] == aAddingRaceFormIDC)
            uiRaceIndex = i;
    }
    uint32_t uiDataIndex = uiInvalid;
    if (uiRaceIndex < OwnedRaceA.size) {
        const uint32_t uiDataCount = rArray.size;
        const ArrayEqualFunctor<const BGSKeyword*, const BGSKeyword*> Equal;
        // Q14: the loop condition goes through a lambda: written in the for statement itself it compiles to another loop
        auto Searching = [&]() -> bool { return uiEntry < uiDataCount && uiDataIndex == uiInvalid; };
        for (; Searching(); ++uiEntry) {
            const SubGraphData& rEntry = rArray[uiEntry];
            // Q14: the entry is indexed again in the first two tests instead of going through rEntry: that is the code the original has
            if (rArray[uiEntry].OwnedRaceIndex == uiRaceIndex &&
                CompareArraysIgnoreOrder(arData.ActorKeywordA, rArray[uiEntry].ActorKeywordA, Equal) &&
                CompareArraysIgnoreOrder(arData.TargetKeywordA, rEntry.TargetKeywordA, Equal)) {
                uiDataIndex = uiEntry;
            }
        }
        if (uiDataIndex != uiInvalid)
            rArray.Remove(uiDataIndex, uiDataCount);
    }
}
}   // namespace f4m_140031a80

// @f4 0x140031bd0
// RaceSubGraphData::RemoveDataForRace   bgsanimationsubgraphdatasingleton.cpp:572
namespace f4m_140031bd0 {
// src: PC_PDB_2019 0x140031bd0
template <class T, unsigned int InlineCount>
class BSTSmallArray
{
public:
    T* GetData()
    {
        return usesInlineStorage ? storage.inlineData : storage.heapData;
    }

    unsigned int Find(const T& value)
    {
        unsigned int result = static_cast<unsigned int>(-1);
        for (unsigned int index = 0; index < size && result == static_cast<unsigned int>(-1); ++index)
        {
            if ((usesInlineStorage ? storage.inlineData : storage.heapData)[index] == value)
                result = index;
        }
        return result;
    }

    unsigned int capacity : 31;
    unsigned int usesInlineStorage : 1;
    union
    {
        T inlineData[InlineCount];
        T* heapData;
    } storage;
    unsigned int size;
};

// src: PC_PDB_2019 0x140031bd0
struct SubGraphData
{
    uint64_t identifier;
    BSTSmallArray<const void*, 1> actorKeywords;
    BSTSmallArray<const void*, 1> targetKeywords;
    BSTSmallArray<const char*, 1> animationPaths;
    unsigned int role;
    const char* graphName;
    unsigned int rank;
    unsigned int order;
    uint16_t ownedRaceIndex;
    bool first;
};

// src: PC_PDB_2019 0x140031bd0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned name for the array's element iterator
    class Iterator
    {
    public:
        Iterator(T* item) : item(item) {}
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return item != other.item; }
        T* operator->() const { return item; }
        Iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    T* GetData() { return static_cast<T*>(this->data); }

    void RemoveFast(Iterator& item)
    {
        unsigned int index = static_cast<unsigned int>(item.item - GetData());
        unsigned int remaining = this->size - index - 1;
        unsigned int moved = remaining < 1 ? remaining : 1;
        DestructItems(index, 1);
        this->MoveItems(GetData(), index, this->size - moved, moved, sizeof(T));
        --this->size;
        item.item = !this->size ? nullptr : GetData() + index;
    }

private:
    // src: PC_PDB_2019 0x140035ce0
    void DestructItems(unsigned int index, unsigned int count);
};

// src: PC_PDB_2019 0x140031bd0
class SubGraphDataArray : public BSTArray<SubGraphData, BSTArrayHeapAllocator>
{
    BSTArray<unsigned int, BSTArrayHeapAllocator> orderedIndices; // src: reasoned name for secondary storage
};

// src: PC_PDB_2019 0x140031bd0
class RaceSubGraphData
{
public:
    void RemoveDataForRace(unsigned int aAddingRaceFormToRemoveIDC);

private:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTSmallArray<unsigned int, 2> OwnedRaceA;
    unsigned char ucUseCount;
};

// src: PC_PDB_2019 0x140031bd0
void RaceSubGraphData::RemoveDataForRace(unsigned int aAddingRaceFormToRemoveIDC)
{
    unsigned int raceIndex = OwnedRaceA.Find(aAddingRaceFormToRemoveIDC);
    if (raceIndex == static_cast<unsigned int>(-1))
        return;

    for (SubGraphDataArray* array = SubGraphDataArrayA; array != SubGraphDataArrayA + 10; ++array)
    {
        typedef BSTArray<SubGraphData, BSTArrayHeapAllocator>::Iterator Iterator;
        struct EndIterator
        {
            EndIterator(SubGraphDataArray* array, unsigned int count) : array(array), count(count) {}
            ~EndIterator() {}

            SubGraphData* GetPointer() const { return !count ? nullptr : array->GetData() + count; }

            SubGraphDataArray* array;
            unsigned int count;
        };
        Iterator item(!array->size ? nullptr : array->GetData());
        for (;;)
        {
            unsigned int size = array->size;
            const bool hasItem = item.item != (&item ? EndIterator(array, size).GetPointer() : nullptr);
            if (!hasItem)
                break;
            if (item->ownedRaceIndex == raceIndex)
                array->RemoveFast(item);
            else
                ++item;
        }
    }
}
}   // namespace f4m_140031bd0

// @f4 0x1400324d0
// RaceSubGraphData::RetrieveDataFromIdentifier   bgsanimationsubgraphdatasingleton.cpp:776
namespace f4m_1400324d0 {
// src: PC_PDB_2019 0x1400324d0

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
};

struct SubGraphData {
    SubgraphIdentifier Identifier;
    char pad08[0x68];
};

struct SubGraphDataArray {
    SubGraphData* pData;
    unsigned __int64 uiCapacity;
    unsigned int uiSize;
    char pad14[0x1c];

    template <class F>
    BSContainer::ForEachResult ForEach(const F& f) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::Continue; ++i) {
            eResult = f(pData[i]);
        }
        return eResult;
    }
};

struct FindByIdentifier {
    FindByIdentifier(const SubgraphIdentifier& arIdentifier, const SubGraphData*& arpResult)
        : rIdentifier(arIdentifier), rpResult(arpResult) {}
    BSContainer::ForEachResult operator()(const SubGraphData& arData) const
    {
        rpResult = arData.Identifier.ulIdentifier == rIdentifier.ulIdentifier ? &arData : 0;
        return rpResult == 0 ? BSContainer::Continue : BSContainer::Stop;
    }
    const SubgraphIdentifier& rIdentifier;
    const SubGraphData*& rpResult;
};

class RaceSubGraphData {
public:
    const SubGraphData* RetrieveDataFromIdentifier(const SubgraphIdentifier& arIdentifier) const;

    template <class F>
    BSContainer::ForEachResult ForEachSubGraphData(const F& f) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < 10 && eResult == BSContainer::Continue; ++i) {
            const SubGraphDataArray& rArray = SubGraphDataArrayA[i];
            for (unsigned int j = 0; j < rArray.uiSize && eResult == BSContainer::Continue; ++j) {
                eResult = f(rArray.pData[j]);
            }
        }
        return eResult;
    }

    SubGraphDataArray SubGraphDataArrayA[10];
};

const SubGraphData* RaceSubGraphData::RetrieveDataFromIdentifier(const SubgraphIdentifier& arIdentifier) const
{
    const SubGraphData* pResult = 0;
    ForEachSubGraphData(FindByIdentifier(arIdentifier, pResult));
    return pResult;
}
}   // namespace f4m_1400324d0

// @f4 0x140032540
// RaceSubGraphData::GetOrCreateAddingRaceIndex   bgsanimationsubgraphdatasingleton.cpp:814
namespace f4m_140032540 {
// src: PC_PDB_2019 0x140032540

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return sizeFlags & 0x7fffffff; }
    void* GetData() const
    {
        return (sizeFlags & 0x80000000) ? const_cast<BSTSmallArrayHeapAllocator*>(this)->inlineData : heapData;
    }

    uint32_t sizeFlags;  // 0x00
    uint32_t unk04;      // 0x04
    union
    {
        uint8_t inlineData[N];  // 0x08
        void* heapData;         // 0x08
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    uint32_t FindIndex(T const& arValue) const
    {
        uint32_t index = uint32_t(-1);
        for (uint32_t i = 0; i < base.size && index == uint32_t(-1); ++i)
        {
            if (static_cast<T const*>(allocator.GetData())[i] == arValue)
                index = i;
        }
        return index;
    }

    uint32_t AppendValue(T const& arValue)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
                *pEntry = arValue;
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

class RaceSubGraphData
{
public:
    unsigned short GetOrCreateAddingRaceIndex(unsigned int aAddingRaceIDC);

    uint8_t SubGraphDataArrayA[480];                                              // 0x000
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8> > OwnedRaceA;            // 0x1e0
    uint8_t ucUseCount;                                                           // 0x1f8
};

unsigned short RaceSubGraphData::GetOrCreateAddingRaceIndex(unsigned int aAddingRaceIDC)
{
    unsigned int index = OwnedRaceA.FindIndex(aAddingRaceIDC);
    if (index == uint32_t(-1))
        index = OwnedRaceA.AppendValue(aAddingRaceIDC);
    return index < 0xffff ? static_cast<unsigned short>(index) : 0xffff;
}
}   // namespace f4m_140032540

// @f4 0x140032600
// RaceSubGraphData::DecrementUseCount   bgsanimationsubgraphdatasingleton.cpp:829
namespace f4m_140032600 {
extern void BSTArray_DestructItems(void*, uint32_t, uint32_t);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void RaceSubGraphData_DecrementUseCount(uint8_t* self)
{
    if (--*(uint8_t*)(self + 0x1f8) != 0) return;
    uint8_t* end = self + 0x1e0;
    for (uint8_t* p = self; p != end; p += 0x30) {
        if (*(void**)p) {
            BSTArray_DestructItems(p, 0, *(uint32_t*)(p + 0x10));
            ((BSTArrayHeapAllocator*)p)->Deallocate();
            *(uint32_t*)(p + 0x10) = 0;
        }
    }
    void* q = (*(uint32_t*)end & 0x80000000u) ? (void*)(end + 8) : *(void**)(end + 8);
    if (q) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(end);
        *(uint32_t*)(end + 0x10) = 0;
    }
}
}   // namespace f4m_140032600

// @f4 0x1400328a0
// `anonymous namespace'::CalculateKeywordArrayRank   bgsanimationsubgraphdatasingleton.cpp:874
namespace f4m_1400328a0 {
// BGSKeyword: the form type that carries a typed keyword (KYWD). Only the parts
// this file needs are declared; IsType resolves to the engine's own function.
class BGSKeyword
{
public:
    enum KeywordType : uint32_t
    {
        kNone,
        kComponentTechLevel,
        kAttachPoint,
        kComponentProperty,
        kInstantiationFilter,
        kModAssociation,
        kSound,
        kAnimArchetype,
        kFunctionCall,
        kRecipeFilter,
        kAttractionType,
        kDialogueSubtype,
        kQuestTarget,
        kAnimFlavor,
        kAnimGender,
        kAnimFaceArchetype,
        kQuestGroup,
        kAnimInjured,
        kDispelEffect,

        kTotal
    };

    bool IsType(KeywordType type) const;
};

// BSTSmallArray: a BSTArray that keeps its first elements inline. The high bit
// of the flags word says the element storage starts at the data member itself;
// otherwise the data member holds the heap block.
template <class T, uint32_t N>
class BSTSmallArray
{
public:
    uint32_t size() const { return count; }

    bool empty() const { return count == 0; }

    const T* data() const { return (flags & 0x80000000) ? inlineStorage : heapData; }

    const T* begin() const { return empty() ? nullptr : data(); }

    const T* end() const { return empty() ? nullptr : data() + size(); }

private:
    uint32_t flags;
    union
    {
        T* heapData;
        T inlineStorage[N];
    };
    uint32_t count;
};

namespace
{
    // Ranks a keyword array: bit 1 for an animation archetype keyword, bit 0
    // for an animation gender keyword.
    // src: PC_PDB_2019 0x1400328a0
    unsigned int CalculateKeywordArrayRank(const BSTSmallArray<const BGSKeyword*, 1>& arKeywordA)
    {
        unsigned int rank = 0;
        const BGSKeyword* const* keyword = arKeywordA.begin();
        const BGSKeyword* const* keywordEnd = arKeywordA.end();
        while (keyword != keywordEnd)
        {
            const BGSKeyword* pKeyword = *keyword;
            if (pKeyword->IsType(BGSKeyword::kAnimArchetype))
            {
                rank |= 2;
                ++keyword;
                continue;
            }
            if (pKeyword->IsType(BGSKeyword::kAnimGender))
                rank |= 1;
            ++keyword;
        }
        return rank;
    }
}
}   // namespace f4m_1400328a0

// @f4 0x140032970
// <lambda_fb2a3b3a4b84575e3fe4b68ac7790464>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140032970 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_fb2a3b3a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140032970

// @f4 0x1400329f0
// <lambda_137640e916312a36d7e5a9cd0a0f0716>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400329f0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_137640e9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400329f0

// @f4 0x140032a80
// <lambda_5e24ded8e50d1905d3ffbf8684780555>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140032a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5e24ded8_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140032a80

// @f4 0x140032ad0
// <lambda_5e24ded8e50d1905d3ffbf8684780555>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140032ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5e24ded8(ManagedObject* const& object)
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
}   // namespace f4m_140032ad0

// @f4 0x140032b50
// <lambda_b2f1c61a9f8e61c22efb79f8a9abb80b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140032b50 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b2f1c61a_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140032b50

// @f4 0x140032b70
// <lambda_b2f1c61a9f8e61c22efb79f8a9abb80b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140032b70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b2f1c61a(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140032b70

// @f4 0x140032ba0
// BSTArray<BGSKeyword const *,BSTSmallArrayHeapAllocator<8> >::BSTArray<BGSKeyword const *,BSTSmallArrayHeapAllocator<8> ><BGSKeyword const *,BSScrapArrayAllocator>   bstarray.inl:121
namespace f4m_140032ba0 {
class BGSKeyword;
class ScrapHeap;

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140032ba0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140032ba0Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray of keywords.
struct Unknown140032ba0Iterator {
    explicit Unknown140032ba0Iterator(const BGSKeyword* const* item) : item(item) {}
    const BGSKeyword* const*& Get() { return item; }
    const BGSKeyword* const& operator*() const { return *item; }
    Unknown140032ba0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140032ba0Iterator& other) const { return item != other.item; }

    const BGSKeyword* const* item;
};

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSScrapArray<const BGSKeyword*>.
class Unknown140032ba0Source : public BSScrapArrayAllocator {
public:
    Unknown140032ba0Iterator begin() const
    {
        const BGSKeyword* const* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BGSKeyword* const*>(pBuffer);
        }
        return Unknown140032ba0Iterator(first);
    }
    Unknown140032ba0Iterator end() const
    {
        const BGSKeyword* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BGSKeyword* const*>(pBuffer) + base.size;
        }
        return Unknown140032ba0Iterator(last);
    }

    BSTArrayBase base;
};

// A BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x140032ba0
class Unknown140032ba0Array {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown140032ba0Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(const BGSKeyword*));
    }

    void Add(const BGSKeyword* const& item)
    {
        Unknown140032ba0Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(const BGSKeyword*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            const BGSKeyword** pData;
            if (allocator.capacityAndFlag & 0x80000000) {
                pData = &local;
            } else {
                pData = static_cast<const BGSKeyword**>(heap);
            }
            new (&pData[index]) const BGSKeyword*(item);
        }
    }

    // Builds the array as a copy of a scrap array.  src: PC_PDB_2019 0x140032ba0 (copy constructor)
    Unknown140032ba0Array* BSTArray_ctor_3(const Unknown140032ba0Source& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        const BGSKeyword* local;
    };
    BSTArrayBase base;
};

Unknown140032ba0Array* Unknown140032ba0Array::BSTArray_ctor_3(const Unknown140032ba0Source& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_140032ba0

// @f4 0x140032ca0
// BSTSmallArray<BSFixedString,1>::BSTSmallArray<BSFixedString,1><BSTObjectArenaScrapAlloc,32>   bstsmallarray.inl:183
namespace f4m_140032ca0 {
void BSTArray_ctor_4(void* apThis);

void* BSTSmallArray_ctor(void* apThis)
{
	BSTArray_ctor_4(apThis);
	return apThis;
}
}   // namespace f4m_140032ca0

// @f4 0x140032e50
// BSTSmallArray<BGSKeyword const *,1>::BSTSmallArray<BGSKeyword const *,1><BSScrapArrayAllocator>   bstsmallarray.inl:176
namespace f4m_140032e50 {
void BSTArray_ctor_3(void* apThis);

void* BSTSmallArray_ctor_2(void* apThis)
{
	BSTArray_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_140032e50

// @f4 0x140032e70
// BSTArray<SubGraphData,BSTArrayHeapAllocator>::Add<enum BGSAnimationSubGraphDataSingleton::Role const &,BSScrapArray<BGSKeyword const *> const &,BSScrapArray<BGSKeyword const *> const &,BSFixedString c   bstarray.inl:677
namespace f4m_140032e70 {
struct Array_140032e70 : public BSTArrayHeapAllocator
{
    void BSTArray_ConstructItems(uint32_t index, uint32_t flag, void* a, void* b, void* c, void* d, void* e);

    BSTArrayBase base;      // 0x10
};

uint32_t BSTArray_Add(Array_140032e70* array, void* a, void* b, void* c, void* d, void* e)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t capacity = array->capacity;
    uint32_t index = array->base.AddUninitialized(functor, capacity, 0x70);
    if (index != 0xffffffff)
        array->BSTArray_ConstructItems(index, 1, a, b, c, d, e);
    return index;
}
}   // namespace f4m_140032e70

// @f4 0x140032f20
// BSTArray<RaceSubGraphData,BSTArrayHeapAllocator>::Add<unsigned int>   bstarray.inl:629
namespace f4m_140032f20 {
struct Outer_f20 {
    void* data;
    uint32_t cap;
    char pad[4];
    BSTArrayBase array;
};
extern "C" void BSTArray_ConstructItems_2(void*, uint32_t, uint32_t, uint32_t);

uint32_t BSTArray_Add_2(Outer_f20* self, uint32_t v)
{
    uint32_t cap = self->cap;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(functor, cap, 0x200);
    if (idx != 0xFFFFFFFFu)
        BSTArray_ConstructItems_2(self, idx, 1, v);
    return idx;
}
}   // namespace f4m_140032f20

// @f4 0x1400331d0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::AppendTo<BSFixedString,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:219
namespace f4m_1400331d0 {
// src: PC_PDB_2019 class layout BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> > (allocator at 0x0, BSTArrayBase at 0x10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);   // src: map 0x14002e3f0 (parameter name src: reasoned)
    template <class T2, class Allocator2>
    bool AppendTo(BSTArray<T2, Allocator2>& arDestArray) const;

    // Q14: the small allocator's size word (bit 31 = local buffer in use) and its buffer, read through the shared header's ExtendedBuffer bytes
    uint32_t QAllocSize() const { return *reinterpret_cast<const uint32_t*>(&ExtendedBuffer[0]) & 0x7fffffff; }   // src: reasoned (allocator accessor)
    const T* QBuffer() const   // src: reasoned (allocator accessor)
    {
        if (*reinterpret_cast<const uint32_t*>(&ExtendedBuffer[0]) & 0x80000000)   // Q14: as above
            return reinterpret_cast<const T*>(&ExtendedBuffer[8]);
        return *reinterpret_cast<T* const*>(&ExtendedBuffer[8]);
    }
    bool Reserve(uint32_t auiSize)   // src: reasoned (grow the buffer to hold auiSize items)
    {
        uint32_t uiCapacity = QAllocSize();   // src: reasoned
        if (uiCapacity < auiSize) {
            BSTArrayAllocatorFunctor<Allocator> functor(this);   // src: reasoned
            return SetAllocSize(functor, uiCapacity, auiSize, sizeof(T));
        }
        return true;
    }
    const T* begin() const { return !size ? 0 : QBuffer(); }          // src: reasoned (iterator start)
    const T* end() const { return !size ? 0 : QBuffer() + size; }     // src: reasoned (iterator end)
};

// src: PC_PDB_2019 0x1400331d0
template <>
template <>
bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::AppendTo<BSFixedString, BSTSmallArrayHeapAllocator<8> >(BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    if (!arDestArray.Reserve(size + arDestArray.size))
        return false;
    const BSFixedString* pIter = begin();   // src: reasoned
    const BSFixedString* pEnd = end();   // src: reasoned
    if (pIter != pEnd) {
        do {
            arDestArray.Add(*pIter);
        } while (++pIter != pEnd);
        return true;   // Q14: a return inside the non-empty branch gives the game's restore order (rbx before rdi) after the loop
    }
    return true;
}
}   // namespace f4m_1400331d0

// @f4 0x140033510
// ArrayQuickSortRecursive<SubGraphData,<lambda_7168b5c1b6bf54d35bfd6a7f6a447466>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140033510 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140033510

// @f4 0x1400337f0
// BSTArray<SubGraphData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_40e38f26af1abd738c14f692b03e1f6b> >   bstarray.h:614
namespace f4m_1400337f0 {
// One animation sub-graph entry of the array, 112 bytes.  // src: PDB 1.10.155
struct SubGraphData
{
    unsigned char pad00[0x68];
    unsigned short OwnedRaceIndex;  // src: PDB 1.10.155
    unsigned char pad6A[6];
};

// The removal predicate: the race index whose sub-graph goes away.  // src: PC_PDB_2019
struct SubGraphRemoveFunctor
{
    unsigned int indexForRace;
};

// BSTArray<SubGraphData, BSTArrayHeapAllocator>  // src: PC_PDB_2019
struct SubGraphArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Iteration guard kept in memory by the original loop.  // src: reasoned
struct IterState
{
    volatile unsigned int marker;
};

// BSTArray<SubGraphData, BSTArrayHeapAllocator>::DestructItems  // src: PC_PDB_2019
void BSTArray_DestructItems(SubGraphArray* apArray, unsigned int auiStartIndex, unsigned int auiCount);
void BSTArrayBase_MoveItems(BSTArrayBase* base, void* data, unsigned int dst, unsigned int src, unsigned int count,
                   unsigned int itemSize);

// BSTArray<SubGraphData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_40e38f26af1abd738c14f692b03e1f6b> >
// src: PC_PDB_2019 0x1400337f0
void BSTArray_ConditionalRemove(SubGraphArray* apArray, const SubGraphRemoveFunctor* apFunctor, bool abRemoveFast)
{
    unsigned int iterFlags = 0;
    IterState state;
    state.marker = 0;
    SubGraphData* pCursor;
    if (apArray->base.size == 0)
        pCursor = nullptr;
    else
        pCursor = (SubGraphData*)apArray->allocator.data;

    for (;;)
    {
        iterFlags |= 1u;
        unsigned int size = apArray->base.size;
        SubGraphData* pEnd;
        if (size == 0)
            pEnd = nullptr;
        else
            pEnd = (SubGraphData*)apArray->allocator.data + size;
        bool bNotAtEnd = pCursor != pEnd;
        if ((iterFlags & 1u) != 0)
            iterFlags &= ~1u;
        if (!bNotAtEnd)
            break;

        if (pCursor->OwnedRaceIndex == apFunctor->indexForRace)
        {
            if (abRemoveFast)
            {
                unsigned int index = (unsigned int)(((const char*)pCursor - (const char*)apArray->allocator.data) / 0x70);
                unsigned int toRemove = 1;
                unsigned int remaining = size - index - 1;
                if (remaining < toRemove)
                    toRemove = remaining;
                BSTArray_DestructItems(apArray, index, 1);
                apArray->base.MoveItems(apArray->allocator.data, index, apArray->base.size - toRemove, toRemove, 0x70);
                if (--apArray->base.size == 0)
                {
                    pCursor = nullptr;
                    continue;
                }
                pCursor = (SubGraphData*)apArray->allocator.data + index;
                continue;
            }

            unsigned int index = (unsigned int)(((const char*)pCursor - (const char*)apArray->allocator.data) / 0x70);
            if (size == 1)
            {
                if (apArray->allocator.data != nullptr)
                {
                    BSTArray_DestructItems(apArray, 0, 1);
                    apArray->base.size = 0;
                    pCursor = nullptr;
                    continue;
                }
            }
            else
            {
                BSTArray_DestructItems(apArray, index, 1);
                apArray->base.MoveItems(apArray->allocator.data, index, index + 1, apArray->base.size - index - 1, 0x70);
                --apArray->base.size;
            }
            if (apArray->base.size == 0)
            {
                pCursor = nullptr;
                continue;
            }
            pCursor = (SubGraphData*)apArray->allocator.data + index;
            continue;
        }

        ++pCursor;
    }
}
}   // namespace f4m_1400337f0

// @f4 0x140033c50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:606
namespace f4m_140033c50 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

uint32_t BSTScatterTableKernel_ConditionalRemoveAt(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint32_t& key, uint32_t* const& removedValue)
{
    bool removed = false;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next)
        {
            const uint32_t lookupKey = key;
            HashEntry* previous = nullptr;
            do
            {
                if (entry->key == lookupKey)
                {
                    removed = true;
                    *removedValue = entry->value;
                    HashEntry* next = entry->next;
                    HashEntry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = chainEnd;
                        }
                        entry->next = nullptr;
                    }
                    else
                    {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(HashEntry), next, sizeof(HashEntry));
                        next->next = nullptr;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            }
            while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_140033c50

// @f4 0x1400341c0
// BSTArray<SubGraphData,BSTArrayHeapAllocator>::ForEach<IRaceSubGraphDataFunctor>   bstarray.h:688
namespace f4m_1400341c0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// class key unknown (no RTTI)
class SubGraphData {
public:
    uint8_t bytes[0x70];
};

// src: RTTI (class key)
class IRaceSubGraphDataFunctor {
public:
    virtual BSContainer::ForEachResult operator()(SubGraphData& item) = 0;
};

template <class T, class Allocator>
class BSTArray;

// BSTArray<SubGraphData, BSTArrayHeapAllocator>
template <>
class BSTArray<SubGraphData, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

// Calls functor on each item until it asks to stop; returns its last answer.  src: modding community (Buffout 4 PDB)
template <>
BSContainer::ForEachResult BSTArray<SubGraphData, BSTArrayHeapAllocator>::ForEach<IRaceSubGraphDataFunctor>(IRaceSubGraphDataFunctor& functor)
{
    SubGraphData* last = 0;
    SubGraphData* it = 0;
    if (size) {
        it = static_cast<SubGraphData*>(data);
        last = it + size;
    }
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1400341c0

// @f4 0x140034390
// RaceSubGraphData::ForEachSubGraphData<<lambda_7c2dbf6fec8707fd480cff79f14ce400> >   bgsanimationsubgraphdatasingleton.cpp:785
namespace f4m_140034390 {
struct RecordBucket {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    uint8_t metadata[0x1c];
};

struct RecordVisitor {
    virtual uint32_t Visit(void* record) = 0;
};

// src: Fallout 4 1.10.163 x64
void VisitRecordBuckets(RecordBucket* buckets, RecordVisitor** visitor)
{
    uint32_t result = 1;
    for (uint32_t bucket = 0; bucket < 10; ++bucket) {
        if (result != 1)
            break;

        RecordBucket& current = buckets[bucket];
        for (uint32_t index = 0; index < current.array.size; ++index) {
            if (result != 1)
                break;

            result = (*visitor)->Visit(
                static_cast<uint8_t*>(current.allocator.data) +
                static_cast<size_t>(index) * 0x70);
        }
    }
}
}   // namespace f4m_140034390

// @f4 0x140034520
// QuickSort<SubGraphData,<lambda_7168b5c1b6bf54d35bfd6a7f6a447466>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140034520 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140034520

// @f4 0x140034d20
// SubGraphDataArray::SubGraphDataArray
namespace f4m_140034d20 {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
struct S { char b10[0x10]; char f10; char b11[7]; char f18; char b19[0xf]; char f28; };

S* SubGraphDataArray_ctor(S* self)
{
    char* sub = (char*)self + 0x10;
    BSTArrayHeapAllocator_ctor(sub - 0x10);
    BSTArrayBase_ctor(sub);
    BSTArrayHeapAllocator_ctor(&self->f18);
    BSTArrayBase_ctor(&self->f28);
    return self;
}
}   // namespace f4m_140034d20

// @f4 0x140034d60
// BSScrapArray<BGSKeyword const *>::~BSScrapArray<BGSKeyword const *>
namespace f4m_140034d60 {
struct BGSKeyword;  // BGSKeyword
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSKeyword*, BSScrapArrayAllocator>
struct BGSKeywordPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSKeywordPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140034d60

// @f4 0x140035100
// BSTSmallArray<unsigned int,2>::~BSTSmallArray<unsigned int,2>
namespace f4m_140035100 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor(void* self)
{
    uint32_t f = *(uint32_t*)self;
    void* p = (f & 0x80000000) ? (char*)self + 8 : *(void**)((char*)self + 8);
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        *(uint32_t*)((char*)self + 0x10) = 0;
    }
    BSTArrayBase_dtor((char*)self + 0x10);
}
}   // namespace f4m_140035100

// @f4 0x140035210
// SubGraphDataArray::~SubGraphDataArray
namespace f4m_140035210 {
extern "C" {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
}

struct ArrayPair {
    BSTArrayHeapAllocator firstAllocator;
    BSTArrayBase firstBase;
    BSTArrayHeapAllocator secondAllocator;
    BSTArrayBase secondBase;
};

void FUN_140000000(ArrayPair* self)
{
    if (self->secondAllocator.data) {
        self->secondAllocator.Deallocate();
        self->secondBase.size = 0;
    }

    BSTArrayBase_dtor(&self->secondBase);
    BSTArrayHeapAllocator_dtor(&self->secondAllocator);

    if (self->firstAllocator.data) {
        BSTArray_DestructItems(&self->firstAllocator, 0, self->firstBase.size);
        self->firstAllocator.Deallocate();
        self->firstBase.size = 0;
    }

    BSTArrayBase_dtor(&self->firstBase);
    BSTArrayHeapAllocator_dtor(&self->firstAllocator);
}
}   // namespace f4m_140035210

// @f4 0x140035500
// IRaceSubGraphDataFunctor::operator()   bgsanimationsubgraphdatasingleton.h:134
namespace f4m_140035500 {
struct vc0 {
    virtual void s0();
};


void IRaceSubGraphDataFunctor_op_call(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s0();
    return;
}
}   // namespace f4m_140035500

// @f4 0x140035e80
// RaceSubGraphData::ForEachData   bgsanimationsubgraphdatasingleton.cpp:64
namespace f4m_140035e80 {
struct BucketEntry {
    uint8_t storage[0x70];
};

struct Bucket {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    uint8_t storage[0x1C];
};

class BucketVisitor {
public:
    virtual int Visit(BucketEntry* entry) = 0;
};

// src: supplied Fallout 4 1.10.163 disassembly
int VisitBuckets(Bucket* buckets, BucketVisitor* visitor)
{
    int result = 1;
    for (uint32_t bucket = 0; bucket < 10 && result == 1; ++bucket) {
        for (uint32_t index = 0; index < buckets[bucket].array.size; ++index) {
            if (result != 1)
                break;

            result = visitor->Visit(
                static_cast<BucketEntry*>(buckets[bucket].allocator.data) + index);
        }
    }
    return result;
}
}   // namespace f4m_140035e80

// @f4 0x140035ef0
// RaceSubGraphData::ForEachData   bgsanimationsubgraphdatasingleton.cpp:66
namespace f4m_140035ef0 {
struct ObjectGroupVisitor {
  virtual bool Visit(void *object) = 0;
};
struct VisitorReference {
  ObjectGroupVisitor *visitor;
};
extern void RaceSubGraphData_ForEachSubGraphData(void *registry, uint32_t group,
                          const VisitorReference *visitor);
// src: reasoned — visits the objects associated with a group identifier.
void VisitObjectGroup(void *registry, uint32_t group,
                      ObjectGroupVisitor *visitor) {
  VisitorReference reference = {visitor};
  RaceSubGraphData_ForEachSubGraphData(registry, group, &reference);
}
}   // namespace f4m_140035ef0

// @f4 0x1400360f0
// RaceSubGraphData::GetSubGraphDataArray   bgsanimationsubgraphdatasingleton.cpp:49
namespace f4m_1400360f0 {
struct Entry_1400360f0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
};

Entry_1400360f0* RaceSubGraphData_GetSubGraphDataArray(Entry_1400360f0* base, uint32_t index, uint8_t flag)
{
    uint32_t combined = (index << 1) | flag;
    return (Entry_1400360f0*)((uint8_t*)base + ((uint64_t)combined * 48));
}
}   // namespace f4m_1400360f0

// @f4 0x140036110
// RaceSubGraphData::GetSubGraphDataArray   bgsanimationsubgraphdatasingleton.cpp:50
namespace f4m_140036110 {
struct Entry_140036110 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
};

Entry_140036110* RaceSubGraphData_GetSubGraphDataArray_2(Entry_140036110* base, uint32_t index, uint8_t flag)
{
    uint32_t combined = (index << 1) | flag;
    return (Entry_140036110*)((uint8_t*)base + ((uint64_t)combined * 48));
}
}   // namespace f4m_140036110

// @f4 0x140036320
// RaceSubGraphData::QInUse   bgsanimationsubgraphdatasingleton.cpp:85
namespace f4m_140036320 {
bool RaceSubGraphData_QInUse(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1f8);
    return value1 > static_cast<uint8_t>(0);
}
}   // namespace f4m_140036320

// @f4 0x140036360
// RaceSubGraphData::QOwnedRace   bgsanimationsubgraphdatasingleton.cpp:71
namespace f4m_140036360 {
// src: target disassembly
uint32_t GetFirstIndex(const void* self)
{
    const uint8_t* bytes = static_cast<const uint8_t*>(self);
    if (*reinterpret_cast<const uint32_t*>(bytes + 0x1f0) != 0) {
        const uint32_t* first =
            (*reinterpret_cast<const uint32_t*>(bytes + 0x1e0) & 0x80000000u)
                ? reinterpret_cast<const uint32_t*>(bytes + 0x1e8)
                : *reinterpret_cast<const uint32_t* const*>(bytes + 0x1e8);
        return *first;
    }
    return 0xffffffffu;
}
}   // namespace f4m_140036360

// @f4 0x140036ba0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:370
namespace f4m_140036ba0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140036ba0

// @f4 0x140036dc0
// RaceSubGraphData::SetOwnedRace   bgsanimationsubgraphdatasingleton.cpp:74
namespace f4m_140036dc0 {
// Adds the value to the owner's small list (+0x1e0, BSTSmallArray of 32-bit values with 8 bytes inline) only
// while the list is still empty. Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// src: modding community (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray140036dc0 : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    void push_back(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N> > functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity & 0x7FFFFFFF, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* items = (this->capacity & 0x80000000) ? (T*)this->local : (T*)this->heap;
            new (&items[index]) T(value);
        }
    }
};

struct Owner140036dc0
{
    void AddFirst(uint32_t value);

    char unk000[0x1e0];
    BSTSmallArray140036dc0<uint32_t, 8> values;   // 1e0
};

void Owner140036dc0::AddFirst(uint32_t value)
{
    if (values.empty())
        values.push_back(value);
}
}   // namespace f4m_140036dc0

// @f4 0x1429a2250
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a2260 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a2260

// @f4 0x1429a2260
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a2270 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a2270

// @f4 0x142b524e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b524f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b524f0

// @f4 0x142b524f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b52500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b52500
