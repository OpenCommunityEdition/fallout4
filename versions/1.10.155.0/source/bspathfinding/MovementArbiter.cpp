#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14253a2a0
// MovementArbiter::MovementArbiter   movementarbiter.cpp:23
namespace f4m_14253a2b0 {
// The state of no movement.  src: modding community (Buffout 4 PDB)
class NullMovementState {
public:
    // BSTSingletonImplicit<NullMovementState>::QInstance  // src: modding community (Buffout 4 PDB)
    static NullMovementState* BSTSingletonImplicit_QInstance();
};

// A reference count kept in the object.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

// Chooses the movement to use.  src: modding community (Buffout 4 PDB)
class MovementArbiter : public BSIntrusiveRefCounted {
public:
    MovementArbiter();
    virtual ~MovementArbiter();

    NullMovementState* state;  // src: reasoned
};

// Starts in the null movement state.  src: modding community (Buffout 4 PDB)
MovementArbiter::MovementArbiter() : state(NullMovementState::BSTSingletonImplicit_QInstance())
{
}
}   // namespace f4m_14253a2b0

// @f4 0x14253a2e0
// MovementArbiter::~MovementArbiter   movementarbiter.cpp:29
namespace f4m_14253a2f0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143033558[];
}

void MovementArbiter_dtor(void* self)
{
    *(void**)self = DAT_143033558;
}
}   // namespace f4m_14253a2f0

// @f4 0x14253a300
// MovementArbiter::RegisterWithController   movementarbiter.cpp:36
namespace f4m_14253a310 {
class MovementArbiter;

void MovementArbiter_RegisterWithController(MovementArbiter*)
{
}
}   // namespace f4m_14253a310

// @f4 0x14253a310
// MovementArbiter::GetDebugRenderingInterface   movementarbiter.cpp:67
namespace f4m_14253a320 {
class MovementHandlerArbiter;

int MovementArbiter_GetDebugRenderingInterface(const MovementHandlerArbiter*)
{
    return 0;
}
}   // namespace f4m_14253a320

// @f4 0x14253a320
// MovementArbiter::Activate   movementarbiter.cpp:41
namespace f4m_14253a330 {
class MovementPostUpdateArbiter;

void MovementArbiter_Activate(MovementPostUpdateArbiter*)
{
}
}   // namespace f4m_14253a330

// @f4 0x14253a330
// MovementArbiter::Init   movementarbiter.cpp:47
namespace f4m_14253a340 {
class MovementPathManagerArbiter;

void MovementArbiter_Init(MovementPathManagerArbiter*)
{
}
}   // namespace f4m_14253a340

// @f4 0x14253a340
// MovementArbiter::Kill   movementarbiter.cpp:52
namespace f4m_14253a350 {
class MovementHandlerArbiter;

void MovementArbiter_Kill(MovementHandlerArbiter*)
{
}
}   // namespace f4m_14253a350

// @f4 0x14253a350
// MovementArbiter::Deactivate   movementarbiter.cpp:57
namespace f4m_14253a360 {
class MovementHandlerArbiter;

void MovementArbiter_Deactivate(MovementHandlerArbiter*)
{
}
}   // namespace f4m_14253a360

// @f4 0x14253a360
// MovementArbiter::UnregisterWithController   movementarbiter.cpp:62
namespace f4m_14253a370 {
class MovementArbiter;

void MovementArbiter_UnregisterWithController(MovementArbiter*)
{
}
}   // namespace f4m_14253a370

// @f4 0x14253a370
// MovementArbiter::SaveGame   movementarbiter.cpp:74
namespace f4m_14253a380 {
class MovementArbiter;

void MovementArbiter_SaveGame(MovementArbiter*)
{
}
}   // namespace f4m_14253a380

// @f4 0x14253a380
// MovementArbiter::LoadGame   movementarbiter.cpp:81
namespace f4m_14253a390 {
class MovementArbiter;

void MovementArbiter_LoadGame(MovementArbiter*)
{
}
}   // namespace f4m_14253a390

// @f4 0x14253a390
// MovementArbiter::AddAgent   movementarbiter.cpp:89
namespace f4m_14253a3a0 {
class MovementPostUpdateArbiter;

bool MovementArbiter_AddAgent(const MovementPostUpdateArbiter*)
{
    return false;
}
}   // namespace f4m_14253a3a0

// @f4 0x14253a3a0
// MovementArbiter::RemoveAgent   movementarbiter.cpp:98
namespace f4m_14253a3b0 {
class MovementPostUpdateArbiter;

bool MovementArbiter_RemoveAgent(const MovementPostUpdateArbiter*)
{
    return false;
}
}   // namespace f4m_14253a3b0

// @f4 0x14253a3b0
// MovementArbiter::RemoveAllAgents   movementarbiter.cpp:105
namespace f4m_14253a3c0 {
class MovementPostUpdateArbiter;

void MovementArbiter_RemoveAllAgents(MovementPostUpdateArbiter*)
{
}
}   // namespace f4m_14253a3c0

// @f4 0x14253a3c0
// MovementArbiter::RegisterSaveType   movementarbiter.cpp:128
namespace f4m_14253a3d0 {
extern int32_t DAT_146594b54;
extern uint32_t DAT_146594c28;
extern uint8_t DAT_1438a92f0[];
extern char DAT_146594b48[];
extern void* DAT_146594b4c;
extern void* __restrict DAT_146594b58;
extern void* __restrict DAT_146594c20;
void* BSTScatterTableBase_SetAtImpl(void*, void*, void*) throw();
void* atexit_f(void (*)(), void*);
void QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes();

void MovementArbiter_RegisterSaveType(char apArg1, void* apArg2)
{
    if ((DAT_146594c28 & 0x1) == 0)
    {
        DAT_146594b4c = 0;
        DAT_146594b54 = 0;
        DAT_146594c28 = DAT_146594c28 | 1u;
        DAT_146594b58 = DAT_1438a92f0;
        DAT_146594c20 = 0;
        atexit_f(QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes, apArg2);
    }
    BSTScatterTableBase_SetAtImpl(DAT_146594b48, &apArg1, apArg2);
}
}   // namespace f4m_14253a3d0

// @f4 0x14253a430
// MovementArbiter::GetTypeFromSaveType   movementarbiter.cpp:142
namespace f4m_14253a440 {
extern int32_t DAT_146594b54;
extern uint32_t DAT_146594c28;
extern uint8_t DAT_1438a92f0[];
extern char DAT_146594b48[];
extern void* DAT_146594b4c;
extern void* __restrict DAT_146594b58;
extern void* __restrict DAT_146594c20;
void* BSTScatterTableBase_GetAtImpl(void*, void*, void*) throw();
void* atexit_f(void (*)(), void*);
void QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes();

void MovementArbiter_GetTypeFromSaveType(char apArg1, void* apArg2)
{
    if ((DAT_146594c28 & 0x1) == 0)
    {
        DAT_146594b4c = 0;
        DAT_146594b54 = 0;
        DAT_146594c28 = DAT_146594c28 | 1u;
        DAT_146594b58 = DAT_1438a92f0;
        DAT_146594c20 = 0;
        atexit_f(QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes, apArg2);
    }
    BSTScatterTableBase_GetAtImpl(DAT_146594b48, &apArg1, apArg2);
}
}   // namespace f4m_14253a440

// @f4 0x14253a4a0
// `anonymous namespace'::QRegisteredArbiterTypesMap   movementarbiter.cpp:117
namespace f4m_14253a4b0 {
extern uint32_t DAT_146594c28;
extern uint64_t DAT_146594b4c;
extern uint32_t DAT_146594b54;
extern uint64_t DAT_146594c20;
extern void* DAT_146594b58;
extern uint8_t kRegisteredTypes_f;
extern uint8_t DAT_1438a92f0;
extern uint8_t QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes_2;

void atexit_f(void* arg);

void* QRegisteredArbiterTypesMap_f()
{
    if ((DAT_146594c28 & 1) == 0)
    {
        DAT_146594b4c = 0;
        DAT_146594b54 = 0;
        DAT_146594c20 = 0;
        DAT_146594c28 |= 1;
        DAT_146594b58 = &DAT_1438a92f0;
        atexit_f(&QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes_2);
    }
    return &kRegisteredTypes_f;
}
}   // namespace f4m_14253a4b0

// @f4 0x14253a500
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:342
namespace f4m_14253a510 {
struct HashEntry
{
    uint8_t key;
    uint8_t unknown001[7];
    uint8_t unknown008;
    uint8_t unknown009[7];
    HashEntry* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashEntry* endEntry;
};

void BSFixedString_op_assign(void* context, void* value);

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint8_t* key, void* context)
{
    HashEntry* found = NULL;
    if (entries != NULL)
    {
        uint32_t index = (table->capacity - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry != NULL && entry->next != NULL)
        {
            uint8_t wanted = *key;
            HashEntry* current = entry;
            do
            {
                if (current->key == wanted)
                {
                    found = current;
                    break;
                }
                current = current->next;
            } while (current != NULL && current != table->endEntry);
        }
    }

    bool matched = (found != NULL);
    if (matched)
        BSFixedString_op_assign(context, &found->unknown008);
    return matched;
}
}   // namespace f4m_14253a510

// @f4 0x14253a570
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:962
namespace f4m_14253a580 {
extern "C" void BSFixedString_dtor(void* self);

struct Cls_14253a580 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0xc8];
    void* unk_d8;
};

struct Elem_14253a580 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BSTScatterTableBase_KillTable(Cls_14253a580* self, void (*callback)(void*, void*), uint8_t flag)
{
    void* rdi = self->unk_d8;
    if (rdi != nullptr) {
        uint32_t esi = self->unk04;
        if (esi != 0) {
            Elem_14253a580* rbx = reinterpret_cast<Elem_14253a580*>(reinterpret_cast<uint8_t*>(rdi) + 8);
            do {
                --esi;
                if (rbx->unk08 != nullptr) {
                    callback(rdi, rbx);
                    rbx->unk08 = nullptr;
                    BSFixedString_dtor(rbx);
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
                rbx = reinterpret_cast<Elem_14253a580*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (esi != 0);
        }
        if (flag != 0) {
            self->unk04 = 0;
            self->unk_d8 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace f4m_14253a580

// @f4 0x14253a620
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:438
namespace f4m_14253a630 {
struct FixedStr_14253a630 { const void* pData; };
extern "C" {
void BSFixedString_ctor(FixedStr_14253a630* dst, const FixedStr_14253a630* src);
void BSFixedString_op_assign(FixedStr_14253a630* dst, const FixedStr_14253a630* src);
}
struct ScatterEntry_14253a630;
struct ScatterTable_14253a630;

extern "C" {
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14253a630* dst, ScatterEntry_14253a630* next, const uint8_t* key, const FixedStr_14253a630* value);
}
extern ScatterEntry_14253a630* BSTScatterTableKernel_GetNewEntry(ScatterTable_14253a630* table, ScatterEntry_14253a630* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterEntry_14253a630 {
    uint8_t key;
    FixedStr_14253a630 value;
    ScatterEntry_14253a630* next;

    __forceinline ScatterEntry_14253a630(ScatterEntry_14253a630* nextEntry, const uint8_t& newKey, const FixedStr_14253a630& newValue) {
        key = newKey; BSFixedString_ctor(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_14253a630 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14253a630* sentinel;

    bool SetAt(ScatterEntry_14253a630* entries, uint32_t hash, const uint8_t* key, const FixedStr_14253a630* value);
};

// src: PC_PDB_2019 0x14253a630
bool ScatterTable_14253a630::SetAt(ScatterEntry_14253a630* entries, uint32_t hash, const uint8_t* key, const FixedStr_14253a630* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14253a630* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14253a630(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14253a630* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedString_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14253a630* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, &entry->key, 1, 0);
                    ScatterEntry_14253a630* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14253a630), entry, sizeof(ScatterEntry_14253a630));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14253a630

// @f4 0x14253a790
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:1058
namespace f4m_14253a7a0 {
void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t length, uint32_t seed);

__forceinline uint32_t CalcHash(const void* key) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 1, 0);
    return hash;
}

struct NameTable {
    bool BSTScatterTableKernel_SetAt(void* entries, uint32_t hash, const void* key, void* value, void* inserted);
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_SetAtImpl_2(const void* key, void* value, void* inserted);

    uint8_t unk00[0xd8];
    void* entries;
};

// Inserts key, growing the table until it fits.
void NameTable::BSTScatterTableBase_SetAtImpl_2(const void* key, void* value, void* inserted) {
    uint32_t hash = CalcHash(key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, inserted)) {
        BSTScatterTableBase_Rehash();
    }
}
}   // namespace f4m_14253a7a0

// @f4 0x14253a940
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:1024
namespace f4m_14253a950 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry {
    void* key;           // 00
    BSFixedString name;  // 08
    void* value;         // 10
};

struct Table {
    uint32_t unk00;
    uint32_t count;      // 04
    uint32_t used;       // 08
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    Entry* entries;      // d8
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, BSFixedString* name) throw();

void BSTScatterTableBase_dtor(Table* self)
{
    Entry* e = self->entries;
    if (e) {
        uint32_t n = self->count;
        if (n) {
            do {
                --n;
                if (e->value) {
                    BSTScatterTableKernel_NoOpFunctor(e, &e->name);
                    e->value = 0;
                    e->name.~BSFixedString();
                }
                ++e;
            } while (n);
        }
        self->count = 0;
        self->used = 0;
        self->entries = 0;
        self->unk0c = 0;
    } else {
        self->count = 0;
        self->used = 0;
        self->unk0c = 0;
    }
}
}   // namespace f4m_14253a950

// @f4 0x14253aa30
// MovementArbiter::`scalar deleting destructor'
namespace f4m_14253aa40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (MovementArbiter, vtable slot 0 is its scalar deleting destructor)
class MovementArbiter
{
public:
	virtual ~MovementArbiter() {}

	void* MovementArbiter_scalar_deleting_destructor(unsigned int flags);
};

void* MovementArbiter::MovementArbiter_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementArbiter::~MovementArbiter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253aa40

// @f4 0x14253ab10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:301
namespace f4m_14253ab20 {
struct Entry_1424e7740 {
    uint8_t key;
    uint8_t unk01[0x0F];
    Entry_1424e7740* next;
};

struct Table_1424e7740 {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Entry_1424e7740* sentinel;
};

Entry_1424e7740* BSTScatterTableKernel_GetAt_2(Table_1424e7740* self, Entry_1424e7740* items, uint32_t hash, const uint8_t& key) {
    Entry_1424e7740* found = nullptr;
    if (items) {
        Entry_1424e7740* e = &items[(self->capacity - 1) & hash];
        if (e && e->next != nullptr) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14253ab20

// @f4 0x14253ab70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:1133
namespace f4m_14253ab80 {
struct InternedStringValue { const char* value; };
struct ByteStringMapEntry {
    uint8_t key;
    InternedStringValue value;
    ByteStringMapEntry* next;
};

struct ByteStringMap {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ByteStringMapEntry* sentinel;
    ByteStringMapEntry inlineEntries[8];
    ByteStringMapEntry* entries;
    bool FindString(const uint8_t& key, InternedStringValue& output) const;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, const void* bytes, uint32_t length, uint32_t seed);
extern InternedStringValue& BSFixedString_op_assign(InternedStringValue* destination, const InternedStringValue* source);

// src: reasoned name; hashes a byte key and copies its interned string when present.
bool ByteStringMap::FindString(const uint8_t& key, InternedStringValue& output) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, &key, 1, 0);
    ByteStringMapEntry* result = 0;
    if (entries) {
        ByteStringMapEntry* entry = entries + ((capacity - 1) & hash);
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
    bool found = result != 0;
    if (found)
        BSFixedString_op_assign(&output, &result->value);
    return found;
}
}   // namespace f4m_14253ab80

// @f4 0x14253ac20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:236
namespace f4m_14253ac30 {
// BSTScatterTableEntry<uchar, BSFixedString>: one slot of the hash table.
struct UcharBSFixedStringEntry {
    uint8_t key;
    void* value;
    UcharBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys uchar and values BSFixedString: the counts of a hash table.
struct UcharBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UcharBSFixedStringEntry* BSTScatterTableKernel_GetNewEntry(UcharBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UcharBSFixedStringEntry* UcharBSFixedStringEntryKernel::BSTScatterTableKernel_GetNewEntry(UcharBSFixedStringEntry* entries)
{
    UcharBSFixedStringEntry* entry = nullptr;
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
}   // namespace f4m_14253ac30

// @f4 0x14253acf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:148
namespace f4m_14253ad00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14253ad00

// @f4 0x14253ad00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:163
namespace f4m_14253ad10 {
extern char DAT_1438a92f0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1438a92f0;
}
}   // namespace f4m_14253ad10

// @f4 0x14253ad10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:916
namespace f4m_14253ad20 {
void BSCRC32_GenerateCRC(uint32_t* result, void* argument, uint32_t a, uint32_t b);

struct Entry_14253ad20
{
    uint64_t key;
    uint64_t value;
    uint64_t used;
};

struct InlineEntries_14253ad20
{
    Entry_14253ad20 entries[8];
};

struct Header_14253ad20
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t limit;
    uint64_t pad10;
};

struct Table_14253ad20 : public Header_14253ad20, public InlineEntries_14253ad20
{
    Entry_14253ad20* data;
};

void BSTScatterTableKernel_SetAt_2(Table_14253ad20* table, Entry_14253ad20* data, uint32_t hash, Entry_14253ad20* entry);

void BSTScatterTableBase_Rehash(Table_14253ad20* table)
{
    uint32_t oldCapacity = table->capacity;
    Entry_14253ad20* oldData = table->data;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    InlineEntries_14253ad20* storage = table;
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->data = storage->entries;
    table->limit = newCapacity;
    if (storage && newCapacity)
    {
        Entry_14253ad20* entry = storage->entries;
        uint32_t remainingNew = newCapacity;
        do
        {
            entry->used = 0;
            ++entry;
        } while (--remainingNew);
    }
    if (oldData && oldCapacity)
    {
        int32_t remaining = oldCapacity;
        do
        {
            --remaining;
            if (oldData->used)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, oldData, 1, 0);
                BSTScatterTableKernel_SetAt_2(table, table->data, hash, oldData);
            }
            ++oldData;
        } while (remaining);
    }
}
}   // namespace f4m_14253ad20

// @f4 0x14253add0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:370
namespace f4m_14253ade0 {
struct ScatterEntry_14253ade0 {
    uint8_t payload[0x10];
    ScatterEntry_14253ade0* next;
};

struct ScatterTable_14253ade0;
extern ScatterEntry_14253ade0* BSTScatterTableKernel_GetNewEntry(ScatterTable_14253ade0* table, ScatterEntry_14253ade0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_14253ade0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14253ade0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_14253ade0* entries, uint32_t hash, const ScatterEntry_14253ade0* entry);
};

bool ScatterTable_14253ade0::InsertEntry(ScatterEntry_14253ade0* entries, uint32_t hash, const ScatterEntry_14253ade0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_14253ade0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_14253ade0), entry, sizeof(ScatterEntry_14253ade0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_14253ade0* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket, 0x1, 0);
            ScatterEntry_14253ade0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_14253ade0), entry, sizeof(ScatterEntry_14253ade0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_14253ade0), bucket, sizeof(ScatterEntry_14253ade0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_14253ade0), entry, sizeof(ScatterEntry_14253ade0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14253ade0

// @f4 0x14253af30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:1077
namespace f4m_14253af40 {
void BSCRC32_GenerateCRC(uint32_t* result, const void* argument, uint32_t a, uint32_t b);

struct Entry_14253af40
{
    uint64_t key;
    uint64_t value;
    uint64_t used;
};

struct Table_14253af40
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t limit;
    uint64_t pad10;
    Entry_14253af40 entries[8];
    Entry_14253af40* data;          // 0xd8
};

bool BSTScatterTableKernel_SetAt(Table_14253af40* table, Entry_14253af40* data, uint32_t hash, const uint8_t* key,
                   const uint64_t* value, bool* found);
void BSTScatterTableBase_Rehash(Table_14253af40* table);

// Inserts (key, value), growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(Table_14253af40* table, const uint8_t* key, const uint64_t* value)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, key, 1, 0);
    uint32_t hash = hashValue;
    bool found;
    while (!BSTScatterTableKernel_SetAt(table, table->data, hash, key, value, &found))
        BSTScatterTableBase_Rehash(table);
}
}   // namespace f4m_14253af40

// @f4 0x142c032b0
// ``anonymous namespace'::QRegisteredArbiterTypesMap'::`2'::`dynamic atexit destructor for 'kRegisteredTypes''
namespace f4m_142c032c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594b48;
void BSTScatterTableBase_dtor(void *object);

void QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes() { BSTScatterTableBase_dtor(&DAT_146594b48); }
}   // namespace f4m_142c032c0
