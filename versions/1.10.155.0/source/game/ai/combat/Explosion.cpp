#include "f4_common.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSExtraData.h"
#include "BSSimpleList.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSHandleRefObject.h"
#include <utility>
#include "havok_base.h"
#include "TESForm.h"
#include <float.h>
#include <atomic>
#include <stdint.h>
#include <cstdlib>
#include <cstring>

// @f4 0x140fa9b40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa9b50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa9b50

// @f4 0x140fa9b90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa9ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fa9ba0

// @f4 0x140fa9c00
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140fa9c10 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140fa9c10

// @f4 0x140fa9c60
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140fa9c70 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140fa9c70;

class Checker_140fa9c70 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140fa9c70* a_item);  // 20
};

struct Callback_140fa9c70 {
    bool*              result;   // 00
    Checker_140fa9c70* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140fa9c70* a_item);
};

uint32_t Callback_140fa9c70::lambda_8070c6ed_op_call(void* a_key, Item_140fa9c70* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140fa9c70

// @f4 0x140fa9ca0
// IExplosionFactory::~IExplosionFactory   explosion.cpp:159
namespace f4m_140fa9cb0 {
// src: RTTI
class IExplosionFactory
{
public:
    IExplosionFactory() {}
    virtual ~IExplosionFactory();

    void IExplosionFactory_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IExplosionFactory::IExplosionFactory_dtor()
{
    this->IExplosionFactory::IExplosionFactory();
}
}   // namespace f4m_140fa9cb0

// @f4 0x140fa9cc0
// IExplosionFactory::GetFactory   explosion.cpp:165
namespace f4m_140fa9cd0 {
extern uint8_t bExplosionFactoriesInitialized_f;
extern uint64_t pExplosionFactoriesA_f;
extern uint64_t DAT_145ad6d08;

uint64_t IExplosionFactory_GetFactory(uint8_t index)
{
    if (bExplosionFactoriesInitialized_f == 0)
    {
        bExplosionFactoriesInitialized_f = 1;
        pExplosionFactoriesA_f = 0;
        DAT_145ad6d08 = 0;
    }
    if (index < 2)
        return (&pExplosionFactoriesA_f)[index];
    return 0;
}
}   // namespace f4m_140fa9cd0

// @f4 0x140fa9d00
// IExplosionFactory::RegisterFactory   explosion.cpp:180
namespace f4m_140fa9d10 {
extern uint8_t bExplosionFactoriesInitialized_f;
extern uint64_t pExplosionFactoriesA_f;
extern uint64_t DAT_145ad6d08;

void IExplosionFactory_RegisterFactory(uint8_t index, uint64_t value)
{
    if (bExplosionFactoriesInitialized_f == 0)
    {
        bExplosionFactoriesInitialized_f = 1;
        pExplosionFactoriesA_f = 0;
        DAT_145ad6d08 = 0;
    }

    if (index < 2)
    {
        uint64_t* slots = &pExplosionFactoriesA_f;
        slots[index] = value;
    }
}
}   // namespace f4m_140fa9d10

// @f4 0x140fa9d40
// IExplosionFactory::UnregisterFactory   explosion.cpp:190
namespace f4m_140fa9d50 {
extern bool bExplosionFactoriesInitialized_f;
extern void* pExplosionFactoriesA_f[2];

void IExplosionFactory_UnregisterFactory(uint8_t index)
{
    if (!bExplosionFactoriesInitialized_f)
    {
        bExplosionFactoriesInitialized_f = true;
        memset(pExplosionFactoriesA_f, 0, sizeof(pExplosionFactoriesA_f));
    }
    if (index < 2)
        pExplosionFactoriesA_f[index] = 0;
}
}   // namespace f4m_140fa9d50

// @f4 0x140faa0a0
// Explosion::Manager::AddTransientRef   explosion.cpp:274
namespace f4m_140faa0b0 {
// Under the lock, stores a float value for the reference's handle in the value map.

struct ObjectRefHandle
{
	uint32_t handle;  // 00
};

struct HandleSource
{
	ObjectRefHandle* TESObjectREFR_GetHandle(ObjectRefHandle* a_out) throw();  // the object's handle
};

struct HandleValueMap
{
	void BSTArray_Add(const ObjectRefHandle& a_handle, float a_value) throw();
};

struct LockedSpinLock : BSSpinLock
{
	void BSSpinLock_Lock(const char* a_name) throw();  // lock

	void Unlock()
	{
		uint32_t expected = lockCount;
		uint32_t desired = expected - 1;
		if (desired == 0) {
			owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&lockCount, desired, expected);
		} else {
			_InterlockedDecrement((long*)&lockCount);
		}
	}
};

// Holds a spin lock for the lifetime of the guard.
struct SpinLockGuard
{
	explicit SpinLockGuard(LockedSpinLock* a_lock) :
		lock(a_lock)
	{
		lock->BSSpinLock_Lock(0);
	}

	~SpinLockGuard()
	{
		if (lock)
			lock->Unlock();
	}

	LockedSpinLock* lock;
};

struct HandleValueTable
{
	void Explosion_Manager_AddTransientRef(HandleSource* a_source, float a_value);

	uint32_t unk00;          // 00
	LockedSpinLock lock;     // 04
	uint32_t unk0C;          // 0C
	uint64_t unk10;          // 10
	uint64_t unk18;          // 18
	uint64_t unk20;          // 20
	HandleValueMap values;   // 28
};

void HandleValueTable::Explosion_Manager_AddTransientRef(HandleSource* a_source, float a_value)
{
	SpinLockGuard guard(&lock);
	ObjectRefHandle handle;
	values.BSTArray_Add(*a_source->TESObjectREFR_GetHandle(&handle), a_value);
}
}   // namespace f4m_140faa0b0

// @f4 0x140faa130
// Explosion::Manager::Update   explosion.cpp:283
namespace f4m_140faa140 {
extern float DAT_145b5b6d0;
void Explosion_Manager_Update(void*, float);

void Explosion_Manager_Update_2(void* apArg1)
{
    Explosion_Manager_Update(apArg1, DAT_145b5b6d0);
}
}   // namespace f4m_140faa140

// @f4 0x140faa610
// Explosion::Manager::LoadGame   explosion.cpp:381
namespace f4m_140faa620 {
struct Record_140faa620 {
    uint32_t first;
    uint32_t second;
};

struct Owner_140faa620 {
    uint8_t unk00[0x28];
    Record_140faa620* records;
};

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BSTArray_SetSize(Record_140faa620** array, uint32_t count);
void BGSLoadGameBuffer_LoadFormID(void* stream, Record_140faa620* record);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* destination, uint32_t size, uint32_t count);

void Explosion_Manager_LoadGame(Owner_140faa620* owner, void* stream)
{
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    BSTArray_SetSize(&owner->records, count);
    for (uint32_t i = 0; i < count; i++)
    {
        Record_140faa620* record = &owner->records[i];
        BGSLoadGameBuffer_LoadFormID(stream, record);
        BGSLoadGameBuffer_LoadDataEndian(stream, &record->second, 4, 4);
    }
}
}   // namespace f4m_140faa620

// @f4 0x140faa6b0
// Explosion::Manager::Revert   explosion.cpp:392
namespace f4m_140faa6c0 {
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

// Explosion_Manager_Revert: frees the array at offset 0x28.  src: reasoned name (placeholder kept)
void Explosion_Manager_Revert(char* self)
{
    ((HeapArray*)(self + 0x28))->Clear();
}
}   // namespace f4m_140faa6c0

// @f4 0x140faa7c0
// operator==   explosion.cpp:404
namespace f4m_140faa7d0 {
// A hazard keeps a live handle target in the low bits of its reference count.
// src: PDB 1.10.155
struct Hazard {
    char pad[0x28];
    unsigned int m_uiRefCount;
};

// Null bit pattern shared by untyped pointer handles.
extern unsigned BSUntypedPointerHandle_hNull;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void BSPointerHandleManagerInterface_CreateHandle(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool op_equals(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == BSUntypedPointerHandle_hNull) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace f4m_140faa7d0

// @f4 0x140faa820
// Explosion::Explosion   explosion.cpp:417
namespace f4m_140faa830 {
struct Explosion
{
    void* vt0;
    uint8_t pad8[0x18];
    void* __restrict vt20;
    char pad28[0x8];
    void* __restrict vt30;
    void* vt38;
    void* vt40;
    void* vt48;
    void* vt50;
    void* vt58;
    uint8_t Collector[0x410];
    bool pad60[0xb0];
    void* hExplosionDBHandle;
    float fAge;
    float fAudioLifetime;
    float f3dLifetime;
    float fBuildTime;
    float fInnerRadius;
    float fOuterRadius;
    float fImageSpaceRadius;
    float fDamageMult;
    void* __restrict TargetListHead;
    void* TargetListTail;
    int8_t pad580[0x8];
    uint8_t SoundHandleA[0x28];
    void* spLight;
    uint32_t hOwner;
    uint32_t hExplodedRef;
    int32_t hCreatedRef;
    uint8_t pad59c[0x4];
    void* __restrict pCaster;
    void* spActorCause;
    uint8_t WeaponSource[0x10];
    int iFrameCount;
    uint8_t pad5c4[0xc];
    float ClosestPointX;
    float ClosestPointY;
    float ClosestPointZ;
    uint8_t pad5dc[0x4];
    float ClosestPointNormalX;
    float ClosestPointNormalY;
    float ClosestPointNormalZ;
    uint8_t pad5ec[0x4];
    float fCalculatedDamage;
    float fScale;
    uint32_t uiFlags;
};

extern void* DAT_142d54968[];
extern void* DAT_142d54fb8[];
extern void* DAT_142d54fd0[];
extern void* DAT_142d54fe8[];
extern void* DAT_142d55000[];
extern void* DAT_142d55018[];
extern void* DAT_142d550f0[];
extern void* DAT_142d55118[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void TESObjectREFR_ctor(void*) throw();
void hknpClosestUniqueBodyIdHitCollector_ctor(void*);
void BSTArrayBase_ctor(void*) throw();
void BGSObjectInstance_ctor(void*, void*, void*);

Explosion* Explosion_ctor(Explosion* apExplosion)
{
    TESObjectREFR_ctor(apExplosion);
    apExplosion->vt0 = (void*)DAT_142d54968;
    (&apExplosion->vt20)[0] = (void*)DAT_142d54fb8;
    apExplosion->vt30 = (void*)DAT_142d54fd0;
    apExplosion->vt38 = (void*)DAT_142d54fe8;
    apExplosion->vt40 = (void*)DAT_142d55000;
    (&apExplosion->vt48)[0] = (void*)DAT_142d55018;
    apExplosion->vt50 = (void*)DAT_142d550f0;
    (&apExplosion->vt58)[0] = (void*)DAT_142d55118;
    hknpClosestUniqueBodyIdHitCollector_ctor(0x110 + (((((int8_t*)apExplosion)))));
    apExplosion->hExplosionDBHandle = 0;
    apExplosion->fAge = 0;
    apExplosion->f3dLifetime = 0;
    apExplosion->fAudioLifetime = 0;
    (&apExplosion->fInnerRadius)[0] = 0;
    (&apExplosion->fBuildTime)[0] = 0;
    apExplosion->fOuterRadius = 0;
    (&apExplosion->fImageSpaceRadius)[0] = 0;
    (&apExplosion->fDamageMult)[0] = 1.0f;
    apExplosion->TargetListHead = 0;
    (&apExplosion->TargetListTail)[0] = 0;
    *(uint32_t*)(0x558 + ((bool*)apExplosion)) = 0x80000000;
    BSTArrayBase_ctor(0x580 + ((((((uint8_t*)apExplosion))))));
    apExplosion->spLight = 0;
    (&apExplosion->hOwner)[0] = 0;
    (&apExplosion->hCreatedRef)[0] = 0;
    (&apExplosion->hExplodedRef)[0] = 0;
    apExplosion->pCaster = 0;
    (&apExplosion->spActorCause)[0] = 0;
    BGSObjectInstance_ctor(0x5b0 + (((char*)apExplosion)), (void*)0, (void*)0);
    apExplosion->iFrameCount = 0;
    (&apExplosion->ClosestPointX)[0] = NiPoint3_ZERO;
    apExplosion->ClosestPointY = DAT_145c08da4;
    apExplosion->ClosestPointZ = DAT_145c08da8;
    (&apExplosion->ClosestPointNormalX)[0] = NiPoint3_ZERO;
    apExplosion->ClosestPointNormalY = DAT_145c08da4;
    apExplosion->ClosestPointNormalZ = DAT_145c08da8;
    (&apExplosion->fCalculatedDamage)[0] = -1.0f;
    apExplosion->fScale = 1.0f;
    apExplosion->uiFlags = 0;
    return apExplosion;
}
}   // namespace f4m_140faa830

// @f4 0x140fac060
// Explosion::Kill   explosion.cpp:586
namespace f4m_140fac070 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual unsigned int V40(unsigned char);
	char pad08[0x8];
	unsigned int u10;
};

extern unsigned __int64 TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueSet3DNull(unsigned __int64, Object*);

unsigned int Explosion_Kill(Object* apThis)
{
	if (!((unsigned char)(apThis->u10 >> 5) & 1))
	{
	TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, apThis);
	return apThis->V40(1);

	}
	return apThis->u10 >> 5;
}
}   // namespace f4m_140fac070

// @f4 0x140fac3f0
// Explosion::InitHavok   explosion.cpp:982
namespace f4m_140fac400 {
extern "C" void Explosion_InitHavok(void* rcx)
{
    struct Source {
        uint64_t unk00[31];
        uintptr_t target_ptr;
    };

    Source* self = (Source*)rcx;
    uintptr_t rax = self->unk00[0x78 / 8]; 
    
    
    

    uintptr_t* ptr_field = (uintptr_t*)((uint8_t*)rcx + 0xf0);
    uintptr_t rax_val = *ptr_field;

    if (rax_val != 0)
    {
        uint16_t* target = (uint16_t*)rax_val;
        target[0x20 / 2] |= 1;
    }
}
}   // namespace f4m_140fac400

// @f4 0x140fac410
// Explosion::AttachDistant   explosion.cpp:675
namespace f4m_140fac420 {
class Object;
class Type_145a544c8;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};

class Type_145a544c8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58(unsigned __int64, unsigned char);
};

extern unsigned __int64 tes_f;
extern Type_145a544c8* BGSTerrainManager_spLODRoot;
unsigned __int64 TES_GetWorldSpace(unsigned __int64);
unsigned __int64 TESWorldSpace_GetTerrainManager(unsigned __int64, unsigned int);

void Explosion_AttachDistant(Object* apThis)
{
	unsigned __int64 r0 = apThis->V140();
	if (r0)
	{
	unsigned __int64 r1 = TES_GetWorldSpace(tes_f);
	if (r1)
	{
	unsigned __int64 r2 = TES_GetWorldSpace(tes_f);
	unsigned __int64 r3 = TESWorldSpace_GetTerrainManager(r2, 0);
	if (r3)
	{
	Type_145a544c8* v0 = BGSTerrainManager_spLODRoot;
	if (v0)
	{
	v0->V58(r0, 1);
	return;
	}
	}
	}
	}
}
}   // namespace f4m_140fac420

// @f4 0x140fac480
// Explosion::Update   explosion.cpp:987
namespace f4m_140fac490 {
struct VTable
{
    void* slots[0x650 / 8];
};

struct RefFlags
{
    unsigned int b0to4 : 5;
    unsigned int b5 : 1;
    unsigned int rest : 26;
    bool bit5() const { return b5 ? true : false; }
};

struct ExplFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2to8 : 7;
    unsigned int b9 : 1;
    unsigned int rest : 22;
    bool bit1() const { return b1 ? true : false; }
    bool bit9() const { return b9 ? true : false; }
};

class Explosion
{
public:
    char unused00[8];
    RefFlags refrFlags;
    char unused14[0x528 - 0x14];
    float fAge;
    float f3dLifetime;
    float fAudioLifetime;
    float fBuildTime;
    char unused538[0x588 - 0x538];
    void* spLight;
    char unused590[0x5c0 - 0x590];
    int iFrameCount;
    char unused5c4[0x5f8 - 0x5c4];
    ExplFlags uiFlags;

    // src: PC_PDB_2019 0x140fac490
    virtual void Update(float afDelta);
};

extern char TaskQueueInterface_pInstance[];
extern char DAT_142c48d60[];

bool Explosion_CheckInit3D(Explosion* self);
void Explosion_UpdateAudioLifetime(Explosion* self);
void TaskQueueInterface_QueueSet3DNull(void* queue, Explosion* ref);
void Explosion_ApplyImpactDecals(Explosion* self);

// src: PC_PDB_2019 0x140fac490
void Explosion::Update(float afDelta)
{
    if (!Explosion_CheckInit3D(this))
        return;

    if (fAge >= fBuildTime && !uiFlags.bit1())
    {
        VTable* vt = *(VTable**)this;
        ((void(__cdecl*)(Explosion*))vt->slots[0x640 / 8])(this);
    }

    void* light = spLight;
    ++iFrameCount;
    if (light)
    {
        void* holder = *(void**)((char*)this + 0xe0);
        void* data = *(void**)((char*)holder + 0xd8);
        float value = fAge * 2.0f / f3dLifetime;
        value = *(float*)DAT_142c48d60 - value;
        value *= *(float*)((char*)data + 0x180);
        float stored = 0.0f;
        if (value >= 0.0f)
            stored = value;
        *(float*)((char*)light + 0x144) = stored;
    }

    if (!uiFlags.bit9())
        Explosion_UpdateAudioLifetime(this);

    float age = fAge;
    float audio = fAudioLifetime;
    float limit = f3dLifetime > audio ? f3dLifetime : audio;
    if (age > limit)
    {
        if (!refrFlags.bit5())
        {
            TaskQueueInterface_QueueSet3DNull(*(void**)TaskQueueInterface_pInstance, this);
            VTable* vt = *(VTable**)this;
            ((void(__cdecl*)(Explosion*, bool))vt->slots[0x140 / 8])(this, true);
        }
    }
    else
    {
        Explosion_ApplyImpactDecals(this);
    }
    fAge += afDelta;
}
}   // namespace f4m_140fac490

// @f4 0x140fac5c0
// Explosion::GetExplosionBase   explosion.cpp:2473
namespace f4m_140fac5d0 {
// Explosion_GetExplosionBase: qword field getter at far offset 0xe0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Explosion_GetExplosionBase(void* self) { return *(long long*)((char*)self + 0xe0); }
}   // namespace f4m_140fac5d0

// @f4 0x140fac5d0
// Explosion::GetAllowPromoteToPersistent   explosion.cpp:2479
namespace f4m_140fac5e0 {
class ChainExplosion;

bool Explosion_GetAllowPromoteToPersistent(const ChainExplosion*)
{
    return false;
}
}   // namespace f4m_140fac5e0

// @f4 0x140fac5e0
// Explosion::IsExplosion   explosion.cpp:596
namespace f4m_140fac5f0 {
class ChainExplosion;

ChainExplosion* Explosion_IsExplosion(ChainExplosion* self)
{
    return self;
}
}   // namespace f4m_140fac5f0

// @f4 0x140fac5f0
// Explosion::IsExplosion   explosion.cpp:602
namespace f4m_140fac600 {
class ChainExplosion;

ChainExplosion* Explosion_IsExplosion_2(ChainExplosion* self)
{
    return self;
}
}   // namespace f4m_140fac600

// @f4 0x140fac600
// Explosion::IsDistant   explosion.cpp:608
namespace f4m_140fac610 {
struct FUN_140fac610_Data
{
    uint8_t  unk00[0x10];
    uint32_t unkLow : 13; // 0x10
    uint32_t bit13 : 1;
    uint32_t unkHigh : 18;
    bool IsBit13() const { return bit13 ? true : false; }
};

// Reasoned: whether there is no data (0xb8) or its bit 13 is set.
struct FUN_140fac610_Owner
{
    bool Explosion_IsDistant() const;

    uint8_t             unk00[0xb8];
    FUN_140fac610_Data* data; // 0xb8
};

bool FUN_140fac610_Owner::Explosion_IsDistant() const
{
    if (!data || data->IsBit13())
        return true;
    return false;
}
}   // namespace f4m_140fac610

// @f4 0x140fac630
// Explosion::SaveGame   explosion.cpp:2282
namespace f4m_140fac640 {
class BGSSaveFormBuffer;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad30[0x110 - 0x30];
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class __declspec(align(16)) NiPoint3A
{
public:
    float x, y, z, w;
};

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveData(const NiPoint3A* apData, uint32_t auiSize, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019 (MagicCaster; vtable slots from the code)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, writes the caster to the save)
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class NonActorMagicCaster : public BSExtraData, public MagicCaster
{
};

// src: PC_PDB_2019 (ActorCause; layout from the code)
class ActorCause
{
public:
    uint8_t pad00[0x10];
    uint32_t uiActorCauseID;    // 10  src: reasoned name
};

// src: symbol map (BSTSmartPointerGamebryoRefCount)
struct BSTSmartPointerGamebryoRefCount
{
};

// src: symbol map (BSTSmartPointer<T, RefManager>)
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

class TESObjectWEAP;

// src: PC_PDB_2019
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, ObjectRefHandle ahOwner) const;

    TESForm* pObject;           // 00
    void* spInstanceData;       // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PC_PDB_2019
class Explosion : public TESObjectREFR
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t Collector[0x520 - 0x110];                                           // 110
    void* hExplosionDBHandle;                                                   // 520
    float fAge;                                                                 // 528
    float f3dLifetime;                                                          // 52c
    float fAudioLifetime;                                                       // 530
    float fBuildTime;                                                           // 534
    float fInnerRadius;                                                         // 538
    float fOuterRadius;                                                         // 53c
    float fImageSpaceRadius;                                                    // 540
    float fDamageMult;                                                          // 544
    uint8_t TargetList[0x10];                                                   // 548
    uint8_t SoundHandleA[0x588 - 0x558];                                        // 558
    void* spLight;                                                              // 588
    ObjectRefHandle hOwner;                                                     // 590
    ObjectRefHandle hExplodedRef;                                               // 594
    ObjectRefHandle hCreatedRef;                                                // 598
    BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> spActorCause;  // 5a0
    NonActorMagicCaster* pCaster;                                               // 5a8
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;                             // 5b0
    int32_t iFrameCount;                                                        // 5c0
    NiPoint3A ClosestPoint;                                                     // 5d0
    NiPoint3A ClosestPointNormal;                                               // 5e0
    float fCalculatedDamage;                                                    // 5f0
    float fScale;                                                               // 5f4
    uint32_t uiFlags;                                                           // 5f8
};

// src: PC_PDB_2019 0x140fac640
void Explosion::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESObjectREFR::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fAge);
    apSaveGameBuffer->Write(f3dLifetime);
    apSaveGameBuffer->Write(fInnerRadius);
    apSaveGameBuffer->Write(fOuterRadius);
    apSaveGameBuffer->Write(fImageSpaceRadius);
    apSaveGameBuffer->Write(uiFlags);
    apSaveGameBuffer->Write(iFrameCount);
    apSaveGameBuffer->Write(fBuildTime);
    apSaveGameBuffer->Write(fDamageMult);
    apSaveGameBuffer->SaveData(&ClosestPoint, sizeof(NiPoint3A), 0);
    apSaveGameBuffer->SaveData(&ClosestPointNormal, sizeof(NiPoint3A), 0);
    apSaveGameBuffer->Write(fCalculatedDamage);
    HandlePointer<TESObjectREFR> spowner = LookupHandle(hOwner);
    apSaveGameBuffer->SaveFormID(spowner.m_pointer, 0);
    if (spowner.m_pointer)
        spowner.m_pointer->DecRefHandle();
    HandlePointer<TESObjectREFR> spexplodedRef = LookupHandle(hExplodedRef);
    apSaveGameBuffer->SaveFormID(spexplodedRef.m_pointer, 0);
    if (spexplodedRef.m_pointer)
        spexplodedRef.m_pointer->DecRefHandle();
    HandlePointer<TESObjectREFR> spcreatedRef = LookupHandle(hCreatedRef);
    apSaveGameBuffer->SaveFormID(spcreatedRef.m_pointer, 0);
    if (spcreatedRef.m_pointer)
        spcreatedRef.m_pointer->DecRefHandle();
    WeaponSource.SaveGame(apSaveGameBuffer, hOwner);
    apSaveGameBuffer->Write(fScale);
    const int32_t iactorCauseID = spActorCause.m_pointer ? spActorCause.m_pointer->uiActorCauseID : -1;
    apSaveGameBuffer->Write(iactorCauseID);
    const bool bhasCaster = pCaster != 0;
    apSaveGameBuffer->Write(bhasCaster);
    if (bhasCaster)
        pCaster->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140fac640

// @f4 0x140facd10
// Explosion::InitLoadGame   explosion.cpp:2375
namespace f4m_140facd20 {
// The object queried for the flag word at +0x10.  src: reasoned name
struct FlagSource {
    char pad00[0x10];
    uint32_t m_uiFlags;   // +0x10
};

// The step object: a flag source at +0xb8 and the tail dispatch at vtable
// slot 0x630.  src: reasoned name
class StepBase;

class StepVtable
{
public:
    void* m_apSlots[0xc6];                    // 0x000..0x62f
    void (*m_pfnDispatch)(StepBase* pSelf);   // 0x630
};

class StepBase
{
public:
    StepVtable* m_pVtable;                    // +0x00
    char pad08[0xb0];                         // +0x08
    FlagSource* m_pFlags;                     // +0xb8
};

// The step's per-frame update.  src: reasoned name
extern "C" void TESObjectREFR_InitLoadGame(StepBase* pSelf);

// Runs the base update, then dispatches unless the object's bit 13 is clear.
// src: reasoned name
void Explosion_InitLoadGame(StepBase* pSelf)
{
    TESObjectREFR_InitLoadGame(pSelf);

    FlagSource* pFlags = pSelf->m_pFlags;
    if (pFlags != NULL)
    {
        uint8_t uiBit = (uint8_t)(pFlags->m_uiFlags >> 0x0d) & 1;
        if (uiBit == 0)
            return;
    }

    pSelf->m_pVtable->m_pfnDispatch(pSelf);
}
}   // namespace f4m_140facd20

// @f4 0x140facd60
// Explosion::FinishLoadGame   explosion.cpp:2386
namespace f4m_140facd70 {
extern void* DAT_145a6ad70;
void TESObjectREFR_FinishLoadGame(void*);
void Explosion_Manager_Add(void*, void*);

void Explosion_FinishLoadGame(void* apArg1)
{
    TESObjectREFR_FinishLoadGame(apArg1);
    Explosion_Manager_Add(DAT_145a6ad70, apArg1);
}
}   // namespace f4m_140facd70

// @f4 0x140facd90
// Explosion::Revert   explosion.cpp:2394
namespace f4m_140facda0 {
extern __declspec(thread) uint32_t etMemContextS;
struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
  uint32_t saved;
};

struct NiPoint3 {
  float x, y, z;
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
extern NiPoint3 NiPoint3_ZERO;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, uint32_t *apuiInitFence) throw();
inline void MemoryFree(void *apMem) throw() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  DAT_1438cc980.Deallocate(apMem, false);
}

extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();
extern void BSSimpleList_RemoveAll(void *self, void *apDeallocateFn, void *apArg) throw();

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~BSTArray() throw() {
    if (data) {
      BSTArrayHeapAllocator::Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};

class ActorCause {
public:
  void DecRefCount() throw();
};

template <class T> class BSTSmartPointer {
public:
  T *ptr;
  void reset() throw() {
    if (ptr) {
      T *old = ptr;
      ptr = 0;
      old->DecRefCount();
    }
  }
};

class BGSLoadFormBuffer;

class TESObjectREFR {
public:
  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer) throw();
  char refData[0x110 - 8];
};

class Explosion : public TESObjectREFR {
public:
  class ExplodedLimb;
  class ExplosionTarget {
  public:
    uint32_t hRef;
    uint32_t uiFlags;
    float fHitFromExplosionSqrLen;
    BSTArray<ExplodedLimb> LimbArray;
    static void operator delete(void *apMem) throw() { MemoryFree(apMem); }
  };

  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);

  char explosionData[0x544 - 0x110];
  float fDamageMult;
  BSSimpleList<ExplosionTarget *> TargetList;
  char sounds[0x5a0 - 0x558];
  BSTSmartPointer<ActorCause> spActorCause;
  char sourceData[0x5d0 - 0x5a8];
  NiPoint3A ClosestPoint;
  NiPoint3A ClosestPointNormal;
  float fCalculatedDamage;
  float fScale;
  uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140facda0
void Explosion::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
  ScopedMemoryContext context(0x5d);
  TESObjectREFR::Revert(apLoadGameBuffer);
  uiFlags = 0;
  spActorCause.reset();
  fDamageMult = 1.0f;
  ClosestPoint = NiPoint3_ZERO;
  ClosestPointNormal = NiPoint3_ZERO;
  while (TargetList.m_pkNext || TargetList.m_item) {
    delete TargetList.m_item;
    BSSimpleList<ExplosionTarget *> *pNext = TargetList.m_pkNext;
    if (pNext) {
      TargetList.m_pkNext = pNext->m_pkNext;
      TargetList.m_item = pNext->m_item;
      pNext->m_pkNext = 0;
      BSSimpleList_RemoveAll(pNext, 0, 0);
      MemoryFree(pNext);
    } else {
      TargetList.m_item = 0;
    }
  }
}
}   // namespace f4m_140facda0

// @f4 0x140fad0c0
// Explosion::GetOwnerActor   explosion.cpp:2486
namespace f4m_140fad0d0 {
struct Object_140fad0d0;
struct Object2_140fad0d0;
struct Object3_140fad0d0;

struct Object_140fad0d0
{
    uint8_t pad0[0x590];
    unsigned char m590; // +0x590
};

struct Object2_140fad0d0
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
};

struct Object3_140fad0d0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


extern "C" void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);

// src: PC_PDB_2019 0x140fad0d0
void* Explosion_GetOwnerActor(Object_140fad0d0* apArg1)
{
    Object2_140fad0d0* tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&apArg1->m590, &tmp);
    Object2_140fad0d0* value6;
    if (tmp != 0)
    {
        Object3_140fad0d0* sub = (Object3_140fad0d0*)&tmp->m20;
        value6 = (tmp->m1a == 0x41 ? tmp : 0);
        long result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    else
    {
        value6 = 0;
    }
    return value6;
}
}   // namespace f4m_140fad0d0

// @f4 0x140fad120
// Explosion::GetActorCause   explosion.cpp:2482
namespace f4m_140fad130 {
// Explosion_GetActorCause: qword field getter at far offset 0x5a0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Explosion_GetActorCause(void* self) { return *(long long*)((char*)self + 0x5a0); }
}   // namespace f4m_140fad130

// @f4 0x140fad1f0
// Explosion::FindTargets   explosion.cpp:1337
namespace f4m_140fad200 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS

namespace DirectX {
struct XMVECTORI32 {
    union {
        int32_t i[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
}

extern float fBS2HkScaleSC_f;
extern __m128 DAT_143828470;
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 vHk2BSScaleSC_f, vBS2HkScaleSC_f;

class NiAVObject;

class __declspec(align(16)) NiPoint3A {
public:
    float x, y, z;
    NiPoint3A() {}
    NiPoint3A(const __m128& v) { _mm_store_ps(&x, v); }
    hkVector4f ToHk() const { hkVector4f r; r.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), vBS2HkScaleSC_f), DirectX::g_XMMask3); return r; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    __m128 get() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
    float SqrLength() const
    {
        __m128 v = *this;
        __m128 vDot = _mm_mul_ps(v, v);
        __m128 vTemp = _mm_shuffle_ps(vDot, vDot, 0x99);
        vDot = _mm_add_ss(vDot, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
        vDot = _mm_add_ss(vDot, vTemp);
        return _mm_cvtss_f32(vDot);
    }
};


class TESObjectCELL;
class hknpBSWorld;
class bhkWorld {
public:
    uint8_t pad00[0x60];
    hknpBSWorld* spWorldNP;
};
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct hknpThreadSafetyCheck {
    uint8_t pad00[0x690];
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
    class ReadAccessor {
    public:
        hknpThreadSafetyCheck* m_check;
        ReadAccessor(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
        ~ReadAccessor() { m_check->releaseReadAccess(); }
    };
};

struct hknpClosestPointsQuery {
    void* filter;
    uint16_t u08;
    uint32_t u0c;
    uint64_t u10;
    uint8_t u18;
    void* shape;
    float u28;   // Q14: a float field cleared with 0.0f; it keeps the 0.0f constant in a saved register
    uint64_t u30;
};

struct hknpQueryResult {
    __m128 a;
    __m128 b;
    uint32_t fraction;
    uint32_t c24;
    uint32_t c28;
    uint16_t c2c;
    uint32_t c30;
    uint32_t c34;
    uint64_t c38;
    int bodyId;
    uint16_t c44;
    uint32_t c48;
    uint32_t c4c;
    uint64_t c50;
    uint64_t c58;
};

class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    int m08;
    __m128 aabb;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    hknpQueryResult* hits;
    int numHits;
    int capacity;
    hknpQueryResult storage[10];
    virtual void vc1();
    virtual void vc2();
    virtual void vc3();
    virtual void vc4();
    virtual int getNumHits();
    virtual hknpQueryResult* getHits();
    void sortHits();
};
class hknpBSWorld;
class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector {
public:
    void registerAsLatentCollector(hknpBSWorld& world);
};
class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector {
public:
    
    void SetCenter(const hkVector4f& center);
};

class hknpShape : public hkReferencedObject {
public:
    uint32_t flags;
    float convexRadius;
    uint64_t userData;
    void* properties;
    uint64_t unk28;
    hknpShape(float r)
    {
        properties = 0;
        flags = 0x1000111;
        userData = 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    uint32_t vertices;
    uint32_t unk34;
    uint64_t unk38;
    hkVector4f vertexBlock[4];
    hknpConvexShape(float r) : hknpShape(r)
    {
        vertices = 0x100004;
        convexRadius = r;
    }
};

class hknpSphereShape : public hknpConvexShape {
public:
    hknpSphereShape(const hkVector4f& center, float r) : hknpConvexShape(r)
    {
        vertexBlock[0] = center; vertexBlock[0].setInt24W(0);
        vertexBlock[1] = center; vertexBlock[1].setInt24W(0);
        vertexBlock[2] = center; vertexBlock[2].setInt24W(0);
        vertexBlock[3] = center; vertexBlock[3].setInt24W(0);
    }
    ~hknpSphereShape();
};

class hknpWorld {
public:
    uint8_t pad00[0x150];
    struct Holder {
        uint8_t pad00[0x5e8];
        void* shape;
    }* holder;
    uint8_t pad158[0x538];
    hknpThreadSafetyCheck check;
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& xf, hknpCollisionQueryCollector* c) const throw();
    void* getShape()
    {
        hknpThreadSafetyCheck::ReadAccessor accessor(check);
        return holder->shape;
    }
};
class hknpBSWorld : public hknpWorld {};

void hknpBSWorld_markForRead(hknpBSWorld* w) throw();
void hknpBSWorld_unmarkForRead(hknpBSWorld* w) throw();
void hknpBSWorld_unmarkForWrite(hknpBSWorld* w) throw();

struct hknpBodyId { unsigned value; };
class bhkNPCollisionObject {
public:
    char objectState[0x10];
    NiAVObject* sceneObject;
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* world, const hknpBodyId& id);
    bool IsTrigger() const;
    bool IsBodyStaticOrKeyframed() const;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long count;
    void Release() throw() {
        unsigned remaining = _InterlockedDecrement(&count);
        if (!(remaining & 0x3ff)) DeleteThis();
    }
    void AddRef() throw() { _InterlockedIncrement(&count); }
};

class TESObjectREFR;
class Actor;
class Explosion;
class CollisionShapeObj { public: char pad[0xa0]; NiPoint3A location; };
class TESForm {
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual CollisionShapeObj* GetCollisionShape();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void FindTargets();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual bool IsTargetable(Actor* target);
    virtual void vf245();
    char formHeader[0x12];
    unsigned char formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    uint8_t padc0[0xd0 - 0xc0];
    NiPoint3A location;
    uint8_t pade0[0x110 - 0xe0];
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObj) throw();
};

class Actor : public TESObjectREFR {
public:
    uint8_t pad110[0x300 - 0x110];
    void* unk300;
    bool GetGhost() const;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* ptr;
    SmartPtr_14000ac90() : ptr(0) {}
    
};
bool ResolveHandle_14000ac90(const unsigned* handle, SmartPtr_14000ac90& out) throw();


extern TESObjectREFR* pPlayer;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;


class Explosion : public TESObjectREFR {
public:
    hknpClosestUniqueBodyIdHitCollector collector;
    uint8_t pad53c[0x53c - 0x110 - sizeof(hknpClosestUniqueBodyIdHitCollector)];
    float radius;
    uint8_t pad540[0x590 - 0x540];
    unsigned hExplodedRef;
    uint8_t pad594[0x5f8 - 0x594];
    unsigned flags;
    class ExplosionTarget { public:
        uint32_t unk00;
        uint32_t bFlag0 : 1;
        uint32_t bFlag1 : 1;
        uint32_t bFlag2 : 1;
        uint32_t bProcessed : 1;
        bool IsProcessed() const { return bProcessed; }
    };
    virtual void FindTargets();
    ExplosionTarget* AddTarget(TESObjectREFR* apRef, bool abFirst, bool abBodyFlag, float afDistance);
    float GetDamage();
};







extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;


class WorldReadLocker {
public:
    hknpBSWorld* pWorld;
    int iMode;
    WorldReadLocker(bhkWorld* apWorld)
    {
        iMode = 0;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
                hknpBSWorld_markForRead(pWorld);
        }
        else
        {
            iMode = 2;
            pWorld = 0;
        }
    }
    ~WorldReadLocker()
    {
        if (pWorld)
        {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
};

struct FindTargetsVisitor {
    Actor** ppactor;
    hknpSphereShape** ppquerySphere;
    hknpClosestPointsQuery* pquery;
    hknpBSWorld** ppphysicsWorld;
    hkTransformf* pqueryTransf;
    Explosion* pexplosion;
    Explosion::ExplosionTarget** pptargetEntry;
};
void BSVisit_TraverseScenegraphNPCollision(NiAVObject* apNode, FindTargetsVisitor& arVisitor);

// src: PC_PDB_2019 0x140fad200
void Explosion::FindTargets()
{
    hkTransformf queryTransf;
    hknpClosestPointsQuery query;
    __declspec(align(16)) char shapeBuffer[0x100];
    hknpBSWorld* pphysicsWorld;
    NiPoint3A locationNi;
    hknpSphereShape* pquerySphere;
    hkVector4f location;

    Explosion::ExplosionTarget* pplayerEntry = AddTarget(pPlayer, false, true, (pPlayer->location - this->location).SqrLength());

    Actor* powner;
    {
        SmartPtr_14000ac90 spexp;
        ResolveHandle_14000ac90(&hExplodedRef, spexp);
        powner = 0;
        if (spexp.ptr)
        {
            if (spexp.ptr->formType == 0x41)
                powner = static_cast<Actor*>(spexp.ptr);
            spexp.ptr->Release();
        }
    }

    CollisionShapeObj* pcol = GetCollisionShape();
    const NiPoint3A* ploc = pcol ? &pcol->location : &this->location;
    locationNi.x = ploc->x;
    locationNi.y = ploc->y;
    locationNi.z = ploc->z;
    location = locationNi.ToHk();
    collector.SetCenter(location);

    hknpSphereShape* psphere = new (shapeBuffer) hknpSphereShape(hkVector4f::getZero(), fBS2HkScaleSC_f * radius);
    psphere->setMemorySizeAndFlags(0);
    pquerySphere = psphere;

    // Q14: query fields are filled in this order to give the original store order
    query.u08 = 0xffff;
    query.u0c = 0;
    query.u10 = 0;
    query.filter = 0;
    query.u18 = 0;
    query.u28 = 0.0f;
    query.shape = psphere;
    query.u30 = 0;

    bhkWorld* phavokWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    if (phavokWorld)
        pphysicsWorld = phavokWorld->spWorldNP;
    else
        pphysicsWorld = 0;

    queryTransf.setIdentity();

    if (pphysicsWorld)
    {
        query.u0c = 0x6002d;
        query.filter = pphysicsWorld->getShape();
        queryTransf.getTranslation() = location;
        {
            WorldReadLocker locker(pParentCell->GetHavokWorld());
            pphysicsWorld->getClosestPoints(query, queryTransf, &collector);
        }
        collector.sortHits();
        collector.registerAsLatentCollector(*phavokWorld->spWorldNP);
    }

    for (int i = 0; i < collector.getNumHits(); ++i)
    {
        const hknpQueryResult& hit = collector.getHits()[i];
        hknpBodyId bodyId;
        bodyId.value = hit.bodyId;
        bhkNPCollisionObject* pcolObj = bhkNPCollisionObject::Getbhk(pphysicsWorld, bodyId);
        NiAVObject* pnode = pcolObj ? pcolObj->sceneObject : 0;
        TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pnode);
        if (pref)
        {
            pref->AddRef();
            Actor* pactor = pref->formType == 0x41 ? static_cast<Actor*>(pref) : 0;
            if (!pactor || (!pactor->GetGhost() && (!powner || powner->IsTargetable(pactor))))
            {
                bool bbodyFlag = (pcolObj && !pcolObj->IsTrigger()) ? !pcolObj->IsBodyStaticOrKeyframed() : false;
                Explosion::ExplosionTarget* ptargetEntry = 0;
                bool bvalid = true;
                if (pref != pPlayer && pref != powner)
                {
                    NiPoint3A hitLocation(_mm_mul_ps(_mm_load_ps(reinterpret_cast<const float*>(&hit)), vHk2BSScaleSC_f));
                    ptargetEntry = AddTarget(pref, false, bbodyFlag, (hitLocation - this->location).SqrLength());
                }
                else if (pref == TESObjectREFR_pPlayerRefr)
                    ptargetEntry = pplayerEntry;
                else
                    bvalid = false;
                if (bvalid && ptargetEntry && !ptargetEntry->IsProcessed() && pactor && pactor->unk300 && GetDamage() > 0.0f)
                {
                    FindTargetsVisitor visitor = { &pactor, &pquerySphere, &query, &pphysicsWorld, &queryTransf, this, &ptargetEntry };
                    BSVisit_TraverseScenegraphNPCollision(pnode, visitor);
                    ptargetEntry->bProcessed = 1;
                }
            }
            pref->Release();
        }
    }
    flags |= 2;
}
}   // namespace f4m_140fad200

// @f4 0x140faf900
// Explosion::PushActor   explosion.cpp:1800
namespace f4m_140faf910 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
};

void AIProcess_KnockExplosion(unsigned __int64, Arg1*, void*, float);

void Explosion_PushActor(Object* apThis, Arg1* apArg1, float afArg2)
{
	if (apArg1)
	{
	unsigned __int64 v0 = apArg1->u300;
	if (v0)
	{
	if (afArg2 > 0.15f)
	{
	AIProcess_KnockExplosion(v0, apArg1, &apThis->kd0, 0.0f);
	return;
	}
	}
	}
}
}   // namespace f4m_140faf910

// @f4 0x140faf940
// Explosion::AddSound   explosion.cpp:1898
namespace f4m_140faf950 {
extern const unsigned char DAT_142c62ea8[];

struct NiAVObject {
    char pad[0xa0];
    NiPoint3 position;  // 0xa0
};
struct BGSSoundDescriptorForm;
struct BSISoundDescriptor;

// A sound handle: id, assumed-success flag and state.  src: PDB 1.10.155
struct BSSoundHandle {
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

struct TESObjectREFR {
    char vftable[8];
};

// The 31-bit allocation size and the internal-buffer flag.  src: PDB 1.10.155
struct SmallArrayCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
};

// The allocator callback handed to AddUninitialized.  src: PDB 1.10.155
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;

    explicit AllocatorFunctor(void* a) : vftable(DAT_142c62ea8), allocator(a) {}
};

// BSTSmallArray<BSSoundHandle, 4> as embedded in an Explosion.  src: PDB 1.10.155
struct SoundHandleArray {
    SmallArrayCore core;   // 0x00
    char pad0[4];          // 0x04
    void* buffer;          // 0x08
    char pad1[0x18];       // 0x10
    BSTArrayBase base;     // 0x28
};

struct Explosion : TESObjectREFR {
    char pad[0x550];
    SoundHandleArray SoundHandleA;  // 0x558
};

extern "C" void* TESObjectREFR_Get3D(void* object);
extern "C" void* BSAudioManager_QInstance();
extern "C" float BSAudioManager_GetListenerDistance(void* manager, const void* point);
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* array, void* functor, unsigned int capacity, unsigned int itemSize);
extern "C" void BSAudioManager_GetSoundHandle(void* manager, void* handle, const void* descriptor, float distance, unsigned int flags, void* extra);
extern "C" bool BSSoundHandle_IsValid(void* handle);
extern "C" void BSSoundHandle_SetObjectToFollow(void* handle, void* object);
extern "C" void BSSoundHandle_Play(void* handle);

// Explosion::AddSound  // src: PC_PDB_2019 0x140faf950
bool Explosion_AddSound(Explosion* self, const BGSSoundDescriptorForm& arSound)
{
    NiAVObject* object3D = (NiAVObject*)TESObjectREFR_Get3D(self);
    float listenerDistance;
    if (object3D != nullptr) {
        const NiPoint3* point = &object3D->position;
        listenerDistance = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), point);
    } else {
        listenerDistance = 0.0f;
    }

    BSSoundHandle newHandle;
    newHandle.iSoundID = 0xFFFFFFFF;
    newHandle.bAssumeSuccess = false;
    newHandle.eState = 0;

    const BGSSoundDescriptorForm* sound = &arSound;
    if (sound != nullptr)
        sound = (const BGSSoundDescriptorForm*)((const char*)sound + 0x20);

    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), &newHandle, sound, listenerDistance, 0x10, nullptr);

    bool isValid = BSSoundHandle_IsValid(&newHandle);
    if (isValid) {
        if (object3D != nullptr)
            BSSoundHandle_SetObjectToFollow(&newHandle, object3D);
        BSSoundHandle_Play(&newHandle);

        SoundHandleArray* array = &self->SoundHandleA;
        AllocatorFunctor functor(array);
        unsigned int index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->core.uiAllocSize, 8);
        if (index != 0xFFFFFFFFu) {
            BSSoundHandle* buffer;
            if (array->core.uiUsingInternalBuffer)
                buffer = (BSSoundHandle*)&array->buffer;
            else
                buffer = (BSSoundHandle*)array->buffer;
            BSSoundHandle* slot = buffer + (unsigned __int64)index;
            if (slot != nullptr)
                *slot = newHandle;
        }
    }
    return isValid;
}
}   // namespace f4m_140faf950

// @f4 0x140fafa80
// Explosion::StartSounds   explosion.cpp:1928
namespace f4m_140fafa90 {
struct Unk140fafa90Object;

struct Unk140fafa90Pair
{
    void* first;   // 0xE0
    void* second;  // 0xE8
};

struct Unk140fafa90Owner
{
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    Unk140fafa90Pair pair;  // 0xE0
};

extern Unk140fafa90Owner* pWaterExplosion;

void Explosion_StopSounds(Unk140fafa90Object* self);
bool Explosion_AddSound(Unk140fafa90Object* self, void* entry);

struct Unk140fafa90Object
{
    bool Explosion_StartSounds();

    bool HasFlag20() const { return (flags >> 5) & 1; }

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    void* unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    Unk140fafa90Owner* owner;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint32_t flags;
};

bool Unk140fafa90Object::Explosion_StartSounds()
{
    Explosion_StopSounds(this);
    bool found = false;
    if (owner)
    {
        void* first = owner->pair.first;
        void* second = owner->pair.second;
        found = first && Explosion_AddSound(this, first);
        found = (second && Explosion_AddSound(this, second)) || found;
    }
    if (unkB8 && HasFlag20() && pWaterExplosion)
    {
        void* first = pWaterExplosion->pair.first;
        void* second = pWaterExplosion->pair.second;
        found = (first && Explosion_AddSound(this, first)) || found;
        found = (second && Explosion_AddSound(this, second)) || found;
    }
    return found;
}
}   // namespace f4m_140fafa90

// @f4 0x140fafb90
// Explosion::StopSounds   explosion.cpp:1958
namespace f4m_140fafba0 {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Stop(void* self);

struct Cls_140fafba0 {
    uint8_t unk00[0x558];
    uint32_t flags;
    uint8_t unk55c[4];
    void* data;
    uint8_t unk568[0x18];
    uint32_t count;
};

extern "C" void Explosion_StopSounds(Cls_140fafba0* self)
{
    uint32_t eax = self->count;
    void* rbx;
    if (eax == 0) {
        rbx = nullptr;
    } else if (self->flags & 0x80000000U) {
        rbx = &self->data;
    } else {
        rbx = self->data;
    }
    void* rdi = nullptr;
    if (eax != 0) {
        void* rcx;
        if (self->flags & 0x80000000U) {
            rcx = &self->data;
        } else {
            rcx = self->data;
        }
        rdi = reinterpret_cast<uint8_t*>(rcx) + static_cast<uint64_t>(eax) * 8;
    }
    if (rbx != rdi) {
        do {
            if (BSSoundHandle_IsValid(rbx)) {
                BSSoundHandle_Stop(rbx);
            }
            rbx = reinterpret_cast<uint8_t*>(rbx) + 8;
        } while (rbx != rdi);
    }
}
}   // namespace f4m_140fafba0

// @f4 0x140fafc20
// Explosion::UpdateAudioLifetime   explosion.cpp:1970
namespace f4m_140fafc30 {
struct TrackedItem;

// Small array of item pointers: up to four inline (flag bit 31 set), otherwise on the heap.
struct ItemSmallArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        TrackedItem** heapItems;
        TrackedItem* localItems[4];
    };                  // 0x08
    uint32_t size;      // 0x28

    TrackedItem** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
    TrackedItem** begin() { return size == 0 ? 0 : data(); }
    TrackedItem** end() { return size == 0 ? 0 : data() + size; }
};

// Visitor that clears allValid when an item fails.
struct ValidityVisitor
{
    bool* allValid;
};

// Owner of the tracked items and the timing derived from them.
struct ItemTracker
{
    uint8_t headerData[0x528];
    float baseDelay;          // 0x528
    uint8_t pad52c[4];
    float delay;              // 0x530
    uint8_t pad534[0x24];
    ItemSmallArray items;     // 0x558
    uint8_t pad588[0x70];
    uint32_t flags;           // 0x5f8
};

void BSTArray_ForEach(ItemSmallArray* items, ValidityVisitor* visitor);
uint64_t BSSoundHandle_GetDuration(TrackedItem* const* item);

// When every item is valid, marks the tracker ready and sets the delay from the longest item time (in ms).
void Explosion_UpdateAudioLifetime(ItemTracker* tracker)
{
    bool allValid = true;
    ValidityVisitor visitor = { &allValid };
    BSTArray_ForEach(&tracker->items, &visitor);
    if (allValid)
    {
        tracker->flags |= 0x200;
        uint64_t longest = 0;
        TrackedItem** item = tracker->items.begin();
        TrackedItem** end = tracker->items.end();
        for (; item != end; ++item)
        {
            if (BSSoundHandle_GetDuration(item) > longest)
                longest = BSSoundHandle_GetDuration(item);
        }
        tracker->delay = (float)longest * 0.001f + tracker->baseDelay;
    }
}
}   // namespace f4m_140fafc30

// @f4 0x140fafe60
// Explosion::DetachLight   explosion.cpp:2013
namespace f4m_140fafe70 {
// A reference-counted scene object (refcount after the vtable, deleted through DeleteThis).
class SharedSceneObject
{
public:
    virtual ~SharedSceneObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SceneObjectOwner {
    uint8_t unknown000[0x588];
    SharedSceneObject* attachedObject;
};

extern void* BSShaderManager_St;
void ShadowSceneNode_RemoveLight(void* manager, SharedSceneObject* object);

// src: reasoned name (unregisters the attached object from its manager and drops the owner's reference)
void Explosion_DetachLight(SceneObjectOwner* owner)
{
    if (owner->attachedObject) {
        ShadowSceneNode_RemoveLight(BSShaderManager_St, owner->attachedObject);
        SharedSceneObject* object = owner->attachedObject;
        if (object) {
            owner->attachedObject = nullptr;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                object->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_140fafe70

// @f4 0x140fafec0
// Explosion::GetAffectedLimbArray   explosion.cpp:2071
namespace f4m_140fafed0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct BSPointerHandle {
    uint32_t iBits;
};

extern "C" {
extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle_2(BSPointerHandle* ahTarget, TESObjectREFR* apTarget);
}

class Explosion {
public:
    struct ExplodedLimb {
        uint8_t pad00[0x10];
    };

    struct ExplosionTarget {
        BSPointerHandle hRef;
        uint8_t pad04[0x0c];
        BSTArray<ExplodedLimb, BSTArrayHeapAllocator> LimbArray;
    };

    uint8_t pad00[0x548];
    BSSimpleList<ExplosionTarget*> TargetList;

    BSTArray<ExplodedLimb, BSTArrayHeapAllocator> const* GetAffectedLimbArray(TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x140fafed0
BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> const* Explosion::GetAffectedLimbArray(TESObjectREFR* apTarget)
{
    BSTArray<ExplodedLimb, BSTArrayHeapAllocator>* p_LimbArray = 0;
    BSPointerHandle hTarget;
    if (apTarget != 0 && (apTarget->m_uiRefCount & 0x3FF) == 0) {
        hTarget.iBits = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandle ahTarget;
        BSPointerHandleManagerInterface_CreateHandle_2(&ahTarget, apTarget);
        hTarget = ahTarget;
    }

    BSSimpleList<ExplosionTarget*>* p_TargetList = &TargetList;
    do {
        if (p_TargetList == 0 || (p_TargetList->m_pkNext == 0 && p_TargetList->m_item == 0))
            break;
        ExplosionTarget* m_item = p_TargetList->m_item;
        if (m_item != 0 && m_item->hRef.iBits == hTarget.iBits)
            p_LimbArray = &m_item->LimbArray;
        p_TargetList = p_TargetList->m_pkNext;
    } while (p_LimbArray == 0);

    return p_LimbArray;
}
}   // namespace f4m_140fafed0

// @f4 0x140faff40
// Explosion::GetMagicCaster   explosion.cpp:2468
namespace f4m_140faff50 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x18.  src: reasoned name
struct Part {
    char unknown000[0x18];
    Member member;
};

// An object with an optional part at +0x5a8.  src: reasoned name
struct Owner {
    char unknown000[0x5a8];
    Part* part;

    Member* Explosion_GetMagicCaster() const;
};

// The part's member, or the default when there is no part.
Member* Owner::Explosion_GetMagicCaster() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_140faff50

// @f4 0x140faff60
// Explosion::Release3DRelatedData   explosion.cpp:550
namespace f4m_140faff70 {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct Counted {
    virtual void Unk00();
    virtual void Destroy();
    uint32_t refCount;
};

struct ExplosionRef {
    void** vtable;
    void* unk08;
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
    TESObjectCELL* cell;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4a0;
    void* unk4a8;
    void* unk4b0;
    void* unk4b8;
    void* unk4c0;
    void* unk4c8;
    void* unk4d0;
    void* unk4d8;
    void* unk4e0;
    void* unk4e8;
    void* unk4f0;
    void* unk4f8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    Counted* held;
};

extern void* BSShaderManager_St;
void TESObjectREFR_Release3DRelatedData(ExplosionRef* self);
bool TESObjectREFR_HasAddonFlags(void* p);
void TESObjectREFR_RemoveMasterParticleAddonNodes(void* p);
void ShadowSceneNode_RemoveLight(void* a, void* b);
void Explosion_StopSounds(ExplosionRef* self);
void* TESObjectCELL_GetPortalGraph(TESObjectCELL* cell);
void BSPortalGraph_DetachAlwaysRenderChild(void* a, void* b);
void bhkWorld_RemoveObjects(void* p, bool a, uint32_t b);

void Explosion_Release3DRelatedData(ExplosionRef* self)
{
    TESObjectREFR_Release3DRelatedData(self);
    void* target = ((void* (*)(ExplosionRef*))self->vtable[0x460 / 8])(self);
    if (target) {
        ContextSave context(0x5d);
        void* part = ((void* (*)(void*))(*(void***)target)[4])(target);
        if (part && TESObjectREFR_HasAddonFlags(part))
            TESObjectREFR_RemoveMasterParticleAddonNodes(part);
        if (self->held) {
            ShadowSceneNode_RemoveLight(BSShaderManager_St, self->held);
            if (self->held) {
                Counted* old = self->held;
                self->held = 0;
                uint32_t n = _InterlockedDecrement((long*)&old->refCount);
                if (n == 0)
                    old->Destroy();
            }
        }
        Explosion_StopSounds(self);
        TESObjectCELL* cell = self->cell;
        if (cell) {
            void* thing = TESObjectCELL_GetPortalGraph(cell);
            if (thing)
                BSPortalGraph_DetachAlwaysRenderChild(thing, target);
            if (cell->GetHavokWorld())
                bhkWorld_RemoveObjects(target, true, 0);
        }
        context.Restore();
    }
}
}   // namespace f4m_140faff70

// @f4 0x140fb0500
// Explosion::OnAddCellPerformQueueReference   explosion.cpp:2495
namespace f4m_140fb0510 {
class ChainExplosion;

bool Explosion_OnAddCellPerformQueueReference(const ChainExplosion*)
{
    return false;
}
}   // namespace f4m_140fb0510

// @f4 0x140fb11b0
// <lambda_675214b84f5e0f6442f9eeb8d1fd7b83>::operator()   aiprocess.h:1380
namespace f4m_140fb11c0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_675214b8_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140fb11c0

// @f4 0x140fb11e0
// <lambda_573db4ab40e379ffd129b80503e83eda>::operator()   aiprocess.h:1395
namespace f4m_140fb11f0 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_573db4ab_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_140fb11f0

// @f4 0x140fb1270
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_140fb1280 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_140fb1280 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x140fb1280
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_140fb1280
}   // namespace f4m_140fb1280

// @f4 0x140fb1cd0
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_140fb1ce0 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_140fb1ce0
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_140fb1ce0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_140fb1ce0
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_140fb1ce0* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_140fb1ce0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_140fb1ce0
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_140fb1ce0
{
    Context_140fb1ce0(const Context_140fb1ce0& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_140fb1ce0 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_140fb1ce0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_140fb1ce0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_140fb1ce0* shape,
                         unsigned int key, ChildShape_140fb1ce0* child, void** queryData);
};

struct Walker_140fb1ce0
{
    void* dispatcher;                       // 0x00
    ChildListener_140fb1ce0* listener;      // 0x08
    ChildShape_140fb1ce0* childShape;       // 0x10
};

struct ChildData_140fb1ce0
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_140fb1ce0
{
    ChildData_140fb1ce0 lower;
    ChildData_140fb1ce0 upper;
};

void hknpTriangleShape_setVertices(ChildShape_140fb1ce0* child, ChildData_140fb1ce0* data, ChildData_140fb1ce0* out0,
                   ChildData_140fb1ce0* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_140fb1ce0* walker, Query_140fb1ce0* query, Context_140fb1ce0* context,
                   const Filter_140fb1ce0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_140fb1ce0* walker, const Query_140fb1ce0* query, const Context_140fb1ce0* context,
                   const Filter_140fb1ce0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_140fb1ce0* shape = (Shape_140fb1ce0*)query->shape;
    ChildCollection_140fb1ce0* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_140fb1ce0 data;
        children->GetChild(i, &data);
        ChildShape_140fb1ce0* child = walker->childShape;
        ChildBounds_140fb1ce0 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_140fb1ce0 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_140fb1ce0 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_140fb1ce0

// @f4 0x140fb1f10
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_140fb1f20 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_140fb1f20

// @f4 0x140fb2250
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_140fb2260 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_140fb2260

// @f4 0x140fb34b0
// <lambda_78e2b824b7aa8b00d2e31c2ddd83b124>::operator()   explosion.cpp:1961
namespace f4m_140fb34c0 {
void BSSoundHandle_Stop(void*);
uint8_t BSSoundHandle_IsValid(void*);

uint32_t lambda_78e2b824_op_call(void*, void* object)
{
    if (BSSoundHandle_IsValid(object) != 0) {
        BSSoundHandle_Stop(object);
    }
    return 1;
}
}   // namespace f4m_140fb34c0

// @f4 0x140fb34e0
// <lambda_78e2b824b7aa8b00d2e31c2ddd83b124>::<helper_func_cdecl>   explosion.cpp:1965
namespace f4m_140fb34f0 {
void BSSoundHandle_Stop(void*);
uint8_t BSSoundHandle_IsValid(void*);

uint32_t lambda_78e2b824(void* object)
{
    if (BSSoundHandle_IsValid(object) != 0) {
        BSSoundHandle_Stop(object);
    }
    return 1;
}
}   // namespace f4m_140fb34f0

// @f4 0x140fb3530
// <lambda_6b8bcab96e4a6fe27364a0b74a53b3f9>::operator()   explosion.cpp:1974
namespace f4m_140fb3540 {
bool BSSoundHandle_IsValid(void* o);
bool BSSoundHandle_IsPlaying(void* o);

struct Closure_140fb3540
{
    char* flag;
    bool lambda_6b8bcab9_op_call(void* o);
};

bool Closure_140fb3540::lambda_6b8bcab9_op_call(void* o)
{
    if (BSSoundHandle_IsValid(o) && !BSSoundHandle_IsPlaying(o))
        *flag = 0;
    return *flag != 0;
}
}   // namespace f4m_140fb3540

// @f4 0x140fb3590
// <lambda_6e39fe288679b6553a44bd5a1ed07aa7>::operator()   explosion.cpp:1986
namespace f4m_140fb35a0 {
extern "C" uint64_t BSSoundHandle_GetDuration(void* self);

extern "C" uint32_t lambda_6e39fe28_op_call(void** self, void* arg)
{
    uint64_t v = BSSoundHandle_GetDuration(arg);
    uint64_t* p = static_cast<uint64_t*>(*self);
    if (v > *p) {
        uint64_t v2 = BSSoundHandle_GetDuration(arg);
        *static_cast<uint64_t*>(*self) = v2;
    }
    return 1;
}
}   // namespace f4m_140fb35a0

// @f4 0x140fb35e0
// LimbSortFunction   explosion.cpp:2034
namespace f4m_140fb35f0 {
struct ExplodedLimb
{
    uint64_t unk00, unk08;
    float sortValue;        // 0x10
};

// Sort comparison of the limbs hit by an explosion: smallest value first.
int LimbSortFunction_f(const ExplodedLimb& left, const ExplodedLimb& right)
{
    if (left.sortValue > right.sortValue)
        return 1;
    return right.sortValue > left.sortValue ? -1 : 0;
}
}   // namespace f4m_140fb35f0

// @f4 0x140fb3670
// <lambda_392ac1f480c0c856fd18490c8bfe09c9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fb3680 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_392ac1f4_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140fb3680

// @f4 0x140fb36f0
// <lambda_36d8fdf2d3b3194b13402d76233e4001>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fb3700 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_36d8fdf2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb3700

// @f4 0x140fb3770
// <lambda_e42b8485657861489c2360f965e77ccd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fb3780 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e42b8485_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb3780

// @f4 0x140fb3800
// <lambda_072d4706ea2c60f83f55ba8d5cb763e3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fb3810 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fb3810 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fb3810 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fb3810* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140fb3810* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_072d4706_op_call(void* context, Entry140fb3810** item)
{
    EntryManager140fb3810* manager = DAT_1438ccfd0;
    Entry140fb3810* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fb3810

// @f4 0x140fb3850
// <lambda_072d4706ea2c60f83f55ba8d5cb763e3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fb3860 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_072d4706(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fb3860

// @f4 0x140fb38d0
// <lambda_1d0984552b79b4f7d617a3736fbdb54f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fb38e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1d098455_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fb38e0

// @f4 0x140fb38f0
// <lambda_1d0984552b79b4f7d617a3736fbdb54f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fb3900 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_1d098455(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fb3900

// @f4 0x140fb3940
// <lambda_adc9ff7d4b0aef0bfa7b312f33225818>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fb3950 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fb3950 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fb3950 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fb3950* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140fb3950* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_adc9ff7d_op_call(void* context, Entry140fb3950** item)
{
    EntryManager140fb3950* manager = DAT_1458cd0a0;
    Entry140fb3950* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fb3950

// @f4 0x140fb3990
// <lambda_adc9ff7d4b0aef0bfa7b312f33225818>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fb39a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_adc9ff7d(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fb39a0

// @f4 0x140fb3a50
// <lambda_170040794731642eccede00f7b0e1c10>::operator()   aiprocess.h:1441
namespace f4m_140fb3a60 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_17004079_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fb3a60

// @f4 0x140fb3a90
// <lambda_6c9791baad61a258b8b7f023e65e6a33>::operator()   aiprocess.h:1453
namespace f4m_140fb3aa0 {
void BSTArray_Add_3(void* apArg1);

int lambda_6c9791ba_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_140fb3aa0

// @f4 0x140fb3ad0
// <lambda_4249ffbd3a92db73261fa1a96d0255cb>::operator()   aiprocess.h:1441
namespace f4m_140fb3ae0 {
struct Form_140fb3ae0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fb3ae0
{
    void* unk00;
};

void BSTArray_Add_3(void* collector, Form_140fb3ae0** form);

struct Functor_140fb3ae0
{
    const uint8_t* formType;
    Collector_140fb3ae0** collector;

    uint32_t operator()(Form_140fb3ae0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_3((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_4249ffbd_op_call(Functor_140fb3ae0* self, Form_140fb3ae0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fb3ae0

// @f4 0x140fb3b00
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>   bstarray.inl:641
namespace f4m_140fb3b10 {
// twin propagate: copied from matched 0x140ec9fb0 (byte-identical normalised body), references renamed positionally

// BSTArray_Add: appends a pair of a 32-bit value and a float to a BSTArray.
struct PointerHandle {
    PointerHandle() : value(0) {}
    PointerHandle(const PointerHandle& rhs) : value(rhs.value) {}
    PointerHandle& operator=(const PointerHandle& rhs)
    {
        value = rhs.value;
        return *this;
    }

    uint32_t value;
};

struct ArrayElement {
    ArrayElement(const PointerHandle& a_first, float a_second)
        : first(a_first)
        , second(a_second)
    {
    }

    PointerHandle first;
    float second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

static inline void ConstructElement(ArrayElement* element, PointerHandle a_first, float a_second)
{
    if (element) {
        element->first = a_first;
        element->second = a_second;
    }
}

uint32_t BSTArray_Add(ElementArray* array, const PointerHandle& value, float f)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(ArrayElement));
    if (index != 0xFFFFFFFF) {
        ConstructElement(static_cast<ArrayElement*>(array->allocator.data) + index, value, f);
    }
    return index;
}
}   // namespace f4m_140fb3b10

// @f4 0x140fb3b90
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScr   bstbtree.h:359
namespace f4m_140fb3ba0 {
struct TreeNode;

struct ListNode
{
	uint8_t unk00[0x20];
	ListNode* next;
};

struct NodeContainer
{
	void* vtable;
	int32_t count;
	TreeNode* root;
	ListNode* pending;
};

void BSTBTreePolicy_ClearNode(NodeContainer* container, TreeNode** root, void* context, bool releaseNodes);
void BSTObjectArenaScrapAlloc_Deallocate(NodeContainer* container, ListNode* node);

// Clears the tree, optionally releases the pending node list, then resets the count.
void BSTBTreePolicy_ClearEachImpl(NodeContainer* container, void* context, bool releaseNodes)
{
	BSTBTreePolicy_ClearNode(container, &container->root, context, releaseNodes);
	if (releaseNodes)
	{
		ListNode* node = container->pending;
		while (node)
		{
			ListNode* current = node;
			node = node->next;
			BSTObjectArenaScrapAlloc_Deallocate(container, current);
		}
	}
	container->count = 0;
}
}   // namespace f4m_140fb3ba0

// @f4 0x140fb3bf0
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAl   bstbtree.h:1145
namespace f4m_140fb3c00 {
struct Node;

struct Pool {
  unsigned int field_0x00;
  unsigned int field_0x04;
  unsigned int field_0x08;
  unsigned int used_bytes_0x0c;
  unsigned __int64 field_0x10;
  Node* free_head_0x18;
};

struct Node {
  unsigned __int64 field_0x00;
  unsigned __int64 field_0x08;
  unsigned __int64 field_0x10;
  unsigned __int64 field_0x18;
  Node* children_0x20[9];
  unsigned int count_0x68;
};

void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Node* node);

// Releases the node held in *slot together with its children.
int BSTBTreePolicy_ClearNode(Pool* pool, Node** slot, void* context, bool release) {
  Node* node = *slot;
  if (node != nullptr) {
    unsigned int count = node->count_0x68;
    if (count != 0) {
      Node** cursor = node->children_0x20;
      do {
        BSTBTreePolicy_ClearNode(pool, cursor, context, release);
        ++cursor;
      } while (--count != 0);
      BSTBTreePolicy_ClearNode(pool, cursor, context, release);
    }
    if (release) {
      BSTObjectArenaScrapAlloc_Deallocate(pool, node);
      pool->used_bytes_0x0c -= 8;
      *slot = nullptr;
      return 0;
    }
    node->children_0x20[0] = pool->free_head_0x18;
    node->count_0x68 = 0;
    pool->free_head_0x18 = node;
    *slot = nullptr;
    return 0;
  }
  *slot = nullptr;
  return 0;
}
}   // namespace f4m_140fb3c00

// @f4 0x140fb3d80
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>   bstarray.inl:1366
namespace f4m_140fb3d90 {
class TESObjectREFR;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iBits(arRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arRhs) : Handle(arRhs) {}
};

namespace Explosion
{
    struct Manager
    {
        struct TransientRefData
        {
            BSPointerHandle<TESObjectREFR> hRef;  // 00
            float fTime;                          // 04

            TransientRefData(const BSPointerHandle<TESObjectREFR>& ahRef, float afTime) : hRef(ahRef), fTime(afTime) {}
        };
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() { return static_cast<T*>(Allocator::data); }

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1)
    {
        T* pItem = GetData() + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i, ++pItem)
            new (pItem) T(aP0, aP1);
    }
};

// src: PC_PDB_2019 0x140fb3d90
template void BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR>, float>(
    unsigned int aiStartIndex, unsigned int aiCount, BSPointerHandle<TESObjectREFR> aP0, float aP1);
}   // namespace f4m_140fb3d90

// @f4 0x140fb3e40
// Find<Explosion::ExplodedLimb,<lambda_4d1cf1d91272623d8525e6dd9e2a9be2>,BSTArrayHeapAllocator,Explosion::ExplodedLimb>   bstarrayalg.h:197
namespace f4m_140fb3e50 {
struct Entry { uint8_t unknown0[8]; void* f8; uint8_t unknown10[8]; };
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
struct Key { void* f0; void* f8; };
// Finds the first entry at or after start whose key matches, returning its index or -1.
int Find_f(Arr* arr, Key* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        Entry* e = (Entry*)((char*)arr->data + (size_t)i * 24);
        if (e->f8 == key->f8)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fb3e50

// @f4 0x140fb3e90
// Find<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,Explosion *>,BSTArrayHeapAllocator,Explosion *>   bstarrayalg.h:197
namespace f4m_140fb3ea0 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class Explosion : public TESObjectREFR {};
template<unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle>
struct BSPointerHandle : Handle {
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Explosion, BSUntypedPointerHandle<21,5> > ExplosionHandle;
extern ExplosionHandle BSUntypedPointerHandle_hNull;
extern ExplosionHandle BSPointerHandleManagerInterface_CreateHandle(Explosion* apPtr);

template<class T, class A> struct BSTArray : A, BSTArrayBase {};
static inline ExplosionHandle GetHandle(Explosion* ptr) {
    if (!(ptr->m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_hNull;
    return BSPointerHandleManagerInterface_CreateHandle(ptr);
}
template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(T handle, U ptr) const {
        return (ptr && GetHandle(ptr).value == handle.value) ||
               (!ptr && handle.value == BSUntypedPointerHandle_hNull.value);
    }
};
template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);
typedef ArrayEqualFunctor<ExplosionHandle, Explosion*> ExplosionEqual;
template<>
// src: PC_PDB_2019 0x140fb3ea0
unsigned Find<ExplosionHandle, ExplosionEqual, BSTArrayHeapAllocator, Explosion*>(
    const BSTArray<ExplosionHandle,BSTArrayHeapAllocator>& arArray, Explosion* const& arValue,
    unsigned aiStartIndex, const ExplosionEqual& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i)
        if (arFunctor(static_cast<const ExplosionHandle*>(arArray.data)[i], arValue))
            found = i;
    return found;
}
}   // namespace f4m_140fb3ea0

// @f4 0x140fb3f50
// Find<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> > >,BSTA   bstarrayalg.h:197
namespace f4m_140fb3f60 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4FromIndex_140fb3f60(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140fb3f60

// @f4 0x140fb3fb0
// FindFirstGreaterEqualSorted<Explosion::ExplodedLimb,int __cdecl(Explosion::ExplodedLimb const &,Explosion::ExplodedLimb const &),BSTArrayHeapAllocator,Explosion::ExplodedLimb>   bstarrayalg.inl:262
namespace f4m_140fb3fc0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class TESQuest;
class BGSRefAlias;
class TESPackage;

// src: PC_PDB_2019 BGSRefAliasInstanceData
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

typedef int CompareAliasInstanceData(const BGSRefAliasInstanceData&, const BGSRefAliasInstanceData&);

// src: PC_PDB_2019 0x140fb3fc0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted_140fb3fc0(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted_140fb3fc0<BGSRefAliasInstanceData, CompareAliasInstanceData,
    BSTArrayHeapAllocator, BGSRefAliasInstanceData>(
    const BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>& arArray,
    const BGSRefAliasInstanceData& arValue, CompareAliasInstanceData& arFunctor) {
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_140fb3fc0

// @f4 0x140fb4050
// FindFirstGreaterEqualSorted<Explosion::ExplodedLimb,int __cdecl(Explosion::ExplodedLimb const &,Explosion::ExplodedLimb const &),BSTArrayHeapAllocator,Explosion::ExplodedLimb>   bstarrayalg.inl:210
namespace f4m_140fb4060 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class ActorValueInfo;

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
}

class Explosion {
public:
    // src: PC_PDB_2019 Explosion::ExplodedLimb
    struct ExplodedLimb {
        BGSBodyPartDefs::LIMB_ENUM eLimb;
        const ActorValueInfo* pLimbCondition;
        float fDistance;
    };
};

typedef int CompareExplodedLimbs(const Explosion::ExplodedLimb&, const Explosion::ExplodedLimb&);

// src: PC_PDB_2019 0x140fb4060
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<Explosion::ExplodedLimb, CompareExplodedLimbs,
    BSTArrayHeapAllocator, Explosion::ExplodedLimb>(
    const BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>& arArray,
    const Explosion::ExplodedLimb& arValue, CompareExplodedLimbs& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_140fb4060

// @f4 0x140fb40f0
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::ForEach<<lambda_6b8bcab96e4a6fe27364a0b74a53b3f9> >   bstarray.h:700
namespace f4m_140fb4100 {
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::ForEach<<lambda_6b8bcab96e4a6fe27364a0b74a53b3f9> >
// src: PC_PDB_2019 0x140fb4100
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSSoundHandle
{
public:
    bool IsPlaying() const;
    bool BSSoundHandle_IsValid() const; // BSSoundHandle::GetSoundType (bool use)
    unsigned int uiID;
    unsigned int uiFlags;
};

template <unsigned int N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
    union
    {
        void* pHeap;
        char cBuffer[N];
    };
    void* GetData() { return (uiCapacityAndFlag & 0x80000000) ? (void*)cBuffer : pHeap; }
};

template <class T, class A> class Array_140fb4100 : public A
{
public:
    unsigned int uiSize; // +0x28
    T* begin() { return uiSize == 0 ? NULL : (T*)A::GetData(); }
    T* end() { return uiSize == 0 ? NULL : (T*)A::GetData() + uiSize; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

struct Lambda_140fb4100
{
    bool* pbAllStopped;
    BSContainer::ForEachResult operator()(BSSoundHandle& arHandle) const
    {
        if (arHandle.BSSoundHandle_IsValid() && !arHandle.IsPlaying())
            *pbAllStopped = false;
        return (BSContainer::ForEachResult)(*pbAllStopped != false);
    }
};

template BSContainer::ForEachResult Array_140fb4100<BSSoundHandle, BSTSmallArrayHeapAllocator<32> >::ForEach<Lambda_140fb4100>(const Lambda_140fb4100&);
}   // namespace f4m_140fb4100

// @f4 0x140fb41a0
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::ForEach<<lambda_6e39fe288679b6553a44bd5a1ed07aa7> >   bstarray.h:700
namespace f4m_140fb41b0 {
struct Item_140fb41b0
{
    uint64_t BSSoundHandle_GetDuration() const; // the item value

    void* data;
};

// A small array: the items live inline while the top bit of capacity is set.
struct SmallArray_140fb41b0
{
    Item_140fb41b0* Data() { return (capacity & 0x80000000) ? reinterpret_cast<Item_140fb41b0*>(&heap) : heap; }
    Item_140fb41b0* begin() { return size == 0 ? NULL : Data(); }
    Item_140fb41b0* end() { return size == 0 ? NULL : Data() + size; }

    uint32_t        capacity; // 0x00
    uint32_t        unk04;
    Item_140fb41b0* heap;     // 0x08
    uint8_t         unk10[0x18];
    uint32_t        size;     // 0x28
};

// Raises the running maximum to the largest item value; always returns 1.
uint32_t BSTArray_ForEach_2(SmallArray_140fb41b0* items, uint64_t** maximum)
{
    for (Item_140fb41b0& item : *items)
    {
        if (item.BSSoundHandle_GetDuration() > **maximum)
        {
            **maximum = item.BSSoundHandle_GetDuration();
        }
    }
    return 1;
}
}   // namespace f4m_140fb41b0

// @f4 0x140fb4230
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::ForEach<<lambda_78e2b824b7aa8b00d2e31c2ddd83b124> >   bstarray.h:700
namespace f4m_140fb4240 {
struct SmallArray_140fb4240
{
    uint32_t capacityAndStorage; 
    uint32_t unk04;              
    union
    {
        void** heapEntries;
        uint64_t inlineStorage[2];
    };                           
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t count;              

    void** begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (void**)inlineStorage;
        return heapEntries;
    }

    void** end()
    {
        if (!count)
            return 0;
        void** entries;
        if (capacityAndStorage & 0x80000000)
            entries = (void**)inlineStorage;
        else
            entries = heapEntries;
        return entries + count;
    }
};

bool BSSoundHandle_IsValid(void** item);
void BSSoundHandle_Stop(void** item);

int BSTArray_ForEach_3(SmallArray_140fb4240* self)
{
    void** it = self->begin();
    void** end = self->end();
    for (; it != end; ++it)
    {
        if (BSSoundHandle_IsValid(it))
            BSSoundHandle_Stop(it);
    }
    return 1;
}
}   // namespace f4m_140fb4240

// @f4 0x140fb42b0
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrap   bstbtree.h:531
namespace f4m_140fb42c0 {
struct BodyId_140fb42c0 {
    uint32_t id;
};

struct BTreeNode_140fb42c0 {
    BodyId_140fb42c0 entries[8];
    BTreeNode_140fb42c0* children[9];
    uint32_t count;
};

struct EntryAccum_140fb42c0 {
    BodyId_140fb42c0 entry;
    uint32_t unk04;
    BTreeNode_140fb42c0* rightChild;
};

struct PrevValDetect_140fb42c0 {
    uint64_t unk00;
    uint32_t notFound;
};

struct BTree_140fb42c0 {
    bool InsertEntry(BTreeNode_140fb42c0* node, uint32_t& splitFlag, EntryAccum_140fb42c0& outAccum,
                     const BodyId_140fb42c0& key, const BodyId_140fb42c0& val,
                     PrevValDetect_140fb42c0& prevVal, bool failIfPresent);
};

extern "C" {
void BSTBTreePolicy_ShiftRight(BTreeNode_140fb42c0* node, uint32_t idx, uint32_t count);
BTreeNode_140fb42c0* BSTBTreePolicy_NewNode(BTree_140fb42c0* self);
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(EntryAccum_140fb42c0* accum, BTreeNode_140fb42c0* node, uint32_t idx);
void BSTBTreePolicy_MoveToNode(BTreeNode_140fb42c0* dst, uint32_t dstIdx, BTreeNode_140fb42c0* src, uint32_t srcIdx, uint32_t count);
}

// src: PC_PDB_2019 0x140fb42c0
bool BTree_140fb42c0::InsertEntry(BTreeNode_140fb42c0* node, uint32_t& splitFlag, EntryAccum_140fb42c0& outAccum,
                                  const BodyId_140fb42c0& key, const BodyId_140fb42c0& val,
                                  PrevValDetect_140fb42c0& prevVal, bool failIfPresent) {
    uint32_t count = node->count;
    uint32_t lo = 0;
    uint32_t hi = count;
    if (count != 0) {
        uint32_t k = key.id;
        do {
            uint32_t mid = (lo + hi) >> 1;
            if (k <= node->entries[mid].id) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        } while (lo < hi);
        if (hi < count && node->entries[hi].id == k) {
            if (!failIfPresent) {
                prevVal.notFound = 0;
                return true;
            }
            prevVal.notFound = 0;
            return false;
        }
    }

    EntryAccum_140fb42c0 childAccum;
    childAccum.rightChild = 0;
    BTreeNode_140fb42c0* child = node->children[hi];
    if (child) {
        bool ret = InsertEntry(child, splitFlag, childAccum, key, val, prevVal, failIfPresent);
        if (splitFlag == 0) {
            return ret;
        }
    } else {
        childAccum.entry.id = key.id;
        splitFlag = 1;
    }

    if (count < 8) {
        BSTBTreePolicy_ShiftRight(node, hi, count);
        new (&node->entries[hi]) BodyId_140fb42c0(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        node->count = count + 1;
        splitFlag = 0;
        return true;
    }

    BTreeNode_140fb42c0* newNode = BSTBTreePolicy_NewNode(this);
    if (hi < 4) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&outAccum, node, 3);
        uint32_t moveCount = 3 - hi;
        if (moveCount != 0) {
            BodyId_140fb42c0* ep = &node->entries[hi];
            memmove_s(ep + 1, moveCount * sizeof(BodyId_140fb42c0),
                      ep, moveCount * sizeof(BodyId_140fb42c0));
            memmove_s((node->children + 2) + hi, moveCount * sizeof(BTreeNode_140fb42c0*),
                      (node->children + 1) + hi, moveCount * sizeof(BTreeNode_140fb42c0*));
        }
        new (&node->entries[hi]) BodyId_140fb42c0(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        memcpy_s(&newNode->entries[0], 4 * sizeof(BodyId_140fb42c0),
                 &node->entries[4], 4 * sizeof(BodyId_140fb42c0));
        memcpy_s(&newNode->children[1], 4 * sizeof(BTreeNode_140fb42c0*),
                 &node->children[5], 4 * sizeof(BTreeNode_140fb42c0*));
    } else {
        uint32_t rIdx = hi - 4;
        uint32_t copyStart = 0;
        if (rIdx != 0) {
            BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&outAccum, node, 4);
            uint32_t insIdx = rIdx - 1;
            BSTBTreePolicy_MoveToNode(newNode, 0, node, 5, insIdx);
            new (&newNode->entries[insIdx]) BodyId_140fb42c0(childAccum.entry);
            newNode->children[insIdx + 1] = childAccum.rightChild;
            copyStart = rIdx;
        } else {
            outAccum.entry = childAccum.entry;
            outAccum.rightChild = childAccum.rightChild;
        }
        if (copyStart < 4) {
            BSTBTreePolicy_MoveToNode(newNode, copyStart, node, copyStart + 4, 4 - copyStart);
        }
    }
    node->count = 4;
    newNode->count = 4;
    newNode->children[0] = outAccum.rightChild;
    outAccum.rightChild = newNode;
    return true;
}
}   // namespace f4m_140fb42c0

// @f4 0x140fb4590
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrap   bstbtree.h:461
namespace f4m_140fb45a0 {
// Inserts a key into a B-tree; when the root splits, a new root holding the promoted entry is made.

struct hknpBodyId
{
    uint32_t serialAndIndex;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int size) const;

    void* unk00;
};

template <class Key>
struct BSTScrapSet
{
    struct Entry
    {
        Key key;
    };
};

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
class BSTBTreePolicy : public Allocator
{
public:
    // src: reasoned name
    enum
    {
        kMaxEntries = ((NodeSize - sizeof(void*) - sizeof(uint32_t)) / (sizeof(Entry) + sizeof(void*))) & ~1u
    };

    struct Node
    {
        Entry entries[kMaxEntries];
        Node* children[kMaxEntries + 1];
        uint32_t count;
    };

    struct EntryAccum
    {
        EntryAccum() : right(0) {}

        Entry entry;
        Node* right;
    };

    struct NoOpFunctor
    {
    };

    template <class Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(Functor& f) : functor(f), added(1) {}

        Functor& functor;
        uint32_t added;
    };

private:
    Node* NewNode()
    {
        Node* node = freeList;
        if (node)
        {
            freeList = node->children[0];
        }
        else
        {
            node = static_cast<Node*>(this->Allocate(NodeSize));
            capacity += kMaxEntries;
        }
        node->children[0] = 0;
        node->count = 0;
        return node;
    }

    template <class Functor>
    bool InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace);

    template <class Functor>
    bool InsertEntry(Node* node, unsigned int& promoted, EntryAccum& accum, const Key& key, const Value& value, Functor& functor, bool replace);

    uint32_t size;
    uint32_t capacity;
    Node* root;
    Node* freeList;
};

// src: PC_PDB_2019 0x140fb45a0
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
template <class Functor>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NodeSize, Flags>::InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace)
{
    EntryAccum accum;
    unsigned int promoted = 0;
    Node* oldRoot = root;
    PreviousValueInvokedDetect<Functor> detect(functor);
    bool result = InsertEntry(oldRoot, promoted, accum, key, value, detect, replace);
    if (promoted)
    {
        Node* newRoot = NewNode();
        newRoot->count = 1;
        newRoot->children[0] = oldRoot;
        new (&newRoot->entries[0]) Entry(accum.entry);
        newRoot->children[1] = accum.right;
        root = newRoot;
    }
    size += detect.added;
    return result;
}

typedef BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0> BodyIdTreePolicy;

template bool BodyIdTreePolicy::InsertEntry<BodyIdTreePolicy::NoOpFunctor>(BodyIdTreePolicy::Node*&, const hknpBodyId&, const hknpBodyId&, BodyIdTreePolicy::NoOpFunctor&, bool);
}   // namespace f4m_140fb45a0

// @f4 0x140fb4670
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectAren   bstbtree.h:507
namespace f4m_140fb4680 {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_140fb4680 {
    char pad_a[0x20];
    PoolNode_140fb4680 *next;
    char pad_b[0x40];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_140fb4680 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_140fb4680 *slot;
    PoolNode_140fb4680 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_140fb4680(SlotPool_140fb4680 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_140fb4680 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_140fb4680 *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->node_count += 0x8;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_140fb4680

// @f4 0x140fb4710
// IsInArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:305
namespace f4m_140fb4720 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4_140fb4720(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_140fb4720

// @f4 0x140fb4770
// IsInArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator,BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:310
namespace f4m_140fb4780 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4_140fb4780(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_140fb4780

// @f4 0x140fb47d0
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc   bstbtree.h:966
namespace f4m_140fb47e0 {
// src: PC_PDB_2019 0x140fb47e0

// Stand-in declarations for the classes this unit needs; include/ does not define them yet.

// A Havok body identifier: a 32-bit handle.
struct hknpBodyId
{
    unsigned int uiValue;
};

// A set of scrap entries keyed by a handle.
template <typename Key>
struct BSTScrapSet
{
    struct Entry
    {
        unsigned int uiKey;
    };
};

// Arena allocator the B-tree policy derives from.
struct BSTObjectArenaScrapAlloc
{
};

// B-tree policy over a fixed-size node.
template <typename Key, typename Value, typename Entry, typename Alloc, unsigned int uiNodeSize, unsigned int uiFlags>
struct BSTBTreePolicy : Alloc
{
    struct Node
    {
        Entry Entries[8];
        Node* pNodes[9];
        unsigned int uiUsedEntries;
    };

    // Functor that does nothing: Search only reports whether the key is present.
    struct NoOpFunctor
    {
    };

private:
    template <typename Functor>
    static bool Search(Node const* apNode, Key const& arKey, Functor& arFunctor);
};

typedef BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> ScrapBodyBTree;

// Looks a body id up in the B-tree, descending through the child at the lower bound.
template <>
template <>
bool ScrapBodyBTree::Search<ScrapBodyBTree::NoOpFunctor>(ScrapBodyBTree::Node const* apNode,
                                                         hknpBodyId const& arKey,
                                                         ScrapBodyBTree::NoOpFunctor& arFunctor)
{
    ScrapBodyBTree::Node* node = const_cast<ScrapBodyBTree::Node*>(apNode);
    do
    {
        unsigned int count = node->uiUsedEntries;
        unsigned int low = 0;
        unsigned int index = node->uiUsedEntries;
        if (count != 0)
        {
            unsigned int target = arKey.uiValue;
            while (low < index)
            {
                unsigned int mid = (low + index) / 2;
                if (target <= node->Entries[mid].uiKey)
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->Entries[index].uiKey == target)
                return true;
        }
        node = node->pNodes[index];
    } while (node);
    return false;
}
}   // namespace f4m_140fb47e0

// @f4 0x140fb4850
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAl   bstbtree.h:251
namespace f4m_140fb4860 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_140fb4860

// @f4 0x140fb4870
// SortedInsert<Explosion::ExplodedLimb,int __cdecl(Explosion::ExplodedLimb const &,Explosion::ExplodedLimb const &),BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140fb4880 {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const ArrayEntry& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140fb4880

// @f4 0x140fb48b0
// BSVisit::TraverseScenegraphNPCollision<<lambda_306420c5eee27fd4f6ba5b54c687ec85> >   bsnodevisitation.h:241
namespace f4m_140fb48c0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_306420c5_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_306420c5_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fb48c0

// @f4 0x140fb4990
// TryAtomicUpdate<ActorCause>   bstsmartpointer.h:91
namespace f4m_140fb49a0 {
extern "C" void ActorCause_DecRefCount(void* self);

struct Cls_140fb49a0 {
    uint8_t unk00[0x14];
    volatile long refCount;
};

extern "C" bool TryAtomicUpdate_f(void** slot, void** src, void** dst)
{
    Cls_140fb49a0* rdi = static_cast<Cls_140fb49a0*>(*src);
    if (rdi != nullptr) {
        _InterlockedIncrement(&rdi->refCount);
    }
    Cls_140fb49a0* rbx = static_cast<Cls_140fb49a0*>(*slot);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool sil = false;
    void** r14 = dst;
    Cls_140fb49a0* rax = static_cast<Cls_140fb49a0*>(
        _InterlockedCompareExchangePointer(slot, rdi, rbx));
    Cls_140fb49a0* rcx = static_cast<Cls_140fb49a0*>(*r14);
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        *r14 = rax;
        if (rcx != nullptr) {
            ActorCause_DecRefCount(rcx);
        }
    }
    if (*r14 == rbx) {
        if (rbx != rdi) {
            if (rdi != nullptr) {
                _InterlockedIncrement(&rdi->refCount);
            }
            if (rbx != nullptr) {
                ActorCause_DecRefCount(rbx);
            }
        }
        sil = true;
    }
    if (rbx != nullptr) {
        ActorCause_DecRefCount(rbx);
    }
    if (rdi != nullptr) {
        ActorCause_DecRefCount(rdi);
    }
    return sil;
}
}   // namespace f4m_140fb49a0

// @f4 0x140fb4a40
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_140fb4a50 {
struct hkVector4_140fb4a50
{
    __m128 m_quad;
};

struct hkTransform_140fb4a50
{
    hkVector4_140fb4a50 m_col0;
    hkVector4_140fb4a50 m_col1;
    hkVector4_140fb4a50 m_col2;
    hkVector4_140fb4a50 m_translation;
};

struct QueryFilterData_140fb4a50
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_140fb4a50 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_140fb4a50 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_140fb4a50 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_140fb4a50* queryFilterData, void* targetShape, hkTransform_140fb4a50* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_140fb4a50* targetFilterData, void* queryInfo, const hkTransform_140fb4a50* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_140fb4a50 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_140fb4a50

// @f4 0x140fb4c90
// BSTArray<Explosion::ExplodedLimb,BSTArrayHeapAllocator>::BSTArray<Explosion::ExplodedLimb,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140fb4ca0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140fb4ca0

// @f4 0x140fb4cb0
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:43
namespace f4m_140fb4cc0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140fb4cc0

// @f4 0x140fb4ce0
// BSTBTree<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:1214
namespace f4m_140fb4cf0 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140fb4cf0

// @f4 0x140fb4d30
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:227
namespace f4m_140fb4d40 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140fb4d40

// @f4 0x140fb4d80
// BSTHashMapBase<BSTHashMapTraits<hknpBodyId,hknpBodyId,BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapTraits<hknpBodyI   bsthashmap.h:153
namespace f4m_140fb4d90 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140fb4d90

// @f4 0x140fb4dd0
// BSTScrapSet<hknpBodyId>::BSTScrapSet<hknpBodyId>   bstscrapset.h:49
namespace f4m_140fb4de0 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140fb4de0

// @f4 0x140fb4e20
// BSTSmallArray<BSSoundHandle,4>::BSTSmallArray<BSSoundHandle,4>   bstsmallarray.inl:129
namespace f4m_140fb4e30 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140fb4e30

// @f4 0x140fb4f30
// ExplosionClosestHitCollector::ExplosionClosestHitCollector   explosion.cpp:2095
#pragma push_macro("g_vectorfConstants")
namespace f4m_140fb4f40 {
#define g_vectorfConstants g_vectorfConstants_f

typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
    BodyId;
typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
    MaterialId;
struct hknpCollisionResult {
  struct BodyInfo {
    BodyId m_bodyId;
    MaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
    __forceinline void reset() {
      m_bodyId = BodyId::invalid();
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = MaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position, m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
  __forceinline void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};
struct CollectorMethods;
extern const CollectorMethods DAT_142c4a7d8;
extern const CollectorMethods DAT_142c4a818;
extern const CollectorMethods DAT_142c65fe8;
class hknpCollisionQueryCollector {
protected:
  const CollectorMethods *methods;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector()
      : methods(&DAT_142c4a7d8), m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
protected:
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  __forceinline hknpClosestHitCollector() {
    methods = &DAT_142c4a818;
    m_hit.reset();
    reset();
  }
  __forceinline void reset() {
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.reset();
    m_hasHit = false;
  }
};



struct BSPointerHandle {
    unsigned handle;
    BSPointerHandle(const BSPointerHandle &aOther) : handle(aOther.handle) {}
};
extern const BSPointerHandle BSUntypedPointerHandle_hNull;

class Explosion {
public:
    char pad000[0x590];
    BSPointerHandle hOwner;
};

struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned *, SmartPtr_14000ac90 &);
struct SmartPtr_14000ac90 {
    TESObjectREFR *p;
    __forceinline SmartPtr_14000ac90(BSPointerHandle ahHandle) : p(0) { ResolveHandle_14000ac90(&ahHandle.handle, *this); }
    ~SmartPtr_14000ac90() { if (p) p->DecRefCount(); }
};

class hknpBSWorld;
extern const CollectorMethods DAT_142d551e8;

class ExplosionClosestHitCollector : public hknpClosestHitCollector {
public:
    ExplosionClosestHitCollector(const Explosion *apExplosion, const hknpBSWorld &arWorld);
    const Explosion *pExplosion;
    const TESObjectREFR *pExplosionOwner;
    const hknpBSWorld &rWorld;
};

// src: PC_PDB_2019 0x140fb4f40
ExplosionClosestHitCollector::ExplosionClosestHitCollector(const Explosion *apExplosion, const hknpBSWorld &arWorld)
    : pExplosion(apExplosion), rWorld(arWorld) {
    methods = &DAT_142d551e8;
    SmartPtr_14000ac90 spOwner(apExplosion ? BSPointerHandle(apExplosion->hOwner) : BSPointerHandle(BSUntypedPointerHandle_hNull));
    pExplosionOwner = spOwner.p;
}
}   // namespace f4m_140fb4f40
#pragma pop_macro("g_vectorfConstants")

// @f4 0x140fb5090
// Explosion::ExplosionTarget::ExplosionTarget   explosion.h:169
namespace f4m_140fb50a0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_140fb50a0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140fb50a0() throw() {}
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};
class TESObjectREFR;

class Explosion
{
public:
    struct ExplodedLimb { char pad[0x10]; };
    class ExplosionTarget
    {
    public:
        ExplosionTarget();

        BSPointerHandle<TESObjectREFR> hRef;                    // 0x00
        uint32_t uiFlags;                                       // 0x04
        float fHitFromExplosionSqrLen;                          // 0x08
        BSTArray_140fb50a0<ExplodedLimb> LimbArray;             // 0x10
    };
};

// src: PC_PDB_2019 0x140fb50a0
Explosion::ExplosionTarget::ExplosionTarget()
: uiFlags(0), fHitFromExplosionSqrLen(FLT_MAX)
{
}
}   // namespace f4m_140fb50a0

// @f4 0x140fb5100
// BSSimpleList<Explosion::ExplosionTarget *>::~BSSimpleList<Explosion::ExplosionTarget *>   bssimplelist.inl:40
namespace f4m_140fb5110 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140fb5110

// @f4 0x140fb51a0
// BSTArray<Explosion::ExplodedLimb,BSTArrayHeapAllocator>::~BSTArray<Explosion::ExplodedLimb,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140fb51b0 {
struct Explosion_ExplodedLimb;  // Explosion::ExplodedLimb
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>
struct Explosion_ExplodedLimbArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Explosion_ExplodedLimbArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140fb51b0

// @f4 0x140fb51e0
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::~BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:155
namespace f4m_140fb51f0 {
// BSTArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140fb51f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140fb51f0 {
    void BSTArray_dtor_2();

    SmallArrayAllocator_140fb51f0 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140fb51f0::BSTArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140fb51f0

// @f4 0x140fb5230
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0   bstbtree.h:237
namespace f4m_140fb5240 {
struct Node_140fb5240 {
    uint8_t unk00[0x20];
    union {
        void* children[9];
        Node_140fb5240* next;
    };
    uint32_t count;
};

struct Tree_140fb5240;
extern "C" void BSTBTreePolicy_ClearNode(Tree_140fb5240* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_140fb5240* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_140fb5240* self);

struct Tree_140fb5240 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140fb5240* root;
    Node_140fb5240* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_140fb5240::BSTBTreePolicy_dtor() {
    Node_140fb5240* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 8;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140fb5240* cur = freeList; cur != nullptr; ) {
        Node_140fb5240* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140fb5240

// @f4 0x140fb5310
// BSTSmallArray<BSSoundHandle,4>::~BSTSmallArray<BSSoundHandle,4>
namespace f4m_140fb5320 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140fb5320 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140fb5320 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_140fb5320 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140fb5320::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140fb5320

// @f4 0x140fb53d0
// Explosion::ExplosionTarget::~ExplosionTarget
namespace f4m_140fb53e0 {
struct Array_1427d2e90 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
struct Object_1427d2e90 {
    char pad00[0x10];
    Array_1427d2e90 array;  // 10
};
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Frees the array's block, then runs the base and allocator destructors.
inline void DestroyArray_1427d2e90(Array_1427d2e90* array)
{
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Destroys the array at +0x10.
void Explosion_ExplosionTarget_dtor(Object_1427d2e90* object)
{
    DestroyArray_1427d2e90(&object->array);
}
}   // namespace f4m_140fb53e0

// @f4 0x140fb5420
// BSTSmartPointer<ActorCause,BSTSmartPointerGamebryoRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140fb5430 {
// A reference-counted object with its count at +0x14; ActorCause_DecRefCount drops one reference to it.
struct CountedObject_140fb5430
{
	void*         m_unk00;     // 00
	unsigned int  m_unk08;     // 08
	unsigned int  m_unk0C;     // 0C
	unsigned int  m_unk10;     // 10
	volatile long m_refCount;  // 14
};

void ActorCause_DecRefCount(CountedObject_140fb5430* a_object);

// A counted pointer to such an object.
struct CountedPointer_140fb5430
{
	CountedObject_140fb5430* m_object;  // 00

	CountedPointer_140fb5430& BSTSmartPointer_op_assign(CountedObject_140fb5430* a_object);
};

// Assigns a new object: takes a reference to it, stores it and drops the reference to the old one.
CountedPointer_140fb5430& CountedPointer_140fb5430::BSTSmartPointer_op_assign(CountedObject_140fb5430* a_object)
{
	CountedObject_140fb5430* old = m_object;
	if (a_object != old) {
		if (a_object) {
			_InterlockedIncrement(&a_object->m_refCount);
		}
		m_object = a_object;
		if (old) {
			ActorCause_DecRefCount(old);
		}
	}
	return *this;
}
}   // namespace f4m_140fb5430

// @f4 0x140fb5540
// ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,Explosion *>::operator()   bstarrayalg.h:184
namespace f4m_140fb5550 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The part of a handle-bearing object this comparison inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" uint32_t BSUntypedPointerHandle_hNull;

// Gets the object's handle, creating one when it does not have it yet.
// src: reasoned name (handle get-or-create)
extern "C" void BSPointerHandleManagerInterface_CreateHandle(uint32_t* apHandle, HandleRefObject* apObject);

// Compares a stored handle with the handle of the given object.  src: reasoned
// name (handle equality test)
// ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,Explosion * __ptr64>::operator() in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >)
bool ArrayEqualFunctor_op_call(void* unused, const uint32_t* value, HandleRefObject** objectPtr)
{
    (void)unused;

    uint32_t stored = *value;
    HandleRefObject* object = *objectPtr;

    if (object) {
        uint32_t handle;
        if ((object->handleBits & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&handle, object);

        if (handle == stored)
            goto pass;
    } else if (stored == BSUntypedPointerHandle_hNull) {
        // A null object only matches the "no object" handle.
        goto pass;
    }

    return false;

pass:
    return true;
}
}   // namespace f4m_140fb5550

// @f4 0x140fb5610
// BSSimpleList<Explosion::ExplosionTarget *>::`scalar deleting destructor'
namespace f4m_140fb5620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSSimpleList_RemoveAll(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSSimpleList_RemoveAll(apArg1, 0, 0);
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
}   // namespace f4m_140fb5620

// @f4 0x140fb5670
// ConcreteExplosionFactory<Explosion,0>::`scalar deleting destructor'
namespace f4m_140fb5680 {
// src: PC_PDB_2019 0x140fb5680
// Game/AI/Combat/Explosion.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class Explosion;
class IExplosionFactory;

// In Explosion.cpp these two are file statics; they are declared here by their placeholders so the
// relocations resolve. A file static cannot be aliased by a store through the object pointer, which
// the __restrict on the destructor's object pointer below stands in for.
extern bool bExplosionFactoriesInitialized_f;                   // bExplosionFactoriesInitialized
extern IExplosionFactory* pExplosionFactoriesA_f[2];  // pExplosionFactoriesA (0 Explosion, 1 ChainExplosion)

class IExplosionFactory
{
public:
    virtual ~IExplosionFactory() {}

    static void InitFactories()
    {
        if (!bExplosionFactoriesInitialized_f)
        {
            bExplosionFactoriesInitialized_f = true;
            memset(pExplosionFactoriesA_f, 0, sizeof(pExplosionFactoriesA_f));
        }
    }

    static void UnregisterFactory(unsigned char cType)
    {
        InitFactories();
        pExplosionFactoriesA_f[cType] = 0;
    }
};

template <class T, unsigned char TYPE>
class ConcreteExplosionFactory : public IExplosionFactory
{
public:
    virtual ~ConcreteExplosionFactory() { UnregisterFactory(TYPE); }
};

// ConcreteExplosionFactory<Explosion,0>::`scalar deleting destructor'
void* ConcreteExplosionFactory_scalar_deleting_destructor(ConcreteExplosionFactory<Explosion, 0>* __restrict p, unsigned int uiFlags)
{
    p->ConcreteExplosionFactory<Explosion, 0>::~ConcreteExplosionFactory();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140fb5680

// @f4 0x140fb5700
// BSTScrapSet<hknpBodyId>::Entry::`scalar deleting destructor'
namespace f4m_140fb5710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140fb5710

// @f4 0x140fb5750
// Explosion::`scalar deleting destructor'
namespace f4m_140fb5760 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Explosion;

void Explosion_dtor(Explosion* object);  // Explosion's destructor

// src: RTTI (slot 0 of Explosion's vtable, .?AVExplosion@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Explosion* object, unsigned int flags)
{
    Explosion_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fb5760

// @f4 0x140fb57b0
// ExplosionClosestHitCollector::`scalar deleting destructor'
namespace f4m_140fb57c0 {
// Target: the hkBaseObject constructor at 0x140fb57c0 (ExplosionClosestHitCollector's
// base subobject).  src: RTTI (??_7hkBaseObject@@6B@) and the Havok hkBaseObject
// construction pattern.  The constructor installs its vtable, then registers this
// object with the thread-local memory tracker when the finish-loaded flag is set.

extern "C" {
extern int hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

// Thread-local memory tracker reached through TlsGetValue's slot.
struct HavokMemoryTracker {
    virtual void trackerSlot0();
    virtual void trackerSlot1();
    virtual void registerObject(void* object, unsigned long long size);
};

struct HavokThreadMemory {
    unsigned char gap00[0x58];
    HavokMemoryTracker* tracker;
};

// src: RTTI
struct hkBaseObject {
    virtual void hkBaseVirtual();

    hkBaseObject(bool registerWithTracker);
};

hkBaseObject::hkBaseObject(bool registerWithTracker)
{
    if (registerWithTracker & 1) {
        HavokThreadMemory* threadMemory = (HavokThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        threadMemory->tracker->registerObject(this, 0x90);
    }
}
}   // namespace f4m_140fb57c0

// @f4 0x140fb57f0
// Explosion::ExplosionTarget::`scalar deleting destructor'
namespace f4m_140fb5800 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray_140fb5800 : BSTArrayHeapAllocator {
    BSTArrayBase items;           

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Object_140fb5800 {
    uint64_t unk00;               
    uint64_t unk08;               
    ItemArray_140fb5800 items;    
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

Object_140fb5800* Explosion_ExplosionTarget_scalar_deleting_destructor(Object_140fb5800* object, int flags)
{
    object->items.Destroy();

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140fb5800

// @f4 0x140fb5890
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140fb58a0 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_4(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_140fb58a0

// @f4 0x140fb58f0
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::Add   bstarray.inl:584
namespace f4m_140fb5900 {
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

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_140fb5900;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140fb5900> SmallPointerAllocator_140fb5900;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140fb5900 : public SmallPointerStorage_140fb5900
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_5(SmallPointerArray_140fb5900* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140fb5900 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140fb5900

// @f4 0x140fb5980
// BSSimpleList<Explosion::ExplosionTarget *>::AddHead   bssimplelist.inl:93
namespace f4m_140fb5990 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140fb5990

// @f4 0x140fb5a20
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140fb5a30 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Explosion_Manager_TransientRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
}
}   // namespace f4m_140fb5a30

// @f4 0x140fb5a60
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140fb5a70 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleExplosionBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140fb5a70

// @f4 0x140fb5aa0
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::AddUninitialized   bstarray.inl:731
namespace f4m_140fb5ab0 {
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
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140fb5ab0

// @f4 0x140fb5ae0
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_140fb5af0 {
struct StateResource;

struct IndexedState
{
    uint32_t values[8];
    StateResource* resources[9];
};

struct SelectedState
{
    uint32_t value;
    StateResource* resource;
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(SelectedState* destination, const IndexedState* source, uint32_t index)
{
    memcpy_s(&destination->value, sizeof(destination->value),
             &source->values[index], sizeof(source->values[index]));
    destination->resource = source->resources[index + 1];
}
}   // namespace f4m_140fb5af0

// @f4 0x140fb5b40
// BSTArray<Explosion::ExplodedLimb,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140fb5b50 {
struct Explosion_ExplodedLimb;  // Explosion::ExplodedLimb

// BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>
struct Explosion_ExplodedLimbArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Explosion_ExplodedLimbArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140fb5b50

// @f4 0x140fb5b70
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::Clear   bstarray.inl:1188
namespace f4m_140fb5b80 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140fb5b80 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray_140fb5b80 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_140fb5b80 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140fb5b80::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140fb5b80

// @f4 0x140fb5bb0
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_140fb5bc0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x20);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140fb5bc0

// @f4 0x140fb5c10
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140fb5c20 {
class TESObjectREFR;
extern const uint32_t BSUntypedPointerHandle_hNull;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_hNull) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

class Explosion {
public:
    class Manager {
    public:
        struct TransientRefData {
            TransientRefData() : remainingTime(0.0f) {}

            BSPointerHandle<TESObjectREFR> reference;
            float remainingTime;
        };
    };
};

static_assert(sizeof(Explosion::Manager::TransientRefData) == 8, "transient reference stride");

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(uint32_t first, uint32_t count);
};

// src: PC_PDB_2019 0x140fb5c20
template <class T, class Allocator>
void BSTArray<T, Allocator>::ConstructDefaultItems(uint32_t first, uint32_t count)
{
    T* item = static_cast<T*>(this->data) + first;
    for (uint32_t i = 0; i < count; ++i, ++item)
        ::new (item) T;
}

template void BSTArray<Explosion::Manager::TransientRefData>::ConstructDefaultItems(uint32_t, uint32_t);
}   // namespace f4m_140fb5c20

// @f4 0x140fb5c40
// ConcreteExplosionFactory<Explosion,0>::Create   explosion.h:126
namespace f4m_140fb5c50 {
extern uint8_t DAT_1438cc980[]; // memory manager
extern int DAT_1438cce00;       // its initialization state
void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* Explosion_ctor_2(void* object, void* source);

// Factory method (the creator itself is unused): allocates a 0x600-byte, 16-aligned object from the memory manager
// and constructs it from source.
void* ConcreteExplosionFactory_Create(void* creator, void* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x600, 0x10, true);
    if (memory)
        return Explosion_ctor_2(memory, source);
    return 0;
}
}   // namespace f4m_140fb5c50

// @f4 0x140fb5ca0
// BSPointerHandleManagerInterface<Explosion,HandleManager>::CreateHandle   bspointerhandlemanager.h:269
namespace f4m_140fb5cb0 {
struct VolU32_140fb5cb0 {
    volatile uint32_t v;
};

struct HandleEntry_140fb5cb0 {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject_140fb5cb0 {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object_140fb5cb0 {
    uint8_t pad00[0x20];
    BSHandleRefObject_140fb5cb0 kRefObj;
};

struct BSPointerHandle_140fb5cb0 {
    uint32_t uiHandle;
    BSPointerHandle_140fb5cb0() : uiHandle(0) {}
    BSPointerHandle_140fb5cb0(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle_140fb5cb0& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle_140fb5cb0& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32_140fb5cb0 BSPointerHandleManager_iFreeListHead;
extern uint32_t BSPointerHandleManager_iFreeListTail;
extern uint8_t BSPointerHandleManager_HandleManagerLock[];
extern HandleEntry_140fb5cb0 BSPointerHandleManager_HandleEntries[];
extern BSPointerHandle_140fb5cb0 BSUntypedPointerHandle_hNull_2;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_op_assign(void** dst, BSHandleRefObject_140fb5cb0* obj);
}

__forceinline BSPointerHandle_140fb5cb0 GetHandle_140fb5cb0(Object_140fb5cb0* apObject) {
    BSPointerHandle_140fb5cb0 h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x140fb5cb0
BSPointerHandle_140fb5cb0 __fastcall CreateHandle_140fb5cb0(Object_140fb5cb0* apObject) {
    BSPointerHandle_140fb5cb0 outHandle;
    if (apObject) {
        outHandle = GetHandle_140fb5cb0(apObject);
        if (outHandle == BSUntypedPointerHandle_hNull_2) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_HandleManagerLock);

            outHandle = GetHandle_140fb5cb0(apObject);
            if (outHandle == BSUntypedPointerHandle_hNull_2) {
                if (BSPointerHandleManager_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry_140fb5cb0& entry = BSPointerHandleManager_HandleEntries[BSPointerHandleManager_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_iFreeListHead.v | age;
                    NiPointer_op_assign(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(BSPointerHandleManager_iFreeListHead.v);
                    uint32_t nextFree = BSPointerHandleManager_HandleEntries[BSPointerHandleManager_iFreeListHead.v].GetNextFree();
                    if (nextFree == BSPointerHandleManager_iFreeListHead.v) {
                        BSPointerHandleManager_iFreeListHead.v = 0xFFFFFFFFu;
                        BSPointerHandleManager_iFreeListTail = 0xFFFFFFFFu;
                    } else {
                        BSPointerHandleManager_iFreeListHead.v = nextFree;
                    }
                }
            }

            BSReadWriteLock_UnlockWrite(BSPointerHandleManager_HandleManagerLock);
        }
    }
    return outHandle;
}
}   // namespace f4m_140fb5cb0

// @f4 0x140fb5e20
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_140fb5e30 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct Node_14018ed90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct List_14018ed90 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    Node_14018ed90* head;
};

extern "C" void BSTBTreePolicy_DeleteNode(List_14018ed90* self, Node_14018ed90* node, uint8_t flag)
{
    if (flag) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->unk0c += 0xFFFFFFF8;
        return;
    }
    Node_14018ed90* head = self->head;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(node) + 0x68) = 0;
    *reinterpret_cast<Node_14018ed90**>(reinterpret_cast<uint8_t*>(node) + 0x20) = head;
    self->head = node;
}
}   // namespace f4m_140fb5e30

// @f4 0x140fb5e60
// BSPointerHandleManagerInterface<Explosion,HandleManager>::Destroy   bspointerhandlemanager.h:383
namespace f4m_140fb5e70 {
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);

struct RefObj_140fb5e70 {
    union {
        volatile long refCountRaw;
        struct {
            uint32_t refCount : 10;
            uint32_t flags : 22;
        };
    };
    virtual ~RefObj_140fb5e70();
    virtual void Destroy();
};

struct PoolEntry_140fb5e70 {
    uint32_t next : 21;
    uint32_t gen : 5;
    uint32_t valid : 1;
    uint32_t pad : 5;
    RefObj_140fb5e70* obj;
};

struct Handle_140fb5e70 {
    uint32_t value;
    void Release();
};

extern "C" uint32_t BSPointerHandleManager_iFreeListHead_2;
extern "C" volatile uint32_t BSPointerHandleManager_iFreeListTail_2;
extern "C" uint64_t BSPointerHandleManager_HandleManagerLock_2;
extern "C" PoolEntry_140fb5e70 BSPointerHandleManager_HandleEntries_2[];

// Releases a pooled handle and pushes its slot onto the free list under the pool write lock.
// src: reasoned name
void Handle_140fb5e70::Release() {
    if (value != 0) {
        BSReadWriteLock_LockForWrite(&BSPointerHandleManager_HandleManagerLock_2);
        uint32_t h = value;
        uint32_t idx = h & 0x1fffff;
        PoolEntry_140fb5e70* entry = &BSPointerHandleManager_HandleEntries_2[idx];
        if (entry->valid && ((entry->gen ^ (h >> 21)) & 0x1f) == 0) {
            entry->obj->flags = 0;
            RefObj_140fb5e70* obj = entry->obj;
            if (obj) {
                entry->obj = NULL;
                if ((_InterlockedDecrement(&obj->refCountRaw) & 0x3ff) == 0) {
                    obj->Destroy();
                }
            }
            entry->valid = 0;
            if (BSPointerHandleManager_iFreeListTail_2 == 0xffffffffu) {
                BSPointerHandleManager_iFreeListHead_2 = idx;
            } else {
                BSPointerHandleManager_HandleEntries_2[BSPointerHandleManager_iFreeListTail_2].next = idx;
            }
            entry->next = idx;
            BSPointerHandleManager_iFreeListTail_2 = idx;
        }
        value = 0;
        BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_HandleManagerLock_2);
    }
}
}   // namespace f4m_140fb5e70

// @f4 0x140fb5fc0
// TESImageSpaceModifier::GetExplosionInFace   tesimagespacemodifier.h:468
namespace f4m_140fb5fd0 {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern uint64_t TESImageSpaceModifier_pExplosionInFace;
extern unsigned char DAT_1436cfb18[];
extern unsigned char DAT_1436cb140[];

uint64_t TESImageSpaceModifier_GetExplosionInFace()
{
    const uint64_t value1 = TESImageSpaceModifier_pExplosionInFace;
    if (value1 != 0) {
        return value1;
    }
    const uint64_t callResult1 = TESForm_GetFormByNumericID(0x166);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cfb18), 0);
    TESImageSpaceModifier_pExplosionInFace = callResult2;
    return callResult2;
}
}   // namespace f4m_140fb5fd0

// @f4 0x140fb6010
// BSPointerHandleManagerInterface<Explosion,HandleManager>::GetHandle   bspointerhandlemanager.h:534
namespace f4m_140fb6020 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void* self);

struct Param_140d21dc0 {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" uint32_t* BSPointerHandleManagerInterface_GetHandle(uint32_t* self, Param_140d21dc0* param)
{
    if (param != nullptr && (param->unk28 & 0x3FF) == 0) {
        *self = BSUntypedPointerHandle_hNull;
        return self;
    }
    BSPointerHandleManagerInterface_CreateHandle(self);
    return self;
}
}   // namespace f4m_140fb6020

// @f4 0x140fb6140
// BSTArray<Explosion::ExplodedLimb,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140fb6150 {
// A BSTArray of 24-byte items laid out as the engine's arrays are.
struct Item24Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A 24-byte item of three words.
struct Item24 {
    uint64_t word0;
    uint64_t word1;
    uint64_t word2;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(Item24Array* array, uint32_t index, const Item24* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index,
                                  sizeof(Item24));
    if (inserted) {
        Item24* slot = &static_cast<Item24*>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return inserted;
}
}   // namespace f4m_140fb6150

// @f4 0x140fb61d0
// BSTArray<Explosion::ExplodedLimb,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140fb61e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 24);
}
}   // namespace f4m_140fb61e0

// @f4 0x140fb6230
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fb6240 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Explosion_Manager_TransientRefDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
}
}   // namespace f4m_140fb6240

// @f4 0x140fb6260
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fb6270 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140fb6270

// @f4 0x140fb6290
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_140fb62a0 {
// Parallel record table: 32-bit words from the start, 64-bit entries from offset 0x28.
struct ParallelTable
{
    uint32_t words[1];
    uint8_t unk_04[0x24];
    uint64_t entries[1];
};

// Copies a run of words and a run of 64-bit entries between two tables.
void BSTBTreePolicy_MoveToNode(ParallelTable* dest, uint32_t destIndex, ParallelTable* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0)
    {
        memcpy_s(&dest->words[destIndex], count * sizeof(uint32_t), &source->words[sourceIndex], count * sizeof(uint32_t));
        memcpy_s(&dest->entries[destIndex], count * sizeof(uint64_t), &source->entries[sourceIndex], count * sizeof(uint64_t));
    }
}
}   // namespace f4m_140fb62a0

// @f4 0x140fb6320
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_140fb6330 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x20);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 8;
    }
    *reinterpret_cast<void**>(node + 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_140fb6330

// @f4 0x140fb6390
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::QContainsKeyImpl   bstbtree.h:347
namespace f4m_140fb63a0 {
struct BTreeNode
{
    uint32_t keys[8];
    BTreeNode* children[9];
    uint32_t count;
};

struct BTree
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};

bool BSTBTreePolicy_QContainsKeyImpl(BTree* tree, const uint32_t* key)
{
    if (tree->root)
    {
        BTreeNode* node = tree->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            if (count)
            {
                do
                {
                    uint32_t mid = (hi + lo) >> 1;
                    if (*key <= node->keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->keys[hi] == *key)
                {
                    found = true;
                    break;
                }
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_140fb63a0

// @f4 0x140fb6570
// Explosion::QWeaponSource   explosion.h:324
namespace f4m_140fb6580 {
struct Object;

struct Member5b0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x5b0];
	Member5b0_Object k5b0;
};

void BGSObjectInstance_ctor_2(unsigned __int64, void*);

unsigned __int64 Explosion_QWeaponSource(Object* apThis, unsigned __int64 auiArg1)
{
	BGSObjectInstance_ctor_2(auiArg1, &apThis->k5b0);
	return auiArg1;
}
}   // namespace f4m_140fb6580

// @f4 0x140fb65b0
// BSSimpleList<Explosion::ExplosionTarget *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140fb65c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSSimpleList_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140fb65c0

// @f4 0x140fb6690
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fb66a0 {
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
}   // namespace f4m_140fb66a0

// @f4 0x140fb66f0
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fb6700 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 4);
    array->elements.size -= count;
}
}   // namespace f4m_140fb6700

// @f4 0x140fb6750
// BSSimpleList<Explosion::ExplosionTarget *>::RemoveHead   bssimplelist.inl:190
namespace f4m_140fb6760 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void BSSimpleList_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_RemoveAll(node, 0, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_140fb6760

// @f4 0x140fb6820
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_140fb6830 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct StackObj40
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry_2(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl_2(Object* apArg1, void* apArg2, void* apArg3)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (apArg1->m10 == 0)
    {
        Object3* value4;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        apArg1->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = apArg1->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_2(apArg1, value5, &tmp4, &tmp3, apArg2, apArg3, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (apArg1->m18 != 0)
        {
            void* value7 = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        apArg1->m10 = value9;
    }
    apArg1->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_140fb6830

// @f4 0x140fb6a20
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140fb6a30 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool Explosion_Manager_TransientRefDataArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140fb6a30

// @f4 0x140fb6ad0
// BSTBTreePolicy<hknpBodyId,hknpBodyId,BSTScrapSet<hknpBodyId>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_140fb6ae0 {
struct Object
{
    uint32_t unknown000[10];
    uint64_t unknown028[2];
};

extern void (*imp_memmove_s)(void*, uint64_t, const void*, uint64_t);

void BSTBTreePolicy_ShiftRight(Object* object, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count == 0)
        return;
    uint64_t bytes = (uint64_t)count * 4;
    imp_memmove_s(object->unknown000 + first + 1, bytes, object->unknown000 + first, bytes);
    uint64_t otherBytes = (uint64_t)count * 8;
    imp_memmove_s(object->unknown028 + first + 1, otherBytes, object->unknown028 + first, otherBytes);
}
}   // namespace f4m_140fb6ae0

// @f4 0x140fb6b40
// ExplosionClosestHitCollector::addHit   explosion.cpp:2100
namespace f4m_140fb6b50 {
// src: reasoned layout from this function: a ray hit (its fraction at +0x20, the hit body's ID at +0x40)
struct ExplosionRayHit {
    uint8_t unk00[0x20];
    float hitFraction;  // 20
    uint8_t unk24[0x1c];
    uint32_t bodyID;    // 40
};

void* bhkUtilFunctions_GetAVObjectFromBodyID(void* world, uint32_t bodyID);  // the world's body for an ID
void* TESObjectREFR_FindReferenceFor3D(void* body);                    // the reference that owns a body

// src: RTTI (.?AVExplosionClosestHitCollector@@, a closest-hit ray collector); fields from this function
struct ExplosionClosestHitCollectorView {
    uint8_t unk00[0x40];
    float earlyOutHitFraction;  // 40
    uint32_t unk44;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* ignoredA;             // 90
    void* ignoredB;             // 98
    void* world;                // A0
};

void hknpClosestHitCollector_addHit(ExplosionClosestHitCollectorView* collector, const ExplosionRayHit& hit);  // the base collector's addition

// src: RTTI (slot 3 of ExplosionClosestHitCollector's vtable); the function's name is not known. Takes a closer hit
// unless it belongs to one of the two references the explosion ignores.
void ExplosionClosestHitCollector_addHit(ExplosionClosestHitCollectorView* collector, const ExplosionRayHit& hit)
{
    if (collector->earlyOutHitFraction > hit.hitFraction) {
        if (!collector->ignoredA) {
            hknpClosestHitCollector_addHit(collector, hit);
        } else {
            void* owner = TESObjectREFR_FindReferenceFor3D(bhkUtilFunctions_GetAVObjectFromBodyID(collector->world, hit.bodyID));
            if (owner != collector->ignoredA && owner != collector->ignoredB) {
                hknpClosestHitCollector_addHit(collector, hit);
            }
        }
    }
}
}   // namespace f4m_140fb6b50

// @f4 0x142ab4c40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab4c50 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab4c50

// @f4 0x142ab4c70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab4c80 {
extern unsigned char BSPointerHandleManager_HandleManagerLock_2[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock_2);
}
}   // namespace f4m_142ab4c80

// @f4 0x142ab4c80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab4c90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab4c90

// @f4 0x142ab4c90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab4ca0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab4ca0

// @f4 0x142ab4ca0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab4cb0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab4cb0

// @f4 0x142ab4cb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab4cc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab4cc0

// @f4 0x142ab4cc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab4cd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab4cd0

// @f4 0x142ab4cd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab4ce0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ab4ce0

// @f4 0x142ab4ce0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab4cf0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab4cf0

// @f4 0x142ab4d00
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab4d10 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab4d10

// @f4 0x142ab4d20
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142ab4d30 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142ab4d30

// @f4 0x142ab4d40
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142ab4d50 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142ab4d50

// @f4 0x142ab4d60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab4d70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab4d70

// @f4 0x142ab4d70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab4d80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab4d80

// @f4 0x142ab4e00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab4e10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab4e10

// @f4 0x142ab4e20
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab4e30 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab4e30

// @f4 0x142ab4eb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab4ec0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab4ec0

// @f4 0x142ab4ed0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab4ee0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab4ee0

// @f4 0x142ab4f50
// `anonymous namespace'::`dynamic initializer for 'sDefaultExplosionFactory''   explosion.cpp:197
namespace f4m_142ab4f60 {
class IExplosionFactory;

struct ExplosionFactoryLink
{
    const void* first;
    const void* last;
};

extern bool bExplosionFactoriesInitialized_f;
extern ExplosionFactoryLink pExplosionFactoriesA_f;
extern IExplosionFactory sDefaultExplosionFactory_f;
extern "C" void destroy_sDefaultExplosionFactory();

// src: reasoned from the explosion factory storage and its exit handler
void RegisterDefaultExplosionFactory()
{
    if (!bExplosionFactoriesInitialized_f)
    {
        bExplosionFactoriesInitialized_f = true;
        std::memset(&pExplosionFactoriesA_f, 0, sizeof pExplosionFactoriesA_f);
    }
    pExplosionFactoriesA_f.first = &sDefaultExplosionFactory_f;
    std::atexit(destroy_sDefaultExplosionFactory);
}
}   // namespace f4m_142ab4f60

// @f4 0x142ab4f90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab4fa0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6cf4;
extern float DAT_145ad6cf8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6cf4 = fBS2HkScaleSC_f;
    DAT_145ad6cf8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab4fa0

// @f4 0x142ab4fc0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab4fd0 {
extern const float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6ce4;
extern float DAT_145ad6ce8;

// Static initialiser: sets the three components of a vector to the same value.
void bhkConvert_init_vHk2BSScaleSC()
{
    float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f = value;
    DAT_145ad6ce4 = value;
    DAT_145ad6ce8 = value;
}
}   // namespace f4m_142ab4fd0

// @f4 0x142be8550
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8560 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be8560() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8560

// @f4 0x142be85b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be85c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be85c0

// @f4 0x142be85c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be85d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be85d0

// @f4 0x142be85d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be85e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be85e0

// @f4 0x142be85e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be85f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be85f0

// @f4 0x142be85f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be8600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be8600

// @f4 0x142be8600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be8610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be8610

// @f4 0x142be8610
// `dynamic atexit destructor for 'fDebrisDecalTimer''
namespace f4m_142be8620 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fDebrisDecalTimer_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDebrisDecalTimer:Decals" (the key of the setting at fDebrisDecalTimer_f)
void DestroyINISetting_fDebrisDecalTimer_Decals()
{
	fDebrisDecalTimer_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fDebrisDecalTimer_f));
	Setting_dtor(&fDebrisDecalTimer_f);
}
}   // namespace f4m_142be8620

// @f4 0x142be8650
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxLinearSpeedAfterExplosion''
namespace f4m_142be8660 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1437b2bc0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxLinearSpeedAfterExplosion:Explosion" (the key of the setting at DAT_1437b2bc0)
void DestroyINISetting_fMaxLinearSpeedAfterExplosion_Explosion()
{
	DAT_1437b2bc0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1437b2bc0));
	Setting_dtor(&DAT_1437b2bc0);
}
}   // namespace f4m_142be8660

// @f4 0x142be86d0
// `anonymous namespace'::`dynamic atexit destructor for 'sDefaultExplosionFactory''
namespace f4m_142be86e0 {
class IExplosionFactory
{
public:
    virtual ~IExplosionFactory() {}
};

// Keeps the factory that makes the explosions.
class ExplosionManager
{
public:
    ExplosionManager() { memset(this, 0, sizeof(*this)); }
    void SetFactory(IExplosionFactory* factory) { pFactory = factory; }

    IExplosionFactory* pFactory;
    IExplosionFactory* pDefault;
};
extern bool bExplosionFactoriesInitialized_f;          // set once the manager exists
extern ExplosionManager pExplosionFactoriesA_f;

inline ExplosionManager& GetExplosionManager()
{
    if (!bExplosionFactoriesInitialized_f)
    {
        bExplosionFactoriesInitialized_f = true;
        new (&pExplosionFactoriesA_f) ExplosionManager;
    }
    return pExplosionFactoriesA_f;
}

class DefaultExplosionFactory : public IExplosionFactory
{
public:
    virtual ~DefaultExplosionFactory() { GetExplosionManager().SetFactory(0); }
};
extern DefaultExplosionFactory sDefaultExplosionFactory_f;

// Exit-time destructor of the default explosion factory: takes it out of the manager.
void destroy_sDefaultExplosionFactory()
{
    sDefaultExplosionFactory_f.DefaultExplosionFactory::~DefaultExplosionFactory();
}
}   // namespace f4m_142be86e0
