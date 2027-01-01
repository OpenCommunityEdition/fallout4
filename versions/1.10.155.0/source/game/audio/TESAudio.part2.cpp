#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include "BSSimpleList.h"
#include <stdint.h>
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "NiPoint3.h"
#include <type_traits>
#include "BSPointerHandle.h"
#include <stdarg.h>
#include <stdio.h>
#include "TESObjectREFR.h"
#include <atomic>

// @f4 0x140c92eb0
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::Add<BGSSoundOutput *>   bstarray.inl:629
namespace f4m_140c92ec0 {
// The base of every game form: a vtable and 24 bytes of form data.  src: PC_PDB_2019 0x140c92ec0
class TESForm {
public:
	virtual ~TESForm();

	char formData[24];
};

// The interface a sound output model offers to the audio system.  src: PC_PDB_2019 0x140c92ec0
class BSISoundOutputModel {
public:
	virtual ~BSISoundOutputModel();
};

// A sound output model form: TESForm at 0, BSISoundOutputModel at 32.  src: PC_PDB_2019 0x140c92ec0
class BGSAudioEffectChain;

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
	struct DynamicAttenuationCharacteristics;
	struct SpeakerArrays;
	enum SPEAKER_OUTPUT_MODE {};

	DynamicAttenuationCharacteristics* pAttenuation;
	SpeakerArrays* pSpeakerOutputArrays;
	BGSAudioEffectChain* pEffectChain;
	unsigned int uiFlags;
	SPEAKER_OUTPUT_MODE eMode;
	unsigned short uiStaticAttenuation;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140c92ec0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	uint32_t Add(P0 aP0);

	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			new (item) T(aP0);
		}
	}
};

// Appends one element converted from aP0 and returns its index, or 0xFFFFFFFF when the array
// cannot grow.  src: PC_PDB_2019 0x140c92ec0
template <class T, class Allocator>
template <class P0>
uint32_t BSTArray<T, Allocator>::Add(P0 aP0)
{
	BSTArrayAllocatorFunctor<Allocator> functor(this);

	const uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
	if (index != static_cast<uint32_t>(-1)) {
		ConstructItems(index, 1, aP0);
	}
	return index;
}

template uint32_t BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>::Add<BGSSoundOutput*>(BGSSoundOutput*);
}   // namespace f4m_140c92ec0

// @f4 0x140c92f30
// BSCRC32::CRC<Setting const *>   bscrc32.h:107
namespace f4m_140c92f40 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, const char* key, uint32_t seed);

// src: reasoned name (hashes a string key with a seed)
uint32_t HashCStringKey(const char* const& key, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, seed);
    return hash;
}
}   // namespace f4m_140c92f40

// @f4 0x140c92f50
// BSCRC32::CRC<Setting const *>   bscrc32.h:96
namespace f4m_140c92f60 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

// Hashes the value the source points at and returns the result.
uint32_t BSCRC32_CRC(uint64_t* source, uint32_t seed, uint32_t count)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *source, seed);
    return hash;
}
}   // namespace f4m_140c92f60

// @f4 0x140c92f70
// BSCRC32::CRC<enum TESAudio::CategoryDuckingType>   bscrc32.h:107
namespace f4m_140c92f80 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_2(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140c92f80

// @f4 0x140c92f90
// BSCRC32::CRC<enum TESAudio::CategoryDuckingType>   bscrc32.h:88
namespace f4m_140c92fa0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_3(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140c92fa0

// @f4 0x140c93200
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:606
namespace f4m_140c93210 {
struct ScatterTableEntry140c93210
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c93210* next;
};

struct ScatterTable140c93210
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c93210* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140c93210(ScatterTable140c93210* table, ScatterTableEntry140c93210* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c93210* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c93210* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140c93210* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c93210

// @f4 0x140c932d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:606
namespace f4m_140c932e0 {
struct ScatterTableEntry140c932e0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c932e0* next;
};

struct ScatterTable140c932e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c932e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c932e0(ScatterTable140c932e0* table, ScatterTableEntry140c932e0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c932e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c932e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c932e0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c932e0

// @f4 0x140c933a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTab   bstscattertable.h:606
namespace f4m_140c933b0 {
struct ScatterTableEntry140c933b0
{
    uint32_t key;
    ScatterTableEntry140c933b0* next;
};

struct ScatterTable140c933b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c933b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c933b0(ScatterTable140c933b0* table, ScatterTableEntry140c933b0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c933b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c933b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c933b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c933b0

// @f4 0x140c93640
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:606
namespace f4m_140c93650 {
struct ScatterTableEntry140c93650
{
    uint32_t key;
    ScatterTableEntry140c93650* next;
};

struct ScatterTable140c93650
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c93650* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c93650(ScatterTable140c93650* table, ScatterTableEntry140c93650* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c93650* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c93650* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c93650* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c93650

// @f4 0x140c93a50
// Find<BSTEventSink<MenuModeCounterChangedEvent> *,ArrayEqualFunctor<BSTEventSink<MenuModeCounterChangedEvent> *,BSTEventSink<MenuModeCounterChangedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MenuModeC   bstarrayalg.h:197
namespace f4m_140c93a60 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c93a60

// @f4 0x140c93aa0
// Find<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<MenuModeCounterChangedEvent> *>   bstarrayalg.h:220
namespace f4m_140c93ab0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_3(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c93ab0

// @f4 0x140c93af0
// Find<BGSMusicType *,ArrayEqualFunctor<BGSMusicType *,BGSMusicType *>,BSTSmallArrayHeapAllocator<16>,BGSMusicType *>   bstarrayalg.h:197
namespace f4m_140c93b00 {
uint32_t Find_4(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140c93b00

// @f4 0x140c94690
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:342
namespace f4m_140c946a0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140c946a0

// @f4 0x140c94700
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:342
namespace f4m_140c94710 {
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

    bool BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_140c94710

// @f4 0x140c94920
// IsInArray<BSTEventSink<MenuModeCounterChangedEvent> *,ArrayEqualFunctor<BSTEventSink<MenuModeCounterChangedEvent> *,BSTEventSink<MenuModeCounterChangedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Menu   bstarrayalg.h:305
namespace f4m_140c94930 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MenuModeCounterChangedEvent>*, BSTEventSink<MenuModeCounterChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkMenuModeCounterChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkMenuModeCounterChangedEvent* a, const BSTEventSinkMenuModeCounterChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMenuModeCounterChangedEventPtrArray& array, BSTEventSinkMenuModeCounterChangedEvent*& key, BSTEventSinkMenuModeCounterChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMenuModeCounterChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c94930

// @f4 0x140c94980
// IsInArray<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<MenuModeCounterChangedEvent> *>   bstarrayalg.h:310
namespace f4m_140c94990 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMenuModeCounterChangedEventPtrArray& array, BSTEventSinkMenuModeCounterChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMenuModeCounterChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c94990

// @f4 0x140c949e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:962
namespace f4m_140c949f0 {
struct FUN_140c949f0_Entry {
    uint64_t key;
    uint64_t value;
    FUN_140c949f0_Entry* next;
};

struct FUN_140c949f0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeCount;
    uint8_t pad[0x10];
    FUN_140c949f0_Entry* entries;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Runs the callback on every used entry, empties the table and optionally releases its storage.
void BSTScatterTableBase_KillTable(FUN_140c949f0_Table* table, void (*callback)(FUN_140c949f0_Entry*, uint64_t*), bool release)
{
    FUN_140c949f0_Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->capacity;
        if (remaining) {
            do {
                --remaining;
                if (entry->next) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining);
        }
        if (release) {
            FUN_140c949f0_Entry* storage = table->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, storage, 0);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->count = table->capacity;
    table->freeCount = table->capacity;
}
}   // namespace f4m_140c949f0

// @f4 0x140c94aa0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:962
namespace f4m_140c94ab0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_2(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c94ab0

// @f4 0x140c94c20
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:962
namespace f4m_140c94c30 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_4(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_140c94c30

// @f4 0x140c94cc0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:962
namespace f4m_140c94cd0 {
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

void BSTScatterTableBase_KillTable_5(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140c94cd0

// @f4 0x140c94fb0
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:962
namespace f4m_140c94fc0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_8(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c94fc0

// @f4 0x140c95290
// BGSLoadGameBuffer::LoadFormID<BGSSoundCategorySnapshot const >   bgsloadgamebuffer.h:123
namespace f4m_140c952a0 {
// src: RTTI
class BGSSoundCategorySnapshot : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSSoundCategorySnapshot; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, BGSSoundCategorySnapshot** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSSoundCategorySnapshot*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140c952a0

// @f4 0x140c952f0
// BGSLoadGameBuffer::LoadFormID<BGSMusicType>   bgsloadgamebuffer.h:123
namespace f4m_140c95300 {
// src: RTTI
class BGSMusicType : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSMusicType; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_3(Reader* reader, BGSMusicType** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSMusicType*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140c95300

// @f4 0x140c95410
// RemoveFirstEqual<BGSMusicType *,ArrayEqualFunctor<BGSMusicType *,BGSMusicType *>,BSTSmallArrayHeapAllocator<16>,BGSMusicType *>   bstarrayalg.h:409
namespace f4m_140c95420 {
void EraseOrderedInlineRangeOfItemSize8(uint8_t* arr, uint32_t idx, uint32_t count);

struct InlineArr_140c95420 {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint64_t* ptr;
        uint64_t inlineBuf[2];
    };
    uint32_t size;
};

bool target_140c95420(InlineArr_140c95420* self, const uint64_t& val) {
    int32_t found = -1;
    for (uint32_t i = 0; i < self->size && found == -1; ++i) {
        uint64_t* p = (self->flags & 0x80000000u) ? self->inlineBuf : self->ptr;
        if (p[i] == val) {
            found = (int32_t)i;
        }
    }
    if (found != -1) {
        EraseOrderedInlineRangeOfItemSize8((uint8_t*)self, (uint32_t)found, 1);
    }
    return found != -1;
}
}   // namespace f4m_140c95420

// @f4 0x140c95480
// RemoveFirstEqual<BGSMusicType *,BSTSmallArrayHeapAllocator<16>,BGSMusicType *>   bstarrayalg.h:417
namespace f4m_140c95490 {
void EraseOrderedInlineRangeOfItemSize8(uint8_t* arr, uint32_t idx, uint32_t count);

struct InlineArr_140c95420 {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint64_t* ptr;
        uint64_t inlineBuf[2];
    };
    uint32_t size;
};

bool RemoveFirstEqual_f(InlineArr_140c95420* self, const uint64_t& val) {
    int32_t found = -1;
    for (uint32_t i = 0; i < self->size && found == -1; ++i) {
        uint64_t* p = (self->flags & 0x80000000u) ? self->inlineBuf : self->ptr;
        if (p[i] == val) {
            found = (int32_t)i;
        }
    }
    if (found != -1) {
        EraseOrderedInlineRangeOfItemSize8((uint8_t*)self, (uint32_t)found, 1);
    }
    return found != -1;
}
}   // namespace f4m_140c95490

// @f4 0x140c954f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:438
namespace f4m_140c95500 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c95500

// @f4 0x140c95660
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:438
namespace f4m_140c95670 {
struct ScatterEntry_140c95670 {
    uint64_t key;
    ScatterEntry_140c95670* next;

    ScatterEntry_140c95670(const uint64_t& newKey, ScatterEntry_140c95670* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c95670;
extern ScatterEntry_140c95670* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140c95670* table, ScatterEntry_140c95670* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140c95670 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c95670* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140c95670* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140c95670::InsertEntry(ScatterEntry_140c95670* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c95670* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c95670(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c95670* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140c95670* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140c95670* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c95670(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c95670), entry, sizeof(ScatterEntry_140c95670));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c95670(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95670

// @f4 0x140c95900
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_140c95910 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c95910

// @f4 0x140c95a70
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:438
namespace f4m_140c95a80 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_5(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_5(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_5(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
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
}   // namespace f4m_140c95a80

// @f4 0x140c95f50
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:438
namespace f4m_140c95f60 {
struct ScatterEntry_140c95f60 {
    uint32_t key;
    ScatterEntry_140c95f60* next;
    ScatterEntry_140c95f60(const uint32_t& newKey, ScatterEntry_140c95f60* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c95f60;
extern ScatterEntry_140c95f60* BSTScatterTableKernel_GetNewEntry_7(ScatterTable_140c95f60* table, ScatterEntry_140c95f60* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c95f60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c95f60* sentinel;
    bool SetAt(ScatterEntry_140c95f60* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140c95f60
bool ScatterTable_140c95f60::SetAt(ScatterEntry_140c95f60* entries, uint32_t hash, const uint32_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c95f60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c95f60(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c95f60* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140c95f60* freeEntry = BSTScatterTableKernel_GetNewEntry_7(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140c95f60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c95f60(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c95f60), entry, sizeof(ScatterEntry_140c95f60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c95f60(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95f60

// @f4 0x140c96080
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1058
namespace f4m_140c96090 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_140c96090

// @f4 0x140c96110
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1058
namespace f4m_140c96120 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140c96120

// @f4 0x140c96230
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1058
namespace f4m_140c96240 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_5(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_5(table);
    }
}
}   // namespace f4m_140c96240

// @f4 0x140c962c0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:1058
namespace f4m_140c962d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_6(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_140c962d0

// @f4 0x140c96470
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1058
namespace f4m_140c96480 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_8(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_140c96480

// @f4 0x140c96710
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:43
namespace f4m_140c96720 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140c96720

// @f4 0x140c96740
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140c96750 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140c96750

// @f4 0x140c967c0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPo   bstarray.inl:56
namespace f4m_140c967d0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_3(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140c967d0

// @f4 0x140c96a10
// BSTDefaultScrapScatterTable<BGSScene const *,float>::BSTDefaultScrapScatterTable<BGSScene const *,float>   bstscraphashmap.h:63
namespace f4m_140c96a20 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140c96a20

// @f4 0x140c96b60
// BSTHashMapBase<BSTHashMapTraits<BGSScene const *,float,BSTDefaultScrapScatterTable<BGSScene const *,float> > >::BSTHashMapBase<BSTHashMapTraits<BGSScene const *,float,BSTDefaultScrapScatterTable<BGSSc   bsthashmap.h:153
namespace f4m_140c96b70 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140c96b70

// @f4 0x140c96d80
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1012
namespace f4m_140c96d90 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1437881fc;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_140c96d90 {
    uint64_t payload[2];
    ScrapEntry_140c96d90* next;
};

struct ScrapStorage_140c96d90 {
    ScrapHeap* heap;
    ScrapEntry_140c96d90* entries;

    ScrapStorage_140c96d90() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_140c96d90 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_140c96d90 storage;

    void ClearEntries() {
        ScrapEntry_140c96d90* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_140c96d90(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_140c96d90(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_140c96d90::ScrapTable_140c96d90(uint32_t initialSize)
    : capacity(CalcPow2Cap_140c96d90(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1437881fc),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_140c96d90*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_140c96d90), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_140c96d90

// @f4 0x140c97230
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSScene const *,float,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSScene const *,float,BSTScatterTableD   bstscraphashmap.h:32
namespace f4m_140c97240 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140c97240

// @f4 0x140c97270
// BSTScrapHashMap<BGSScene const *,float>::BSTScrapHashMap<BGSScene const *,float>   bstscraphashmap.h:83
namespace f4m_140c97280 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140c97280

// @f4 0x140c973b0
// BSTSmallArray<BGSMusicType *,2>::BSTSmallArray<BGSMusicType *,2>   bstsmallarray.inl:129
namespace f4m_140c973c0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140c973c0

// @f4 0x140c97d10
// BSStringT<char,128,FixedLengthMemoryManagementPol>::~BSStringT<char,128,FixedLengthMemoryManagementPol>   bsstring.h:670
namespace f4m_140c97d20 {
struct FUN_140c97d00_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk80;
};

extern "C" void BSStringT_dtor(FUN_140c97d00_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace f4m_140c97d20

// @f4 0x140c97d30
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::~BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:155
namespace f4m_140c97d40 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c97d40 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140c97d40 {
    void BSTArray_dtor();

    SmallArrayAllocator_140c97d40 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140c97d40::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140c97d40

// @f4 0x140c97d70
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::~BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c97d80 {
struct BSISoundOutputModel;  // BSISoundOutputModel
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSISoundOutputModelPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140c97d80

// @f4 0x140c97df0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartP   bstarray.inl:155
namespace f4m_140c97e00 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_4(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140c97e00

// @f4 0x140c98160
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1024
namespace f4m_140c98170 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c98170

// @f4 0x140c98220
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1024
namespace f4m_140c98230 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_3(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c98230

// @f4 0x140c983a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1024
namespace f4m_140c983b0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_5(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_140c983b0

// @f4 0x140c98440
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:1024
namespace f4m_140c98450 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_5(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_6(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c98450

// @f4 0x140c98520
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1024
namespace f4m_140c98530 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_6(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_7(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_6(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c98530

// @f4 0x140c988e0
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:753
namespace f4m_140c988f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_3()
{
}
}   // namespace f4m_140c988f0

// @f4 0x140c988f0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSScene const *,float,BSTScatterTableDefaultKVStorage> >::~BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSScene const *,float,BSTScatterTable   bstscraphashmap.h:33
namespace f4m_140c98900 {
// Does nothing (an empty override or callback).
void BSTScatterTableScrapAllocator_dtor()
{
}
}   // namespace f4m_140c98900

// @f4 0x140c98900
// BSTScrapHashMap<BGSScene const *,float>::~BSTScrapHashMap<BGSScene const *,float>   bstscraphashmap.h:88
namespace f4m_140c98910 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_5(void*);

void BSTScrapHashMap_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_5(&apArg1->m8);
}
}   // namespace f4m_140c98910

// @f4 0x140c98930
// BSTSetBase<BSTSetTraits<BGSSoundCategory *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::~BSTSetBase<BSTSetTraits<BGSSoundCategory *,BSTScatterTableDefaultHashPolicy,BSTScatterTabl   bstset.h:62
namespace f4m_140c98940 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_3(void*);

void BSTSetBase_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_3(&apArg1->m8);
}
}   // namespace f4m_140c98940

// @f4 0x140c98940
// BSTSetBase<BSTSetTraits<enum TESAudio::CategoryDuckingType,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::~BSTSetBase<BSTSetTraits<enum TESAudio::CategoryDuckingType,BSTScatterTable   bstset.h:62
namespace f4m_140c98950 {
// src: PC_PDB_2019 0x140c98950
namespace TESAudio
{
    enum CategoryDuckingType : int;
}

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Policy> struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    // src: reasoned from heap-backed entry storage
    size_t allocationSize;
    Entry* entries;
};

template <class Key, class Value, class Policy, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits
{
    typedef Hash HashPolicy;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;
};

template <class Traits>
class BSTScatterTableBase : public Traits
{
protected:
    ~BSTScatterTableBase();

    // src: reasoned from scatter table storage and free slot tracking
    typename Traits::HashPolicy hash;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    typename Traits::Entry* sentinel;
    typename Traits::AllocatorType allocator;
};

template <class Key, class Value, class Policy, template <class> class Hash,
          template <class> class Allocator, unsigned Alignment>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Policy, Hash<Key>,
          Allocator<BSTScatterTableEntry<Key, Value, Policy> >, Alignment> >
{};

template <class Key, template <class> class Hash, template <class> class Allocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<Key, Key, BSTSetKeyValuePolicy, Hash, Allocator, 8> Table;
};

template <class Traits>
class BSTSetBase : public Traits, public Traits::Table
{
public:
    ~BSTSetBase();
};

typedef BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
                     BSTScatterTableHeapAllocator> DuckingTraits;

static_assert(sizeof(BSTSetBase<DuckingTraits>) == 48, "Unexpected ducking set size");

// src: PC_PDB_2019 0x140c98950
template <>
BSTSetBase<DuckingTraits>::~BSTSetBase()
{
}
}   // namespace f4m_140c98950

// @f4 0x140c98950
// BSTSetKeyValuePolicy<BGSSoundCategory *,BGSSoundCategory *>::~BSTSetKeyValuePolicy<BGSSoundCategory *,BGSSoundCategory *>   bstset.h:31
namespace f4m_140c98960 {
// Does nothing (an empty override or callback).
void BSTSetKeyValuePolicy_dtor()
{
}
}   // namespace f4m_140c98960

// @f4 0x140c98960
// BSTSetKeyValuePolicy<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType>::~BSTSetKeyValuePolicy<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType>   bstset.h:31
namespace f4m_140c98970 {
// Does nothing (an empty override or callback).
void BSTSetKeyValuePolicy_dtor_2()
{
}
}   // namespace f4m_140c98970

// @f4 0x140c98970
// BSTSingletonImplicit<BGSPlayerMusicChanger>::~BSTSingletonImplicit<BGSPlayerMusicChanger>   bstsingleton.h:406
namespace f4m_140c98980 {
// Does nothing (an empty override or callback).
void BSTSingletonImplicit_dtor()
{
}
}   // namespace f4m_140c98980

// @f4 0x140c98980
// BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>   bstsingleton.h:179
namespace f4m_140c98990 {
extern void* DAT_1459da110;

void BSTSingletonSDM_dtor()
{
    DAT_1459da110 = 0;
}
}   // namespace f4m_140c98990

// @f4 0x140c98990
// BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState> > >::~BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSinglet   bstsingleton.h:92
namespace f4m_140c989a0 {
extern void* DAT_1459da110;

void BSTSingletonSDMBase_dtor()
{
    DAT_1459da110 = 0;
}
}   // namespace f4m_140c989a0

// @f4 0x140c989a0
// BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>::~BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>   bstsingleton.h:210
namespace f4m_140c989b0 {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_dtor()
{
}
}   // namespace f4m_140c989b0

// @f4 0x140c98ab0
// BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_140c98ac0 {
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTSmartPointer_dtor_3(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        }
    }
}
}   // namespace f4m_140c98ac0

// @f4 0x140c98e40
// BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount> >::operator=   bstarray.inl:1690
namespace f4m_140c98e50 {
struct Object_140c98e50
{
    Object_140c98e50& BSTArrayIterator_op_assign(const Object_140c98e50& other);

    void* value; // 0x00
};

// Assignment.
Object_140c98e50& Object_140c98e50::BSTArrayIterator_op_assign(const Object_140c98e50& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140c98e50

// @f4 0x140c9a050
// BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c9a060 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c9a060

// @f4 0x140c9a0b0
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::Add   bstarray.inl:584
namespace f4m_140c9a0c0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<16> SmallPointerStorage_140c9a0c0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140c9a0c0> SmallPointerAllocator_140c9a0c0;

// An array of up to 2 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140c9a0c0 : public SmallPointerStorage_140c9a0c0
{
public:
    BSTArrayBase base;  // 0x18
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(SmallPointerArray_140c9a0c0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140c9a0c0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140c9a0c0

// @f4 0x140c9a1a0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c9a1b0 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace TESAudio {
namespace VoiceCategoryMgmt {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class SpeechEntry : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> TESAudio_VoiceCategoryMgmt_SpeechEntryPtr;

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct TESAudio_VoiceCategoryMgmt_SpeechEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const TESAudio_VoiceCategoryMgmt_SpeechEntryPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESAudio_VoiceCategoryMgmt_SpeechEntryPtrArray::Add(const TESAudio_VoiceCategoryMgmt_SpeechEntryPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESAudio_VoiceCategoryMgmt_SpeechEntryPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESAudio_VoiceCategoryMgmt_SpeechEntryPtr*>(data)[index]) TESAudio_VoiceCategoryMgmt_SpeechEntryPtr(item);
    }
    return index;
}
}   // namespace f4m_140c9a1b0

// @f4 0x140c9a230
// BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c9a240 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuModeCounterChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuModeCounterChangedEvent*));
}
}   // namespace f4m_140c9a240

// @f4 0x140c9a270
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::AddUninitialized   bstarray.inl:731
namespace f4m_140c9a280 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140c9a280

// @f4 0x140c9a2b0
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c9a2c0 {
struct BSISoundOutputModel;  // BSISoundOutputModel

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSISoundOutputModelPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSISoundOutputModel*));
}
}   // namespace f4m_140c9a2c0

// @f4 0x140c9a330
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c9a340 {
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c9a340

// @f4 0x140c9a370
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c9a380 {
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
}   // namespace f4m_140c9a380

// @f4 0x140c9a3c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140c9a3d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a3d0

// @f4 0x140c9a460
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c9a470 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a470

// @f4 0x140c9a550
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140c9a560 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_7(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a560

// @f4 0x140c9a8e0
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::Clear   bstarray.inl:1188
namespace f4m_140c9a8f0 {
// BSTArray_Clear_2: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c9a8f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray_140c9a8f0 {
    void BSTArray_Clear_2(bool a_freeMemory);

    SmallArrayAllocator_140c9a8f0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140c9a8f0::BSTArray_Clear_2(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140c9a8f0

// @f4 0x140c9a920
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c9a930 {
struct BSISoundOutputModel;  // BSISoundOutputModel

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSISoundOutputModelPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c9a930

// @f4 0x140c9a980
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c9a990 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear(Object* apArg1, unsigned char apArg2)
{
    Object2* value8 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value7 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value6;
            do
            {
                value6 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
                    }
                    value6 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace f4m_140c9a990

// @f4 0x140c9acb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c9acc0 {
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
}   // namespace f4m_140c9acc0

// @f4 0x140c9acf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c9ad00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ad00

// @f4 0x140c9ad70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c9ad80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ad80

// @f4 0x140c9ae30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c9ae40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ae40

// @f4 0x140c9af40
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140c9af50 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140c9af50

// @f4 0x140c9af60
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140c9af70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

namespace TESAudio { namespace VoiceCategoryMgmt {
class SpeechEntry {
public:
    long refCount;
    static void operator delete(void* storage) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
    }
};
}}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> SpeechPtr;

template<>
// src: PC_PDB_2019 0x140c9af70
void BSTArray<SpeechPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    SpeechPtr* next = static_cast<SpeechPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~SpeechPtr();
}
}   // namespace f4m_140c9af70

// @f4 0x140c9b160
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:301
namespace f4m_140c9b170 {
// One entry of the hash map: key, value, chain link.
struct Entry140c9b170 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140c9b170* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140c9b170 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140c9b170* sentinel;   // 10 (end of chain)

    Entry140c9b170* BSTScatterTableKernel_GetAt_5(Entry140c9b170* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140c9b170* ScatterTable140c9b170::BSTScatterTableKernel_GetAt_5(Entry140c9b170* entries, uint32_t hash, const uint32_t& key)
{
    Entry140c9b170* result = NULL;
    if (entries != NULL)
    {
        Entry140c9b170* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140c9b170

// @f4 0x140c9b210
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:301
namespace f4m_140c9b220 {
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

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140c9b220

// @f4 0x140c9b270
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:301
namespace f4m_140c9b280 {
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

    TableEntry* BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140c9b280

// @f4 0x140c9b3e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1133
namespace f4m_140c9b3f0 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140c9b3f0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140c9b3f0* next;
};

struct HashMap_140c9b3f0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140c9b3f0* sentinel;
    uint64_t unk18;
    HashMapEntry_140c9b3f0* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_140c9b3f0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140c9b3f0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140c9b3f0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140c9b3f0

// @f4 0x140c9b470
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1133
namespace f4m_140c9b480 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _140c9b480_Entry {
    uint64_t val;
    _140c9b480_Entry* next;
};

struct _140c9b480_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _140c9b480_Entry* sentinel;
    uint64_t f18;
    _140c9b480_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_140c9b480(const uint64_t* key, uint64_t* out);
};

bool _140c9b480_Table::Find_140c9b480(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC_2(&h, *key, 0);
    _140c9b480_Entry* found = 0;
    if (entries) {
        _140c9b480_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_140c9b480

// @f4 0x140c9b500
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1133
namespace f4m_140c9b510 {
struct BGSScene;

struct SceneScatterEntry {
    const BGSScene* key;
    float value;
    SceneScatterEntry* next;
};

struct SceneScatterTable {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    SceneScatterEntry* sentinel;
    uint8_t pad18[0x8];
    SceneScatterEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(unsigned int* hash, uint64_t key, unsigned int seed);

struct SceneScatterTableBase {
    bool GetAtImpl(BGSScene const* const& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x140c9b510
bool SceneScatterTableBase::GetAtImpl(BGSScene const* const& aKey, float& aValue) const
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, (uint64_t)aKey, 0);
    SceneScatterEntry* result = 0;
    SceneScatterEntry* entries = ((const SceneScatterTable*)this)->entries;
    if (entries) {
        SceneScatterEntry* entry = &entries[hash & (((const SceneScatterTable*)this)->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ((const SceneScatterTable*)this)->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_140c9b510

// @f4 0x140c9b5a0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:1133
namespace f4m_140c9b5b0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c9b5b0
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c9b5b0* next;
};

struct HashMap_140c9b5b0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c9b5b0* sentinel;
    uint64_t unk18;
    HashEntry_140c9b5b0* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_140c9b5b0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_140c9b5b0* found = nullptr;
    if (map->entries) {
        HashEntry_140c9b5b0* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_140c9b5b0

// @f4 0x140c9b780
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1133
namespace f4m_140c9b790 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_5(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace f4m_140c9b790

// @f4 0x140c9b980
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140c9b990 {
int64_t BSTArray_GetIndex(const uint64_t *const *left,
                      const uint64_t *const *right) {
  return *right - *left;
}
}   // namespace f4m_140c9b990

// @f4 0x140c9b990
// BSTSetBase<BSTSetTraits<BGSSoundCategory *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_140c9b9a0 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c9b9a0 { uint64_t key; ScatterEntry_140c9b9a0* next; };

struct ScatterTable_140c9b9a0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c9b9a0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c9b9a0* entries;

    __forceinline ScatterEntry_140c9b9a0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry_140c9b9a0* result = 0;
        if (entries) {
            ScatterEntry_140c9b9a0* e = &entries[hash & (capacity - 1)];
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

struct Owner_140c9b9a0 {
    uint8_t pad0[0x8];
    ScatterTable_140c9b9a0 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_140c9b9a0(Owner_140c9b9a0* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_140c9b9a0

// @f4 0x140c9ba20
// BSTSetBase<BSTSetTraits<enum TESAudio::CategoryDuckingType,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_140c9ba30 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140c9ba30 { uint32_t key; Entry_140c9ba30* next; };

struct Table_140c9ba30 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140c9ba30* sentinel;
    uint8_t pad18[0x8];
    Entry_140c9ba30* entries;

    __forceinline Entry_140c9ba30* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140c9ba30* result = 0;
        if (entries) {
            Entry_140c9ba30* e = &entries[hash & (capacity - 1)];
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

struct Owner_140c9ba30 {
    uint8_t pad0[0x8];
    Table_140c9ba30 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_140c9ba30(Owner_140c9ba30* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_140c9ba30

// @f4 0x140c9bae0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:236
namespace f4m_140c9baf0 {
// BSTScatterTableEntry<uint, BSSoundHandle*>: one slot of the hash table.
struct UintBSSoundHandleEntry {
    uint32_t key;
    void* value;
    UintBSSoundHandleEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSoundHandle*: the counts of a hash table.
struct UintBSSoundHandleEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSoundHandleEntry* GetNewEntry(UintBSSoundHandleEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSoundHandleEntry* UintBSSoundHandleEntryKernel::GetNewEntry(UintBSSoundHandleEntry* entries)
{
    UintBSSoundHandleEntry* entry = nullptr;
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
}   // namespace f4m_140c9baf0

// @f4 0x140c9bb40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:236
namespace f4m_140c9bb50 {
struct HashEntry_140c9bb50
{
    uint64_t value;     // 00
    HashEntry_140c9bb50* next;    // 08
};

struct HashTable_140c9bb50
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c9bb50* BSTScatterTableKernel_GetNewEntry_2(HashTable_140c9bb50* table, HashEntry_140c9bb50* entries)
{
    HashEntry_140c9bb50* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c9bb50* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c9bb50

// @f4 0x140c9bbf0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_140c9bc00 {
// BSTScatterTableEntry<BGSScene*, float>: one slot of the hash table.
struct BGSSceneFloatEntry {
    void* key;
    float value;
    BGSSceneFloatEntry* next;
};

// BSTScatterTableKernel for keys BGSScene* and values float: the counts of a hash table.
struct BGSSceneFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSSceneFloatEntry* GetNewEntry(BGSSceneFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSSceneFloatEntry* BGSSceneFloatEntryKernel::GetNewEntry(BGSSceneFloatEntry* entries)
{
    BGSSceneFloatEntry* entry = nullptr;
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
}   // namespace f4m_140c9bc00

// @f4 0x140c9bc50
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:236
namespace f4m_140c9bc60 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_5(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_140c9bc60

// @f4 0x140c9bd70
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:236
namespace f4m_140c9bd80 {
struct HashEntry_140c9bd80
{
    uint64_t value;     // 00
    HashEntry_140c9bd80* next;    // 08
};

struct HashTable_140c9bd80
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c9bd80* BSTScatterTableKernel_GetNewEntry_7(HashTable_140c9bd80* table, HashEntry_140c9bd80* entries)
{
    HashEntry_140c9bd80* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c9bd80* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c9bd80

// @f4 0x140c9bdc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:171
namespace f4m_140c9bdd0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140c9bdd0

// @f4 0x140c9bde0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:171
namespace f4m_140c9bdf0 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c9bdf0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c9bdf0(const Entry_140c9bdf0* a_it, const Entry_140c9bdf0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c9bdf0* BSTScatterTableKernel_GetOccupied_2(Entry_140c9bdf0* a_begin, Entry_140c9bdf0* a_end)
{
    while (IsEmpty_140c9bdf0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c9bdf0

// @f4 0x140c9be20
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTab   bstscattertable.h:171
namespace f4m_140c9be30 {
// BSTScatterTableKernel_GetOccupied_4: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c9be30 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c9be30(const Entry_140c9be30* a_it, const Entry_140c9be30* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c9be30* BSTScatterTableKernel_GetOccupied_4(Entry_140c9be30* a_begin, Entry_140c9be30* a_end)
{
    while (IsEmpty_140c9be30(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c9be30

// @f4 0x140c9be60
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:171
namespace f4m_140c9be70 {
// BSTScatterTableKernel_GetOccupied_6: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c9be70 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c9be70(const Entry_140c9be70* a_it, const Entry_140c9be70* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c9be70* BSTScatterTableKernel_GetOccupied_6(Entry_140c9be70* a_begin, Entry_140c9be70* a_end)
{
    while (IsEmpty_140c9be70(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c9be70

// @f4 0x140c9be80
// BGSAcousticSpace::GetRegion   bgsacousticspace.h:38
namespace f4m_140c9be90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void* BGSAcousticSpace_GetRegion(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_140c9be90

// @f4 0x140c9be90
// BGSAcousticSpace::GetReverbType   bgsacousticspace.h:35
namespace f4m_140c9bea0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* BGSAcousticSpace_GetReverbType(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_140c9bea0

// @f4 0x140c9bfa0
// BSTScatterTableDefaultHashPolicy<Setting const *>::Hash   bstscattertable.h:1634
namespace f4m_140c9bfb0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140c9bfb0

// @f4 0x140c9bfc0
// BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType>::Hash   bstscattertable.h:1634
namespace f4m_140c9bfd0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash_2(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140c9bfd0

// @f4 0x140c9c3e0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140c9c3f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_140c9c3f0

// @f4 0x140c9c5d0
// BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140c9c5e0 {
// TESAudio::ScriptedMusicState: the singleton object (destroyed through its virtual destructor).
class TESAudio_ScriptedMusicState {
public:
    virtual ~TESAudio_ScriptedMusicState();
};

extern TESAudio_ScriptedMusicState* g_1459da110;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>
struct TESAudio_ScriptedMusicStateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void TESAudio_ScriptedMusicStateSDM::KillSDM()
{
    if (g_1459da110) {
        g_1459da110->~TESAudio_ScriptedMusicState();
        g_1459da110 = nullptr;
    }
}
}   // namespace f4m_140c9c5e0

// @f4 0x140c9c600
// BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState> > >::KillSDM   bstsingleton.h:128
namespace f4m_140c9c610 {
// TESAudio::ScriptedMusicState: the singleton object (destroyed through its virtual destructor).
class TESAudio_ScriptedMusicState {
public:
    virtual ~TESAudio_ScriptedMusicState();
};

extern TESAudio_ScriptedMusicState* g_1459da110;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>>>
struct TESAudio_ScriptedMusicStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void TESAudio_ScriptedMusicStateSDMBase::KillSDM()
{
    if (g_1459da110) {
        g_1459da110->~TESAudio_ScriptedMusicState();
        g_1459da110 = nullptr;
    }
}
}   // namespace f4m_140c9c610

// @f4 0x140c9c780
// BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c9c790 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuModeCounterChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMenuModeCounterChangedEvent*));
}
}   // namespace f4m_140c9c790

// @f4 0x140c9c7b0
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::MoveItems   bstarray.inl:1478
namespace f4m_140c9c7c0 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_140c9c7c0

// @f4 0x140c9c7f0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c9c800 {
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c9c800

// @f4 0x140c9c8f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:148
namespace f4m_140c9c900 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140c9c900

// @f4 0x140c9c900
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:148
namespace f4m_140c9c910 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140c9c910

// @f4 0x140c9c920
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_140c9c930 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_140c9c930

// @f4 0x140c9c930
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:148
namespace f4m_140c9c940 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_140c9c940

// @f4 0x140c9c960
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:148
namespace f4m_140c9c970 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_140c9c970

// @f4 0x140c9d480
// BSTEventSource<BGSHotloadCompletedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c9d490 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140c9d490

// @f4 0x140c9d630
// BSTEventSource<MenuModeCounterChangedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c9d640 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140c9d640

// @f4 0x140c9d7e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:916
namespace f4m_140c9d7f0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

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

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_9(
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

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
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
                BSTScatterTableKernel_SetAt_9(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c9d7f0

// @f4 0x140c9db10
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:916
namespace f4m_140c9db20 {
// Element of the hashed array (0x18 bytes).
struct Node140c9db20 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140c9db20 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140c9db20* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_5();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_2(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_12(Cls140c9db20*, Node140c9db20*, int, Node140c9db20*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls140c9db20::BSTScatterTableBase_Rehash_5()
{
    uint32_t count = f04;
    Node140c9db20* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140c9db20* data = (Node140c9db20*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node140c9db20), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140c9db20* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140c9db20* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_2(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_12(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_140c9db20

// @f4 0x140c9dbe0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:916
namespace f4m_140c9dbf0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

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
extern "C" void BSTScatterTableKernel_SetAt_13(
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
    void BSTScatterTableBase_Rehash_6();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_6() {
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
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_13(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c9dbf0

// @f4 0x140c9e0d0
// BSTSmartPointerIntrusiveRefCount<TESAudio::VoiceCategoryMgmt::SpeechEntry>::Release   bstsmartpointer.h:428
namespace f4m_140c9e0e0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14042ddc0 {
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release_3(RefCounted_14042ddc0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
}
}   // namespace f4m_140c9e0e0

// @f4 0x140c9e130
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::Remove   bstarray.inl:1040
namespace f4m_140c9e140 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}
}   // namespace f4m_140c9e140

// @f4 0x140c9e280
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSSoundHandle *,BSTDefaultScatterTable<unsigned int,BSSoundHandle *> > >::Remove   bsthashmap.h:238
namespace f4m_140c9e290 {
struct UnkMap_140c9e290
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e290
{
    uint64_t unk00;
    UnkMap_140c9e290 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_140c9e290* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_140c9e290* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e290* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e290

// @f4 0x140c9e370
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:691
namespace f4m_140c9e380 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e380

// @f4 0x140c9e390
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTab   bstscattertable.h:691
namespace f4m_140c9e3a0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_4(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e3a0

// @f4 0x140c9e3f0
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:691
namespace f4m_140c9e400 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_5(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_5(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_5(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e400

// @f4 0x140c9e480
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSSoundHandle *,BSTDefaultScatterTable<unsigned int,BSSoundHandle *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140c9e490 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140c9e490
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_6(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140c9e490
{
	void*           vtbl;   // 00
	Table_140c9e490 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140c9e490::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140c9e490* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_6(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c9e490

// @f4 0x140c9e4e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:681
namespace f4m_140c9e4f0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_6(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_6(a, b, c, d, &value);
}
}   // namespace f4m_140c9e4f0

// @f4 0x140c9e510
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1150
namespace f4m_140c9e520 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140c9e520
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_6(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140c9e520::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140c9e520* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_6(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c9e520

// @f4 0x140c9e660
// BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_140c9e670 {
struct UnkMap_140c9e670
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e670
{
    uint64_t unk00;
    UnkMap_140c9e670 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_140c9e670* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement(UnkOwner_140c9e670* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e670* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e670

// @f4 0x140c9e6b0
// BSTSetBase<BSTSetTraits<enum TESAudio::CategoryDuckingType,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_140c9e6c0 {
struct UnkMap_140c9e6c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e6c0
{
    uint64_t unk00;
    UnkMap_140c9e6c0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_5(UnkMap_140c9e6c0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement_2(UnkOwner_140c9e6c0* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e6c0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_5(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e6c0

// @f4 0x140c9e700
// BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c9e710 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140c9e710

// @f4 0x140c9e760
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140c9e770 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_RemoveFast_2(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_3(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_3(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_2(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140c9e770

// @f4 0x140c9e7d0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c9e7e0 {
extern void BSTArray_DestructItems_3(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems_3(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_140c9e7e0

// @f4 0x140c9e850
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1159
namespace f4m_140c9e860 {
struct UnkMap_140c9e860
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_140c9e860* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_140c9e860* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e860

// @f4 0x140c9e8a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:1159
namespace f4m_140c9e8b0 {
struct UnkMap_140c9e8b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_140c9e8b0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_2(UnkMap_140c9e8b0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e8b0

// @f4 0x140c9e990
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1159
namespace f4m_140c9e9a0 {
struct UnkMap_140c9e9a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_5(UnkMap_140c9e9a0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_5(UnkMap_140c9e9a0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_5(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e9a0

// @f4 0x140c9ea20
// BSStringT<char,128,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_140c9ea30 {
// BSStringT_SPrintF: variadic wrapper that forwards its arguments as a va_list.
void BSStringT_VSPrintF(void* target, const char* format, va_list args);

void BSStringT_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_VSPrintF(target, format, args);
}
}   // namespace f4m_140c9ea30

// @f4 0x140c9ea70
// BSStringT<char,128,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_140c9ea80 {
struct _140c9ea80_StaticString {
    char buf[0x80];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_140c9ea80(const char* src, size_t maxLen);
};


bool _140c9ea80_StaticString::Set_140c9ea80(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x80;
        if (maxLen > 0x80) {
            maxLen = 0x80;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_140c9ea80

// @f4 0x140c9ebf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:370
namespace f4m_140c9ec00 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140c9ec00

// @f4 0x140c9ed40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:370
namespace f4m_140c9ed50 {
struct SetEntry
{
    uint64_t key;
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

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_10(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140c9ed50

// @f4 0x140c9f030
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_140c9f040 {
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
    bool BSTScatterTableKernel_SetAt_12(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_4(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_12(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_4(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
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
}   // namespace f4m_140c9f040

// @f4 0x140c9f180
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:370
namespace f4m_140c9f190 {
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
    bool BSTScatterTableKernel_SetAt_13(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_5(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_13(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_5(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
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
}   // namespace f4m_140c9f190

// @f4 0x140c9f570
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:370
namespace f4m_140c9f580 {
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
bool BSTScatterTableKernel_SetAt_16(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_140c9f580

// @f4 0x140c9f700
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1077
namespace f4m_140c9f710 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9f710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140c9f710* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_140c9f710* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_9(HashMap_140c9f710* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_140c9f710

// @f4 0x140c9f790
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1077
namespace f4m_140c9f7a0 {
struct HashMap_140c9f7a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_140c9f7a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140c9f7a0* map);

void BSTScatterTableBase_SetAtImpl_10(HashMap_140c9f7a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140c9f7a0

// @f4 0x140c9f8b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1077
namespace f4m_140c9f8c0 {
struct HashMap_140c9f8c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_140c9f8c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_5(HashMap_140c9f8c0* map);

void BSTScatterTableBase_SetAtImpl_12(HashMap_140c9f8c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_5(map);
}
}   // namespace f4m_140c9f8c0

// @f4 0x140c9f940
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:1077
namespace f4m_140c9f950 {
struct HashMap_140c9f950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_140c9f950* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_6(HashMap_140c9f950* map);

void BSTScatterTableBase_SetAtImpl_13(HashMap_140c9f950* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_6(map);
}
}   // namespace f4m_140c9f950

// @f4 0x140c9faf0
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1077
namespace f4m_140c9fb00 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9fb00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c9fb00* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_140c9fb00* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_16(HashMap_140c9fb00* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_140c9fb00

// @f4 0x140c9fbe0
// BSStringT<char,128,FixedLengthMemoryManagementPol>::SetLength   bsstring.h:597
namespace f4m_140c9fbf0 {
struct Object_141d306b0 {
    char unk00[0x88];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the width, capped at 0xffff. Name unknown.
void BSStringT_SetLength(Object_141d306b0* object, unsigned long long width)
{
    object->width = (unsigned short)(width <= 0xffff ? width : 0xffff);
}
}   // namespace f4m_140c9fbf0

// @f4 0x140c9fc00
// BSStringT<char,128,FixedLengthMemoryManagementPol>::SetMaxLength   bsstring.h:600
namespace f4m_140c9fc10 {
// Reasoned: a 16-bit count at 0x8a, clamped.
struct FUN_140c9fc10_Object
{
    void BSStringT_SetMaxLength(uint64_t count);

    uint8_t  unk00[0x8a];
    uint16_t count; // 0x8a
};

void FUN_140c9fc10_Object::BSStringT_SetMaxLength(uint64_t value)
{
    count = (uint16_t)(value <= 0xFFFF ? value : 0xFFFF);
}
}   // namespace f4m_140c9fc10

// @f4 0x140c9fc20
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::SetSize   bstarray.inl:380
namespace f4m_140c9fc30 {
struct BGSMusicType;  // BGSMusicType

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BGSMusicType*, BSTSmallArrayHeapAllocator<16>>
struct BGSMusicTypePtrArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSMusicTypePtrArraySmall16::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, sizeof(BGSMusicType*));
            } else {
                result = Reallocate(newSize, size, 0, 0, sizeof(BGSMusicType*));
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140c9fc30

// @f4 0x140c9fec0
// BSTEventSource<BGSHotloadCompletedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c9fed0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_4(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c9fed0

// @f4 0x140ca0060
// BSTEventSource<MenuModeCounterChangedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140ca0070 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ca0070

// @f4 0x140ca0480
// BSStringT<char,128,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_140ca0490 {
struct _140ca0490_BSString {
    uint8_t inlineBuf[0x80];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_140ca0490(char* fmt, va_list args);
};

int _140ca0490_BSString::Format_140ca0490(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x80;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_140ca0490
