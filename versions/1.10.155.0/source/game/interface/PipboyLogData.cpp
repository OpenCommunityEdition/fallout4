#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x140c1db30
// PipboyLogData::PipboyLogData   pipboylogdata.cpp:99
namespace f4m_140c1db40 {
typedef uint64_t code_t(...);


extern uint64_t DAT_143784744;
extern uint64_t PTR_FUN_142d2ab08;
extern uint64_t PTR_FUN_142d2ab30;
uint64_t * PipboyDataGroup_ctor(void);

uint64_t * PipboyLogData_ctor(uint64_t *a1,uint64_t a2,uint64_t a3)
{
  PipboyDataGroup_ctor();
  *(0x14 + a1) = a3;
  *a1 = (uint64_t)(&PTR_FUN_142d2ab08);
  a1[0x13] = (uint64_t)(&PTR_FUN_142d2ab30);
  *(uint64_t *)((int64_t)a1 + 0xb4) = 0;
  a1[0x18] = (uint64_t)(&DAT_143784744);
  *(uint32_t *)((int64_t)a1 + 0xbc) = 0;
  a1[0x1a] = 0;
  return a1;
}
}   // namespace f4m_140c1db40

// @f4 0x140c1dba0
// PipboyLogData::Populate   pipboylogdata.cpp:122
namespace f4m_140c1dbb0 {
struct PipboyLogData;
struct Object2;
struct Object3;

struct PipboyLogData
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x7];
    void* ma0;
    uint8_t pada8[0xc];
    int mb4;
    int mb8;
    int mbc;
    uint8_t padc0[0x10];
    void* md0;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object3
{
    int m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern int DAT_1438cce00;
extern int PipboyLogData_VisibleStatTypes;
extern unsigned char DAT_142d2aaf8[];
extern uint64_t TESTrackedEvents_StatCategories[];
extern unsigned char DAT_1438cc980[];
extern unsigned char PipboyLogData_StatTypeNameKeySC[];
extern unsigned char PipboyLogData_StatArrayKeySC[];
void* MiscStatManager_VisitStats(void*);
void* TESObjectREFR_Events_RegisterForTrackedStatsEvent(void*);
void* PipboyArray_ctor(void*, void*);
void* PipboyArray_Clear(void*);
void* PipboyArray_AddElement(void*, void*);
void* BSTScatterTableKernel_NoOpFunctor(void*, void*);
void* PipboyObject_CreateMember(void*, void*, void*);
void* PipboyObject_ctor(void*, void*);
void* PipboyObject_AddMember(void*, void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void PipboyLogData_Populate(PipboyLogData* apThis)
{
    StackObj20 tmp;
    void* result;
    void* result2;
    void* value4;
    int value5;
    Object2* cur;
    int cur2;
    void* result3;
    void* result4;
    void* value10;
    int value13;
    int64_t count;
    Object3* cur4;
    void* value16;
    void* result5;
    void* result6;
    void* value22;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* value28;
    void* result12;
    void* result13;
    void* result14;
    void* value;
    if (apThis != 0)
    {
        value = &apThis->m98;
    }
    else
    {
        value = 0;
    }
    result = TESObjectREFR_Events_RegisterForTrackedStatsEvent(value);
    result2 = PipboyArray_Clear(apThis->ma0);
    Object2* value11;
    if (apThis->md0 != 0)
    {
        if (apThis->mb4 == 0)
        {
            goto L_91;
        }
        value4 = apThis->md0;
        value5 = apThis->mb4;
        cur = (Object2*)value4;
        cur2 = value5;
        do
        {
            cur2 = cur2 - 1;
            if (cur->m10 != 0)
            {
                result3 = BSTScatterTableKernel_NoOpFunctor(cur, (uint8_t*)cur + 8);
                cur->m10 = 0;
                result4 = BSFixedString_dtor(cur);
            }
            cur = (Object2*)((uint8_t*)cur + 0x18);
        } while (cur2 != 0);
        value11 = cur;
    }
    else
    {
        value10 = apThis->md0;
        apThis->mb4 = 0;
        value11 = (Object2*)value10;
    }
L_91:
    value13 = apThis->mb4;
    cur4 = (Object3*)&PipboyLogData_VisibleStatTypes;
    count = 5;
    apThis->mb8 = value13;
    apThis->mbc = value13;
    do
    {
        value16 = apThis->ma0;
        if (DAT_1438cce00 != 2)
        {
            result5 = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        result6 = MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, 0);
        if (result6 != 0)
        {
            result7 = PipboyObject_ctor(result6, value16);
            value22 = result7;
        }
        else
        {
            value22 = 0;
        }
        result8 = PipboyArray_AddElement(value16, value22);
        result9 = PipboyObject_CreateMember(value22, PipboyLogData_StatTypeNameKeySC, (void*)TESTrackedEvents_StatCategories[cur4->m0]);
        if (DAT_1438cce00 != 2)
        {
            result10 = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        result11 = MemoryManager_Allocate(DAT_1438cc980, 0x80, 0, 0);
        if (result11 != 0)
        {
            result12 = PipboyArray_ctor(result11, value22);
            value28 = result12;
        }
        else
        {
            value28 = 0;
        }
        result13 = PipboyObject_AddMember(value22, PipboyLogData_StatArrayKeySC, value28);
        cur4 = (Object3*)((uint8_t*)cur4 + 4);
        count = count - 1;
    } while (count != 0);
    tmp.m8 = apThis;
    tmp.m0 = DAT_142d2aaf8;
    result14 = MiscStatManager_VisitStats(&tmp);
}
}   // namespace f4m_140c1dbb0

// @f4 0x140c1dd80
// PipboyLogData::DoClearData   pipboylogdata.cpp:106
namespace f4m_140c1dd90 {
// A pooled, case-insensitive game string.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct LogValue;
struct LogEntry {
    BSFixedString key;
    uint64_t value;
    LogEntry* next;
};

void PipboyArray_Clear(LogValue* root);
void BSTScatterTableKernel_NoOpFunctor(LogEntry* entry, uint64_t* value);

struct PipboyLogData {
    void PipboyLogData_DoClearData();

    uint8_t unk00[0xa0];
    LogValue* root;
    uint8_t unka8[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unkc0;
    uint64_t unkc8;
    LogEntry* entries;
};

// Releases the value tree and clears the log map.
void PipboyLogData::PipboyLogData_DoClearData() {
    PipboyArray_Clear(root);
    LogEntry* entry = entries;
    if (entry) {
        for (uint32_t remaining = capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = 0;
                entry->key.~BSFixedString();
            }
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace f4m_140c1dd90

// @f4 0x140c1de20
// PipboyLogData::DoClearSink   pipboylogdata.cpp:115
namespace f4m_140c1de30 {
uint32_t TESObjectREFR_Events_UnregisterForTrackedStatsEvent(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyLogData_DoClearSink(char* arg0)
{
    if (arg0 != 0) {
        return TESObjectREFR_Events_UnregisterForTrackedStatsEvent((arg0 + 0x98));
    }
    return TESObjectREFR_Events_UnregisterForTrackedStatsEvent(arg0);
}
}   // namespace f4m_140c1de30

// @f4 0x140c1de40
// PipboyLogData::ProcessEvent   pipboylogdata.cpp:163
namespace f4m_140c1de50 {
void PipboyLogData_UpdateStat(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyLogData_ProcessEvent(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    PipboyLogData_UpdateStat((arg0 - 0x98), arg1, value1);
    return 0;
}
}   // namespace f4m_140c1de50

// @f4 0x140c1ded0
// PipboyLogData::UpdateStat   pipboylogdata.cpp:144
namespace f4m_140c1dee0 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

template <class T>
class PipboyPrimitiveValue {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void OnValueChanged();
    uint64_t pad08[2];
    T value;
};

class PipboyObject {
public:
    template <class T>
    T* GetMember(BSFixedString const& name);
};

extern "C" const BSFixedString PipboyLogData_StatValueKeySC;

class PipboyArray;

struct StatEntry {
    void* key;
    PipboyObject* value;
    StatEntry* next;
};

struct StatHashMap {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    StatEntry* pSentinel;
    uint64_t pad20;
    StatEntry* pEntries;

    __forceinline StatEntry* FindEntry(BSFixedString const& arId) {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)arId.pData, 0);
        if (!pEntries) return 0;
        StatEntry* entry = &pEntries[crc & (uiSize - 1)];
        if (!entry || !entry->next) return 0;
        
        StatEntry* res = 0;
        do {
            if (entry->key == arId.pData) { res = entry; break; }
            entry = entry->next;
        } while (entry && entry != pSentinel);
        return res;
    }
};

class PipboyDataGroup {
public:
    char pad00[152];
};

template <class T>
class BSTEventSink {
public:
    char pad00[8];
};

class TESTrackedStatsEvent;

class PipboyLogData : public PipboyDataGroup, public BSTEventSink<TESTrackedStatsEvent> {
public:
    PipboyArray& rStatTypeArray;
    StatHashMap StatMap;

private:
    void UpdateStat(BSFixedString const& arId, int aiValue);
};

// src: PC_PDB_2019 0x140c1dee0
void PipboyLogData::UpdateStat(BSFixedString const& arId, int aiValue) {
    StatEntry* entry = StatMap.FindEntry(arId);
    if (entry && entry->value) {
        PipboyPrimitiveValue<int>* pVal = entry->value->GetMember<PipboyPrimitiveValue<int> >(PipboyLogData_StatValueKeySC);
        if (pVal->value != aiValue) {
            pVal->value = aiValue;
            pVal->OnValueChanged();
        }
    }
}
}   // namespace f4m_140c1dee0

// @f4 0x140c1dfc0
// <lambda_452cde9b903064f43ab72b90f1624cba>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c1dfd0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_452cde9b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c1dfd0

// @f4 0x140c1e040
// <lambda_90a71de8bd2c98ce20b6163998a1f86f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c1e050 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_90a71de8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c1e050

// @f4 0x140c1e0d0
// <lambda_91ebde67b1a03b64372710cb2b8dd19f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c1e0e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c1e0e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c1e0e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c1e0e0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c1e0e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_91ebde67_op_call(void* context, Entry140c1e0e0** item)
{
    EntryManager140c1e0e0* manager = DAT_1438ccfd0;
    Entry140c1e0e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c1e0e0

// @f4 0x140c1e120
// <lambda_91ebde67b1a03b64372710cb2b8dd19f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c1e130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_91ebde67(ManagedObject* const& object)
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
}   // namespace f4m_140c1e130

// @f4 0x140c1e1a0
// <lambda_53d9f14f37c34521b14ea602bbf152e0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c1e1b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_53d9f14f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c1e1b0

// @f4 0x140c1e1c0
// <lambda_53d9f14f37c34521b14ea602bbf152e0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c1e1d0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_53d9f14f(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c1e1d0

// @f4 0x140c1e1f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:342
namespace f4m_140c1e200 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c1e200

// @f4 0x140c1e260
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:438
namespace f4m_140c1e270 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140c1e270
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140c1e270* m_next;     // 10

	ScatterEntry_140c1e270(const BSFixedString& a_key, void* const& a_value, ScatterEntry_140c1e270* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140c1e270* a_entry, ScatterEntry_140c1e270* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_140c1e270
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140c1e270* m_eolPtr;   // 10

	ScatterEntry_140c1e270* BSTScatterTableKernel_GetNewEntry(ScatterEntry_140c1e270* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140c1e270* Find(ScatterEntry_140c1e270* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_140c1e270* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_140c1e270* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140c1e270::BSTScatterTableKernel_SetAt(ScatterEntry_140c1e270* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140c1e270* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140c1e270(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140c1e270* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140c1e270* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140c1e270* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140c1e270* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140c1e270), entry, sizeof(ScatterEntry_140c1e270));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140c1e270

// @f4 0x140c1e3d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1058
namespace f4m_140c1e3e0 {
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
}   // namespace f4m_140c1e3e0

// @f4 0x140c1e510
// BSTScatterTableDefaultKVStorage<BSFixedString,PipboyObject *>::BSTScatterTableDefaultKVStorage<BSFixedString,PipboyObject *>   bstscattertable.h:1611
namespace f4m_140c1e520 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140c1e520

// @f4 0x140c1e540
// BSTScatterTableEntry<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_140c1e550 {
extern "C" {
void BSFixedString_ctor(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_140c1e550

// @f4 0x140c1e5c0
// PipboyLogData::`scalar deleting destructor'
namespace f4m_140c1e5d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
    uint8_t pad61[0x37];
    void* m98; // +0x98
    uint8_t pada0[0x10];
    unsigned char mb0; // +0xb0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2a038[];
extern unsigned char DAT_142d2a260[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* BSTEventSource_dtor(void*);
void* BSTScatterTableBase_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyLogData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor(&apArg1->mb0, apArg2);
    apArg1->m98 = DAT_142d2a260;
    apArg1->m0 = DAT_142d2a038;
    DeleteCriticalSection(&apArg1->m60);
    BSTEventSource_dtor(&apArg1->m8);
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
}   // namespace f4m_140c1e5d0

// @f4 0x140c1e650
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c1e660 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c1e660

// @f4 0x140c1e6d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:209
namespace f4m_140c1e6e0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_140c1e6e0

// @f4 0x140c1e730
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:301
namespace f4m_140c1e740 {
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
}   // namespace f4m_140c1e740

// @f4 0x140c1e790
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1133
namespace f4m_140c1e7a0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c1e7a0
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c1e7a0* next;
};

struct HashMap_140c1e7a0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c1e7a0* sentinel;
    uint64_t unk18;
    HashEntry_140c1e7a0* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_140c1e7a0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_140c1e7a0* found = nullptr;
    if (map->entries) {
        HashEntry_140c1e7a0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140c1e7a0

// @f4 0x140c1e830
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:236
namespace f4m_140c1e840 {
// BSTScatterTableEntry<BSFixedString, PipboyObject*>: one slot of the hash table.
struct BSFixedStringPipboyObjectEntry {
    void* key;
    void* value;
    BSFixedStringPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values PipboyObject*: the counts of a hash table.
struct BSFixedStringPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringPipboyObjectEntry* GetNewEntry(BSFixedStringPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringPipboyObjectEntry* BSFixedStringPipboyObjectEntryKernel::GetNewEntry(BSFixedStringPipboyObjectEntry* entries)
{
    BSFixedStringPipboyObjectEntry* entry = nullptr;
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
}   // namespace f4m_140c1e840

// @f4 0x140c1e910
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:916
namespace f4m_140c1e920 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c1e920

// @f4 0x140c1ea30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:370
namespace f4m_140c1ea40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c1ea40

// @f4 0x140c1eb80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1077
namespace f4m_140c1eb90 {
struct HashMap_140c1eb90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c1eb90* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140c1eb90* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140c1eb90* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140c1eb90

// @f4 0x142a8fb60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8fb70 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8fb70

// @f4 0x142a8fb70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8fb80 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8fb80

// @f4 0x142a8fb80
// `dynamic initializer for 'PipboyLogData::StatArrayKeySC''   pipboylogdata.cpp:41
namespace f4m_142a8fb90 {
class BSFixedString;

extern BSFixedString PipboyLogData_StatArrayKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StatArrayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStatArrayFixedString()
{
    BSFixedString_ctor_2(&PipboyLogData_StatArrayKeySC, "statArray");
    atexit_f(destroy_StatArrayKeySC);
}
}   // namespace f4m_142a8fb90

// @f4 0x142a8fbb0
// `dynamic initializer for 'PipboyLogData::StatNameKeySC''   pipboylogdata.cpp:42
namespace f4m_142a8fbc0 {
struct BSFixedString;
extern BSFixedString PipboyLogData_StatNameKeySC;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_StatNameKeySC();
int atexit_f(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_StatNameKeySC()
{
    BSFixedString_ctor_2(&PipboyLogData_StatNameKeySC, "text");
    return atexit_f(destroy_StatNameKeySC);
}
}   // namespace f4m_142a8fbc0

// @f4 0x142a8fbe0
// `dynamic initializer for 'PipboyLogData::StatShowIfZeroKeySC''   pipboylogdata.cpp:43
namespace f4m_142a8fbf0 {
class BSFixedString;

extern BSFixedString PipboyLogData_StatShowIfZeroKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StatShowIfZeroKeySC();

// src: The initializer's string literal supplies the name.
void InitializeShowIfZeroFixedString()
{
    BSFixedString_ctor_2(&PipboyLogData_StatShowIfZeroKeySC, "showIfZero");
    atexit_f(destroy_StatShowIfZeroKeySC);
}
}   // namespace f4m_142a8fbf0

// @f4 0x142a8fc10
// `dynamic initializer for 'PipboyLogData::StatTypeNameKeySC''   pipboylogdata.cpp:40
namespace f4m_142a8fc20 {
struct BSFixedString;
extern BSFixedString PipboyLogData_StatTypeNameKeySC;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_StatTypeNameKeySC();
int atexit_f(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_StatTypeNameKeySC()
{
    BSFixedString_ctor_2(&PipboyLogData_StatTypeNameKeySC, "text");
    return atexit_f(destroy_StatTypeNameKeySC);
}
}   // namespace f4m_142a8fc20

// @f4 0x142a8fc40
// `dynamic initializer for 'PipboyLogData::StatValueKeySC''   pipboylogdata.cpp:44
namespace f4m_142a8fc50 {
struct BSFixedString;
extern BSFixedString PipboyLogData_StatValueKeySC;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_StatValueKeySC();
int atexit_f(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_StatValueKeySC()
{
    BSFixedString_ctor_2(&PipboyLogData_StatValueKeySC, "value");
    return atexit_f(destroy_StatValueKeySC);
}
}   // namespace f4m_142a8fc50

// @f4 0x142a8fc70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8fc80 {
struct SubgraphIdentifier; // src: PDB 1.10.155

extern SubgraphIdentifier *SubgraphIdentifier_ctor(void *a1, int a2); // src: PDB 1.10.155
extern unsigned char EmptyIdentifierSC_f[];

SubgraphIdentifier *SubgraphDataUtils_init_EmptyIdentifierSC(void) // src: PDB 1.10.155
{
    return SubgraphIdentifier_ctor(&EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8fc80

// @f4 0x142a8fc80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8fc90 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8fc90

// @f4 0x142a8fca0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8fcb0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69544;
extern float DAT_145a69548;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a69544 = fBS2HkScaleSC_f;
    DAT_145a69548 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8fcb0

// @f4 0x142a8fcd0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8fce0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69534;
extern float DAT_145a69538;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a69534 = fHk2BSScaleSC;
    DAT_145a69538 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8fce0

// @f4 0x142bd2ae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd2af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd2af0

// @f4 0x142bd2af0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd2b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd2b00

// @f4 0x142bd2b00
// `dynamic atexit destructor for 'PipboyLogData::StatArrayKeySC''
namespace f4m_142bd2b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatArrayKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatArrayKeySC() { BSFixedString_dtor(&PipboyLogData_StatArrayKeySC); }
}   // namespace f4m_142bd2b10

// @f4 0x142bd2b10
// `dynamic atexit destructor for 'PipboyLogData::StatNameKeySC''
namespace f4m_142bd2b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatNameKeySC() { BSFixedString_dtor(&PipboyLogData_StatNameKeySC); }
}   // namespace f4m_142bd2b20

// @f4 0x142bd2b20
// `dynamic atexit destructor for 'PipboyLogData::StatShowIfZeroKeySC''
namespace f4m_142bd2b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatShowIfZeroKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatShowIfZeroKeySC() { BSFixedString_dtor(&PipboyLogData_StatShowIfZeroKeySC); }
}   // namespace f4m_142bd2b30

// @f4 0x142bd2b30
// `dynamic atexit destructor for 'PipboyLogData::StatTypeNameKeySC''
namespace f4m_142bd2b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatTypeNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatTypeNameKeySC() { BSFixedString_dtor(&PipboyLogData_StatTypeNameKeySC); }
}   // namespace f4m_142bd2b40

// @f4 0x142bd2b40
// `dynamic atexit destructor for 'PipboyLogData::StatValueKeySC''
namespace f4m_142bd2b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatValueKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatValueKeySC() { BSFixedString_dtor(&PipboyLogData_StatValueKeySC); }
}   // namespace f4m_142bd2b50
