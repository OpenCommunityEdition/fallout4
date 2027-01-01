#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x1406e8240
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406e8250 {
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
}   // namespace f4m_1406e8250

// @f4 0x1406e8260
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406e8270 {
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
}   // namespace f4m_1406e8270

// @f4 0x1406e82a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406e82b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e82b0

// @f4 0x1406e82b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e82c0 {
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
}   // namespace f4m_1406e82c0

// @f4 0x1406e8300
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e8310 {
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
}   // namespace f4m_1406e8310

// @f4 0x1406e8350
// BGSProcedureLock::GetNumParamsExpected   bgsprocedurelockunlock.cpp:68
namespace f4m_1406e8360 {
// src: RTTI .?AVBGSProcedureLock@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureLock {
public:
    virtual uint32_t BGSProcedureLock_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureLock_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureLock::BGSProcedureLock_GetNumParamsExpected()
{
    return 2;
}
}   // namespace f4m_1406e8360

// @f4 0x1406e8360
// BGSProcedureLock::InitActorLocation   bgsprocedurelockunlock.cpp:109
namespace f4m_1406e8370 {
// src: RTTI - BGSProcedureLock, virtual function slot 10 (vtable offset 0x48)

struct Object;

struct ObjectVtbl
{
    char unknown[0x98];
    bool (*is_usable)(Object *self);
};

struct Object
{
    ObjectVtbl *vtbl;
};

struct LockVtbl
{
    char unknown[0x48];
    void (*run)(void *self, void *argument);
};

struct Lock
{
    LockVtbl *vtbl;
};

struct Holder
{
    char unknown[0x08];
    Object *object;
};

struct LockArgument
{
    char unknown[0x08];
    Holder *holder;
};

struct LockResult
{
    char unknown[0x1c];
    bool finished;
};

void BGSVisitProceduresInitActorLocation_SetInitialLocation(LockResult *result, Object *object);

void BGSProcedureLock_InitActorLocation(Lock *self, LockArgument *argument, LockResult *result)
{
    Holder *holder = argument->holder;
    if (holder->object == 0 || !holder->object->vtbl->is_usable(holder->object))
    {
        self->vtbl->run(self, argument);
    }

    if (holder->object != 0 && holder->object->vtbl->is_usable(holder->object))
    {
        BGSVisitProceduresInitActorLocation_SetInitialLocation(result, holder->object);
        result->finished = true;
    }
}
}   // namespace f4m_1406e8370

// @f4 0x1406e83f0
// BGSProcedureLock::InitExecState   bgsprocedurelockunlock.cpp:139
namespace f4m_1406e8400 {
uint64_t BGSProcedureBase_AllocateLocation(uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t BGSProcedureBase_ParameterArray_GetParam(uint64_t, uint32_t, uint64_t);

void BGSProcedureLock_InitExecState(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    BGSProcedureBase_AllocateLocation(arg1, arg2, 0, value1 + 0x8);
    *reinterpret_cast<uint8_t*>(value1 + 0x10) = 1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
    const uint64_t callResult2 = BGSProcedureBase_ParameterArray_GetParam(arg1 + 0x8, 1, value5);
    if (!(callResult2 == 0)) {
        const uint8_t value7 = *reinterpret_cast<const uint8_t*>(callResult2 + 0x8);
        *reinterpret_cast<uint8_t*>(value1 + 0x12) = ((static_cast<uint8_t>(static_cast<uint32_t>(value7)) >> 1) & 1);
        return;
    }
    *reinterpret_cast<uint8_t*>(value1 + 0x12) = 1;
    return;
}
}   // namespace f4m_1406e8400

// @f4 0x1406e8470
// BGSProcedureLock::Process   bgsprocedurelockunlock.cpp:167
namespace f4m_1406e8480 {
extern "C" void BGSProcedureLockUnlockExecState_Process(void* self, void* arg);

struct VTable_1406e8480 {
    uint64_t unk_field_1[9];
    void (*func48)(void* self, void* arg);
    uint64_t unk_field_2[9];
    bool (*func98)(void* self);
};

struct Obj_1406e8480 {
    VTable_1406e8480* vtable;
};

struct Inner_1406e8480 {
    uint64_t unk_field_3;
    Obj_1406e8480* obj;
};

struct Arg_1406e8480 {
    uint64_t unk_field_4;
    Inner_1406e8480* inner;
};

extern "C" void BGSProcedureLock_Process(Obj_1406e8480* self, Arg_1406e8480* arg)
{
    Inner_1406e8480* inner = arg->inner;
    Obj_1406e8480* obj = inner->obj;
    if (obj == nullptr || !obj->vtable->func98(obj)) {
        self->vtable->func48(self, arg);
        obj = inner->obj;
        if (obj == nullptr || !obj->vtable->func98(obj)) {
            return;
        }
    }
    BGSProcedureLockUnlockExecState_Process(inner, arg);
}
}   // namespace f4m_1406e8480

// @f4 0x1406e84f0
// BGSProcedureLock::CreateExecState   bgsprocedurelockunlock.cpp:87
namespace f4m_1406e8500 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { BSFixedString_ctor(this); }
    ~BSFixedString_1406e8500() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& BSTSingletonImplicit_QInstance() throw();

extern BSFixedString_1406e8500 BGSTypedItem_TypeName;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* BGSProcedureLock_CreateExecState(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::BGSProcedureLock_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = BSTSingletonImplicit_QInstance().FindEntry(BGSTypedItem_TypeName, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406e8500

// @f4 0x1406e8590
// BGSProcedureLock::InitSDM   bgsprocedurelockunlock.cpp:75
namespace f4m_1406e85a0 {
class BGSProcedureLock; // src: RTTI
class IProcedure;       // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_2( BSFixedString* outStr, const char* text );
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
    BSFixedString_op_assign( this, BSFixedString_ctor_2( &temp, text ) );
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
typedef BSTDerivedCreator<BGSProcedureLock, IProcedure>         ProcedureLockCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureLock_f;
extern "C" uint32_t      DAT_145a05638;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureLock();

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

void RegisterProcedureLockFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "LockDoors" );

    if ( ( DAT_145a05638 & 1 ) == 0 )
    {
        DAT_145a05638 |= 1;
        void* self = new ( &autoRegBGSProcedureLock_f )
            AutoRegisterFactory<ProcedureLockCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureLock_f ) AutoRegisterCreator<BGSProcedureLock, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureLock );
    }
}
}   // namespace f4m_1406e85a0

// @f4 0x1406e86c0
// BGSProcedureUnlock::GetNumParamsExpected   bgsprocedurelockunlock.cpp:212
namespace f4m_1406e86d0 {
// src: RTTI .?AVBGSProcedureUnlock@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUnlock {
public:
    virtual uint32_t BGSProcedureUnlock_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureUnlock_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureUnlock::BGSProcedureUnlock_GetNumParamsExpected()
{
    return 1;
}
}   // namespace f4m_1406e86d0

// @f4 0x1406e86d0
// BGSProcedureUnlock::InitExecState   bgsprocedurelockunlock.cpp:232
namespace f4m_1406e86e0 {
uint64_t BGSProcedureBase_AllocateLocation(uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t BGSProcedureUnlock_InitExecState(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t callResult1 = BGSProcedureBase_AllocateLocation(arg1, arg2, 0, value1 + 0x8);
    *reinterpret_cast<uint8_t*>(value1 + 0x10) = 0;
    *reinterpret_cast<uint8_t*>(value1 + 0x12) = 0;
    return callResult1;
}
}   // namespace f4m_1406e86e0

// @f4 0x1406e8700
// BGSProcedureUnlock::Process   bgsprocedurelockunlock.cpp:264
namespace f4m_1406e8710 {
extern "C" void BGSProcedureLockUnlockExecState_Process(void* self, void* arg);

struct VTable_1406e8480 {
    uint64_t unk_field_1[9];
    void (*func48)(void* self, void* arg);
    uint64_t unk_field_2[9];
    bool (*func98)(void* self);
};

struct Obj_1406e8480 {
    VTable_1406e8480* vtable;
};

struct Inner_1406e8480 {
    uint64_t unk_field_3;
    Obj_1406e8480* obj;
};

struct Arg_1406e8480 {
    uint64_t unk_field_4;
    Inner_1406e8480* inner;
};

extern "C" void BGSProcedureUnlock_Process(Obj_1406e8480* self, Arg_1406e8480* arg)
{
    Inner_1406e8480* inner = arg->inner;
    Obj_1406e8480* obj = inner->obj;
    if (obj == nullptr || !obj->vtable->func98(obj)) {
        self->vtable->func48(self, arg);
        obj = inner->obj;
        if (obj == nullptr || !obj->vtable->func98(obj)) {
            return;
        }
    }
    BGSProcedureLockUnlockExecState_Process(inner, arg);
}
}   // namespace f4m_1406e8710

// @f4 0x1406e8780
// BGSProcedureUnlock::CreateExecState   bgsprocedurelockunlock.cpp:254
namespace f4m_1406e8790 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { BSFixedString_ctor(this); }
    ~BSFixedString_1406e8500() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& BSTSingletonImplicit_QInstance() throw();

extern BSFixedString_1406e8500 BGSTypedItem_TypeName;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* BGSProcedureUnlock_CreateExecState(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::BGSProcedureUnlock_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = BSTSingletonImplicit_QInstance().FindEntry(BGSTypedItem_TypeName, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406e8790

// @f4 0x1406e8820
// BGSProcedureUnlock::InitSDM   bgsprocedurelockunlock.cpp:219
namespace f4m_1406e8830 {
class BGSProcedureUnlock; // src: RTTI
class IProcedure;         // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_2( BSFixedString* outStr, const char* text );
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
    BSFixedString_op_assign( this, BSFixedString_ctor_2( &temp, text ) );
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
typedef BSTDerivedCreator<BGSProcedureUnlock, IProcedure>       ProcedureUnlockCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_2;
extern "C" uint64_t      autoRegBGSProcedureUnlock_f;
extern "C" uint32_t      DAT_145a05648;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureUnlock();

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

void RegisterProcedureUnlockFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_2.Assign( "UnlockDoors" );

    if ( ( DAT_145a05648 & 1 ) == 0 )
    {
        DAT_145a05648 |= 1;
        void* self = new ( &autoRegBGSProcedureUnlock_f )
            AutoRegisterFactory<ProcedureUnlockCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName_2.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_2, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureUnlock_f ) AutoRegisterCreator<BGSProcedureUnlock, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureUnlock );
    }
}
}   // namespace f4m_1406e8830

// @f4 0x1406e8950
// BGSProcedureLockUnlockExecState::BGSProcedureLockUnlockExecState   bgsprocedurelockunlock.cpp:100
namespace f4m_1406e8960 {
class FUN_1406e8960_Base
{
public:
    FUN_1406e8960_Base() : data(NULL), a(1), b(0) {}
    virtual ~FUN_1406e8960_Base();

    void*   data; // 0x08
    uint8_t a;    // 0x10
    uint8_t b;    // 0x11
    uint8_t lock; // 0x12
};

// Reasoned: constructor of the lock/unlock procedure state.
class BGSProcedureLockUnlockExecState : public FUN_1406e8960_Base
{
public:
    BGSProcedureLockUnlockExecState();
    virtual ~BGSProcedureLockUnlockExecState();
};

BGSProcedureLockUnlockExecState::BGSProcedureLockUnlockExecState()
{
    lock = 1;
}
}   // namespace f4m_1406e8960

// @f4 0x1406e8980
// BGSProcedureLockUnlockExecState::~BGSProcedureLockUnlockExecState   bgsprocedurelockunlock.cpp:438
namespace f4m_1406e8990 {
extern void* DAT_142cf6fb8[];
extern void* DAT_142c49808[];
void BGSProcedureLockUnlockExecState_RecycleChildren(void* apThis);

void BGSProcedureLockUnlockExecState_dtor(void** apThis)
{
	*apThis = DAT_142cf6fb8;
	BGSProcedureLockUnlockExecState_RecycleChildren(apThis);
	*apThis = DAT_142c49808;
}
}   // namespace f4m_1406e8990

// @f4 0x1406e89b0
// BGSProcedureLockUnlockExecState::RecycleChildren   bgsprocedurelockunlock.cpp:448
namespace f4m_1406e89c0 {
extern "C" void* BSTSingletonImplicit_QInstance_3();
extern "C" void* BSTFactoryManager_GetFactory(void* a, void* b);

struct Obj_1406e5ff0 {
    uint64_t unk00;
    void* unk08;
};

extern "C" void BGSProcedureLockUnlockExecState_RecycleChildren(Obj_1406e5ff0* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void* (*FnB8)(void*);
        void* r = reinterpret_cast<FnB8>(vtable[0x17])(p);
        void* a = BSTSingletonImplicit_QInstance_3();
        void* b = BSTFactoryManager_GetFactory(a, r);
        if (b != nullptr) {
            void** vt = *reinterpret_cast<void***>(b);
            typedef void (*Fn10)(void*, void*);
            reinterpret_cast<Fn10>(vt[2])(b, p);
        }
        self->unk08 = nullptr;
    } else {
        self->unk08 = nullptr;
    }
}
}   // namespace f4m_1406e89c0

// @f4 0x1406e8c70
// BGSProcedureLockUnlockExecState::SaveGame   bgsprocedurelockunlock.cpp:394
namespace f4m_1406e8c80 {
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveString(const char* apString, unsigned auiLength);
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const bool* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            bool bValue = *apValues;
            unsigned uiEnd = uiPosition + 1;
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            pBuffer[uiPosition] = bValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 1, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class CustomActorPackageData;

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual BSFixedString* GetName() const;   // return type is a guess
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureLockUnlockExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

    const IAIWorldLocation* pLocation;
    bool bLock;
    bool bDone;
    bool bWarnBeforeLocking;
};

// src: PC_PDB_2019 0x1406e8c80
void BGSProcedureLockUnlockExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetName()->QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->SaveData(&bLock, 1, 0);
    apSaveGameBuffer->SaveData(&bDone, 1, 0);
}
}   // namespace f4m_1406e8c80

// @f4 0x1406e8d60
// BGSProcedureLockUnlockExecState::LoadGame   bgsprocedurelockunlock.cpp:410
namespace f4m_1406e8d70 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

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
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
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
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureLockUnlockExecState)
class BGSProcedureLockUnlockExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;      // 08
    bool bLock;                             // 10
    bool bDone;                             // 11
    bool bWarnBeforeLocking;                // 12
};

// src: PC_PDB_2019 0x1406e8d70
void BGSProcedureLockUnlockExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&bLock, sizeof(bLock), sizeof(bLock));
    apLoadGameBuffer->LoadDataEndian(&bDone, sizeof(bDone), sizeof(bDone));
}
}   // namespace f4m_1406e8d70

// @f4 0x1406e8e90
// BGSProcedureLockUnlockExecState::InitLoadGame   bgsprocedurelockunlock.cpp:429
namespace f4m_1406e8ea0 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xd0
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void BGSProcedureLockUnlockExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BGSProcedureLockUnlockExecState_InitLoadGame(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_1406e8ea0

// @f4 0x1406e8eb0
// <lambda_b5a7b34a9d1d01acbb4857ceb59513f0>::<lambda_b5a7b34a9d1d01acbb4857ceb59513f0>   aiprocess.h:1380
namespace f4m_1406e8ec0 {
void* lambda_b5a7b34a_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1406e8ec0

// @f4 0x1406e8ec0
// <lambda_b5a7b34a9d1d01acbb4857ceb59513f0>::operator()   aiprocess.h:1380
namespace f4m_1406e8ed0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b5a7b34a_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406e8ed0

// @f4 0x1406e8ef0
// <lambda_9fb07f3e76ae169cb4f344d6233fc5d8>::operator()   aiprocess.h:1395
namespace f4m_1406e8f00 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_9fb07f3e_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406e8f00

// @f4 0x1406e8f10
// UnitTestBGSProcedureLock   bgsprocedurelockunlock.cpp:456
namespace f4m_1406e8f20 {
struct BSFixedString_1406e8f20 {
    const char* data;
};

struct _Obj_1406e8f20 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406e8f20 {
    void** vtbl;
    _Obj_1406e8f20* GetObj() {
        typedef _Obj_1406e8f20* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406e8f20 {
    const char* key;
    _Val_1406e8f20* val;
    _Entry_1406e8f20* next;
};

extern "C" {
    extern BSFixedString_1406e8f20 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406e8f20 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406e8f20* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406e8f20* entries;

    _Entry_1406e8f20* Find(uint32_t h, const BSFixedString_1406e8f20& key) {
        _Entry_1406e8f20* res = 0;
        if (entries) {
            _Entry_1406e8f20* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406e8f20* BSTSingletonImplicit_QInstance_2();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406e8f20() {
    _Table_1406e8f20* tbl = BSTSingletonImplicit_QInstance_2();
    const BSFixedString_1406e8f20& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406e8f20* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406e8f20* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406e8f20

// @f4 0x1406e8fd0
// <lambda_3f6b960527f2ff98c5a5d1c3f2d493f5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e8fe0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3f6b9605_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e8fe0

// @f4 0x1406e9050
// <lambda_7c460183f83097ebc2ab36d343ca5dba>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e9060 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7c460183_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e9060

// @f4 0x1406e9120
// <lambda_6052dca4f8590d42c67f78ac5f2230f4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e9130 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6052dca4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e9130

// @f4 0x1406e9140
// <lambda_6052dca4f8590d42c67f78ac5f2230f4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406e9150 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_6052dca4(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e9150

// @f4 0x1406e9190
// <lambda_7c68bce0645b85559606e631ac69743c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e91a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7c68bce0_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406e91a0

// @f4 0x1406e91e0
// <lambda_7c68bce0645b85559606e631ac69743c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406e91f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7c68bce0(ManagedObject* const& object)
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
}   // namespace f4m_1406e91f0

// @f4 0x1406e9280
// <lambda_7bd1ead6ce1539ac7eb2acde69cb3297>::operator()   aiprocess.h:1441
namespace f4m_1406e9290 {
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
int lambda_7bd1ead6_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e9290

// @f4 0x1406e92c0
// <lambda_af82ce8bfa15d146c93a6c3039002414>::operator()   aiprocess.h:1453
namespace f4m_1406e92d0 {
void BSTArray_Add_2(void* apArg1);

int lambda_af82ce8b_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406e92d0

// @f4 0x1406e9330
// <lambda_a3e61ed03ef65d914056d4e07a303fcf>::operator()   aiprocess.h:1441
namespace f4m_1406e9340 {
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
int lambda_a3e61ed0_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e9340

// @f4 0x1406e9360
// BSTArray<BSTTuple<unsigned int,NiPointer<ActorKnowledge> >,BSTArrayHeapAllocator>::ForEach<<lambda_5479f2436b1d00ce51a5143e06468444> >   bstarray.h:700
namespace f4m_1406e9370 {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t LockUtils_FindActorToWarn_op_call(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach(Context* context)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = context->visitor->LockUtils_FindActorToWarn_op_call(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1406e9370

// @f4 0x1406e93e0
// AIProcess::ForEachActorKnowledge<LockUtils::FindActorToWarn>   aiprocess.h:1724
namespace f4m_1406e93f0 {
enum ForEachResult_1406e93f0
{
    kStop_1406e93f0 = 0,
    kContinue_1406e93f0 = 1
};

class BSReadWriteLock_1406e93f0
{
public:
    void BSReadWriteLock_LockForRead() throw();   // LockForRead
    void BSReadWriteLock_UnlockRead() throw();   // UnlockRead
};

class BSAutoReadLock_1406e93f0
{
public:
    BSAutoReadLock_1406e93f0(BSReadWriteLock_1406e93f0* apLock) : pLock(apLock) { pLock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock_1406e93f0() { if (pLock) pLock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock_1406e93f0* pLock;
};

class Actor_1406e93f0;
class ActorKnowledge_1406e93f0;

struct KnowledgePtr_1406e93f0
{
    ActorKnowledge_1406e93f0* m_pObject;
};

struct FindActorToWarn_1406e93f0
{
    Actor_1406e93f0* pActor;
    Actor_1406e93f0* pActorToWarn;
    bool bNeedToRepeat;
    ForEachResult_1406e93f0 LockUtils_FindActorToWarn_op_call(unsigned int aeHandle, const KnowledgePtr_1406e93f0& aspKnowledge) throw();   // operator()
};

struct KnowledgeEntry_1406e93f0
{
    unsigned int uiHandle;
    KnowledgePtr_1406e93f0 spKnowledge;
};

struct KnowledgeIter_1406e93f0
{
    KnowledgeEntry_1406e93f0* p;
    KnowledgeIter_1406e93f0(KnowledgeEntry_1406e93f0* ap) : p(ap) {}
    bool operator!=(const KnowledgeIter_1406e93f0& o) const { return p != o.p; }
    void operator++() { ++p; }
    KnowledgeEntry_1406e93f0* operator->() const { return p; }
};

struct KnowledgeArray_1406e93f0
{
    KnowledgeEntry_1406e93f0* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;

    KnowledgeIter_1406e93f0 begin() { return KnowledgeIter_1406e93f0(size == 0 ? 0 : data); }
    KnowledgeIter_1406e93f0 end() { return KnowledgeIter_1406e93f0(size == 0 ? 0 : data + size); }
};

class AIProcess_1406e93f0;

BSReadWriteLock_1406e93f0* AIProcess_QKnowledgeLock() throw();
KnowledgeArray_1406e93f0* AIProcess_QKnowledgeArray(AIProcess_1406e93f0* apProcess) throw();

class AIProcess_1406e93f0
{
public:
    void AIProcess_ForEachActorKnowledge(FindActorToWarn_1406e93f0& arFunctor);   // ForEachActorKnowledge<LockUtils::FindActorToWarn>

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
};

// addr: 0x1406e93f0
// src: reasoned from PC_PDB_2019 0x1406e93f0 (AIProcess::ForEachActorKnowledge<LockUtils::FindActorToWarn>)
void AIProcess_1406e93f0::AIProcess_ForEachActorKnowledge(FindActorToWarn_1406e93f0& arFunctor)
{
    if (pHigh)
    {
        BSAutoReadLock_1406e93f0 lock(AIProcess_QKnowledgeLock());
        KnowledgeArray_1406e93f0* pKnowledge = AIProcess_QKnowledgeArray(this);
        KnowledgeIter_1406e93f0 it = pKnowledge->begin();
        KnowledgeIter_1406e93f0 last = pKnowledge->end();
        for (; it != last; ++it)
        {
            if (arFunctor.LockUtils_FindActorToWarn_op_call(it->uiHandle, it->spKnowledge) != kContinue_1406e93f0)
                break;
        }
    }
}
}   // namespace f4m_1406e93f0

// @f4 0x1406e9480
// AutoRegisterCreator<BGSProcedureLock,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureLock,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406e9490 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString,IProcedure,256> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterCreator<BGSProcedureLock,BSTCreateFactoryManager<BSFixedString,IProcedure,256> > // src: PDB 1.10.155
struct Creator
{
    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterCreator specializations.
extern char DAT_142cf7050[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char DAT_142cf7070[];    // src: PDB 1.10.155 — AutoRegisterCreator vftable

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_2();                                    // src: PDB 1.10.155 — QInstance
extern "C" void BSTScatterTableBase_SetAtImpl(void* table, const BSFixedString* id, Creator** outCreator); // src: PDB 1.10.155 — SetAtImpl

// AutoRegisterCreator<BGSProcedureLock,...>::AutoRegisterCreator // src: PDB 1.10.155
Creator* AutoRegisterCreator_ctor(Creator* thisObj, const BSFixedString* arIdentifier)
{
    thisObj->vftable = &DAT_142cf7050;
    Creator* registeredCreator = thisObj;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_2();
    BSTScatterTableBase_SetAtImpl(&instance->factories, arIdentifier, &registeredCreator);

    thisObj->vftable = &DAT_142cf7070;
    return thisObj;
}
}   // namespace f4m_1406e9490

// @f4 0x1406e94d0
// AutoRegisterCreator<BGSProcedureUnlock,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureUnlock,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406e94e0 {
struct FixedString;
struct ProcedureFactoryTable;
struct UnlockProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;
    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* DAT_142cf70c0[];
extern const void* DAT_142cf70e0[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl(ProcedureFactoryTable* table, const FixedString& name,
                   UnlockProcedureCreator* const& creator);

struct UnlockProcedureCreator
{
    const void* dispatch;
    UnlockProcedureCreator* AutoRegisterCreator_ctor_2(const FixedString& name);
};

UnlockProcedureCreator* UnlockProcedureCreator::AutoRegisterCreator_ctor_2(const FixedString& name)
{
    dispatch = DAT_142cf70c0;
    UnlockProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance_2();
    BSTScatterTableBase_SetAtImpl(manager->Table(), name, creator);
    dispatch = DAT_142cf70e0;
    return this;
}
}   // namespace f4m_1406e94e0

// @f4 0x1406e9520
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLock,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLock,IProcedure>,BSTCreate   bstfactory.h:205
namespace f4m_1406e9530 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf7050;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf7050;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e9530

// @f4 0x1406e9570
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock,IProcedure>,BSTCr   bstfactory.h:205
namespace f4m_1406e9580 {
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock,IProcedure>,
// BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory  // src: PDB 1.10.155
// Registers the creator for the BGSProcedureUnlock identifier in the shared factory manager.

extern const unsigned char DAT_142cf70c0[];  // vftable  // src: PDB 1.10.155

struct BSFixedString;
struct IBSTCreator;

// Singleton that owns the factory scatter table; the table begins just past the header.
struct BSTFactoryManager {
    const void* header;
    char factories[1];
};

extern BSTFactoryManager* BSTSingletonImplicit_QInstance_2();  // BSTFactoryManager::QInstance  // src: PDB 1.10.155
extern void BSTScatterTableBase_SetAtImpl(void* table, const BSFixedString* id, const void** creator);  // SetAtImpl  // src: PDB 1.10.155

struct AutoRegisterFactoryUnlock {
    const unsigned char* vftable;
};

AutoRegisterFactoryUnlock* AutoRegisterFactory_ctor_2(AutoRegisterFactoryUnlock* pThis, const BSFixedString* aIdentifier)
{
    pThis->vftable = DAT_142cf70c0;
    const void* pCreator = pThis;
    BSTFactoryManager* manager = BSTSingletonImplicit_QInstance_2();
    BSTScatterTableBase_SetAtImpl(&manager->factories, aIdentifier, &pCreator);
    return pThis;
}
}   // namespace f4m_1406e9580

// @f4 0x1406e95c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>
namespace f4m_1406e95d0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureLockParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e95d0 {
    ParamArray_1406e95d0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406e95d0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e95d0 {
    ParamList_1406e95d0() { flag = false; }

    ParamArray_1406e95d0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e95d0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e95d0

// @f4 0x1406e9610
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>
namespace f4m_1406e9620 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUnlockParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e9620 {
    ParamArray_1406e9620()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406e9620();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e9620 {
    ParamList_1406e9620() { flag = false; }

    ParamArray_1406e9620 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e9620  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e9620

// @f4 0x1406e9690
// BGSProcedureLock::BGSProcedureLock   bgsprocedurelockunlock.h:50
namespace f4m_1406e96a0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureLock)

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
class BGSProcedureLock : public BGSProcedureBase
{
public:
    BGSProcedureLock();
};

BGSProcedureLock::BGSProcedureLock()
{
}
}   // namespace f4m_1406e96a0

// @f4 0x1406e96e0
// BGSProcedureUnlock::BGSProcedureUnlock   bgsprocedurelockunlock.h:74
namespace f4m_1406e96f0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);

struct ProcedureArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    ProcedureArrayStorage() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

struct ProcedureRuntimeState {
    ProcedureRuntimeState() : state(0), target(0) {}
    uint32_t state;
    void* target;
};

class BGSProcedureBase {
public:
    BGSProcedureBase() : enabled(false) {}
    virtual ~BGSProcedureBase();

    ProcedureArrayStorage storage;
    bool enabled;
    ProcedureRuntimeState runtime;
};

class BGSProcedureUnlock : public BGSProcedureBase {
public:
    BGSProcedureUnlock();
};

// src: RTTI BGSProcedureBase and BGSProcedureUnlock; constructor initialization.
BGSProcedureUnlock::BGSProcedureUnlock() {}
}   // namespace f4m_1406e96f0

// @f4 0x1406e99b0
// AutoRegisterCreator<BGSProcedureLock,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e99c0 {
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
}   // namespace f4m_1406e99c0

// @f4 0x1406e9a00
// AutoRegisterCreator<BGSProcedureUnlock,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e9a10 {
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
//   AutoRegisterCreator<BGSProcedureUnlock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureUnlock_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e9a10

// @f4 0x1406e9a50
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLock,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e9a60 {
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
}   // namespace f4m_1406e9a60

// @f4 0x1406e9aa0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e9ab0 {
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
void* AutoRegisterFactory_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e9ab0

// @f4 0x1406e9af0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::`scalar deleting destructor'
namespace f4m_1406e9b00 {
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
}   // namespace f4m_1406e9b00

// @f4 0x1406e9b50
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::`scalar deleting destructor'
namespace f4m_1406e9b60 {
extern void BGSProcedureBase_dtor(void*, int);
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

void* BGSProcedureTyped_scalar_deleting_destructor_2(void* p1, int flags)
{
    BGSProcedureBase_dtor(p1, flags);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p1, 0);
    }
    return p1;
}
}   // namespace f4m_1406e9b60

// @f4 0x1406e9bb0
// BGSTypedItem<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406e9bc0 {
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
}   // namespace f4m_1406e9bc0

// @f4 0x1406e9c00
// BSTDerivedCreator<BGSProcedureLock,IProcedure>::`scalar deleting destructor'
namespace f4m_1406e9c10 {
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
//   BSTDerivedCreator<BGSProcedureLock, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureLock_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e9c10

// @f4 0x1406e9c50
// BSTDerivedCreator<BGSProcedureUnlock,IProcedure>::`scalar deleting destructor'
namespace f4m_1406e9c60 {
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
//   BSTDerivedCreator<BGSProcedureUnlock, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureUnlock_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e9c60

// @f4 0x1406e9ca0
// BGSProcedureLock::`scalar deleting destructor'
namespace f4m_1406e9cb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureLock, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureLock
{
public:
	virtual ~BGSProcedureLock() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureLock_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureLock::BGSProcedureLock_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureLock::~BGSProcedureLock();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e9cb0

// @f4 0x1406e9d00
// BGSProcedureLockUnlockExecState::`scalar deleting destructor'
namespace f4m_1406e9d10 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142cf6fb8[];
    extern char DAT_142c49808[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void BGSProcedureLockUnlockExecState_RecycleChildren(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSProcedureLockUnlockExecState_scalar_deleting_destructor {
    void* vptr;

    BGSProcedureLockUnlockExecState_scalar_deleting_destructor(int flag);
};

BGSProcedureLockUnlockExecState_scalar_deleting_destructor::BGSProcedureLockUnlockExecState_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142cf6fb8;
    BGSProcedureLockUnlockExecState_RecycleChildren(this);
    vptr = DAT_142c49808;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1406e9d10

// @f4 0x1406e9d70
// BGSProcedureUnlock::`scalar deleting destructor'
namespace f4m_1406e9d80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureUnlock, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureUnlock
{
public:
	virtual ~BGSProcedureUnlock() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureUnlock_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureUnlock::BGSProcedureUnlock_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureUnlock::~BGSProcedureUnlock();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e9d80

// @f4 0x1406e9f10
// BSTDerivedCreator<BGSProcedureLock,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e9f20 {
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
}   // namespace f4m_1406e9f20
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e9f30
// BSTDerivedCreator<BGSProcedureUnlock,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e9f40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e9f40
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e9f50
// BGSProcedureLock::GetMentalOnly   bgsprocedurelockunlock.h:59
namespace f4m_1406e9f60 {
class BGSProcedureLock;

bool BGSProcedureLock_GetMentalOnly(const BGSProcedureLock*)
{
    return true;
}
}   // namespace f4m_1406e9f60

// @f4 0x1406e9f60
// BGSProcedureUnlock::GetMentalOnly   bgsprocedurelockunlock.h:82
namespace f4m_1406e9f70 {
class BGSProcedureUnlock;

bool BGSProcedureUnlock_GetMentalOnly(const BGSProcedureUnlock*)
{
    return true;
}
}   // namespace f4m_1406e9f70

// @f4 0x1406e9f70
// BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406e9f80 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureLockParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureLockParamTypes_f[index].type;
}
}   // namespace f4m_1406e9f80

// @f4 0x1406e9f90
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406e9fa0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureUnlockParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired_2(const void*, uint32_t index)
{
    return kProcedureUnlockParamTypes_f[index].type;
}
}   // namespace f4m_1406e9fa0

// @f4 0x1406e9fb0
// LockUtils::FindActorToWarn::QActorToWarn   bgsailockutils.h:93
namespace f4m_1406e9fc0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* LockUtils_FindActorToWarn_QActorToWarn(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406e9fc0

// @f4 0x1406e9fc0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406e9fd0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureLockParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureLockParamTypes_f[index].name;
}
}   // namespace f4m_1406e9fd0

// @f4 0x1406e9fe0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406e9ff0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureUnlockParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName_2(const void*, uint32_t index)
{
    return kProcedureUnlockParamTypes_f[index].name;
}
}   // namespace f4m_1406e9ff0

// @f4 0x1406ea000
// BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406ea010 {
extern "C" {
    extern void* DAT_14373f548[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373f548[index];
}
}   // namespace f4m_1406ea010

// @f4 0x1406ea020
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406ea030 {
extern "C" {
    extern void* DAT_14373f578[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_2(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373f578[index];
}
}   // namespace f4m_1406ea030

// @f4 0x1406ea040
// BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406ea050 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373f548.
// src: reasoned (name unknown)
class Inner_1406ea050 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406ea050 {
    Inner_1406ea050* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406ea050 DAT_14373f548[];

struct Object_1406ea050 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406ea050::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373f548[a_index].object->Unk01();
}
}   // namespace f4m_1406ea050

// @f4 0x1406ea060
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406ea070 {
// BGSProcedureTyped_QExpectedParamTypeName_2: calls virtual function 1 of the object in entry a_index of the table DAT_14373f578.
// src: reasoned (name unknown)
class Inner_1406ea070 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406ea070 {
    Inner_1406ea070* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406ea070 DAT_14373f578[];

struct Object_1406ea070 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_2(uint32_t a_index);
};

void Object_1406ea070::BGSProcedureTyped_QExpectedParamTypeName_2(uint32_t a_index)
{
    DAT_14373f578[a_index].object->Unk01();
}
}   // namespace f4m_1406ea070

// @f4 0x1406ea080
// LockUtils::FindActorToWarn::QNeedToRepeat   bgsailockutils.h:94
namespace f4m_1406ea090 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int LockUtils_FindActorToWarn_QNeedToRepeat(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1406ea090

// @f4 0x1406ea090
// BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406ea0a0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureLockParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406ea0a0

// @f4 0x1406ea0a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406ea0b0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_2;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUnlockParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType_2() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::BGSProcedureTyped_QType_2() const
{
    return BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace f4m_1406ea0b0

// @f4 0x1406ea0b0
// BGSTypedItem<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406ea0c0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureLockUnlockExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_1406ea0c0

// @f4 0x1406ea0c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406ea0d0 {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName;

const char* BGSProcedureTyped_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406ea0d0

// @f4 0x1406ea0d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406ea0e0 {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_2;

const char* BGSProcedureTyped_QTypeS_2()
{
    return &BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace f4m_1406ea0e0

// @f4 0x1406ea0e0
// BGSVisitProceduresInitActorLocation::SetRandomizeLocation   bgsprocesscontext.h:105
namespace f4m_1406ea0f0 {
// Stores a byte into the object at offset 0x1c.
// src: reasoned name from the stored field offset
void BGSVisitProceduresInitActorLocation_SetRandomizeLocation(unsigned char* object, unsigned char value)
{
    object[0x1c] = value;
}
}   // namespace f4m_1406ea0f0

// @f4 0x142a5d410
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5d420 {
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
}   // namespace f4m_142a5d420

// @f4 0x142a5d440
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5d450 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5d450

// @f4 0x142a5d450
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5d460 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a5d460

// @f4 0x142a5d460
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a5d470 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5d470

// @f4 0x142a5d470
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5d480 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5d480

// @f4 0x142a5d480
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5d490 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5d490

// @f4 0x142a5d490
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a5d4a0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a5d4a0

// @f4 0x142a5d4a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5d4b0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a5d4b0

// @f4 0x142a5d4b0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5d4c0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5d4c0

// @f4 0x142a5d4d0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5d4e0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5d4e0

// @f4 0x142a5d4f0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5d500 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_3();

void init_ProcedureTypeName_3()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a5d500

// @f4 0x142a5d510
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d520 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5d520

// @f4 0x142a5d530
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d540 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5d540

// @f4 0x142a5d550
// `dynamic initializer for 'BGSTypedItem<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d560 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5d560

// @f4 0x142a5d570
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d580 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5d580

// @f4 0x142a5d590
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d5a0 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5d5a0

// @f4 0x142a5d5b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d5c0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5d5c0

// @f4 0x142a5d5d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d5e0 {
struct GlobalState;
extern GlobalState BGSTypedItem_TypeName_7;
void BSFixedString_ctor(GlobalState* state);

typedef void (*CleanupCallback)();
void destroy_TypeName_7();
int atexit_f(CleanupCallback callback);

void init_TypeName_7()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5d5e0

// @f4 0x142a5d5f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d600 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5d600

// @f4 0x142a5d610
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d620 {
// dynamic initializer for BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName  // src: PDB 1.10.155

extern unsigned char BGSTypedItem_TypeName_9[];                 // TypeName storage

void BSFixedString_ctor(void* self);                        // BSFixedString::BSFixedString  // src: PDB 1.10.155
__int64 atexit_f(__int64 callback);               // register an atexit callback
void destroy_TypeName_9();                                  // atexit destructor for TypeName  // src: PDB 1.10.155

__int64 init_TypeName_9()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_9);
    return atexit_f((__int64)&destroy_TypeName_9);
}
}   // namespace f4m_142a5d620

// @f4 0x142a5d630
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d640 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5d640

// @f4 0x142a5d650
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d660 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5d660

// @f4 0x142a5d670
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d680 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5d680

// @f4 0x142a5d690
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5d6a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5d6a0

// @f4 0x142a5d6b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5d6c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5d6c0

// @f4 0x142a5d6d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5d6e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5d6e0

// @f4 0x142a5d6e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5d6f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5d6f0

// @f4 0x142a5d700
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5d710 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5d710

// @f4 0x142a5d720
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5d730 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5d730

// @f4 0x142a5d740
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5d750 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5d750

// @f4 0x142a5d760
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5d770 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5d770

// @f4 0x142a5d780
// `dynamic initializer for 'kProcedureLockParamTypes''   bgsprocedurelockunlock.cpp:61
namespace f4m_142a5d790 {
extern const char* DAT_14373f558;
extern int DAT_1458cd1c0;
extern int DAT_145a05138;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373f550;
extern unsigned char DAT_14373f568;
extern void* DAT_14373f548;
extern void* DAT_14373f560;
extern void* DAT_1458cd1b8;
extern void* DAT_145a05130;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();

void* init_kProcedureLockParamTypes()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 = DAT_145a05138 | 1;
        DAT_145a05130 = DAT_142cf2de8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373f550 = 1;
    DAT_14373f548 = &DAT_145a05130;
    DAT_14373f558 = "WarnBeforeLocking";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        DAT_1458cd1b8 = DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373f568 = 0;
    DAT_14373f560 = &DAT_1458cd1b8;
    return &DAT_1458cd1b8;
}
}   // namespace f4m_142a5d790

// @f4 0x142a5d820
// `dynamic initializer for 'kProcedureUnlockParamTypes''   bgsprocedurelockunlock.cpp:206
namespace f4m_142a5d830 {
// Checks that a package data value is a location usable as an AI world location handle.
struct PackageDataTypeCheck
{
    const void* const* vtable;  // 00
};

int atexit_f(void (*func)());
void QInstanceS_2_destroy_Instance_2();

extern const void* DAT_142cf2de8[];
extern uint32_t DAT_145a05138;
extern PackageDataTypeCheck DAT_145a05130;
extern PackageDataTypeCheck* DAT_14373f578;
extern bool DAT_14373f580;

// Builds the function-local type check on first use and stores it, enabled, in the package data type entry.
void init_kProcedureUnlockParamTypes()
{
    if (!(DAT_145a05138 & 1))
    {
        DAT_145a05138 |= 1;
        DAT_145a05130.vtable = DAT_142cf2de8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373f578 = &DAT_145a05130;
    DAT_14373f580 = true;
}
}   // namespace f4m_142a5d830

// @f4 0x142a5d870
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5d880 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05624;
extern float DAT_145a05628;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05624 = fBS2HkScaleSC_f;
	DAT_145a05628 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5d880

// @f4 0x142a5d8a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5d8b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05614;
extern float DAT_145a05618;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05614 = fHk2BSScaleSC;
	DAT_145a05618 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5d8b0

// @f4 0x142bbae30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbae40 {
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
}   // namespace f4m_142bbae40

// @f4 0x142bbae90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbaea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbaea0

// @f4 0x142bbaea0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbaeb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbaeb0

// @f4 0x142bbaeb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbaec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbaec0

// @f4 0x142bbaec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbaed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbaed0

// @f4 0x142bbaed0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbaee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbaee0

// @f4 0x142bbaee0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbaef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbaef0

// @f4 0x142bbaef0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbaf00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bbaf00

// @f4 0x142bbaf00
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::ProcedureTypeName''
namespace f4m_142bbaf10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbaf10

// @f4 0x142bbaf10
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::ProcedureTypeName''
namespace f4m_142bbaf20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbaf20

// @f4 0x142bbaf20
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbaf30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbaf30

// @f4 0x142bbaf30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbaf40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbaf40

// @f4 0x142bbaf40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbaf50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbaf50

// @f4 0x142bbaf50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbaf60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbaf60

// @f4 0x142bbaf60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbaf70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbaf70

// @f4 0x142bbaf70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbaf80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbaf80

// @f4 0x142bbaf80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbaf90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbaf90

// @f4 0x142bbaf90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbafa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbafa0

// @f4 0x142bbafa0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbafb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbafb0

// @f4 0x142bbafb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbafc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbafc0

// @f4 0x142bbafc0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbafd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbafd0

// @f4 0x142bbafd0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbafe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbafe0

// @f4 0x142bbafe0
// `BGSProcedureLock::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureLock''
namespace f4m_142bbaff0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureLock_f;

void InitSDM_2_destroy_autoRegBGSProcedureLock_2()
{
    autoRegBGSProcedureLock_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbaff0

// @f4 0x142bbaff0
// `BGSProcedureUnlock::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureUnlock''
namespace f4m_142bbb000 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureUnlock_f;

void InitSDM_2_destroy_autoRegBGSProcedureUnlock_2()
{
    autoRegBGSProcedureUnlock_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbb000
