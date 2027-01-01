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

// @f4 0x142c032b0
// ``anonymous namespace'::QRegisteredArbiterTypesMap'::`2'::`dynamic atexit destructor for 'kRegisteredTypes''
namespace f4m_142c032c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594b48;
void BSTScatterTableBase_dtor(void *object);

void QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes() { BSTScatterTableBase_dtor(&DAT_146594b48); }
}   // namespace f4m_142c032c0
