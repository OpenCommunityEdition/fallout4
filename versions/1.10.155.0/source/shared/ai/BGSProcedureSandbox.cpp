#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <float.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1406f2fc0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406f2fd0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406f2fd0

// @f4 0x1406f2fe0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406f2ff0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406f2ff0

// @f4 0x1406f3020
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406f3030 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406f3030

// @f4 0x1406f3030
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406f3040 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f3040

// @f4 0x1406f3080
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406f3090 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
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
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool lambda_4b841932_op_call(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406f3090

// @f4 0x1406f30e0
// <lambda_cb5c12be5c69b7ac1946c98f08c3f90f>::operator()   aiprocess.h:1380
namespace f4m_1406f30f0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_cb5c12be_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406f30f0

// @f4 0x1406f3110
// <lambda_1dc3bda0f6a928dc39c82eb287acfabc>::operator()   aiprocess.h:1395
namespace f4m_1406f3120 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_1dc3bda0_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406f3120

// @f4 0x1406f32e0
// SandBoxTarget::LoadGame   bgsproceduresandbox.cpp:328
namespace f4m_1406f32f0 {
struct Object;

struct Member4_Object
{
	char data[0x4];
};

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void BGSLoadGameBuffer_LoadFormID(unsigned __int64, Object*);

void SandBoxTarget_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k4, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->kc, 4, 4);
	BGSLoadGameBuffer_LoadFormID(auiArg1, apThis);
}
}   // namespace f4m_1406f32f0

// @f4 0x1406f3360
// SandboxFurnitureInfo::SandboxFurnitureInfo   bgsproceduresandbox.cpp:344
namespace f4m_1406f3370 {
struct Obj_1406f3370 {
    int32_t a;        // 0x00
    int64_t b;        // 0x08
    char pad[0x28 - 0x10];
    char sub[0x40 - 0x28];   // 0x28
    int32_t index;    // 0x40
    char pad2[4];
    uint8_t flag;     // 0x48
};

void SubgraphIdentifier_ctor(void* p);

Obj_1406f3370* SandboxFurnitureInfo_ctor(Obj_1406f3370* self)
{
    self->a = 0;
    self->b = 0;
    SubgraphIdentifier_ctor(self->sub);
    self->index = -1;
    self->flag = 0;
    return self;
}
}   // namespace f4m_1406f3370

// @f4 0x1406f33e0
// SandboxFurnitureInfo::SaveGame   bgsproceduresandbox.cpp:352
namespace f4m_1406f33f0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct Buffer_1402abb20 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void SandboxFurnitureInfo_SaveGame(uint32_t* value, Buffer_1402abb20* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}
}   // namespace f4m_1406f33f0

// @f4 0x1406f3450
// BGSProcedureSandbox::GetNumParamsExpected   bgsproceduresandbox.cpp:259
namespace f4m_1406f3460 {
// src: RTTI .?AVBGSProcedureSandbox@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSandbox {
public:
    virtual uint32_t BGSProcedureSandbox_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureSandbox_GetSandbox();  // vtable slot 24
};

// Returns the constant 16 for this class.
uint32_t BGSProcedureSandbox::BGSProcedureSandbox_GetNumParamsExpected()
{
    return 16;
}
}   // namespace f4m_1406f3460

// @f4 0x1406f40a0
// BGSProcedureSandbox::InitSDM   bgsproceduresandbox.cpp:266
namespace f4m_1406f40b0 {
class BGSProcedureSandbox; // src: RTTI
class IProcedure;          // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_op_assign( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash( ProcedureFactoryTable* table );
extern "C" int  atexit_f( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_op_assign( this, BSFixedString_ctor( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureSandbox, IProcedure>      ProcedureSandboxCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureSandbox_f;
extern "C" uint32_t      DAT_145a057d8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureSandbox();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureSandboxFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Sandbox" );

    if ( ( DAT_145a057d8 & 1 ) == 0 )
    {
        DAT_145a057d8 |= 1;
        void* self = new ( &autoRegBGSProcedureSandbox_f )
            AutoRegisterFactory<ProcedureSandboxCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureSandbox_f ) AutoRegisterCreator<BGSProcedureSandbox, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureSandbox );
    }
}
}   // namespace f4m_1406f40b0

// @f4 0x1406f4480
// BGSProcedureSandboxExecState::CleanUp   bgsproceduresandbox.cpp:3681
namespace f4m_1406f4490 {
uint64_t BGSSceneFillerSingleton_UnRegisterSceneFiller(uint64_t, uint64_t);
class DispatchInterface1406f4490_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t AIProcess_SetSandboxLocation(uint64_t, uint32_t);

extern uint64_t DAT_145a057e0;

uint64_t BGSProcedureSandboxExecState_CleanUp(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = DAT_145a057e0;
    const uint64_t callResult1 = BGSSceneFillerSingleton_UnRegisterSceneFiller(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    if (value4 == 0) {
        return callResult1;
    }
    reinterpret_cast<DispatchInterface1406f4490_2e*>(value4)->Invoke(arg2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7 + 0x300);
    if (value8 == 0) {
        return value7;
    }
    const uint64_t callResult3 = AIProcess_SetSandboxLocation(value8, 0);
    return callResult3;
}
}   // namespace f4m_1406f4490

// @f4 0x1406f44e0
// BGSProcedureSandboxExecState::RecycleChildren   bgsproceduresandbox.cpp:3707
namespace f4m_1406f44f0 {
// An object handed back to the shared handler registry: slot 23 (vtable offset 0xB8) gives its key.
class SandboxExecObjectVirtuals23 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void* GetHandlerKey();  // 23
};

// An object handed back to the procedure handler registry: slot 5 (vtable offset 0x28) gives its key.
class SandboxExecProcedureObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void* GetHandlerKey();  // 5
};

// A handler: slot 2 releases an object.
class SandboxExecHandler {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(void* object);  // 2
};

// A reference-counted object (count at +0x08; slot 0 deletes it).
class SandboxExecRefCounted {
public:
    virtual void DeleteThis(uint32_t flags);  // 0
    volatile long refCount;  // 08
};

// An intrusively counted block (count at +0x00).
struct SandboxExecShared {
    volatile long refCount;  // 00
};

// One 0x50-byte sandbox entry: a counted object at +0x08.
struct SandboxExecEntry {
    void* unk00;                   // 00
    SandboxExecRefCounted* item;   // 08
    char unk10[0x40];              // 10
};

// A growable array: its data, capacity and size.
struct SandboxExecArray {
    void* data;         // 00
    uint64_t capacity;  // 08
    uint32_t size;      // 10
};

// The sandbox procedure's running state.
struct SandboxExecState {
    void* vtable;                              // 00
    uint32_t phase;                            // 08
    char unk0C[0x04];                          // 0C
    SandboxExecArray points;                   // 10
    SandboxExecArray entries;                  // 28
    SandboxExecObjectVirtuals23* object40;     // 40
    char unk48[0x10];                          // 48
    SandboxExecShared* shared;                 // 58
    uint32_t unk60;                            // 60
    char unk64[0x0C];                          // 64
    SandboxExecProcedureObject* object70;      // 70
};

void BGSProcedureSandboxExecState_ReleaseReservations(SandboxExecState* state);                       // resets the base state
void BSTArrayHeapAllocator_Deallocate(SandboxExecArray* array);                       // frees an array's storage
void* BSTSingletonImplicit_QInstance_2();                                             // the procedure handler registry
SandboxExecHandler* BSTFactoryManager_GetFactory(void* registry, void* key);      // a procedure handler, or NULL
void* BSTSingletonImplicit_QInstance_3();                                             // the shared handler registry
SandboxExecHandler* BSTFactoryManager_GetFactory_2(void* registry, void* key);      // a shared handler, or NULL
void BSActorPathingMessageQueue_scalar_deleting_destructor(SandboxExecShared* shared, uint32_t flags);     // deletes the block

// Frees an array's storage, if it has any, and empties it.
inline void SandboxExecClear(SandboxExecArray& array)
{
    if (array.data) {
        BSTArrayHeapAllocator_Deallocate(&array);
        array.size = 0;
    }
}

// Drops the reference on a shared block and forgets it.
inline void SandboxExecReset(SandboxExecShared*& shared)
{
    SandboxExecShared* block = shared;
    if (block) {
        shared = NULL;
        if (_InterlockedDecrement(&block->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_destructor(block, 1);
        }
    }
}

// src: RTTI .?AVBGSProcedureSandboxExecState@@, virtual function slot 2; the real name is not known yet.
// Clears the state: resets the base, frees its point list and its entries (dropping each entry's object), hands both
// held objects back to their handlers, drops the shared block and puts a finished phase (4) back to 1.
void BGSProcedureSandboxExecState_RecycleChildren(SandboxExecState* state)
{
    BGSProcedureSandboxExecState_ReleaseReservations(state);
    SandboxExecClear(state->points);
    SandboxExecEntry* entries = static_cast<SandboxExecEntry*>(state->entries.data);
    if (entries) {
        const uint32_t count = state->entries.size;
        for (uint32_t i = 0; i < count; ++i) {
            SandboxExecRefCounted* item = entries[i].item;
            if (item && _InterlockedDecrement(&item->refCount) == 0) {
                item->DeleteThis(1);
            }
        }
        BSTArrayHeapAllocator_Deallocate(&state->entries);
        state->entries.size = 0;
    }
    if (state->phase == 4) {
        state->phase = 1;
    }
    SandboxExecProcedureObject* procedureObject = state->object70;
    if (procedureObject) {
        SandboxExecHandler* handler = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance_2(), procedureObject->GetHandlerKey());
        if (handler) {
            handler->Release(procedureObject);
        }
    }
    SandboxExecObjectVirtuals23* object = state->object40;
    state->object70 = NULL;
    if (object) {
        SandboxExecHandler* handler = BSTFactoryManager_GetFactory_2(BSTSingletonImplicit_QInstance_3(), object->GetHandlerKey());
        if (handler) {
            handler->Release(object);
        }
    }
    state->object40 = NULL;
    SandboxExecReset(state->shared);
    state->unk60 = 0;
    if (state->phase == 4) {
        state->phase = 1;
    }
}
}   // namespace f4m_1406f44f0

// @f4 0x1406f4630
// BGSProcedureSandboxExecState::Process   bgsproceduresandbox.cpp:2741
namespace f4m_1406f4640 {
struct Process_1406f4640;

struct Actor_1406f4640
{
    uint8_t            unk000[0x300];
    Process_1406f4640* process; // 0x300
};

void     AIProcess_SetTarget(Process_1406f4640* process, Actor_1406f4640* actor, const int32_t& value);
uint32_t Actor_GetProcessLevel(Actor_1406f4640* actor); // the actor's state

struct Handler_1406f4640
{
    void BGSProcedureSandboxExecState_Process(Actor_1406f4640** const* actor);
    void BGSProcedureSandboxExecState_ProcessHigh(Actor_1406f4640** const* actor); // handles state 0
    void BGSProcedureSandboxExecState_ProcessLow(Actor_1406f4640** const* actor); // handles states 1 to 3

    uint8_t  unk00[0xB8];
    uint32_t value; // 0xB8
};

// Passes the value to the actor's process, then handles the actor by its state.
void Handler_1406f4640::BGSProcedureSandboxExecState_Process(Actor_1406f4640** const* actor)
{
    Actor_1406f4640* a = **actor;
    if (a->process)
    {
        AIProcess_SetTarget(a->process, a, value);
        switch (Actor_GetProcessLevel(a))
        {
        case 0:
            BGSProcedureSandboxExecState_ProcessHigh(actor);
            break;
        case 1:
        case 2:
        case 3:
            return BGSProcedureSandboxExecState_ProcessLow(actor);
        }
    }
}
}   // namespace f4m_1406f4640

// @f4 0x1406f5e20
// BGSProcedureSandboxExecState::SetProcedureAndTarget   bgsproceduresandbox.cpp:1308
namespace f4m_1406f5e30 {
class TESObjectREFR;
class IAITarget;
class IAIWorldLocation;
class PackageTarget;
class BGSProcessParams;

enum PACK_TARG_TYPE
{
    PTT_REF = 0
};

namespace BGSSandbox
{
    enum PROCEDURE
    {
        PROC_SIT = 0,
        PROC_SLEEP = 1,
        PROC_EAT = 2,
        PROC_FURNITURE = 3,
        PROC_WANDER = 4,
        PROC_IDLE_MARKER = 5,
        PROC_ANY_FURNITURE = 6
    };
}

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs)
    {
        this->iBits = aRhs.iBits;
        return *this;
    }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 aValue, unsigned int auiSeed);
}

class AiFormulas
{
public:
    static float ComputeRandomSandboxSubProcessDuration(float afEnergy, int aeProcedure);
};

class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
};

struct BGSProcedureCleanUpContext
{
    void* pActor;      // 00
    void* pTarget;     // 08
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext& arContext);
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual const BSFixedString& GetTypeName() const;
};

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator();
    virtual T* CreateObject() const;
    virtual void DestroyObject(T* apObject) const;
};

struct FactoryEntry
{
    BSFixedString key;                                  // 00
    IBSTCreator<IProcedureTreeExecState>* pValue;       // 08
    FactoryEntry* pNext;                                // 10
};

class BSTProcedureFactoryManager
{
public:
    uint32_t unk00;              // 00
    uint32_t unk04;              // 04
    uint32_t uiFree;             // 08
    uint32_t uiSize;             // 0C
    uint32_t unk10;              // 10
    uint32_t unk14;              // 14
    FactoryEntry* pTerminator;   // 18
    uint8_t Storage[0x1800];     // 20
    FactoryEntry* pTable;        // 1820
};

BSTProcedureFactoryManager& BSTSingletonImplicit_QInstance_2();
IBSTCreator<IProcedureTreeExecState>* BSTFactoryManager_GetFactory(BSTProcedureFactoryManager& arManager, const BSFixedString& arName);

class Calendar;
extern Calendar* DAT_1458d0ac0;
float Calendar_GetHour(Calendar* apCalendar);

extern BSFixedString BGSTypedItem_TypeName;
extern BSFixedString BGSTypedItem_TypeName_2;
extern BSFixedString BGSTypedItem_TypeName_3;
extern BSFixedString BGSTypedItem_TypeName_4;

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    void InitSit(IAITarget* apTarget);
    void InitSleep(IAITarget* apTarget);
};

class BGSProcedureEatExecState : public IProcedureTreeExecState
{
public:
    void Init(bool abStart);
};

class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    void Init(const IAIWorldLocation* apLocation, bool abPreferred, float afMinDist);
};

class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    void Init(BSPointerHandle<TESObjectREFR> ahMarker, bool abStart);
};

class BGSProcessParams
{
public:
    void* pActor;        // 00
    uint8_t unk08[0x10];
    void* pTarget;       // 18
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;               // 00
    IProcedureTreeExecState& rExecState;     // 08
    bool bNodeDone;                          // 10
    bool bNodeSucceeded;                     // 11
    bool bSuccessCompletesPackage;           // 12
};

class BGSPackageDataRef
{
public:
    void* pVTable;                 // 00
    uint8_t unk08[0x10];
    PackageTarget* pTarget;        // 18
};

class BGSProcedureSandboxExecState
{
public:
    void SetProcedureAndTarget(BGSProcessContext& arContext, BGSSandbox::PROCEDURE aeProcedure,
                               BSPointerHandle<TESObjectREFR> ahTarget);

    void* pVTable;                                     // 00
    uint8_t unk08[0x38];
    const IAIWorldLocation* pLocation;                 // 40
    uint8_t unk48[0x20];
    BGSSandbox::PROCEDURE eProcedure;                  // 68
    IProcedureTreeExecState* pProcedureExecState;      // 70
    BGSPackageDataRef TargetWrapper;                   // 78
    float fProcedureDuration;                          // 98
    float fLastTimeChanged;                            // 9C
    uint8_t unkA0[0x18];
    BSPointerHandle<TESObjectREFR> hCurrentTargetObject; // B8
    uint8_t unkBC[0x14];
    float fEnergy;                                     // D0
    float fMinWanderDist;                              // D4
    uint8_t unkD8[0xF];
    bool bWanderPreferred;                             // E7
};

static const FactoryEntry* GetAt(const BSTProcedureFactoryManager& arManager, unsigned int aHashValue,
                                 const BSFixedString& aKey)
{
    const FactoryEntry* result = 0;
    if (arManager.pTable)
    {
        const FactoryEntry* entry = &arManager.pTable[(arManager.uiSize - 1) & aHashValue];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->key.pData == aKey.pData)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != arManager.pTerminator);
        }
    }
    return result;
}

static __forceinline IProcedureTreeExecState* CreateExecState(const BSFixedString& aName)
{
    IProcedureTreeExecState* result = 0;
    BSTProcedureFactoryManager& manager = BSTSingletonImplicit_QInstance_2();
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aName.pData, 0);
    const FactoryEntry* entry = GetAt(manager, hash, aName);
    if (entry)
    {
        IBSTCreator<IProcedureTreeExecState>* creator = entry->pValue;
        if (creator)
            result = creator->CreateObject();
    }
    return result;
}

// src: PC_PDB_2019 0x1406f5e30
void BGSProcedureSandboxExecState::SetProcedureAndTarget(BGSProcessContext& arContext,
                                                         BGSSandbox::PROCEDURE aeProcedure,
                                                         BSPointerHandle<TESObjectREFR> ahTarget)
{
    if (pProcedureExecState)
    {
        BGSProcedureCleanUpContext cleanUpContext;
        cleanUpContext.pActor = arContext.rParams.pActor;
        cleanUpContext.pTarget = arContext.rParams.pTarget;
        pProcedureExecState->CleanUp(cleanUpContext);
        IProcedureTreeExecState* old = pProcedureExecState;
        if (old)
        {
            const BSFixedString& name = old->GetTypeName();
            IBSTCreator<IProcedureTreeExecState>* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance_2(), name);
            if (creator)
                creator->DestroyObject(old);
        }
        pProcedureExecState = 0;
    }
    eProcedure = aeProcedure;
    hCurrentTargetObject = ahTarget;
    fLastTimeChanged = Calendar_GetHour(DAT_1458d0ac0);
    fProcedureDuration = AiFormulas::ComputeRandomSandboxSubProcessDuration(fEnergy, eProcedure);
    PackageTarget* target = TargetWrapper.pTarget;
    target->SetTargType(PTT_REF);
    target->SetTargReference(hCurrentTargetObject);

    IProcedureTreeExecState* state;
    switch (aeProcedure)
    {
    case BGSSandbox::PROC_SIT:
    case BGSSandbox::PROC_FURNITURE:
    case BGSSandbox::PROC_ANY_FURNITURE:
        state = CreateExecState(BGSTypedItem_TypeName);
        pProcedureExecState = state;
        static_cast<BGSProcedureSitSleepExecState*>(state)->InitSit((IAITarget*)&TargetWrapper);
        break;
    case BGSSandbox::PROC_SLEEP:
        state = CreateExecState(BGSTypedItem_TypeName);
        pProcedureExecState = state;
        static_cast<BGSProcedureSitSleepExecState*>(state)->InitSleep((IAITarget*)&TargetWrapper);
        break;
    case BGSSandbox::PROC_EAT:
        state = CreateExecState(BGSTypedItem_TypeName_2);
        pProcedureExecState = state;
        static_cast<BGSProcedureEatExecState*>(state)->Init(true);
        break;
    case BGSSandbox::PROC_WANDER:
        state = CreateExecState(BGSTypedItem_TypeName_3);
        pProcedureExecState = state;
        static_cast<BGSProcedureWanderExecState*>(state)->Init(pLocation, bWanderPreferred, fMinWanderDist);
        break;
    case BGSSandbox::PROC_IDLE_MARKER:
        state = CreateExecState(BGSTypedItem_TypeName_4);
        pProcedureExecState = state;
        static_cast<BGSProcedureUseIdleMarkerExecState*>(state)->Init(hCurrentTargetObject, false);
        break;
    }
}
}   // namespace f4m_1406f5e30

// @f4 0x1406f6430
// BGSProcedureSandboxExecState::IsActivityFinished   bgsproceduresandbox.cpp:466
namespace f4m_1406f6440 {
// BGSProcedureSandboxExecState::IsActivityFinished  // src: PDB 1.10.155

struct Calendar;
extern unsigned __int64 DAT_1458d0ac0;
extern const float DAT_142cb8f90;  // 24.0f
extern const float DAT_142cf8590;  // -24.0f

uint32_t Calendar_GetMidnightsPassed(Calendar* calendar);
float Calendar_GetHour(Calendar* calendar);

struct BGSProcedureSandboxExecState
{
    unsigned char pad00[0xc4];
    unsigned int iActivityStartDay;   // 0xc4  // src: PDB 1.10.155
    float fActivityStartHour;         // 0xc8  // src: PDB 1.10.155
    float fActivityDuration;          // 0xcc  // src: PDB 1.10.155
    unsigned char padD0[8];
    int eActivity;                    // 0xd8  // src: PDB 1.10.155
};

bool BGSProcedureSandboxExecState_IsActivityFinished(BGSProcedureSandboxExecState* state, bool* abJustEndedTodayOut)
{
    unsigned int midnightsPassed = Calendar_GetMidnightsPassed(reinterpret_cast<Calendar*>(DAT_1458d0ac0));
    float hour = Calendar_GetHour(reinterpret_cast<Calendar*>(DAT_1458d0ac0));
    bool justEndedToday = false;

    if (state->eActivity == -1)
        return true;

    unsigned int endDay = state->iActivityStartDay;
    float endTime = state->fActivityDuration + state->fActivityStartHour;
    while (endTime >= DAT_142cb8f90)
    {
        endTime = endTime + DAT_142cf8590;
        ++endDay;
    }

    if (midnightsPassed == endDay)
    {
        if (!(hour >= endTime))
            return false;
        justEndedToday = true;
    }
    else if (midnightsPassed < endDay)
    {
        return false;
    }

    if (abJustEndedTodayOut != nullptr)
        *abJustEndedTodayOut = justEndedToday;
    return true;
}
}   // namespace f4m_1406f6440

// @f4 0x1406f64f0
// BGSProcedureSandboxExecState::IsActivityActive   bgsproceduresandbox.cpp:503
namespace f4m_1406f6500 {
extern const float DAT_142cb8f90;   // 24.0f
extern const float DAT_142cf8590;   // -24.0f
class Calendar {
public:
    uint32_t GetMidnightsPassed() const;
    float Calendar_GetHour() const;   // Calendar::GetHour
};
extern Calendar* DAT_1458d0ac0;   // Calendar singleton
class BGSProcedureSandboxExecState {
public:
    virtual ~BGSProcedureSandboxExecState();
protected:
    bool IsActivityActive() const;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint32_t unkc0;
    uint32_t uiStartDay;     // c4
    float fStartHour;        // c8
    float fDuration;         // cc
    uint64_t unkd0;
    int32_t iActivity;       // d8
};

// src: PC_PDB_2019 0x1406f6500
bool BGSProcedureSandboxExecState::IsActivityActive() const {
    uint32_t uiDay = DAT_1458d0ac0->GetMidnightsPassed();
    float fHour = DAT_1458d0ac0->Calendar_GetHour();
    if (iActivity == -1)
        return true;
    float fStart = fStartHour;
    uint32_t uiEndDay = uiStartDay;
    float fEnd = fStart + fDuration;
    while (fEnd >= DAT_142cb8f90) {
        fEnd += DAT_142cf8590;
        ++uiEndDay;
    }
    if (uiDay < uiStartDay || uiDay > uiEndDay)
        return false;
    if (uiDay == uiStartDay && !(fHour >= fStart))
        return false;
    if (uiDay == uiEndDay && fHour >= fEnd)
        return false;
    return true;
}
}   // namespace f4m_1406f6500

// @f4 0x1406f65a0
// BGSProcedureSandboxExecState::SetUpNextActivity   bgsproceduresandbox.cpp:593
namespace f4m_1406f65b0 {
class Calendar {
public:
    unsigned GetMidnightsPassed() const;
};

extern Calendar* DAT_1458d0ac0;
extern "C" float Calendar_GetHour(const Calendar* calendar);

class AiFormulas {
public:
    static void ComputeRandomSandboxActivityStartAndDuration(int activity, float& start, float& duration);
};

class BGSProcedureSandboxExecState {
protected:
    bool IsActivityFinished(bool* endedToday);
    void SetUpNextActivity();

private:
    char previousState[0xc4];
    unsigned activityDay;
    float activityStart;
    float activityDuration;
    char activityData[8];
    int activity;
};

// src: PC_PDB_2019 0x1406f65b0
void BGSProcedureSandboxExecState::SetUpNextActivity() {
    bool endedToday = false;
    if (!IsActivityFinished(&endedToday))
        return;
    const unsigned today = DAT_1458d0ac0->GetMidnightsPassed();
    const float hour = Calendar_GetHour(DAT_1458d0ac0);
    const bool avoidRepeat = endedToday;
    float start = FLT_MAX;
    float duration = FLT_MAX;
    float bestDelay = FLT_MAX;
    float bestStart = FLT_MAX;
    float bestDuration = FLT_MAX;
    unsigned bestDay = 0;
    int bestActivity = -2;
    bool found = false;

    for (int candidate = 0; candidate < 4; ++candidate) {
        AiFormulas::ComputeRandomSandboxActivityStartAndDuration(candidate, start, duration);
        const bool passed = hour >= start + duration;
        if (avoidRepeat && !passed && candidate == activity)
            continue;

        const float delay = (passed ? start + 24.0f : start) - hour;
        const bool startsNow = !(delay > 0.0f);
        if (startsNow || !(delay >= bestDelay)) {
            bestDelay = delay;
            bestActivity = candidate;
            bestStart = start;
            bestDay = passed ? today + 1 : today;
            bestDuration = duration;
            found = true;
            if (startsNow)
                break;
        }
    }

    if (found) {
        activityStart = bestStart;
        activityDuration = bestDuration;
        activity = bestActivity;
        activityDay = bestDay;
    }
}
}   // namespace f4m_1406f65b0

// @f4 0x1406f8ac0
// BGSProcedureSandboxExecState::SaveGame   bgsproceduresandbox.cpp:1853
namespace f4m_1406f8ad0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref.m_pointer);
    return ref;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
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
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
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
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: symbol map (BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>)
class ObjectRefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectRefHandle& operator[](uint32_t index) const { return static_cast<ObjectRefHandle*>(data)[index]; }
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    // src: reasoned name (slot 5, the type name saved before the state)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: PC_PDB_2019 (SandBoxTarget)
struct SandBoxTarget
{
    void SaveGame(BGSSaveFormBuffer* buffer) const;

    uint8_t pad00[0x14];
};

// src: PC_PDB_2019 (SandboxFurnitureInfo)
struct SandboxFurnitureInfo
{
    uint32_t uiFurniture;
    uint8_t pad04[0x50 - 0x04];
};

// src: symbol map (BSTArray<SandBoxTarget, BSTArrayHeapAllocator>)
class SandBoxTargetArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    SandBoxTarget& operator[](uint32_t index) const { return static_cast<SandBoxTarget*>(data)[index]; }
};

// src: symbol map (BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>)
class SandboxFurnitureInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    SandboxFurnitureInfo& operator[](uint32_t index) const { return static_cast<SandboxFurnitureInfo*>(data)[index]; }
};

class PackageTarget;
class BSActorPathingMessageQueue;

namespace BGSSandbox
{
    enum STATE { };
    enum PROCEDURE { };
    enum ACTIVITY { };
}

// src: PC_PDB_2019 (BGSPackageDataRef)
struct BGSPackageDataRef
{
    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (BGSProcedureSandboxExecState)
class BGSProcedureSandboxExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefHandle();
    }

    BGSSandbox::STATE eState;                                       // 08
    SandBoxTargetArray PotentialTargets;                            // 10
    SandboxFurnitureInfoArray PotentialFurnitures;                  // 28
    const IAIWorldLocation* pLocation;                              // 40
    const PackageTarget* pAllowedTargets;                           // 48
    BSTSmartPointer<BSPathingRequest> spPathRequest;                // 50
    BSActorPathingMessageQueue* spPathToFurnitureQueue;             // 58
    int32_t iNumPendingPathRequests;                                // 60
    uint32_t uiBitFlag;                                             // 64
    BGSSandbox::PROCEDURE eProcedure;                               // 68
    IProcedureTreeExecState* pProcedureExecState;                   // 70
    BGSPackageDataRef TargetWrapper;                                // 78
    float fProcedureDuration;                                       // 98
    float fLastTimeChanged;                                         // 9c
    AITimeStamp NextTimeToChangeLocations;                          // a0
    AITimeStamp NextTimeToScanWorld;                                // a4
    AITimeStamp AtLocationLongEnough;                               // a8
    int32_t iIdleMarkers;                                           // ac
    float HeightUp;                                                 // b0
    float HeightDown;                                               // b4
    ObjectRefHandle hCurrentTargetObject;                           // b8
    uint8_t cCurrentTargetMarker;                                   // bc
    ObjectRefHandle hPrevTargetObject;                              // c0
    uint32_t iActivityStartDay;                                     // c4
    float fActivityStartHour;                                       // c8
    float fActivityDuration;                                        // cc
    float fEnergy;                                                  // d0
    float fMinWanderDist;                                           // d4
    BGSSandbox::ACTIVITY eActivity;                                 // d8
    uint8_t ucProcedureWeight[7];                                   // dc
    bool bStarted;                                                  // e3
    bool bShouldPickNewProcedure;                                   // e4
    bool bChair;                                                    // e5
    bool bBed;                                                      // e6
    bool bWanderPreferred;                                          // e7
    bool bMightHaveNextLocation;                                    // e8
    bool bReservationWasStolen;                                     // e9
    bool bUseOwnedOnly;                                             // ea
    bool bSceneFiller;                                              // eb
};

// src: PC_PDB_2019 0x1406f8ad0
void BGSProcedureSandboxExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    apSaveGameBuffer->SaveDataEndian(&eState, sizeof(eState), sizeof(eState), 0);
    apSaveGameBuffer->SaveDataEndian(&eProcedure, sizeof(eProcedure), sizeof(eProcedure), 0);
    apSaveGameBuffer->Write(fProcedureDuration);
    apSaveGameBuffer->Write(fLastTimeChanged);
    apSaveGameBuffer->Write(bStarted);
    NextTimeToChangeLocations.SaveGame(apSaveGameBuffer);
    NextTimeToScanWorld.SaveGame(apSaveGameBuffer);
    AtLocationLongEnough.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bShouldPickNewProcedure);
    apSaveGameBuffer->Write(bChair);
    apSaveGameBuffer->Write(bBed);
    apSaveGameBuffer->Write(bWanderPreferred);
    apSaveGameBuffer->Write(iIdleMarkers);
    apSaveGameBuffer->Write(cCurrentTargetMarker);
    apSaveGameBuffer->Write(iActivityStartDay);
    apSaveGameBuffer->Write(fActivityStartHour);
    apSaveGameBuffer->Write(fActivityDuration);
    apSaveGameBuffer->Write(fEnergy);
    apSaveGameBuffer->SaveDataEndian(&eActivity, sizeof(eActivity), sizeof(eActivity), 0);
    apSaveGameBuffer->SaveDataEndian(ucProcedureWeight, sizeof(ucProcedureWeight), sizeof(ucProcedureWeight[0]), 0);
    SaveRef(apSaveGameBuffer, hCurrentTargetObject);
    SaveRef(apSaveGameBuffer, hPrevTargetObject);
    const SandBoxTargetArray* targets = &PotentialTargets;
    const uint32_t targetCount = targets ? PotentialTargets.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(targetCount);
    for (uint32_t i = 0; i < targetCount; ++i)
        (*targets)[i].SaveGame(apSaveGameBuffer);
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    if (pProcedureExecState) {
        apSaveGameBuffer->SaveString(pProcedureExecState->GetSaveTypeName().QString(), 0);
        pProcedureExecState->SaveGame(apSaveGameBuffer, apCustomData);
    } else {
        apSaveGameBuffer->SaveString("", 0);
    }
    apSaveGameBuffer->Write(uiBitFlag);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(fMinWanderDist);
    apSaveGameBuffer->Write(bReservationWasStolen);
    apSaveGameBuffer->Write(bSceneFiller);
    apSaveGameBuffer->Write(bUseOwnedOnly);
    apSaveGameBuffer->Write(HeightUp);
    apSaveGameBuffer->Write(HeightDown);
    const SandboxFurnitureInfoArray* furnitures = &PotentialFurnitures;
    const uint32_t furnitureCount = furnitures ? PotentialFurnitures.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(furnitureCount);
    for (uint32_t i = 0; i < furnitureCount; ++i)
        apSaveGameBuffer->Write((*furnitures)[i].uiFurniture);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_1406f8ad0

// @f4 0x1406f9110
// BGSProcedureSandboxExecState::LoadGame   bgsproceduresandbox.cpp:1925
namespace f4m_1406f9120 {
struct SaveReader;
struct LoadContext;
struct Entry { unsigned formId, first, second, third, fourth; };
struct InternedName { const char* text; };
struct Procedure;
struct ProcedureFactory { virtual ~ProcedureFactory(); virtual Procedure* Create() = 0; };
struct Bucket { const char* key; ProcedureFactory* factory; Bucket* next; };
struct Registry;
struct BGSProcedureSandboxExecState;
struct PathReader { void** methods; SaveReader* reader; };

extern void BGSLoadGameBuffer_LoadDataEndian(SaveReader*, void*, unsigned, unsigned);
extern void AITimeStamp_LoadGame(void*, SaveReader*);
extern void BGSLoadGameBuffer_LoadFormID(SaveReader*, void*);
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(SaveReader*);
extern void BSTArray_SetSize(void*, unsigned);
extern void BSTArray_SetSize_2(void*, unsigned);
extern void BSFixedString_ctor_2(InternedName*);
extern void BSFixedString_dtor(InternedName*);
extern void BGSLoadGameBuffer_LoadStringA(SaveReader*, InternedName*);
extern Registry* BSTSingletonImplicit_QInstance_3();
extern Registry* BSTSingletonImplicit_QInstance_2();
extern void BSCRC32_GenerateCRC(unsigned*, const char*, unsigned);
extern void PathingStreamLoadGame_ctor(PathReader*, SaveReader*);
extern void PathingStreamLoadGame_dtor(PathReader*);
template<class T> inline T& member(void* object, size_t offset)
{
    return *reinterpret_cast<T*>(static_cast<char*>(object) + offset);
}
template<unsigned BucketOffset>
inline void FindEntry(Registry* registry, const InternedName& name, Bucket*& found)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, name.text, 0);
    Bucket* buckets = member<Bucket*>(registry, BucketOffset);
    Bucket* result = 0;
    if (buckets) {
        Bucket* entry = &buckets[hash & (member<unsigned>(registry, 0xc) - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == name.text) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != member<Bucket*>(registry, 0x18));
        }
    }
    found = result;
}
struct ProcedureMethods {
    void* baseMethods[7];
    void (*loadState)(Procedure*, SaveReader*, LoadContext*);
    void* procedureMethods[17];
    void (*loadProcedure)(Procedure*, SaveReader*);
};
struct Procedure { ProcedureMethods* methods; };
struct PathMethods {
    void* inherited[13];
    void (*readPath)(PathReader*, void*);
};

void BGSProcedureSandboxExecState_LoadGame(BGSProcedureSandboxExecState* state, SaveReader* reader, LoadContext* context)
{
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0x8), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0x68), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0x98), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0x9c), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned char>(state, 0xe3), 1, 1);
    AITimeStamp_LoadGame(&member<float>(state, 0xa0), reader);
    AITimeStamp_LoadGame(&member<float>(state, 0xa4), reader);
    AITimeStamp_LoadGame(&member<float>(state, 0xa8), reader);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned char>(state, 0xe4), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned char>(state, 0xe5), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned char>(state, 0xe6), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned char>(state, 0xe7), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0xac), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned char>(state, 0xbc), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0xc4), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0xc8), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0xcc), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0xd0), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0xd8), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned char>(state, 0xdc), 7, 1);
    BGSLoadGameBuffer_LoadFormID(reader, &member<unsigned>(state, 0xb8));
    BGSLoadGameBuffer_LoadFormID(reader, &member<unsigned>(state, 0xc0));
    unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(reader);
    Entry*& entries = member<Entry*>(state, 0x10);
    BSTArray_SetSize(&entries, count);
    for (unsigned i = 0; i < count; ++i) {
        Entry& entry = entries[i];
        BGSLoadGameBuffer_LoadDataEndian(reader, &entry.first, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(reader, &entry.second, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(reader, &entry.fourth, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(reader, &entry.third, 4, 4);
        BGSLoadGameBuffer_LoadFormID(reader, &entry.formId);
    }
    bool hasProcedure;
    BGSLoadGameBuffer_LoadDataEndian(reader, &hasProcedure, 1, 1);
    if (hasProcedure) {
        InternedName name;
        BSFixedString_ctor_2(&name);
        BGSLoadGameBuffer_LoadStringA(reader, &name);
        Procedure* procedure = 0;
        Bucket* entry;
        FindEntry<0x1a0>(BSTSingletonImplicit_QInstance_3(), name, entry);
        if (entry && entry->factory) procedure = entry->factory->Create();
        procedure->methods->loadProcedure(procedure, reader);
        member<Procedure*>(state, 0x40) = procedure;
        BSFixedString_dtor(&name);
    }
    {
    InternedName name;
    BSFixedString_ctor_2(&name);
    BGSLoadGameBuffer_LoadStringA(reader, &name);
    Procedure* child = 0;
        Bucket* entry;
        FindEntry<0x1820>(BSTSingletonImplicit_QInstance_2(), name, entry);
        if (entry && entry->factory) child = entry->factory->Create();
    if (child) {
        child->methods->loadState(child, reader, context);
        member<Procedure*>(state, 0x70) = child;
    }
    BSFixedString_dtor(&name);
    }
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0x64), 4, 4);
    PathReader path;
    PathingStreamLoadGame_ctor(&path, reader);
    reinterpret_cast<PathMethods*>(path.methods)->readPath(&path, &member<char>(state, 0x50));
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0xd4), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned char>(state, 0xe9), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned char>(state, 0xeb), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned char>(state, 0xea), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0xb0), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &member<unsigned>(state, 0xb4), 4, 4);
    unsigned locations = BGSLoadGameBuffer_LoadVariableSizedValue(reader);
    char*& records = member<char*>(state, 0x28);
    BSTArray_SetSize_2(&records, locations);
    for (unsigned i = 0; i < locations; ++i) BGSLoadGameBuffer_LoadDataEndian(reader, records + i * size_t(0x50), 4, 4);
    member<bool>(state, 0xe8) = true;
    PathingStreamLoadGame_dtor(&path);
}
}   // namespace f4m_1406f9120

// @f4 0x1406faf70
// `anonymous namespace'::IsTargetRefAllowed   bgsproceduresandbox.cpp:1444
namespace f4m_1406faf80 {
// addr: 0x1406faf80
// src: PC_PDB_2019 0x1406faf80
// src: public symbol name, PC_PDB_2019 0x1406faf80

struct TESForm_1406faf80
{
    void** vtbl;
    uint8_t pad08[0x12];
    uint8_t cFormType;
};

struct BGSKeywordForm_1406faf80
{
    void** vtbl;
};

struct TESObjectREFR_1406faf80
{
    uint8_t pad00[0x50];
    BGSKeywordForm_1406faf80 keywordForm;
    uint8_t pad58[0x88];
    TESForm_1406faf80* pBaseObject;
};

struct ListVisitor_1406faf80
{
    bool* pbResult;
    TESObjectREFR_1406faf80* pRef;
};

extern "C" void BGSListForm_ForEachInList(TESForm_1406faf80* apList, ListVisitor_1406faf80* apVisitor);

// IsTargetRefAllowed
bool IsTargetRefAllowed_f(TESObjectREFR_1406faf80* apRef, TESForm_1406faf80* apAllowedTargetDefinition, bool abRecurseIntoLists)
{
    bool bresult = false;
    if (apAllowedTargetDefinition) {
        if (((bool (*)(TESForm_1406faf80*))apAllowedTargetDefinition->vtbl[0x170 / 8])(apAllowedTargetDefinition)) {
            bresult = apRef->pBaseObject == apAllowedTargetDefinition;
            return bresult;
        }
        uint8_t formType = apAllowedTargetDefinition->cFormType;
        if (formType == 4) {
            return ((bool (*)(BGSKeywordForm_1406faf80*, TESForm_1406faf80*, void*))apRef->keywordForm.vtbl[1])(&apRef->keywordForm, apAllowedTargetDefinition, 0);
        }
        if (abRecurseIntoLists && formType == 0x5E) {
            ListVisitor_1406faf80 visitor;
            visitor.pbResult = &bresult;
            visitor.pRef = apRef;
            BGSListForm_ForEachInList(apAllowedTargetDefinition, &visitor);
        }
        return bresult;
    }
    return false;
}
}   // namespace f4m_1406faf80

// @f4 0x1406fb060
// <lambda_b3b0934e050379fb107cb16e8dc8021f>::operator()   bgsproceduresandbox.cpp:1460
namespace f4m_1406fb070 {
uint64_t IsTargetRefAllowed_f(uint64_t, uint64_t, uint32_t);

uint32_t lambda_b3b0934e_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t callResult1 = IsTargetRefAllowed_f(value1, arg2, 0);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint8_t*>(value3) = 1;
        return 0;
    }
    return 1;
}
}   // namespace f4m_1406fb070

// @f4 0x1406fb710
// UnitTestBGSProcedureSandbox   bgsproceduresandbox.cpp:3956
namespace f4m_1406fb720 {
struct BSFixedString_1406fb720 {
    const char* data;
};

struct _Obj_1406fb720 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406fb720 {
    void** vtbl;
    _Obj_1406fb720* GetObj() {
        typedef _Obj_1406fb720* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406fb720 {
    const char* key;
    _Val_1406fb720* val;
    _Entry_1406fb720* next;
};

extern "C" {
    extern BSFixedString_1406fb720 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406fb720 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406fb720* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406fb720* entries;

    _Entry_1406fb720* Find(uint32_t h, const BSFixedString_1406fb720& key) {
        _Entry_1406fb720* res = 0;
        if (entries) {
            _Entry_1406fb720* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406fb720* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406fb720() {
    _Table_1406fb720* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1406fb720& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406fb720* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406fb720* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406fb720

// @f4 0x1406fb7d0
// <lambda_2a29c028db32bcb3823489dec184a336>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406fb7e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2a29c028_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406fb7e0

// @f4 0x1406fb850
// <lambda_3c48fb1f657313b2b81b3ee4b4bfef46>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406fb860 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3c48fb1f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406fb860

// @f4 0x1406fb900
// <lambda_f8cc4d5e8a29ffc91f694dff8236305d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406fb910 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f8cc4d5e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406fb910

// @f4 0x1406fb920
// <lambda_f8cc4d5e8a29ffc91f694dff8236305d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406fb930 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f8cc4d5e(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406fb930

// @f4 0x1406fb9b0
// <lambda_e19bf426f817361c12fad2dd2fe2fecf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406fb9c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e19bf426_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406fb9c0

// @f4 0x1406fba00
// <lambda_e19bf426f817361c12fad2dd2fe2fecf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406fba10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e19bf426(ManagedObject* const& object)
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
}   // namespace f4m_1406fba10

// @f4 0x1406fba80
// <lambda_2bb1ca08923c2a9d6609c6a7d2c9bfcb>::operator()   aiprocess.h:1441
namespace f4m_1406fba90 {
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

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_2bb1ca08_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406fba90

// @f4 0x1406fbac0
// <lambda_753ef7e371de758fe8b1e2d6d057714b>::operator()   aiprocess.h:1453
namespace f4m_1406fbad0 {
void BSTArray_Add_2(void* apArg1);

int lambda_753ef7e3_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406fbad0

// @f4 0x1406fbb00
// <lambda_d053dd28a998a67430e674d55876ae0c>::operator()   aiprocess.h:1441
namespace f4m_1406fbb10 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_d053dd28_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406fbb10

// @f4 0x1406fbb50
// BSTArray<int,BSScrapArrayAllocator>::Add<unsigned int>   bstarray.inl:629
namespace f4m_1406fbb60 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
};



unsigned int BSTArray_Add_3(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 4);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	}
	}
	return r0;
}
}   // namespace f4m_1406fbb60

// @f4 0x1406fbbb0
// AddUnique<SandBoxTarget,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1406fbbc0 {
class TESObjectREFR;

template <int IndexBits, int FlagBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

namespace BGSSandbox
{
enum PROCEDURE
{
    kNone = 0
};
}

class SandBoxTarget
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSSandbox::PROCEDURE eProcedure;
    int iBaseScore;
    unsigned int iFurnitureIndex;
    int iCachedScore;

    bool operator==(const SandBoxTarget& arOther) const
    {
        return hTarget.uiHandle == arOther.hTarget.uiHandle && eProcedure == arOther.eProcedure;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arValue);
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
    unsigned int Find(const T& arValue) const
    {
        unsigned int uiIndex = ~0u;
        for (unsigned int i = 0; i < this->size && uiIndex == ~0u; ++i)
        {
            if ((*this)[i] == arValue)
            {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x1406fbbc0
template <>
unsigned int AddUnique<SandBoxTarget, BSTArrayHeapAllocator>(
    BSTArray<SandBoxTarget, BSTArrayHeapAllocator>& arArray,
    const SandBoxTarget& arValue)
{
    unsigned int uiIndex = arArray.Find(arValue);
    if (uiIndex == ~0u)
    {
        uiIndex = arArray.Add(arValue);
    }
    return uiIndex;
}
}   // namespace f4m_1406fbbc0

// @f4 0x1406fbc20
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::ConstructItems<BSTTuple<unsigned int,float> const &>   bstarray.inl:1352
namespace f4m_1406fbc30 {
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<unsigned int, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1406fbc30
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_1406fbc30

// @f4 0x1406fbd60
// Find<SandBoxTarget,ArrayEqualFunctor<SandBoxTarget,SandBoxTarget>,BSTArrayHeapAllocator,SandBoxTarget>   bstarrayalg.h:197
namespace f4m_1406fbd70 {
class SandBoxTarget {
public:
    bool operator==(const SandBoxTarget& other) const {
        return targetKey == other.targetKey && targetIndex == other.targetIndex;
    }
private:
    unsigned targetKey;
    unsigned targetIndex;
    unsigned char remainingData[12];
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& left, const U& right) const { return left == right; }
};

template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x1406fbd70
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

typedef BSTArray<SandBoxTarget, BSTArrayHeapAllocator> Targets;
typedef ArrayEqualFunctor<SandBoxTarget, SandBoxTarget> Equal;
template unsigned Find<SandBoxTarget, Equal, BSTArrayHeapAllocator, SandBoxTarget>(
    const Targets&, const SandBoxTarget&, unsigned, const Equal&);
}   // namespace f4m_1406fbd70

// @f4 0x1406fbdc0
// Find<SandBoxTarget,BSTArrayHeapAllocator,SandBoxTarget>   bstarrayalg.h:220
namespace f4m_1406fbdd0 {
struct Entry
{
    uint32_t first;
    uint32_t second;
    uint8_t unknown008[0xc];
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_f(Object* object, const uint32_t* target)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = object->count;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            Entry* entries = object->entries;
            if (entries[index].first == target[0] && entries[index].second == target[1])
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found;
}
}   // namespace f4m_1406fbdd0

// @f4 0x1406fbe10
// BGSListForm::ForEachInList<<lambda_b3b0934e050379fb107cb16e8dc8021f> >   bgslistform.h:75
namespace f4m_1406fbe20 {
struct Element
{
    uint8_t unknown000[0x8];
};

bool IsTargetRefAllowed_f(void* context, Element* element, uint32_t flags);

struct ElementArray
{
    uint8_t unknown000[0x20];
    Element** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

struct Result
{
    uint8_t* found;
    void* unknown008;
};

void BGSListForm_ForEachInList(ElementArray* array, Result* result)
{
    Element** begin = array->count == 0 ? 0 : array->data;
    Element** end = array->count == 0 ? 0 : array->data + array->count;
    for (Element** entry = begin; entry != end; ++entry)
    {
        if (IsTargetRefAllowed_f(result->unknown008, *entry, 0))
        {
            *result->found = 1;
            break;
        }
    }
}
}   // namespace f4m_1406fbe20

// @f4 0x1406fbea0
// AutoRegisterCreator<BGSProcedureSandbox,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureSandbox,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406fbeb0 {
class BGSProcedureSandbox;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSandbox, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406fbeb0

// @f4 0x1406fbef0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox,IProcedure>,BST   bstfactory.h:205
namespace f4m_1406fbf00 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf8558;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf8558;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406fbf00

// @f4 0x1406fbf40
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>
namespace f4m_1406fbf50 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureSandboxParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406fbf50 {
    ParamArray_1406fbf50()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406fbf50();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406fbf50 {
    ParamList_1406fbf50() { flag = false; }

    ParamArray_1406fbf50 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406fbf50  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406fbf50

// @f4 0x1406fbfa0
// BSScrapArray<int>::BSScrapArray<int>   bsscraparray.inl:35
namespace f4m_1406fbfb0 {
// The same machine code as BSTArray<uint,BSScrapArrayAllocator>::BSTArray<uint,BSScrapArrayAllocator>(uint) (0x14004da30); the declarations below are named after that copy's types.

class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<uint, BSScrapArrayAllocator>
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    UintScrapBSTArray* BSScrapArray_ctor(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
UintScrapBSTArray* UintScrapBSTArray::BSScrapArray_ctor(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(uint32_t));
    return this;
}
}   // namespace f4m_1406fbfb0

// @f4 0x1406fc010
// BSTArray<int,BSScrapArrayAllocator>::BSTArray<int,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1406fc020 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<int, BSScrapArrayAllocator>
class IntScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IntScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IntScrapBSTArray* IntScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(int32_t));
    return this;
}
}   // namespace f4m_1406fc020

// @f4 0x1406fc0e0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::BSTArray<SandBoxTarget,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1406fc0f0 {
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
}   // namespace f4m_1406fc0f0

// @f4 0x1406fc100
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1406fc110 {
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
}   // namespace f4m_1406fc110

// @f4 0x1406fc2b0
// BGSProcedureSandbox::BGSProcedureSandbox   bgsproceduresandbox.h:206
namespace f4m_1406fc2c0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSandbox)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureSandbox : public BGSProcedureBase
{
public:
    BGSProcedureSandbox();
};

BGSProcedureSandbox::BGSProcedureSandbox()
{
}
}   // namespace f4m_1406fc2c0

// @f4 0x1406fc360
// SandboxFurnitureInfo::SandboxFurnitureInfo
namespace f4m_1406fc370 {
// SandboxFurnitureInfo_ctor_2: copies a procedure parameter record from a_other, taking a new reference to the
// shared target. Returns this record.

class RefCountedTarget
{
public:
    virtual ~RefCountedTarget();

    volatile long refCount;
};

struct ProcedureParams
{
    ProcedureParams* SandboxFurnitureInfo_ctor_2(const ProcedureParams& a_other);

    unsigned int type;
    RefCountedTarget* target;
    unsigned int value10;
    unsigned int value14;
    unsigned int value18;
    void* pointer20;
    void* pointer28;
    unsigned int value30;
    unsigned int value34;
    unsigned int value38;
    unsigned int pad3c;
    unsigned int value40;
    unsigned int value44;
    bool flag48;
};

ProcedureParams* ProcedureParams::SandboxFurnitureInfo_ctor_2(const ProcedureParams& a_other)
{
    type = a_other.type;
    target = a_other.target;
    if (a_other.target) {
        _InterlockedIncrement(&a_other.target->refCount);
    }
    value10 = a_other.value10;
    value14 = a_other.value14;
    value18 = a_other.value18;
    pointer20 = a_other.pointer20;
    pointer28 = a_other.pointer28;
    value30 = a_other.value30;
    value34 = a_other.value34;
    value38 = a_other.value38;
    value40 = a_other.value40;
    value44 = a_other.value44;
    flag48 = a_other.flag48;
    return this;
}
}   // namespace f4m_1406fc370

// @f4 0x1406fc3d0
// AutoRegisterCreator<BGSProcedureSandbox,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::~AutoRegisterCreator<BGSProcedureSandbox,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >
namespace f4m_1406fc3e0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_1406fc3e0(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_1406fc3e0

// @f4 0x1406fc3e0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::~AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox,IProcedure>,BS
namespace f4m_1406fc3f0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_1406fc3f0(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_1406fc3f0

// @f4 0x1406fc3f0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::~BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>
namespace f4m_1406fc400 {
void BGSProcedureBase_dtor();

void BGSProcedureTyped_dtor(void)
{
    BGSProcedureBase_dtor();
    return;
}
}   // namespace f4m_1406fc400

// @f4 0x1406fc400
// BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::~BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>
namespace f4m_1406fc410 {
// src: RTTI
class IProcedureTreeExecState
{
public:
    IProcedureTreeExecState() {}
    virtual ~IProcedureTreeExecState();

    void BGSTypedItem_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IProcedureTreeExecState::BGSTypedItem_dtor()
{
    this->IProcedureTreeExecState::IProcedureTreeExecState();
}
}   // namespace f4m_1406fc410

// @f4 0x1406fc410
// BSScrapArray<int>::~BSScrapArray<int>
namespace f4m_1406fc420 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IntArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1406fc420

// @f4 0x1406fc440
// BSTArray<int,BSScrapArrayAllocator>::~BSTArray<int,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1406fc450 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1406fc450

// @f4 0x1406fc470
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1406fc480 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintFloatArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1406fc480

// @f4 0x1406fc4b0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::~BSTArray<SandBoxTarget,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1406fc4c0 {
struct SandBoxTarget;  // SandBoxTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void SandBoxTargetArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1406fc4c0

// @f4 0x1406fc4f0
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::~BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1406fc500 {
struct Object_1406fc500;
struct Object2_1406fc500;
struct Object3_1406fc500;
struct Object4_1406fc500;

struct Object_1406fc500
{
    Object2_1406fc500* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2_1406fc500
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3_1406fc500
{
    Object4_1406fc500* m0; // +0x0
};

struct Object4_1406fc500
{
    virtual void unk0(int);
    int m8; // +0x8
};


void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object_1406fc500*);
void BSTArrayHeapAllocator_dtor(Object_1406fc500*);

void BSTArray_dtor_4(Object_1406fc500* apArg1)
{
    Object3_1406fc500* value7 = (Object3_1406fc500*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3_1406fc500* value6 = (Object3_1406fc500*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3_1406fc500* cur = (Object3_1406fc500*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object4_1406fc500* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value5->unk0(1);
                    }
                }
                cur = (Object3_1406fc500*)((uint8_t*)cur + 0x50);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_1406fc500

// @f4 0x1406fc570
// BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTArrayHeapAllocator>::~BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectG   bstbinaryheap.inl:48
namespace f4m_1406fc580 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTBinaryHeap_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1406fc580

// @f4 0x1406fc5b0
// BSTDefaultBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float> >::~BSTDefaultBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterT
namespace f4m_1406fc5c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTDefaultBinaryHeap_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1406fc5c0

// @f4 0x1406fc600
// BSTPriorityQueue<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTDefaultBinaryHeap>::~BSTPriorityQueue<BSTTuple<unsigned int,float>,TupleUtils::SecondOb
namespace f4m_1406fc610 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTPriorityQueue_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1406fc610

// @f4 0x1406fc7a0
// AutoRegisterCreator<BGSProcedureSandbox,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406fc7b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406fc7b0

// @f4 0x1406fc7f0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406fc800 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406fc800

// @f4 0x1406fc840
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::`scalar deleting destructor'
namespace f4m_1406fc850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406fc850

// @f4 0x1406fc8a0
// BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406fc8b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406fc8b0

// @f4 0x1406fc8f0
// BSTDerivedCreator<BGSProcedureSandbox,IProcedure>::`scalar deleting destructor'
namespace f4m_1406fc900 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureSandbox, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSandbox_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406fc900

// @f4 0x1406fc940
// BGSProcedureSandbox::`scalar deleting destructor'
namespace f4m_1406fc950 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureSandbox, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSandbox
{
public:
	virtual ~BGSProcedureSandbox() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureSandbox_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureSandbox::BGSProcedureSandbox_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureSandbox::~BGSProcedureSandbox();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406fc950

// @f4 0x1406fc9a0
// BGSProcedureSandboxExecState::`scalar deleting destructor'
namespace f4m_1406fc9b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureSandboxExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureSandboxExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureSandboxExecState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406fc9b0

// @f4 0x1406fca00
// SandboxFurnitureInfo::`scalar deleting destructor'
namespace f4m_1406fca10 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;
};

struct RefHolder
{
    RefHolder* SandboxFurnitureInfo_scalar_deleting_destructor(uint32_t flags);

    void* unk00;
    NiRefObject* object;
};

// Releases the held reference and frees the holder when bit 0 of flags is set.
RefHolder* RefHolder::SandboxFurnitureInfo_scalar_deleting_destructor(uint32_t flags)
{
    NiRefObject* current = object;
    if (current && _InterlockedDecrement(&current->refCount) == 0) {
        delete current;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406fca10

// @f4 0x1406fca70
// BSTArray<int,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1406fca80 {
class ScrapHeap;

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(int&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t IntArrayScrap::Add(int&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(int));
    new (&static_cast<int*>(data)[index]) int(static_cast<int&&>(item));
    return index;
}
}   // namespace f4m_1406fca80

// @f4 0x1406fcad0
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1406fcae0 {
// BSTTuple<uint,float>
struct BSTTupleUintFloat {
    BSTTupleUintFloat(const BSTTupleUintFloat& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintFloat& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintFloatArray::Add(const BSTTupleUintFloat& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintFloat));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintFloat*>(data)[index]) BSTTupleUintFloat(item);
    }
    return index;
}
}   // namespace f4m_1406fcae0

// @f4 0x1406fcb40
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1406fcb50 {
// SandBoxTarget
struct SandBoxTarget {
    SandBoxTarget(const SandBoxTarget& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const SandBoxTarget& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t SandBoxTargetArray::Add(const SandBoxTarget& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(SandBoxTarget));
    if (index != (uint32_t)-1) {
        new (&static_cast<SandBoxTarget*>(data)[index]) SandBoxTarget(item);
    }
    return index;
}
}   // namespace f4m_1406fcb50

// @f4 0x1406fcbc0
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1406fcbd0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void SandboxFurnitureInfo_ctor_2(void* a_elem, const void* a_src);

struct Functor_1406fcbd0 {
    void* vftable;
    void* m_allocator;
};

struct Array_1406fcbd0 {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_Add_4(Array_1406fcbd0* a_this, const void* a_src) {
    Functor_1406fcbd0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o10, &functor, a_this->m_o08, 0x50);
    functor.vftable = &DAT_142c496c8;
    uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) * 0x50);
    if (elem) {
        SandboxFurnitureInfo_ctor_2(elem, a_src);
    }
    return idx;
}
}   // namespace f4m_1406fcbd0

// @f4 0x1406fcc40
// BSTArray<int,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406fcc50 {
class ScrapHeap;

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IntArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(int) */);
}
}   // namespace f4m_1406fcc50

// @f4 0x1406fcc80
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406fcc90 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintFloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace f4m_1406fcc90

// @f4 0x1406fccc0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406fccd0 {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SandBoxTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(SandBoxTarget) */);
}
}   // namespace f4m_1406fccd0

// @f4 0x1406fcd00
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406fcd10 {
struct SandboxFurnitureInfo;  // SandboxFurnitureInfo

// BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>
struct SandboxFurnitureInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SandboxFurnitureInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(SandboxFurnitureInfo) */);
}
}   // namespace f4m_1406fcd10

// @f4 0x1406fcd40
// BSTArray<int,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406fcd50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1406fcd50

// @f4 0x1406fcd70
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406fcd80 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406fcd80

// @f4 0x1406fcda0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406fcdb0 {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SandBoxTargetArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406fcdb0

// @f4 0x1406fcdd0
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406fcde0 {
struct Shared_FUN_1406fcde0 {
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;
};

struct Slot_FUN_1406fcde0 {
    void* field0;
    Shared_FUN_1406fcde0* shared;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
};

struct List_FUN_1406fcde0 : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Clear_2(uint8_t freeMemory);
};

void List_FUN_1406fcde0::BSTArray_Clear_2(uint8_t freeMemory)
{
    Slot_FUN_1406fcde0* slot = (Slot_FUN_1406fcde0*)data;
    if (slot) {
        if (size) {
            size_t n = size;
            do {
                Shared_FUN_1406fcde0* held = slot->shared;
                if (held) {
                    if (_InterlockedDecrement((long*)&held->refCount) == 0)
                        held->Destroy(1);
                }
                ++slot;
                --n;
            } while (n);
        }
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1406fcde0

// @f4 0x1406fce50
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1406fce60 {
struct Entry
{
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};

struct EntryArray
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems(EntryArray* object, uint32_t index, uint32_t count)
{
    Entry* entry = &object->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != nullptr)
        {
            entry->value0 = 0;
            entry->value1 = 0xffffffff;
            entry->value2 = 0;
            entry->value3 = 0xffffffff;
            entry->value4 = 0;
        }
        ++entry;
    }
}
}   // namespace f4m_1406fce60

// @f4 0x1406fce90
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1406fcea0 {
class FurnitureMarkerState;
extern FurnitureMarkerState* SubgraphIdentifier_ctor(FurnitureMarkerState*) throw();

class FurnitureMarkerState {
public:
    FurnitureMarkerState() { SubgraphIdentifier_ctor(this); }
private:
    void* marker;
    unsigned char markerData[16];
};

struct FurnitureHandle {
    FurnitureHandle() : value(0) {}
    unsigned value;
};

class SandboxFurnitureInfo {
public:
    SandboxFurnitureInfo() : furniture(nullptr), markerIndex(-1), inUse(false) {}
private:
    FurnitureHandle handle;
    void* furniture;
    unsigned char locationData[24];
    FurnitureMarkerState markerState;
    int markerIndex;
    unsigned markerFlags;
    bool inUse;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x1406fcea0
void BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    SandboxFurnitureInfo* next = static_cast<SandboxFurnitureInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SandboxFurnitureInfo;
}
}   // namespace f4m_1406fcea0

// @f4 0x1406fcf90
// BSTDerivedCreator<BGSProcedureSandbox,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406fcfa0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406fcfa0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406fcfb0
// BSTArray<int,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406fcfc0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1406fcfc0

// @f4 0x1406fcfc0
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406fcfd0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1406fcfd0

// @f4 0x1406fcfd0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406fcfe0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1406fcfe0

// @f4 0x1406fcfe0
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406fcff0 {
struct RefObject_1406fcff0
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ptr_1406fcff0
{
    RefObject_1406fcff0* object;
    ~Ptr_1406fcff0() throw()
    {
        RefObject_1406fcff0* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};
struct Element_1406fcff0
{
    uint64_t pad00;
    Ptr_1406fcff0 object;    // 0x08
    char pad10[0x50 - 0x10];
};

struct Array_1406fcff0
{
    Element_1406fcff0* data;        // 0x00
};

void BSTArray_DestructItems_4(Array_1406fcff0* array, uint32_t first, uint32_t count)
{
    Element_1406fcff0* element = &array->data[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element_1406fcff0();
}
}   // namespace f4m_1406fcff0

// @f4 0x1406fd110
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406fd120 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureSandboxParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureSandboxParamTypes_f[index].type;
}
}   // namespace f4m_1406fd120

// @f4 0x1406fd130
// SandboxFurnitureInfo::GetPathRequest   bgsproceduresandbox.h:169
namespace f4m_1406fd140 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* SandboxFurnitureInfo_GetPathRequest(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406fd140

// @f4 0x1406fd140
// SandboxFurnitureInfo::GetPathToData   bgsproceduresandbox.h:173
namespace f4m_1406fd150 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	char pad3c[0x4];
	unsigned int u40;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Arg2
{
	unsigned int u0;
};



void SandboxFurnitureInfo_GetPathToData(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = apThis->u10;
	apArg1->u4 = apThis->u14;
	apArg1->u8 = apThis->u18;
	apArg1->u10 = apThis->u20;
	apArg1->u18 = apThis->u28;
	apArg1->u20 = apThis->u30;
	apArg1->u24 = apThis->u34;
	apArg1->u28 = apThis->u38;
	unsigned int v0 = apThis->u40;
	apArg2->u0 = v0;
}
}   // namespace f4m_1406fd150

// @f4 0x1406fd180
// SandBoxRefEvalFilter::GetQuest   bgsproceduresandbox.cpp:1415
namespace f4m_1406fd190 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* SandBoxRefEvalFilter_GetQuest(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406fd190

// @f4 0x1406fd190
// SandBoxRefEvalFilter::GetRadius   bgsproceduresandbox.cpp:1417
namespace f4m_1406fd1a0 {
struct Self1406fd1a0 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - field accessor at offset 0x20
float SandBoxRefEvalFilter_GetRadius(Self1406fd1a0* self)
{
    return self->value;
}
}   // namespace f4m_1406fd1a0

// @f4 0x1406fd1a0
// SandBoxRefEvalFilter::GetSandBoxActorPackageData   bgsproceduresandbox.cpp:1416
namespace f4m_1406fd1b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* SandBoxRefEvalFilter_GetSandBoxActorPackageData(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1406fd1b0

// @f4 0x1406fd1b0
// BGSProcedureSandbox::GetSandbox   bgsproceduresandbox.h:215
namespace f4m_1406fd1c0 {
class BGSProcedureSandbox;

bool BGSProcedureSandbox_GetSandbox(const BGSProcedureSandbox*)
{
    return true;
}
}   // namespace f4m_1406fd1c0

// @f4 0x1406fd1c0
// BGSProcedureSandboxExecState::GetSandboxProcedure   bgsproceduresandbox.h:294
namespace f4m_1406fd1d0 {
struct Object_1406fd1d0
{
    uint8_t unk00[0x68];
    uint32_t value; // 0x68
};

// Returns the 32-bit field at offset 0x68.
uint32_t BGSProcedureSandboxExecState_GetSandboxProcedure(const Object_1406fd1d0* object)
{
    return object->value;
}
}   // namespace f4m_1406fd1d0

// @f4 0x1406fd1d0
// SandBoxTarget::GetSandboxProcedure   bgsproceduresandbox.h:126
namespace f4m_1406fd1e0 {
// Returns the 32-bit value stored at offset 4 of the object.
// src: reasoned name from the field read
int SandBoxTarget_GetSandboxProcedure(int* object)
{
    return object[1];
}
}   // namespace f4m_1406fd1e0

// @f4 0x1406fd1e0
// SandBoxTarget::GetTarget   bgsproceduresandbox.h:125
namespace f4m_1406fd1f0 {
int* SandBoxTarget_GetTarget(const int* src, int* dst)
{
    *dst = *src;
    return dst;
}
}   // namespace f4m_1406fd1f0

// @f4 0x1406fd1f0
// SandboxFurnitureInfo::HasWalkingEnter   bgsproceduresandbox.h:174
namespace f4m_1406fd200 {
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
    uint8_t unk48;
};

unsigned int SandboxFurnitureInfo_HasWalkingEnter(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1406fd200

// @f4 0x1406fd200
// BSTArray<int,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1406fd210 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace f4m_1406fd210

// @f4 0x1406fd240
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1406fd250 {
struct DispatchView1406fd250 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1406fd250* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_2(void* self, uint32_t index)
{
    DispatchView1406fd250 view = { DAT_142c4a948, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1406fd250

// @f4 0x1406fd280
// Actor::IsFloating   actor.h:1148
namespace f4m_1406fd290 {
extern "C" float Actor_GetFloatHeight();

extern "C" bool Actor_IsFloating()
{
    float val = Actor_GetFloatHeight();
    return (val > 0.0f);
}
}   // namespace f4m_1406fd290

// @f4 0x1406fd2d0
// BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTArrayHeapAllocator>::MoveDown   bstbinaryheap.inl:353
namespace f4m_1406fd2e0 {
// src: reasoned name, an item and its heap priority.
struct PriorityHeapEntry {
    uint32_t item;
    float priority;
};

// src: reasoned name, an array-backed binary heap.
struct PriorityHeap : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t SiftDown(uint32_t index);
};

// src: reasoned name, moves an entry down the heap and returns its final index.
uint32_t PriorityHeap::SiftDown(uint32_t index)
{
    if (index >= size / 2) {
        return index;
    }

    PriorityHeapEntry entry;
    memcpy_s(&entry, sizeof(entry), &static_cast<PriorityHeapEntry*>(data)[index], sizeof(entry));

    const uint32_t startIndex = index;
    while (index < size / 2) {
        uint32_t child = 2 * index + 1;
        if (child < size - 1) {
            const uint32_t right = child + 1;
            const PriorityHeapEntry* entries = static_cast<const PriorityHeapEntry*>(data);
            if (!(entries[right].priority >= entries[child].priority)) {
                child = right;
            }
        }

        PriorityHeapEntry* entries = static_cast<PriorityHeapEntry*>(data);
        if (!(entry.priority >= entries[child].priority)) {
            break;
        }

        memcpy_s(&entries[index], sizeof(entry), &entries[child], sizeof(entry));
        index = child;
    }

    if (index != startIndex) {
        memcpy_s(&static_cast<PriorityHeapEntry*>(data)[index], sizeof(entry), &entry, sizeof(entry));
    }

    return index;
}
}   // namespace f4m_1406fd2e0

// @f4 0x1406fd3c0
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1406fd3d0 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintFloatArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace f4m_1406fd3d0

// @f4 0x1406fd3f0
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1406fd400 {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SandBoxTargetArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 20  /* sizeof(SandBoxTarget) */);
}
}   // namespace f4m_1406fd400

// @f4 0x1406fd420
// BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTArrayHeapAllocator>::MoveUp   bstbinaryheap.inl:313
namespace f4m_1406fd430 {
// addr: 0x1406fd430
// src: public symbol name, PC_PDB_2019 0x1406fd430

struct Tuple_1406fd430
{
    unsigned int first;
    float second;
};

struct Heap_1406fd430
{
    Tuple_1406fd430* data;
};

unsigned int BSTBinaryHeap_MoveUp(Heap_1406fd430* self, unsigned int aiIndex)
{
    if (aiIndex == 0)
        return 0;

    Tuple_1406fd430 tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &self->data[aiIndex], sizeof(tempBuffer));
    unsigned int origIndex = aiIndex;
    while (aiIndex > 0)
    {
        unsigned int parent = (aiIndex - 1) >> 1;
        if (tempBuffer.second >= self->data[parent].second)
            break;
        memcpy_s(&self->data[aiIndex], sizeof(tempBuffer), &self->data[parent], sizeof(tempBuffer));
        aiIndex = parent;
    }
    if (aiIndex != origIndex)
        memcpy_s(&self->data[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}
}   // namespace f4m_1406fd430

// @f4 0x1406fd550
// BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTArrayHeapAllocator>::PopImpl   bstbinaryheap.inl:106
namespace f4m_1406fd560 {
// A heap of pointers kept in the engine's dynamic array, the top element first.
struct PointerHeap : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTBinaryHeap_PopImpl();
    void BSTBinaryHeap_MoveDown(uint32_t index);

    void** items() { return static_cast<void**>(data); }

    // Removes count elements at an index without keeping the order: the gap is filled from the end.
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t after = size - index - count;
        uint32_t moved = after < count ? after : count;
        uint32_t source = size - moved;
        MoveItems(data, index, source, moved, sizeof(void*));
        size -= count;
    }

    void RemoveLast() { --size; }
};

// Removes the top element; false when the heap is empty.  With more than one element the last one takes the
// top's place and BSTBinaryHeap_MoveDown moves it down to where it belongs.
bool PointerHeap::BSTBinaryHeap_PopImpl()
{
    if (size == 0) {
        return false;
    }
    if (size == 1) {
        RemoveFast(0, 1);
        return true;
    }
    void** first = &items()[0];
    void** last = &items()[size - 1];
    void* top = *first;
    *first = *last;
    *last = top;
    RemoveLast();
    BSTBinaryHeap_MoveDown(0);
    return true;
}
}   // namespace f4m_1406fd560

// @f4 0x1406fd5e0
// BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTArrayHeapAllocator>::PushImpl   bstbinaryheap.inl:144
namespace f4m_1406fd5f0 {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const BSTTuple& aRhs) : first(aRhs.first), second(aRhs.second) {}

    T1 first;
    T2 second;
};

namespace TupleUtils {
    template <class T1, class T2> class SecondObjectGreaterThanOperator;
}

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public BSTArray<T, Allocator> {
protected:
    bool PushImpl(const T& aValue);
    uint32_t MoveUp(uint32_t aiIndex);
};

// src: PC_PDB_2019 0x1406fd5f0
template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PushImpl(const T& aValue)
{
    uint32_t index = this->Add(aValue);
    bool added = index != 0xFFFFFFFF;
    if (added) {
        MoveUp(index);
    }
    return added;
}

template bool BSTBinaryHeap<BSTTuple<uint32_t, float>, TupleUtils::SecondObjectGreaterThanOperator<uint32_t, float>, BSTArrayHeapAllocator>::PushImpl(const BSTTuple<uint32_t, float>&);
}   // namespace f4m_1406fd5f0

// @f4 0x1406fd6d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406fd6e0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureSandboxParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureSandboxParamTypes_f[index].name;
}
}   // namespace f4m_1406fd6e0

// @f4 0x1406fd6f0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406fd700 {
struct IndexedObjectRecord { void* object; void* metadata; void* context; };
extern IndexedObjectRecord DAT_143740568[];
// src: reasoned name; reads the object pointer from a fixed table of three-pointer records.
void* GetIndexedObjectRecord(void* context, unsigned int index)
{
    return DAT_143740568[index].object;
}
}   // namespace f4m_1406fd700

// @f4 0x1406fd710
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406fd720 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_143740568.
// src: reasoned (name unknown)
class Inner_1406fd720 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406fd720 {
    Inner_1406fd720* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406fd720 DAT_143740568[];

struct Object_1406fd720 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406fd720::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_143740568[a_index].object->Unk01();
}
}   // namespace f4m_1406fd720

// @f4 0x1406fd730
// BSTSingletonSDM<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_1406fd740 {
extern "C" uint64_t DAT_145a057e0;

uint64_t BSTSingletonSDM_QInstance()
{
    return DAT_145a057e0;
}
}   // namespace f4m_1406fd740

// @f4 0x1406fd740
// BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton> > >::QInstance   bstsingleton.h:138
namespace f4m_1406fd750 {
extern "C" uint64_t DAT_145a057e0;

uint64_t BSTSingletonSDMBase_QInstance()
{
    return DAT_145a057e0;
}
}   // namespace f4m_1406fd750

// @f4 0x1406fd750
// BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_1406fd760 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a057e0;

const char* BSTSingletonSDMBase_QInstancePtr()
{
    return &DAT_145a057e0;
}
}   // namespace f4m_1406fd760

// @f4 0x1406fd760
// BGSProcessContext::QNodeFailed   bgsprocesscontext.h:252
namespace f4m_1406fd770 {
// Reasoned: whether the first flag (0x10) is set and the second (0x11) clear.
struct FUN_1406fd770_Object
{
    bool BGSProcessContext_QNodeFailed() const;

    uint8_t unk00[0x10];
    bool    first;  // 0x10
    bool    second; // 0x11
};

bool FUN_1406fd770_Object::BGSProcessContext_QNodeFailed() const
{
    if (first && !second)
        return true;
    return false;
}
}   // namespace f4m_1406fd770

// @f4 0x1406fd780
// BSTPriorityQueue<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTDefaultBinaryHeap>::QSize   bstpriorityqueue.h:169
namespace f4m_1406fd790 {
// Stand-in for the object whose field at 0x10 is read.
struct UnkObject_1406fd790 {
    uint64_t unk00;
    uint64_t unk08;
    int32_t unk10;
};

int32_t BSTPriorityQueue_QSize(UnkObject_1406fd790* self) {
    return self->unk10;
}
}   // namespace f4m_1406fd790

// @f4 0x1406fd790
// BSTBinaryHeap<BSTTuple<unsigned int,float>,TupleUtils::SecondObjectGreaterThanOperator<unsigned int,float>,BSTArrayHeapAllocator>::QSizeImpl   bstbinaryheap.inl:296
namespace f4m_1406fd7a0 {
// Reads the word at offset 0x10 of the object.
// src: reasoned name from the field offset it reads
int BSTBinaryHeap_QSizeImpl(int* object)
{
    return object[4];
}
}   // namespace f4m_1406fd7a0

// @f4 0x1406fd7a0
// BSPathingStart::QTangent   bspathingstart.h:87
namespace f4m_1406fd7b0 {
// Returns the float at offset 0x30 of the object, the twelfth float slot.
float BSPathingStart_QTangent(float* fields)
{
    return fields[12];
}
}   // namespace f4m_1406fd7b0

// @f4 0x1406fd7b0
// BSPathingStart::QTangentType   bspathingstart.h:91
namespace f4m_1406fd7c0 {
struct Self1406fd7c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint8_t b28;
    uint8_t b29;
    uint8_t b2a;
    uint8_t value;
};

uint32_t BSPathingStart_QTangentType(const Self1406fd7c0* self)
{
    return self->value & 3;
}
}   // namespace f4m_1406fd7c0

// @f4 0x1406fd7c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406fd7d0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSandboxParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406fd7d0

// @f4 0x1406fd7d0
// BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406fd7e0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_5;

class BGSProcedureSandboxExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName_5;
}
}   // namespace f4m_1406fd7e0

// @f4 0x1406fd7e0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406fd7f0 {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName;

const char* BGSProcedureTyped_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406fd7f0

// @f4 0x1406fd7f0
// BGSProcedureSandboxExecState::QUseOwnedOnly   bgsproceduresandbox.h:298
namespace f4m_1406fd800 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xEA.
uint8_t BGSProcedureSandboxExecState_QUseOwnedOnly(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0xEA);
}
}   // namespace f4m_1406fd800

// @f4 0x1406fd800
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1406fd810 {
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
}   // namespace f4m_1406fd810

// @f4 0x1406fd860
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1406fd870 {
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
                              moved, 20);
    array->elements.size -= count;
}
}   // namespace f4m_1406fd870

// @f4 0x1406fda00
// BSTArray<SandBoxTarget,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1406fda10 {
struct SandBoxTarget;  // SandBoxTarget
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool SandBoxTargetArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 20  /* sizeof(SandBoxTarget) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 20  /* sizeof(SandBoxTarget) */);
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
}   // namespace f4m_1406fda10

// @f4 0x1406fdaa0
// BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1406fdab0 {
// addr: 0x1406fdab0
// src: public symbol name, PC_PDB_2019 0x1406fdab0

struct SandboxRefObject_1406fdab0 {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

class SandboxFurnitureInfo_1406fdab0 {
public:
    char pad[8];
    SandboxRefObject_1406fdab0* ref;
    char pad2[0x50 - 0x10];

    ~SandboxFurnitureInfo_1406fdab0() {
        SandboxRefObject_1406fdab0* r = ref;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            r->DeleteThis(1);
    }
};

class SandboxFurnitureInfoArray_1406fdab0 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_2(SandboxFurnitureInfoArray_1406fdab0* arr, uint32_t index, uint32_t count);
void BSTArray_DestructItems_4(SandboxFurnitureInfoArray_1406fdab0* arr, uint32_t index, uint32_t count);

bool BSTArray_SetSize_2(SandboxFurnitureInfoArray_1406fdab0* arr, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (arr->data) {
            SandboxFurnitureInfo_1406fdab0* items = (SandboxFurnitureInfo_1406fdab0*)arr->data;
            uint32_t n = arr->size;
            for (uint32_t i = 0; i < n; ++i)
                items[i].~SandboxFurnitureInfo_1406fdab0();
            arr->size = 0;
        }
    } else if (aiNewSize == arr->size) {
        ok = true;
    } else {
        if (aiNewSize > arr->capacity) {
            if (arr->capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(arr, aiNewSize, sizeof(SandboxFurnitureInfo_1406fdab0));
            else
                ok = BSTArrayHeapAllocator_Reallocate(arr, aiNewSize, arr->size, 0, 0, sizeof(SandboxFurnitureInfo_1406fdab0));
            if (ok)
                BSTArray_ConstructDefaultItems_2(arr, arr->size, aiNewSize - arr->size);
        } else if (aiNewSize < arr->size) {
            BSTArray_DestructItems_4(arr, aiNewSize, arr->size - aiNewSize);
        } else {
            BSTArray_ConstructDefaultItems_2(arr, arr->size, aiNewSize - arr->size);
        }
    }
    if (ok)
        arr->size = aiNewSize;
    return ok;
}
}   // namespace f4m_1406fdab0

// @f4 0x142a5e930
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5e940 {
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
}   // namespace f4m_142a5e940

// @f4 0x142a5e960
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5e970 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5e970

// @f4 0x142a5e970
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a5e980 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a5e980()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a5e980

// @f4 0x142a5e9c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5e9d0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a5e9d0

// @f4 0x142a5e9d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a5e9e0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5e9e0

// @f4 0x142a5e9e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5e9f0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5e9f0

// @f4 0x142a5e9f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5ea00 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5ea00

// @f4 0x142a5ea00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a5ea10 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a5ea10

// @f4 0x142a5ea10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5ea20 {
// Registers the onexit handler with the CRT registration routine.
extern "C" int atexit_f(void* function);
extern "C" char destroy_MaxKeyValue_6;

int register_onexit_handler()  // src: reasoned name - onexit registration thunk
{
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a5ea20

// @f4 0x142a5ea20
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5ea30 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5ea30

// @f4 0x142a5ea40
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5ea50 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5ea50

// @f4 0x142a5ea60
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5ea70 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_3();

void init_ProcedureTypeName_3()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a5ea70

// @f4 0x142a5ea80
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5ea90 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_4();

void init_ProcedureTypeName_4()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_4);
    atexit_f(destroy_ProcedureTypeName_4);
}
}   // namespace f4m_142a5ea90

// @f4 0x142a5eaa0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5eab0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_5();

void init_ProcedureTypeName_5()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_5);
    atexit_f(destroy_ProcedureTypeName_5);
}
}   // namespace f4m_142a5eab0

// @f4 0x142a5eac0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5ead0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_6();

void init_ProcedureTypeName_6()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_6);
    atexit_f(destroy_ProcedureTypeName_6);
}
}   // namespace f4m_142a5ead0

// @f4 0x142a5eae0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5eaf0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_7();

void init_ProcedureTypeName_7()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_7);
    atexit_f(destroy_ProcedureTypeName_7);
}
}   // namespace f4m_142a5eaf0

// @f4 0x142a5eb00
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5eb10 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5eb10

// @f4 0x142a5eb20
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5eb30 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5eb30

// @f4 0x142a5eb40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5eb50 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5eb50

// @f4 0x142a5eb60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5eb70 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5eb70

// @f4 0x142a5eb80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5eb90 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5eb90

// @f4 0x142a5eba0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ebb0 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5ebb0

// @f4 0x142a5ebc0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ebd0 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5ebd0

// @f4 0x142a5ebe0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ebf0 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5ebf0

// @f4 0x142a5ec00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ec10 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5ec10

// @f4 0x142a5ec20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ec30 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5ec30

// @f4 0x142a5ec40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ec50 {
extern unsigned char BGSTypedItem_TypeName_13[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_13);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5ec50

// @f4 0x142a5ec60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ec70 {
extern unsigned char BGSTypedItem_TypeName_14[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_14);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5ec70

// @f4 0x142a5ec80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ec90 {
extern unsigned char BGSTypedItem_TypeName_15[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_13();

void init_TypeName_13()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_15);
    atexit_f(destroy_TypeName_13);
}
}   // namespace f4m_142a5ec90

// @f4 0x142a5eca0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ecb0 {
extern unsigned char BGSTypedItem_TypeName_16[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_14();

void init_TypeName_14()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_16);
    atexit_f(destroy_TypeName_14);
}
}   // namespace f4m_142a5ecb0

// @f4 0x142a5ecc0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ecd0 {
extern unsigned char BGSTypedItem_TypeName_17[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_15();

void init_TypeName_15()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_17);
    atexit_f(destroy_TypeName_15);
}
}   // namespace f4m_142a5ecd0

// @f4 0x142a5ece0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ecf0 {
struct InternedString
{
    const char* text;
};

extern InternedString BGSTypedItem_TypeName_4;
void destroy_TypeName_16();

InternedString* BSFixedString_ctor_2(InternedString* string);
int atexit_f(void (*cleanup)());

int init_TypeName_16()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    return atexit_f(destroy_TypeName_16);
}
}   // namespace f4m_142a5ecf0

// @f4 0x142a5ed00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ed10 {
// dynamic initializer for 'BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::TypeName'  // src: PDB 1.10.155

extern unsigned char BGSTypedItem_TypeName_3[];                 // TypeName fixed string

void BSFixedString_ctor_2(void* self);                        // BSFixedString::BSFixedString  // src: PDB 1.10.155
__int64 atexit_f(__int64 callback);               // register an atexit callback
void destroy_TypeName_17();                                  // atexit destructor for TypeName  // src: PDB 1.10.155

__int64 init_TypeName_17()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    return atexit_f((__int64)destroy_TypeName_17);
}
}   // namespace f4m_142a5ed10

// @f4 0x142a5ed20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5ed30 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5ed30

// @f4 0x142a5ed40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5ed50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5ed50

// @f4 0x142a5ed60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5ed70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5ed70

// @f4 0x142a5ee90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5eea0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5eea0

// @f4 0x142a5eeb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5eec0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5eec0

// @f4 0x142a5eed0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5eee0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5eee0

// @f4 0x142a5eef0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5ef00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5ef00

// @f4 0x142a5ef10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5ef20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5ef20

// @f4 0x142a5efa0
// `dynamic initializer for 'kProcedureSandboxParamTypes''   bgsproceduresandbox.cpp:238
namespace f4m_142a5efb0 {
struct PackageDataTypeCheck {
    const void* dispatch;
};

struct PackageParameter {
    const char* name;
    const PackageDataTypeCheck* type;
    bool required;
};

extern PackageParameter kProcedureSandboxParamTypes_f[];
int atexit_f(void (*cleanup)());

extern unsigned DAT_145a05138;
extern PackageDataTypeCheck DAT_145a05130;
extern const void* const DAT_142cf2de8[];
void QInstanceS_2_destroy_Instance();

static inline const PackageDataTypeCheck* GetLocationType()
{
    if (!(DAT_145a05138 & 1)) {
        DAT_145a05138 |= 1;
        DAT_145a05130.dispatch = DAT_142cf2de8;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    return &DAT_145a05130;
}

extern unsigned DAT_1458cd1c0;
extern PackageDataTypeCheck DAT_1458cd1b8;
extern const void* const DAT_142c49cc8[];
void QInstanceS_2_destroy_Instance_2();

static inline const PackageDataTypeCheck* GetBoolType()
{
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.dispatch = DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    return &DAT_1458cd1b8;
}

extern unsigned DAT_1458cd1d0;
extern PackageDataTypeCheck DAT_1458cd1c8;
extern const void* const DAT_142c49cf0[];
void QInstanceS_2_destroy_Instance_3();

static inline const PackageDataTypeCheck* GetFloatType()
{
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.dispatch = DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    return &DAT_1458cd1c8;
}

extern unsigned DAT_1458cea88;
extern PackageDataTypeCheck DAT_1458cea80;
extern const void* const DAT_142c4a2e0[];
void QInstanceS_2_destroy_Instance_4();

static inline const PackageDataTypeCheck* GetTargetSelectorType()
{
    if (!(DAT_1458cea88 & 1)) {
        DAT_1458cea88 |= 1;
        DAT_1458cea80.dispatch = DAT_142c4a2e0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    return &DAT_1458cea80;
}

void init_kProcedureSandboxParamTypes()
{
    kProcedureSandboxParamTypes_f[0].type = GetLocationType();
    kProcedureSandboxParamTypes_f[0].required = true;

    kProcedureSandboxParamTypes_f[1].name = "AllowEating";
    kProcedureSandboxParamTypes_f[1].type = GetBoolType();
    kProcedureSandboxParamTypes_f[1].required = true;

    kProcedureSandboxParamTypes_f[2].name = "AllowSleeping";
    kProcedureSandboxParamTypes_f[2].type = GetBoolType();
    kProcedureSandboxParamTypes_f[2].required = true;

    kProcedureSandboxParamTypes_f[3].name = "AllowConversation";
    kProcedureSandboxParamTypes_f[3].type = GetBoolType();
    kProcedureSandboxParamTypes_f[3].required = true;

    kProcedureSandboxParamTypes_f[4].name = "AllowIdleMarkers";
    kProcedureSandboxParamTypes_f[4].type = GetBoolType();
    kProcedureSandboxParamTypes_f[4].required = true;

    kProcedureSandboxParamTypes_f[5].name = "AllowSitting";
    kProcedureSandboxParamTypes_f[5].type = GetBoolType();
    kProcedureSandboxParamTypes_f[5].required = true;

    kProcedureSandboxParamTypes_f[6].name = "AllowWandering";
    kProcedureSandboxParamTypes_f[6].type = GetBoolType();
    kProcedureSandboxParamTypes_f[6].required = true;

    kProcedureSandboxParamTypes_f[7].name = "WanderPreferredPath";
    kProcedureSandboxParamTypes_f[7].type = GetBoolType();
    kProcedureSandboxParamTypes_f[7].required = false;

    kProcedureSandboxParamTypes_f[8].name = "Energy";
    kProcedureSandboxParamTypes_f[8].type = GetFloatType();
    kProcedureSandboxParamTypes_f[8].required = false;

    kProcedureSandboxParamTypes_f[9].name = "AllowSpecialFurniture";
    kProcedureSandboxParamTypes_f[9].type = GetBoolType();
    kProcedureSandboxParamTypes_f[9].required = false;

    kProcedureSandboxParamTypes_f[10].name = "MinWanderDistance";
    kProcedureSandboxParamTypes_f[10].type = GetFloatType();
    kProcedureSandboxParamTypes_f[10].required = false;

    kProcedureSandboxParamTypes_f[11].name = "BeSceneFiller";
    kProcedureSandboxParamTypes_f[11].type = GetBoolType();
    kProcedureSandboxParamTypes_f[11].required = false;

    kProcedureSandboxParamTypes_f[12].name = "UseOwnedOnly";
    kProcedureSandboxParamTypes_f[12].type = GetBoolType();
    kProcedureSandboxParamTypes_f[12].required = false;

    kProcedureSandboxParamTypes_f[13].name = "AllowedTargets";
    kProcedureSandboxParamTypes_f[13].type = GetTargetSelectorType();
    kProcedureSandboxParamTypes_f[13].required = false;

    kProcedureSandboxParamTypes_f[14].name = "HeightUp";
    kProcedureSandboxParamTypes_f[14].type = GetFloatType();
    kProcedureSandboxParamTypes_f[14].required = false;

    kProcedureSandboxParamTypes_f[15].name = "HeightDown";
    kProcedureSandboxParamTypes_f[15].type = GetFloatType();
    kProcedureSandboxParamTypes_f[15].required = false;
}
}   // namespace f4m_142a5efb0

// @f4 0x142a5f440
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5f450 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a057c4;
extern float DAT_145a057c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a057c4 = fBS2HkScaleSC_f;
	DAT_145a057c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5f450

// @f4 0x142a5f470
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5f480 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a057b4;
extern float DAT_145a057b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a057b4 = fHk2BSScaleSC;
	DAT_145a057b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5f480

// @f4 0x142bbb530
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbb540 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbb540

// @f4 0x142bbb590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbb5a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbb5a0

// @f4 0x142bbb5a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbb5b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbb5b0

// @f4 0x142bbb5b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbb5c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbb5c0

// @f4 0x142bbb5c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbb5d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbb5d0

// @f4 0x142bbb5d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbb5e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbb5e0

// @f4 0x142bbb5e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbb5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bbb5f0

// @f4 0x142bbb5f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbb600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbb600

// @f4 0x142bbb600
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::ProcedureTypeName''
namespace f4m_142bbb610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bbb610

// @f4 0x142bbb610
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''
namespace f4m_142bbb620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbb620

// @f4 0x142bbb620
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::ProcedureTypeName''
namespace f4m_142bbb630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_4;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_4); }
}   // namespace f4m_142bbb630

// @f4 0x142bbb630
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::ProcedureTypeName''
namespace f4m_142bbb640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_5;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_5() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_5); }
}   // namespace f4m_142bbb640

// @f4 0x142bbb640
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName''
namespace f4m_142bbb650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_6;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_6() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_6); }
}   // namespace f4m_142bbb650

// @f4 0x142bbb650
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::ProcedureTypeName''
namespace f4m_142bbb660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_7;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_7() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_7); }
}   // namespace f4m_142bbb660

// @f4 0x142bbb660
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbb670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbb670

// @f4 0x142bbb670
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbb680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbb680

// @f4 0x142bbb680
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbb690

// @f4 0x142bbb690
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbb6a0

// @f4 0x142bbb6a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbb6b0

// @f4 0x142bbb6b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbb6c0

// @f4 0x142bbb6c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbb6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbb6d0

// @f4 0x142bbb6d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbb6e0

// @f4 0x142bbb6e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbb6f0

// @f4 0x142bbb6f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbb700

// @f4 0x142bbb700
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_13;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_13); }
}   // namespace f4m_142bbb710

// @f4 0x142bbb710
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_14;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_14); }
}   // namespace f4m_142bbb720

// @f4 0x142bbb720
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_15;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_15); }
}   // namespace f4m_142bbb730

// @f4 0x142bbb730
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_16;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_16); }
}   // namespace f4m_142bbb740

// @f4 0x142bbb740
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_17;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName_17); }
}   // namespace f4m_142bbb750

// @f4 0x142bbb750
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbb760

// @f4 0x142bbb760
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbb770

// @f4 0x142bbb770
// `BGSProcedureSandbox::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureSandbox''
namespace f4m_142bbb780 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureSandbox_f;

void InitSDM_2_destroy_autoRegBGSProcedureSandbox_2()
{
    autoRegBGSProcedureSandbox_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbb780
