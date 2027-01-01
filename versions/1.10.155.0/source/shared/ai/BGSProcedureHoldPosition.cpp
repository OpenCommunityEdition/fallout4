#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <atomic>

// @f4 0x1406e3dc0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406e3dd0 {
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
}   // namespace f4m_1406e3dd0

// @f4 0x1406e3de0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406e3df0 {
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
}   // namespace f4m_1406e3df0

// @f4 0x1406e3e20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406e3e30 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e3e30

// @f4 0x1406e3e30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e3e40 {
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
}   // namespace f4m_1406e3e40

// @f4 0x1406e3e80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e3e90 {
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
}   // namespace f4m_1406e3e90

// @f4 0x1406e3ed0
// BGSProcedureHoldPosition::GetNumParamsExpected   bgsprocedureholdposition.cpp:58
namespace f4m_1406e3ee0 {
// src: RTTI .?AVBGSProcedureHoldPosition@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoldPosition {
public:
    virtual uint32_t BGSProcedureHoldPosition_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureHoldPosition_GetCombatProcedure();  // vtable slot 25
    virtual bool BGSProcedureHoldPosition_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureHoldPosition::BGSProcedureHoldPosition_GetNumParamsExpected()
{
    return 3;
}
}   // namespace f4m_1406e3ee0

// @f4 0x1406e3ee0
// BGSProcedureHoldPosition::Process   bgsprocedureholdposition.cpp:79
namespace f4m_1406e3ef0 {
class BGSProcedureBase;
class BGSProcedureHoldPosition;
class BGSProcessContext;
class CombatController;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;
class TESPackage;
class BGSProcedureBase {
public:
    IPackageDataAIWorldLocationHandle * AllocateLocation(BGSProcessContext &, unsigned int, IAIWorldLocation const *&) const;
};
class BGSProcedureHoldPosition {
public:
    virtual void Process(BGSProcessContext & arContext) const;
};
class BGSProcessContext {
public:
    void SetNodeFailed();
};
class CombatController {
public:
    void StartHoldPosition(TESPackage *, IAIWorldLocation const *, IAIWorldLocation const *, IAIWorldLocation const *);
};

// src: PC_PDB_2019 0x1406e3ef0
void BGSProcedureHoldPosition::Process(BGSProcessContext & arContext) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arContext;
    int64_t v1;
    int64_t *v2;
    int64_t v3;
    uint64_t v4;

    v1 = *(int64_t *)(a1 + 8);
    v2 = *(int64_t **)(v1 + 8);
    v3 = **(int64_t **)a1;
    if ((((v2 == (int64_t *)0x0) || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')) && ((v2 = *(int64_t **)(v1 + 0x10), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')))) && ((v2 = *(int64_t **)(v1 + 0x18), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')))) {
        ((BGSProcedureBase *)((uint8_t *)self))->AllocateLocation(*(BGSProcessContext *)(a1), 0, *(IAIWorldLocation const * *)((uint8_t **)(v1 + 8)));
        ((BGSProcedureBase *)((uint8_t *)self))->AllocateLocation(*(BGSProcessContext *)(a1), 1, *(IAIWorldLocation const * *)((uint8_t **)(v1 + 0x10)));
        ((BGSProcedureBase *)((uint8_t *)self))->AllocateLocation(*(BGSProcessContext *)(a1), 2, *(IAIWorldLocation const * *)((uint8_t **)(v1 + 0x18)));
        v2 = *(int64_t **)(v1 + 8);
        if (((v2 == (int64_t *)0x0) || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')) && (((v2 = *(int64_t **)(v1 + 0x10), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')) && ((v2 = *(int64_t **)(v1 + 0x18), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')))))) {
            ((BGSProcessContext *)(a1))->SetNodeFailed();
        }
        else if (*(uint8_t **)(v3 + 0x328) != (uint8_t *)0x0) {
            ((CombatController *)(*(uint8_t **)(v3 + 0x328)))->StartHoldPosition((TESPackage *)(*(uint8_t **)(*(int64_t *)(*(int64_t *)a1 + 0x18) + 8)), (IAIWorldLocation const *)(*(uint8_t **)(v1 + 8)), (IAIWorldLocation const *)(*(uint8_t **)(v1 + 0x10)), (IAIWorldLocation const *)(*(uint8_t **)(v1 + 0x18)));
        }
    }
    return;
}
}   // namespace f4m_1406e3ef0

// @f4 0x1406e4030
// BGSProcedureHoldPosition::InitSDM   bgsprocedureholdposition.cpp:65
namespace f4m_1406e4040 {
class BGSProcedureHoldPosition; // src: RTTI
class IProcedure;               // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure> ProcedureHoldPositionCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureHoldPosition_f;
extern "C" uint32_t      DAT_145a05518;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureHoldPosition();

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

void RegisterProcedureHoldPositionFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "HoldPosition" );

    if ( ( DAT_145a05518 & 1 ) == 0 )
    {
        DAT_145a05518 |= 1;
        void* self = new ( &autoRegBGSProcedureHoldPosition_f )
            AutoRegisterFactory<ProcedureHoldPositionCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureHoldPosition_f )
            AutoRegisterCreator<BGSProcedureHoldPosition, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureHoldPosition );
    }
}
}   // namespace f4m_1406e4040

// @f4 0x1406e4160
// BGSProcedureHoldPositionExecState::~BGSProcedureHoldPositionExecState   bgsprocedureholdposition.cpp:196
namespace f4m_1406e4170 {
extern void* DAT_142cf0338[];
extern void* DAT_142c49808[];
void BGSProcedureHoldPositionExecState_RecycleChildren(void* apThis);

void BGSProcedureHoldPositionExecState_dtor(void** apThis)
{
	*apThis = DAT_142cf0338;
	BGSProcedureHoldPositionExecState_RecycleChildren(apThis);
	*apThis = DAT_142c49808;
}
}   // namespace f4m_1406e4170

// @f4 0x1406e4190
// BGSProcedureHoldPositionExecState::CleanUp   bgsprocedureholdposition.cpp:205
namespace f4m_1406e41a0 {
// name: vtable BGSProcedureHoldPositionExecState slot 1

void CombatController_StopHoldPosition(void* target, void* arg);

// src: reasoned name (resolves a form's 0x328 field and forwards it with a nested pointer)
void BGSProcedureHoldPositionExecState_ApplyHoldTarget(void* unused, void* param)
{
    void* obj = *static_cast<void**>(param);
    void* field = *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x328);
    if (field) {
        void* outer = *reinterpret_cast<void**>(static_cast<char*>(param) + 8);
        void* inner = *reinterpret_cast<void**>(static_cast<char*>(outer) + 8);
        CombatController_StopHoldPosition(field, inner);
    }
}
}   // namespace f4m_1406e41a0

// @f4 0x1406e41c0
// BGSProcedureHoldPositionExecState::RecycleChildren   bgsprocedureholdposition.cpp:223
namespace f4m_1406e41d0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t);
typedef void (*StoredCallback6)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_2();
uint64_t BSTFactoryManager_GetFactory(uint64_t, uint64_t);

void BGSProcedureHoldPositionExecState_RecycleChildren(int64_t argument1)



{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  

  value1 = *(int64_t **)(argument1 + 8);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_2();

    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x10);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_2();

    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_2();

    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback6*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)(argument1 + 8) = 0;

  *(uint64_t *)(argument1 + 0x10) = 0;

  *(uint64_t *)(argument1 + 0x18) = 0;

  return;

}
}   // namespace f4m_1406e41d0

// @f4 0x1406e42b0
// BGSProcedureHoldPositionExecState::SaveGame   bgsprocedureholdposition.cpp:116
namespace f4m_1406e42c0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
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

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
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

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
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
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (BGSProcedureHoldPositionExecState)
class BGSProcedureHoldPositionExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pHoldLocation;                      // 08
    const IAIWorldLocation* pHoldPreferredLocation;             // 10
    const IAIWorldLocation* pHoldUntilEngagedLocation;          // 18
};

// src: PC_PDB_2019 0x1406e42c0
void BGSProcedureHoldPositionExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasHoldLocation = pHoldLocation != 0;
    apSaveGameBuffer->Write(bhasHoldLocation);
    if (bhasHoldLocation) {
        apSaveGameBuffer->SaveString(pHoldLocation->GetSaveTypeName().QString(), 0);
        pHoldLocation->SaveGame(apSaveGameBuffer);
    }
    bool bhasHoldPreferredLocation = pHoldPreferredLocation != 0;
    apSaveGameBuffer->Write(bhasHoldPreferredLocation);
    if (bhasHoldPreferredLocation) {
        apSaveGameBuffer->SaveString(pHoldPreferredLocation->GetSaveTypeName().QString(), 0);
        pHoldPreferredLocation->SaveGame(apSaveGameBuffer);
    }
    bool bhasHoldUntilEngagedLocation = pHoldUntilEngagedLocation != 0;
    apSaveGameBuffer->Write(bhasHoldUntilEngagedLocation);
    if (bhasHoldUntilEngagedLocation) {
        apSaveGameBuffer->SaveString(pHoldUntilEngagedLocation->GetSaveTypeName().QString(), 0);
        pHoldUntilEngagedLocation->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1406e42c0

// @f4 0x1406e4420
// BGSProcedureHoldPositionExecState::LoadGame   bgsprocedureholdposition.cpp:145
namespace f4m_1406e4430 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor_2();       // constructor (empty string)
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

// src: PC_PDB_2019 (BGSProcedureHoldPositionExecState)
class BGSProcedureHoldPositionExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pHoldLocation;                      // 08
    const IAIWorldLocation* pHoldPreferredLocation;             // 10
    const IAIWorldLocation* pHoldUntilEngagedLocation;          // 18
};

// src: PC_PDB_2019 0x1406e4430
void BGSProcedureHoldPositionExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasHoldLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasHoldLocation, sizeof(bhasHoldLocation), sizeof(bhasHoldLocation));
    if (bhasHoldLocation) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pHoldLocation = location;
        string.BSFixedString_dtor();
    }
    bool bhasHoldPreferredLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasHoldPreferredLocation, sizeof(bhasHoldPreferredLocation), sizeof(bhasHoldPreferredLocation));
    if (bhasHoldPreferredLocation) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pHoldPreferredLocation = location;
        string.BSFixedString_dtor();
    }
    bool bhasHoldUntilEngagedLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasHoldUntilEngagedLocation, sizeof(bhasHoldUntilEngagedLocation), sizeof(bhasHoldUntilEngagedLocation));
    if (bhasHoldUntilEngagedLocation) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pHoldUntilEngagedLocation = location;
        string.BSFixedString_dtor();
    }
}
}   // namespace f4m_1406e4430

// @f4 0x1406e46d0
// BGSProcedureHoldPositionExecState::InitLoadGame   bgsprocedureholdposition.cpp:183
namespace f4m_1406e46e0 {
// A reference-like object with the virtual slot called here.  src: reasoned name
struct Ref {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void SetValue(void* value);   // +0xd0
};

// The state whose three references receive the value.  src: reasoned name
struct State {
    char pad00[8];
    Ref* field8;    // +0x08
    Ref* field10;   // +0x10
    Ref* field18;   // +0x18
};

// Forwards the value to each reference that is present.  src: reasoned name
void BGSProcedureHoldPositionExecState_InitLoadGame(State* self, void* value)
{
    if (self->field8 != NULL)
        self->field8->SetValue(value);
    if (self->field10 != NULL)
        self->field10->SetValue(value);
    if (self->field18 != NULL)
        self->field18->SetValue(value);
}
}   // namespace f4m_1406e46e0

// @f4 0x1406e4740
// <lambda_ad85e93556c48dc27663d52b245e24de>::operator()   aiprocess.h:1380
namespace f4m_1406e4750 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_ad85e935_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406e4750

// @f4 0x1406e4770
// <lambda_7a4240f9614a825d01ed14e1f6699ff4>::operator()   aiprocess.h:1395
namespace f4m_1406e4780 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7a4240f9_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406e4780

// @f4 0x1406e4790
// UnitTestBGSProcedureHoldPosition   bgsprocedureholdposition.cpp:236
namespace f4m_1406e47a0 {
struct BSFixedString_1406e47a0 {
    const char* data;
};

struct _Obj_1406e47a0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406e47a0 {
    void** vtbl;
    _Obj_1406e47a0* GetObj() {
        typedef _Obj_1406e47a0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406e47a0 {
    const char* key;
    _Val_1406e47a0* val;
    _Entry_1406e47a0* next;
};

extern "C" {
    extern BSFixedString_1406e47a0 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406e47a0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406e47a0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406e47a0* entries;

    _Entry_1406e47a0* Find(uint32_t h, const BSFixedString_1406e47a0& key) {
        _Entry_1406e47a0* res = 0;
        if (entries) {
            _Entry_1406e47a0* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406e47a0* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406e47a0() {
    _Table_1406e47a0* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1406e47a0& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406e47a0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406e47a0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406e47a0

// @f4 0x1406e4850
// <lambda_0786649a009775b2c019c85e24c7c9c8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e4860 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0786649a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e4860

// @f4 0x1406e48d0
// <lambda_bcf680fe0b6b95084e9682571ec1a28c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e48e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_bcf680fe_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e48e0

// @f4 0x1406e4980
// <lambda_7cde405fe0d8a861d830c00085b4c4de>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e4990 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7cde405f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e4990

// @f4 0x1406e49a0
// <lambda_7cde405fe0d8a861d830c00085b4c4de>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406e49b0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_7cde405f(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e49b0

// @f4 0x1406e49f0
// <lambda_6600f38c8fcea8f4309d2a0b41da79cf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e4a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6600f38c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406e4a00

// @f4 0x1406e4a40
// <lambda_6600f38c8fcea8f4309d2a0b41da79cf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406e4a50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6600f38c(ManagedObject* const& object)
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
}   // namespace f4m_1406e4a50

// @f4 0x1406e4ac0
// <lambda_af11114ae6a140ad1a55911acbe44ced>::operator()   aiprocess.h:1441
namespace f4m_1406e4ad0 {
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
int lambda_af11114a_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e4ad0

// @f4 0x1406e4b00
// <lambda_a3508f48c6461170d7c19e30d2890c42>::operator()   aiprocess.h:1453
namespace f4m_1406e4b10 {
void BSTArray_Add_2(void* apArg1);

int lambda_a3508f48_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406e4b10

// @f4 0x1406e4b40
// <lambda_33f53dbf5912905ea948f389eeb5ab81>::operator()   aiprocess.h:1441
namespace f4m_1406e4b50 {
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
int lambda_33f53dbf_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e4b50

// @f4 0x1406e4b70
// AutoRegisterCreator<BGSProcedureHoldPosition,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureHoldPosition,BSTCreateFactoryManager<BSFixedString,IProcedure,256>   bstcreatefactory.h:124
namespace f4m_1406e4b80 {
class BGSProcedureHoldPosition;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406e4b80

// @f4 0x1406e4bc0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition,IProc   bstfactory.h:205
namespace f4m_1406e4bd0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf60a8;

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
    object->vtable = &DAT_142cf60a8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e4bd0

// @f4 0x1406e4c10
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>
namespace f4m_1406e4c20 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e4c20 {
    ParamArray_1406e4c20()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406e4c20();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e4c20 {
    ParamList_1406e4c20() { flag = false; }

    ParamArray_1406e4c20 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e4c20  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e4c20

// @f4 0x1406e4c70
// BGSProcedureHoldPosition::BGSProcedureHoldPosition   bgsprocedureholdposition.h:49
namespace f4m_1406e4c80 {
struct ConditionList
{
    void* entries;
    uint32_t capacity;
};

struct SpinLock
{
    uint32_t owner;
    uint32_t depth;
};

ConditionList* BSTArrayHeapAllocator_ctor(ConditionList* conditions);
SpinLock* BSTArrayBase_ctor(SpinLock* lock);

struct ProcedureConditions
{
    ConditionList list;
    SpinLock lock;
    bool active;

    ProcedureConditions()
    {
        BSTArrayHeapAllocator_ctor(&list);
        BSTArrayBase_ctor(&lock);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : elapsed(0), target(0) {}
    virtual void Execute();

private:
    ProcedureConditions conditions;
    uint32_t elapsed;
    void* target;
};

class BGSProcedureHoldPosition : public BGSProcedureBase
{
public:
    BGSProcedureHoldPosition() {}
    BGSProcedureHoldPosition* BGSProcedureHoldPosition_ctor();
    virtual void Execute();
};

BGSProcedureHoldPosition* BGSProcedureHoldPosition::BGSProcedureHoldPosition_ctor()
{
    this->BGSProcedureHoldPosition::BGSProcedureHoldPosition();
    return this;
}
}   // namespace f4m_1406e4c80

// @f4 0x1406e4d10
// AutoRegisterCreator<BGSProcedureHoldPosition,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e4d20 {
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
//   AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureHoldPosition_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e4d20

// @f4 0x1406e4d60
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e4d70 {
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
}   // namespace f4m_1406e4d70

// @f4 0x1406e4db0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::`scalar deleting destructor'
namespace f4m_1406e4dc0 {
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
}   // namespace f4m_1406e4dc0

// @f4 0x1406e4e10
// BSTDerivedCreator<BGSProcedureHoldPosition,IProcedure>::`scalar deleting destructor'
namespace f4m_1406e4e20 {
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
//   BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureHoldPosition_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e4e20

// @f4 0x1406e4e60
// BGSProcedureHoldPosition::`scalar deleting destructor'
namespace f4m_1406e4e70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureHoldPosition, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureHoldPosition
{
public:
	virtual ~BGSProcedureHoldPosition() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureHoldPosition_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureHoldPosition::BGSProcedureHoldPosition_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureHoldPosition::~BGSProcedureHoldPosition();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e4e70

// @f4 0x1406e4f60
// BSTDerivedCreator<BGSProcedureHoldPosition,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e4f70 {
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
}   // namespace f4m_1406e4f70
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e4f80
// BGSProcedureHoldPosition::GetCombatProcedure   bgsprocedureholdposition.h:57
namespace f4m_1406e4f90 {
// src: RTTI .?AVBGSProcedureHoldPosition@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoldPosition {
public:
    virtual uint32_t BGSProcedureHoldPosition_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureHoldPosition_GetCombatProcedure();  // vtable slot 25
    virtual bool BGSProcedureHoldPosition_GetMentalOnly();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureHoldPosition::BGSProcedureHoldPosition_GetCombatProcedure()
{
    return true;
}
}   // namespace f4m_1406e4f90

// @f4 0x1406e4f90
// BGSProcedureHoldPosition::GetMentalOnly   bgsprocedureholdposition.h:56
namespace f4m_1406e4fa0 {
// src: RTTI .?AVBGSProcedureHoldPosition@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoldPosition {
public:
    virtual uint32_t BGSProcedureHoldPosition_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureHoldPosition_GetCombatProcedure();  // vtable slot 25
    virtual bool BGSProcedureHoldPosition_GetMentalOnly();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureHoldPosition::BGSProcedureHoldPosition_GetMentalOnly()
{
    return true;
}
}   // namespace f4m_1406e4fa0

// @f4 0x1406e4fa0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406e4fb0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureHoldPositionParamTypes_f[index].type;
}
}   // namespace f4m_1406e4fb0

// @f4 0x1406e4fc0
// BGSProcedureCleanUpContext::QActorPackage   bgsprocesscontext.h:373
namespace f4m_1406e4fd0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSProcedureCleanUpContext_QActorPackage(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406e4fd0

// @f4 0x1406e4fd0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406e4fe0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureHoldPositionParamTypes_f[index].name;
}
}   // namespace f4m_1406e4fe0

// @f4 0x1406e4ff0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406e5000 {
extern "C" {
    extern void* DAT_14373ec68[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373ec68[index];
}
}   // namespace f4m_1406e5000

// @f4 0x1406e5010
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406e5020 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373ec68.
// src: reasoned (name unknown)
class Inner_1406e5020 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e5020 {
    Inner_1406e5020* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e5020 DAT_14373ec68[];

struct Object_1406e5020 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406e5020::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373ec68[a_index].object->Unk01();
}
}   // namespace f4m_1406e5020

// @f4 0x1406e5030
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406e5040 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406e5040

// @f4 0x1406e5040
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406e5050 {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName;

const char* BGSProcedureTyped_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406e5050

// @f4 0x142a5c710
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5c720 {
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
}   // namespace f4m_142a5c720

// @f4 0x142a5c740
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5c750 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5c750

// @f4 0x142a5c750
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5c760 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a5c760

// @f4 0x142a5c760
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5c770 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5c770

// @f4 0x142a5c770
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5c780 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5c780

// @f4 0x142a5c780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5c790 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5c790

// @f4 0x142a5c790
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5c7a0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5c7a0

// @f4 0x142a5c7b0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5c7c0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5c7c0

// @f4 0x142a5c7d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c7e0 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5c7e0

// @f4 0x142a5c7f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c800 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5c800

// @f4 0x142a5c810
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c820 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5c820

// @f4 0x142a5c830
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c840 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5c840

// @f4 0x142a5c850
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c860 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5c860

// @f4 0x142a5c870
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c880 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5c880

// @f4 0x142a5c890
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c8a0 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5c8a0

// @f4 0x142a5c8b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c8c0 {
// Global object built at startup; only its address is used here.
struct GlobalObject
{
    uint64_t objectData;
};

extern GlobalObject BGSTypedItem_TypeName_8;

void BSFixedString_ctor_2(GlobalObject* object);
int atexit_f(void (*function)());
void destroy_TypeName_8();

// Startup initializer: constructs the global object and registers its teardown to run at exit.
void init_TypeName_8()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5c8c0

// @f4 0x142a5c8d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c8e0 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5c8e0

// @f4 0x142a5c8f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c900 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5c900

// @f4 0x142a5c910
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5c920 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5c920

// @f4 0x142a5c930
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5c940 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5c940

// @f4 0x142a5c950
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5c960 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5c960

// @f4 0x142a5c970
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5c980 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5c980

// @f4 0x142a5c980
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5c990 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5c990

// @f4 0x142a5c9a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5c9b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5c9b0

// @f4 0x142a5c9c0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5c9d0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5c9d0

// @f4 0x142a5c9e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5c9f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5c9f0

// @f4 0x142a5ca00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5ca10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5ca10

// @f4 0x142a5ca20
// `dynamic initializer for 'kProcedureHoldPositionParamTypes''   bgsprocedureholdposition.cpp:39
namespace f4m_142a5ca30 {
extern const char* DAT_14373ec78;
extern const char* DAT_14373ec90;
extern int DAT_145a05138;
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373ec70;
extern unsigned char DAT_14373ec88;
extern unsigned char DAT_14373eca0;
extern void* DAT_14373ec68;
extern void* DAT_14373ec80;
extern void* DAT_14373ec98;
extern void* DAT_145a05130;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();

void init_kProcedureHoldPositionParamTypes()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373ec70 = 0;
    DAT_14373ec68 = &DAT_145a05130;
    DAT_14373ec78 = "Hold Preferred Location";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373ec80 = &DAT_145a05130;
    DAT_14373ec88 = 0;
    DAT_14373ec90 = "Hold Until Engaged Location";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373ec98 = &DAT_145a05130;
    DAT_14373eca0 = 0;
}
}   // namespace f4m_142a5ca30

// @f4 0x142a5cb00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5cb10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05504;
extern float DAT_145a05508;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05504 = fBS2HkScaleSC_f;
	DAT_145a05508 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5cb10

// @f4 0x142a5cb30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5cb40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a054f4;
extern float DAT_145a054f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a054f4 = fHk2BSScaleSC;
	DAT_145a054f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5cb40

// @f4 0x142bba990
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bba9a0 {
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
}   // namespace f4m_142bba9a0

// @f4 0x142bba9f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbaa00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbaa00

// @f4 0x142bbaa00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbaa10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbaa10

// @f4 0x142bbaa10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbaa20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bbaa20

// @f4 0x142bbaa20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbaa30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bbaa30

// @f4 0x142bbaa30
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbaa40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbaa40

// @f4 0x142bbaa40
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::ProcedureTypeName''
namespace f4m_142bbaa50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbaa50

// @f4 0x142bbaa50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbaa60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbaa60

// @f4 0x142bbaa60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbaa70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbaa70

// @f4 0x142bbaa70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbaa80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbaa80

// @f4 0x142bbaa80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbaa90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbaa90

// @f4 0x142bbaa90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbaaa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbaaa0

// @f4 0x142bbaaa0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbaab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbaab0

// @f4 0x142bbaab0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbaac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbaac0

// @f4 0x142bbaac0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbaad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbaad0

// @f4 0x142bbaad0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbaae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbaae0

// @f4 0x142bbaae0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbaaf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbaaf0

// @f4 0x142bbaaf0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbab00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbab00

// @f4 0x142bbab00
// `BGSProcedureHoldPosition::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureHoldPosition''
namespace f4m_142bbab10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureHoldPosition_f;

void InitSDM_2_destroy_autoRegBGSProcedureHoldPosition_2()
{
    autoRegBGSProcedureHoldPosition_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbab10
