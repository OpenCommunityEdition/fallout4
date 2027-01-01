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
