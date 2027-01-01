#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1424e6cb0
// MovementAgent::MovementAgent   movementagent.cpp:23
namespace f4m_1424e6cc0 {
struct IMovementState;

// A movement agent: the virtual table, the intrusive reference count it inherits,
// and the movement state it delegates to. (// src: PDB 1.10.155)
struct MovementAgent
{
	void *__vftable;

	struct IntrusiveRefCount
	{
		unsigned int uiRefCount;
		IntrusiveRefCount() : uiRefCount(0) {}
	} refCount;

	const IMovementState *pMovementState;

	MovementAgent();
};

extern "C" const unsigned char DAT_14302ea78[];
const IMovementState *BSTSingletonImplicit_QInstance();

// MovementAgent::MovementAgent (// src: PDB 1.10.155)
MovementAgent::MovementAgent()
{
	this->__vftable = (void *)DAT_14302ea78;
	this->pMovementState = BSTSingletonImplicit_QInstance();
}
}   // namespace f4m_1424e6cc0

// @f4 0x1424e6cf0
// MovementAgent::~MovementAgent   movementagent.cpp:29
namespace f4m_1424e6d00 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302ea78[];
}

void MovementAgent_dtor(void* self)
{
    *(void**)self = DAT_14302ea78;
}
}   // namespace f4m_1424e6d00

// @f4 0x1424e6d10
// MovementAgent::RegisterWithController   movementagent.cpp:36
namespace f4m_1424e6d20 {
class MovementAgent;

void MovementAgent_RegisterWithController(MovementAgent*)
{
}
}   // namespace f4m_1424e6d20

// @f4 0x1424e6d20
// MovementAgent::GetDebugRenderingInterface   movementagent.cpp:67
namespace f4m_1424e6d30 {
class MovementHandlerAgentAnimationDriven;

int MovementAgent_GetDebugRenderingInterface(const MovementHandlerAgentAnimationDriven*)
{
    return 0;
}
}   // namespace f4m_1424e6d30

// @f4 0x1424e6d30
// MovementAgent::Activate   movementagent.cpp:41
namespace f4m_1424e6d40 {
class MovementAgent;

void MovementAgent_Activate(MovementAgent*)
{
}
}   // namespace f4m_1424e6d40

// @f4 0x1424e6d40
// MovementAgent::Init   movementagent.cpp:47
namespace f4m_1424e6d50 {
class MovementHandlerAgentAnimationDriven;

void MovementAgent_Init(MovementHandlerAgentAnimationDriven*)
{
}
}   // namespace f4m_1424e6d50

// @f4 0x1424e6d50
// MovementAgent::Kill   movementagent.cpp:52
namespace f4m_1424e6d60 {
class MovementHandlerAgentAnimationDriven;

void MovementAgent_Kill(MovementHandlerAgentAnimationDriven*)
{
}
}   // namespace f4m_1424e6d60

// @f4 0x1424e6d60
// MovementAgent::Deactivate   movementagent.cpp:57
namespace f4m_1424e6d70 {
class MovementHandlerAgentPlayerControls;

void MovementAgent_Deactivate(MovementHandlerAgentPlayerControls*)
{
}
}   // namespace f4m_1424e6d70

// @f4 0x1424e6d70
// MovementAgent::UnregisterWithController   movementagent.cpp:62
namespace f4m_1424e6d80 {
class MovementAgent;

void MovementAgent_UnregisterWithController(MovementAgent*)
{
}
}   // namespace f4m_1424e6d80

// @f4 0x1424e6d80
// MovementAgent::SaveGame   movementagent.cpp:74
namespace f4m_1424e6d90 {
class MovementAgent;

void MovementAgent_SaveGame(MovementAgent*)
{
}
}   // namespace f4m_1424e6d90

// @f4 0x1424e6d90
// MovementAgent::LoadGame   movementagent.cpp:81
namespace f4m_1424e6da0 {
class MovementHandlerAgentDirectControl;

void MovementAgent_LoadGame(MovementHandlerAgentDirectControl*)
{
}
}   // namespace f4m_1424e6da0

// @f4 0x1424e6da0
// MovementAgent::FinishLoadGame   movementagent.cpp:85
namespace f4m_1424e6db0 {
class MovementHandlerAgentAnimationDriven;

void MovementAgent_FinishLoadGame(MovementHandlerAgentAnimationDriven*)
{
}
}   // namespace f4m_1424e6db0

// @f4 0x1424e6db0
// MovementAgent::RegisterSaveType   movementagent.cpp:109
namespace f4m_1424e6dc0 {
extern int32_t DAT_146593fe4;
extern uint32_t DAT_1465945f8;
extern uint8_t DAT_1438a3fec[];
extern char DAT_146593fd8[];
extern void* DAT_146593fdc;
extern void* __restrict DAT_146593fe8;
extern void* __restrict DAT_1465945f0;
void* BSTScatterTableBase_SetAtImpl(void*, void*, void*) throw();
void* atexit_f(void (*)(), void*);
void QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes();

void MovementAgent_RegisterSaveType(char apArg1, void* apArg2)
{
    if ((DAT_1465945f8 & 0x1) == 0)
    {
        DAT_146593fdc = 0;
        DAT_146593fe4 = 0;
        DAT_1465945f8 = DAT_1465945f8 | 1u;
        DAT_146593fe8 = DAT_1438a3fec;
        DAT_1465945f0 = 0;
        atexit_f(QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes, apArg2);
    }
    BSTScatterTableBase_SetAtImpl(DAT_146593fd8, &apArg1, apArg2);
}
}   // namespace f4m_1424e6dc0

// @f4 0x1424e6e20
// MovementAgent::GetTypeFromSaveType   movementagent.cpp:123
namespace f4m_1424e6e30 {
// src: PC_PDB_2019 0x1424e6e30
// MovementAgent::GetTypeFromSaveType

typedef class { public: void* pData; } BSFixedString;
typedef class {
public:
    static bool GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arsAgentType);
} MovementAgent;

extern "C" {
extern unsigned int DAT_1465945f8;
extern unsigned __int64 DAT_146593fdc;
extern unsigned int DAT_146593fe4;
extern unsigned __int64 DAT_1465945f0;
extern void* DAT_146593fe8;
extern unsigned char DAT_1438a3fec;
extern void QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes_2(void);
extern unsigned char DAT_146593fd8;
extern bool BSTScatterTableBase_GetAtImpl(void* self, unsigned char const& key, BSFixedString& out);
}

bool MovementAgent::GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arsAgentType)
{
    if ((DAT_1465945f8 & 1) == 0) {
        DAT_146593fdc = 0;
        DAT_146593fe4 = 0;
        DAT_1465945f0 = 0;
        DAT_1465945f8 |= 1;
        DAT_146593fe8 = (void*)&DAT_1438a3fec;
        atexit(&QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes_2);
    }
    return BSTScatterTableBase_GetAtImpl((void*)&DAT_146593fd8, aucSaveType, arsAgentType);
}
}   // namespace f4m_1424e6e30

// @f4 0x1424e6e90
// `anonymous namespace'::QRegisteredAgentTypesMap   movementagent.cpp:98
namespace f4m_1424e6ea0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// QRegisteredAgentTypesMap_f: returns the static table, built on first use (its destructor registered to run at exit). The table is
// a private stand-in; fields that are only set are named by offset.

extern uint32_t DAT_1438a3fec;   // what the table's pointer starts at

struct StaticTable
{
    StaticTable() : unknown00c(0), unknown010(0), unknown014(0), unknown018(&DAT_1438a3fec), unknown620(0) {}
    ~StaticTable();

    uint8_t unknown000[0xc];
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t* unknown018;
    uint8_t unknown020[0x600];
    void* unknown620;
};

extern uint32_t DAT_1465945f8;         // guard bit of the table
extern StaticTable kRegisteredTypes_f;      // the table
void QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes();                   // its destructor, run at exit
int atexit_f(void (*function)()); // atexit

StaticTable* QRegisteredAgentTypesMap_f()
{
    if ((DAT_1465945f8 & 1) == 0)
    {
        DAT_1465945f8 |= 1;
        new (&kRegisteredTypes_f) StaticTable;
        atexit_f(QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes);
    }
    return &kRegisteredTypes_f;
}
}   // namespace f4m_1424e6ea0

// @f4 0x1424e6ef0
// BSCRC32::CRC<unsigned char>   bscrc32.h:107
namespace f4m_1424e6f00 {
// Callee at 0x141b10740, declared by its address.
void BSCRC32_GenerateCRC(uint32_t* out, void* source, int mode, uint32_t value);

// Fetches a 32-bit result through the callee into a local and returns it.
uint32_t BSCRC32_CRC(void* source, uint32_t value)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, source, 1, value);
    return result;
}
}   // namespace f4m_1424e6f00

// @f4 0x1424e6f20
// BSCRC32::CRC<unsigned char,BSIntToType<1> >   bscrc32.h:71
namespace f4m_1424e6f30 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

// class key unknown (no RTTI)
class uchar;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 1 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<uchar, 1>(uchar& data, uint32_t seed, BSIntToType<1>)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, &data, 1, seed);
    return result;
}
}   // namespace f4m_1424e6f30

// @f4 0x1424e6f50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:342
namespace f4m_1424e6f60 {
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
}   // namespace f4m_1424e6f60

// @f4 0x1424e6fc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:962
namespace f4m_1424e6fd0 {
// src: symbol map
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   
};

struct MapEntry_1424e6fd0
{
    BSFixedString key;              
    BSFixedString value;            
    MapEntry_1424e6fd0* next;       
};

struct HashMap_1424e6fd0
{
    uint32_t unk00;                 
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint8_t unk10[0x608];           
    MapEntry_1424e6fd0* buckets;    
};

typedef void (*EntryCallback_1424e6fd0)(MapEntry_1424e6fd0* entry, BSFixedString* value);

void BSTScatterTableBase_KillTable(HashMap_1424e6fd0* map, EntryCallback_1424e6fd0 callback, bool freeBuckets)
{
    MapEntry_1424e6fd0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1424e6fd0

// @f4 0x1424e7070
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:438
namespace f4m_1424e7080 {
struct FixedStr_1424e7080 { const void* pData; };
extern "C" {
void BSFixedString_ctor(FixedStr_1424e7080* dst, const FixedStr_1424e7080* src);
void BSFixedString_op_assign(FixedStr_1424e7080* dst, const FixedStr_1424e7080* src);
}
struct ScatterEntry_1424e7080;
struct ScatterTable_1424e7080;

extern "C" {
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1424e7080* dst, ScatterEntry_1424e7080* next, const uint8_t* key, const FixedStr_1424e7080* value);
}
extern ScatterEntry_1424e7080* BSTScatterTableKernel_GetNewEntry(ScatterTable_1424e7080* table, ScatterEntry_1424e7080* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterEntry_1424e7080 {
    uint8_t key;
    FixedStr_1424e7080 value;
    ScatterEntry_1424e7080* next;

    __forceinline ScatterEntry_1424e7080(ScatterEntry_1424e7080* nextEntry, const uint8_t& newKey, const FixedStr_1424e7080& newValue) {
        key = newKey; BSFixedString_ctor(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_1424e7080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424e7080* sentinel;

    bool SetAt(ScatterEntry_1424e7080* entries, uint32_t hash, const uint8_t* key, const FixedStr_1424e7080* value);
};

// src: PC_PDB_2019 0x1424e7080
bool ScatterTable_1424e7080::SetAt(ScatterEntry_1424e7080* entries, uint32_t hash, const uint8_t* key, const FixedStr_1424e7080* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424e7080* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1424e7080(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1424e7080* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedString_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1424e7080* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, &entry->key, 1, 0);
                    ScatterEntry_1424e7080* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1424e7080), entry, sizeof(ScatterEntry_1424e7080));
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
}   // namespace f4m_1424e7080

// @f4 0x1424e71e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:1058
namespace f4m_1424e71f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

void BSCRC32_GenerateCRC(void*, void*, int, int);
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(void*);

void BSTScatterTableBase_SetAtImpl_2(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    int tmp;
    BSCRC32_GenerateCRC(&tmp, apArg2, 0 + 1, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt(apArg1, apArg1->m618, tmp, apArg2, apArg3, apArg4)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash(apArg1);
        } while ((BSTScatterTableKernel_SetAt(apArg1, apArg1->m618, value, apArg2, apArg3, apArg4)) == 0);
    }
}
}   // namespace f4m_1424e71f0

// @f4 0x1424e7310
// BSTScatterTableDefaultKVStorage<unsigned char,BSFixedString>::BSTScatterTableDefaultKVStorage<unsigned char,BSFixedString>   bstscattertable.h:1611
namespace f4m_1424e7320 {
uint64_t BSFixedString_ctor(uint64_t, uint64_t);

uint64_t BSTScatterTableDefaultKVStorage_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2);
    *reinterpret_cast<uint8_t*>((arg1 + 8) - 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    BSFixedString_ctor((arg1 + 8), arg3);
    return arg1;
}
}   // namespace f4m_1424e7320

// @f4 0x1424e7340
// BSTScatterTableEntry<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1424e7350 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct Result_1424e7350 {
    uint8_t unk00;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Result_1424e7350* BSTScatterTableEntry_ctor(Result_1424e7350* self, uint64_t value, const uint8_t* flag, const void* str)
{
    self->unk00 = *flag;
    BSFixedString_ctor(reinterpret_cast<uint8_t*>(self) + 8, str);
    self->unk08 = value;
    return self;
}
}   // namespace f4m_1424e7350

// @f4 0x1424e7430
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:1024
namespace f4m_1424e7440 {
class BSFixedString
{
public:
	~BSFixedString();

	const char* pData;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
	Key key;
	Value value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Storage<Key, Value> Data;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
	template <class Entry>
	struct Allocator
	{
		void Deallocate() { pTable = 0; }

		__declspec(align(8)) unsigned char Storage[N * sizeof(Entry)];
		Entry* pTable;
	};
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class AllocatorT, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key key_type;
	typedef Value mapped_type;
	typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
	typedef AllocatorT allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
	typedef typename Traits::entry_type entry_type;

	static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue);

	unsigned int pad00;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	const entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef BSTScatterTableKernel<Traits> Kernel;
	typedef typename Kernel::entry_type entry_type;

	typename Traits::allocator_type Alloc;

protected:
	~BSTScatterTableBase();
};

// src: PC_PDB_2019 0x1424e7440
template <class Traits>
BSTScatterTableBase<Traits>::~BSTScatterTableBase()
{
	if (Alloc.pTable)
	{
		entry_type* pEntry = Alloc.pTable;
		unsigned int n = this->uiSize;
		while (n)
		{
			--n;
			if (pEntry->pNext)
			{
				Kernel::NoOpFunctor(pEntry->Data.key, pEntry->Data.value);
				pEntry->pNext = 0;
				pEntry->Data.value.~BSFixedString();
			}
			++pEntry;
		}
		this->uiSize = 0;
		this->uiFree = 0;
		Alloc.Deallocate();
		this->uiLastFree = 0;
	}
	else
	{
		this->uiSize = 0;
		this->uiFree = 0;
		this->uiLastFree = 0;
	}
}

typedef BSTScatterTableEntry<unsigned char, BSFixedString, BSTScatterTableDefaultKVStorage> ButtonNameEntry;
typedef BSTScatterTableTraits<unsigned char, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned char>,
	BSTStaticHashMapBase<unsigned char, BSFixedString, 64, BSTScatterTableDefaultHashPolicy>::Allocator<ButtonNameEntry>, 64> ButtonNameTraits;

template BSTScatterTableBase<ButtonNameTraits>::~BSTScatterTableBase();
}   // namespace f4m_1424e7440

// @f4 0x1424e7580
// BSTScatterTableEntry<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1424e7590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1424e7590

// @f4 0x1424e75f0
// MovementAgent::`scalar deleting destructor'
namespace f4m_1424e7600 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (MovementAgent, vtable slot 0 is its scalar deleting destructor)
class MovementAgent
{
public:
	virtual ~MovementAgent() {}

	void* MovementAgent_scalar_deleting_destructor(unsigned int flags);
};

void* MovementAgent::MovementAgent_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementAgent::~MovementAgent();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424e7600

// @f4 0x1424e7640
// NullMovementState::`scalar deleting destructor'
namespace f4m_1424e7650 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { IMovementInterface_dtor(this); }

	void* NullMovementState_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementState::NullMovementState_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424e7650

// @f4 0x1424e76b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:209
namespace f4m_1424e76c0 {
// The small per-object state initialized here: a one-byte flag, the lock that
// has been acquired for the object, and the object it belongs to.
struct ScopedLockState {
    bool active;
    BSSpinLock* lock;
    void* owner;
};

// Acquires the spin lock held by *lockHolder and records it in the output slot.
void BSFixedString_ctor(BSSpinLock** outSlot, BSSpinLock** lockHolder);

// Initializes a scoped-lock record: copies the flag, acquires the lock and
// stores the owning pointer. // src: reasoned name from the field layout and the lock-acquire call
void InitScopedLockState(ScopedLockState* state, void* owner, const bool* active, BSSpinLock** lockHolder)
{
    if (!state)
        return;

    state->active = *active;
    BSFixedString_ctor(&state->lock, lockHolder);
    state->owner = owner;
}
}   // namespace f4m_1424e76c0

// @f4 0x1424e7730
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:301
namespace f4m_1424e7740 {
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

Entry_1424e7740* target_1424e7740(Table_1424e7740* self, Entry_1424e7740* items, uint32_t hash, const uint8_t& key) {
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
}   // namespace f4m_1424e7740

// @f4 0x1424e7790
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:1133
namespace f4m_1424e77a0 {
struct TableBucket_1424e77a0
{
    uint8_t key;                        
    uint64_t unk08;                     
    TableBucket_1424e77a0* next;        
};

struct HashTable_1424e77a0
{
    uint32_t unk00;                     
    uint32_t mask;                      
    uint64_t unk08;                     
    TableBucket_1424e77a0* end;         
    uint64_t unk18;                     
    uint8_t unk20[0x5f8];               
    TableBucket_1424e77a0* buckets;     
};

void BSCRC32_GenerateCRC(uint32_t* hash, const uint8_t* key, uint32_t seed, uint32_t flags);
void BSFixedString_op_assign(void* out, const void* value);

bool BSTScatterTableBase_GetAtImpl(HashTable_1424e77a0* table, const uint8_t* key, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 1, 0);

    TableBucket_1424e77a0* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket_1424e77a0* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        BSFixedString_op_assign(out, &found->unk08);
    return any;
}
}   // namespace f4m_1424e77a0

// @f4 0x1424e7840
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:236
namespace f4m_1424e7850 {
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
    UcharBSFixedStringEntry* GetNewEntry(UcharBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UcharBSFixedStringEntry* UcharBSFixedStringEntryKernel::GetNewEntry(UcharBSFixedStringEntry* entries)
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
}   // namespace f4m_1424e7850

// @f4 0x1424e78a0
// BSTScatterTableDefaultHashPolicy<unsigned char>::Hash   bstscattertable.h:1634
namespace f4m_1424e78b0 {
void BSCRC32_GenerateCRC(uint32_t* result, void* source, uint32_t first, uint32_t second);

// Runs BSCRC32_GenerateCRC on the source with the arguments 1 and 0 and returns the 32-bit result it writes.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* object, void* source)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, source, 1, 0);
    return result;
}
}   // namespace f4m_1424e78b0

// @f4 0x1424e7930
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:148
namespace f4m_1424e7940 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1424e7940

// @f4 0x1424e7940
// BSTSingletonImplicit<NullMovementState>::QInstance   bstsingleton.h:412
namespace f4m_1424e7950 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_1465945fc;
extern uint32_t DAT_146594608;
extern StaticObject DAT_146594600;
extern char DAT_14302eaf8;
extern void QInstance_10_destroy_instance();

void atexit_f(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_QInstance()
{
    int state = BeginInit(&DAT_1465945fc);
    if ((DAT_146594608 & 1) == 0) {
        DAT_146594608 |= 1;
        DAT_146594600.vtable = &DAT_14302eaf8;
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_1465945fc = 2;
    }
    return &DAT_146594600;
}
}   // namespace f4m_1424e7950

// @f4 0x1424e7a40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:916
namespace f4m_1424e7a50 {
struct BSTScatterTableEntry {
    unsigned char key;
    BSFixedString value;
    BSTScatterTableEntry* next;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, const void* __restrict data, unsigned int size, unsigned int seed);
}

struct BSTScatterTableKernel {
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIdx;
    unsigned long long pad10;
};

struct BSTScatterTableStaticAllocator {
    BSTScatterTableEntry staticTable[64];
};

struct BSTScatterTableBase : BSTScatterTableKernel, BSTScatterTableStaticAllocator {
    BSTScatterTableEntry* pTable;

    void Rehash();
};

bool BSTScatterTableKernel_SetAt_2(BSTScatterTableBase* table, BSTScatterTableEntry* entries, unsigned int hash,
                   const BSTScatterTableEntry* entry);

// src: PC_PDB_2019 0x1424e7a50
void BSTScatterTableBase::Rehash()
{
    unsigned int oldCapacity = capacity;
    BSTScatterTableEntry* oldTable = pTable;
    unsigned int newCapacity;
    if (oldCapacity != 0)
        newCapacity = oldCapacity * 2;
    else
        newCapacity = 64;
    pTable = BSTScatterTableStaticAllocator::staticTable;
    capacity = newCapacity;
    freeCount = newCapacity;
    freeIdx = newCapacity;
    if (pTable && newCapacity != 0) {
        BSTScatterTableEntry* e = pTable;
        for (unsigned int n = newCapacity; n != 0; --n) {
            e->next = 0;
            ++e;
        }
    }
    if (oldTable && oldCapacity) {
        unsigned int n = oldCapacity;
        do {
            --n;
            if (oldTable->next) {
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, oldTable, 1, 0);
                BSTScatterTableKernel_SetAt_2(this, pTable, hash, oldTable);
            }
            ++oldTable;
        } while (n);
    }
}
}   // namespace f4m_1424e7a50

// @f4 0x1424e7b00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:370
namespace f4m_1424e7b10 {
struct ScatterEntry_1424e7b10 {
    uint8_t payload[0x10];
    ScatterEntry_1424e7b10* next;
};

struct ScatterTable_1424e7b10;
extern ScatterEntry_1424e7b10* BSTScatterTableKernel_GetNewEntry(ScatterTable_1424e7b10* table, ScatterEntry_1424e7b10* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_1424e7b10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424e7b10* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_1424e7b10* entries, uint32_t hash, const ScatterEntry_1424e7b10* entry);
};

bool ScatterTable_1424e7b10::InsertEntry(ScatterEntry_1424e7b10* entries, uint32_t hash, const ScatterEntry_1424e7b10* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424e7b10* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_1424e7b10), entry, sizeof(ScatterEntry_1424e7b10));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_1424e7b10* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket, 0x1, 0);
            ScatterEntry_1424e7b10* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_1424e7b10), entry, sizeof(ScatterEntry_1424e7b10));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_1424e7b10), bucket, sizeof(ScatterEntry_1424e7b10));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_1424e7b10), entry, sizeof(ScatterEntry_1424e7b10));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1424e7b10

// @f4 0x1424e7c60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:1077
namespace f4m_1424e7c70 {
struct Object;

struct Object
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

void BSCRC32_GenerateCRC(void*, void*, int, int);
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(void*);

void BSTScatterTableBase_SetAtImpl(Object* apArg1, void* apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    BSCRC32_GenerateCRC(&tmp, apArg2, 0 + 1, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt(apArg1, apArg1->m618, tmp, apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash(apArg1);
        } while ((BSTScatterTableKernel_SetAt(apArg1, apArg1->m618, value, apArg2, apArg3, &tmp2)) == 0);
    }
}
}   // namespace f4m_1424e7c70

// @f4 0x142c02260
// `BSTSingletonImplicit<NullMovementState>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142c02270 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3f208[];
extern void* DAT_146594600;
void IMovementInterface_dtor(void*);

void QInstance_10_destroy_instance_2()
{
    DAT_146594600 = DAT_142d3f208;
    IMovementInterface_dtor(&DAT_146594600);
}
}   // namespace f4m_142c02270

// @f4 0x142c02280
// ``anonymous namespace'::QRegisteredAgentTypesMap'::`2'::`dynamic atexit destructor for 'kRegisteredTypes''
namespace f4m_142c02290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146593fd8;
void BSTScatterTableBase_dtor(void *object);

void QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes() { BSTScatterTableBase_dtor(&DAT_146593fd8); }
}   // namespace f4m_142c02290
