#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140702030
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140702040 {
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
}   // namespace f4m_140702040

// @f4 0x140702050
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140702060 {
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
}   // namespace f4m_140702060

// @f4 0x140702090
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1407020a0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1407020a0

// @f4 0x1407020a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407020b0 {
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
}   // namespace f4m_1407020b0

// @f4 0x1407020f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140702100 {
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
}   // namespace f4m_140702100

// @f4 0x140702140
// BGSProcedureTravel::GetNumParamsExpected   bgsproceduretravel.cpp:88
namespace f4m_140702150 {
// src: RTTI .?AVBGSProcedureTravel@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureTravel {
public:
    virtual uint32_t BGSProcedureTravel_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureTravel_GetContinueWhenDone();  // vtable slot 23
};

// Returns the constant 8 for this class.
uint32_t BGSProcedureTravel::BGSProcedureTravel_GetNumParamsExpected()
{
    return 8;
}
}   // namespace f4m_140702150

// @f4 0x140702150
// BGSProcedureTravel::Process   bgsproceduretravel.cpp:218
namespace f4m_140702160 {
class Actor;
class TESQuest;
class TESFile;
class TESObjectREFR;
class TESWorldSpace;
class BGSWorldLocation;
class BGSVisitProceduresInitActorLocation;
class BGSPackageDataList;
class IPackageDataAIWorldLocationHandle;
class BSPathingRequest;

class IAIWorldLocation
{
public:
    // Unidentified virtuals preceding IsValid.
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual void UnknownVirtual18();
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const;
    virtual bool IsRefAt(TESObjectREFR*) const;
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual void UnknownVirtual58();
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual bool GetWorldLocation(BGSWorldLocation&) const;
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual bool IsValid() const;
};

class IPackageData
{
public:
    virtual ~IPackageData();
};

class BGSPackageDataBool : public IPackageData
{
public:
    bool GetValue() const { return (uiFlags & 2) != 0; }
    uintptr_t uiFlags; // name inferred
};

class BGSProcessParams
{
public:
    Actor* pActor;
    TESQuest* pQuest;
    BGSPackageDataList* pDataList;

    BGSPackageDataList* GetDataList() const { return pDataList; }
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;

};

class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
public:
    const IAIWorldLocation* pLocation; // name inferred
    IPackageDataAIWorldLocationHandle* pLocationHandle; // name inferred
    BSPathingRequest* pPathRequest; // pointee inferred
    bool uiUnknown20; // meaning unknown
    bool uiUnknown21; // meaning unknown
    bool uiUnknown22; // meaning unknown
    bool uiUnknown23; // meaning unknown
    bool uiUnknown24; // meaning unknown
    bool uiUnknown25; // meaning unknown
    bool uiUnknown26; // meaning unknown
    bool uiUnknown27; // meaning unknown
    bool uiUnknown28; // meaning unknown

    void Process(BGSProcessContext&, bool);
};

void* PackageDataArray_GetAt_1406c09e0(void* pArray, unsigned int uiIndex, void* pDataList);

class BGSProcedureBase
{
protected:
    class ParameterArray
    {
    public:
        IPackageData* GetParam(unsigned int, const BGSPackageDataList*) const;
    };
    ParameterArray Parameters;

    bool GetBoolParam(BGSProcessContext& context, unsigned int index) const
    {
        const BGSPackageDataBool* value = static_cast<const BGSPackageDataBool*>(
            PackageDataArray_GetAt_1406c09e0(const_cast<ParameterArray*>(&Parameters), index, const_cast<BGSPackageDataList*>(context.rParams.GetDataList())));
        return value ? value->GetValue() : false;
    }

public:
    virtual ~BGSProcedureBase();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void Load(TESFile*);
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
};

class BGSProcedureTravel : public BGSProcedureBase
{
public:
    virtual void Process(BGSProcessContext&) const;
};

// src: PC_PDB_2019 0x140702160
void BGSProcedureTravel::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTravelExecState& state = static_cast<BGSProcedureTravelExecState&>(arContext.rExecState);
    if (!state.pLocation || !state.pLocation->IsValid())
        InitExecState(arContext);
    if (state.pLocation && state.pLocation->IsValid())
    {
        bool travelOption = GetBoolParam(arContext, 1);
        state.uiUnknown25 = GetBoolParam(arContext, 6);
        state.uiUnknown24 = !state.uiUnknown25 && GetBoolParam(arContext, 3);
        state.uiUnknown26 = GetBoolParam(arContext, 4);
        state.uiUnknown27 = GetBoolParam(arContext, 5);
        state.uiUnknown28 = GetBoolParam(arContext, 7);
        state.Process(arContext, travelOption);
    }
}
}   // namespace f4m_140702160

// @f4 0x1407022e0
// BGSProcedureTravel::InitExecState   bgsproceduretravel.cpp:109
namespace f4m_1407022f0 {
extern "C" void* BGSProcedureBase_AllocateLocation(void* a, void* b, void* c, void* d);
extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void* a, uint32_t b, void* c);

struct Cls_1407022f0 {
    uint8_t unk00[8];
};

struct Sub_1407022f0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    uint8_t unk18[0xa];
    uint8_t unk22;
};

struct Inner_1407022f0 {
    uint8_t unk00[8];
    uint8_t unk08;
};

extern "C" void BGSProcedureTravel_InitExecState(Cls_1407022f0* self, void* arg)
{
    Sub_1407022f0* rbx = *reinterpret_cast<Sub_1407022f0**>(reinterpret_cast<uint8_t*>(arg) + 8);
    void* rcx = rbx->unk08;
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(rcx)) {
            return;
        }
    }
    void* r = BGSProcedureBase_AllocateLocation(self, arg, nullptr, &rbx->unk08);
    rbx->unk10 = r;
    void* v = *reinterpret_cast<void**>(arg);
    void* v2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v) + 0x10);
    void* p = BGSProcedureBase_ParameterArray_GetParam(reinterpret_cast<uint8_t*>(self) + 8, 2, v2);
    uint8_t b;
    if (p != nullptr) {
        b = static_cast<uint8_t>((static_cast<uint8_t>(reinterpret_cast<Inner_1407022f0*>(p)->unk08) >> 1) & 1);
    } else {
        b = 1;
    }
    rbx->unk22 = b;
}
}   // namespace f4m_1407022f0

// @f4 0x140702370
// BGSProcedureTravel::InitActorLocation   bgsproceduretravel.cpp:168
namespace f4m_140702380 {
// src: PC_PDB_2019 0x140702380
// virtual void BGSProcedureTravel::InitActorLocation(BGSProcessContext& arContext,
// BGSVisitProceduresInitActorLocation& arVisitor) const (Shared/AI/BGSProcedureTravel.cpp): makes sure the travel
// destination is set up (InitExecState), then offers it as the actor's initial location and says whether the actor
// should be placed at its perimeter or at a random spot inside it.

// src: PC_PDB_2019 (IAIWorldLocation; slot names reasoned from their use here)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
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
    virtual float GetRadius() const;                // 11
    virtual void Unk12();
    virtual void Unk13();
    virtual bool IsArea() const;                    // 14
    virtual void Unk15();
    virtual void Unk16();
    virtual bool UsesRadius() const;                // 17
    virtual void Unk18();
    virtual bool IsValid() const;                   // 19
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

// Reasoned: the execution state of a travel procedure (its destination and how to place the actor there).
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
public:
    IAIWorldLocation* pDestination;     // 08
    char unk10[0x24 - 0x10];
    bool bAlwaysInside;                 // 24
    bool bAtPerimeter;                  // 25
};

struct BGSProcessParams;

// src: PC_PDB_2019 (BGSProcessContext)
struct BGSProcessContext
{
    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

class IAITarget;

extern float DAT_14371afa0;     // minimum radius for placing the actor at a random spot inside the destination (200)

// src: PC_PDB_2019 (IVisitProcedures)
class IVisitProcedures
{
public:
    virtual ~IVisitProcedures();
};

// src: PC_PDB_2019 (BGSVisitProceduresInitActorLocation)
class BGSVisitProceduresInitActorLocation : public IVisitProcedures
{
public:
    void SetInitialLocation(const IAIWorldLocation* apLocation);

    const IAIWorldLocation* pInitialLocation;   // 08
    const IAITarget* pInitialTarget;            // 10
    uint32_t hInitialRef;                       // 18
    bool bRandomizeLocationInInterior;          // 1c
    bool bRandomizeLocationAtPerimeter;         // 1d
    bool bPreferredTrisOnly;                    // 1e
    bool bLookingForSafePos;                    // 1f
    bool bAllowMovingToSafePos;                 // 20
    bool bLocationFound;                        // 21
};

// src: PC_PDB_2019 (BGSProcedureBase, reduced)
class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void InitExecState(BGSProcessContext& arContext) const;                                             // 09
    virtual void InitActorLocation(BGSProcessContext& arContext, BGSVisitProceduresInitActorLocation& arVisitor) const;   // 10
};

// src: PC_PDB_2019 (BGSProcedureTravel)
class BGSProcedureTravel : public BGSProcedureBase
{
public:
    virtual void InitActorLocation(BGSProcessContext& arContext, BGSVisitProceduresInitActorLocation& arVisitor) const;
};

void BGSProcedureTravel::InitActorLocation(BGSProcessContext& arContext, BGSVisitProceduresInitActorLocation& arVisitor) const
{
    BGSProcedureTravelExecState& rState = static_cast<BGSProcedureTravelExecState&>(arContext.rExecState);
    if (!rState.pDestination || !rState.pDestination->IsValid())
        InitExecState(arContext);

    if (rState.pDestination && rState.pDestination->IsValid()) {
        arVisitor.SetInitialLocation(rState.pDestination);
        if (rState.bAtPerimeter || (!rState.bAlwaysInside && rState.pDestination && !rState.pDestination->IsArea()))
            arVisitor.bRandomizeLocationAtPerimeter = true;
        else if (!rState.pDestination->UsesRadius())
            arVisitor.bRandomizeLocationInInterior = true;
        else {
            float fMinRadius = DAT_14371afa0;
            if (rState.pDestination->GetRadius() > fMinRadius)
                arVisitor.bRandomizeLocationInInterior = true;
        }
    }
}
}   // namespace f4m_140702380

// @f4 0x140702460
// BGSProcedureTravel::InitActorAnimPose   bgsproceduretravel.cpp:135
namespace f4m_140702470 {
struct Actor_140702470
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void v18(); virtual bool v19();
};

struct Target_140702470 { int pad; };

struct Entity_140702470
{
    Target_140702470* target;       // 0x00
    uint8_t pad08[8];
    void* key;                      // 0x10
};

struct Holder_140702470
{
    uint8_t pad00[8];
    Actor_140702470* actor;         // 0x08
};

struct PackageData_140702470
{
    uint8_t pad00[8];
    uint16_t flags;                 // 0x08
    bool IsFlagged() const { return (flags >> 1) & 1; }
};
struct Context_140702470
{
    Entity_140702470* entity;       // 0x00
    Holder_140702470* holder;       // 0x08
};

void* PackageDataArray_GetAt_1406c09e0(void* array, uint32_t index, void* key);
bool Actor_CanUseMount(Target_140702470* t);
void Actor_FindHorsetoRideOnLoad(Target_140702470* t);

class BGSProcedureTravel
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void v9(Context_140702470* context);
    virtual void v10();
    virtual void BGSProcedureTravel_InitActorAnimPose(Context_140702470* context);

    uint8_t array[0x20];            // 0x08
};

inline bool HasFlag_140702470(void* array, void* key)
{
    PackageData_140702470* data = (PackageData_140702470*)PackageDataArray_GetAt_1406c09e0(array, 1, key);
    if (data)
        return data->IsFlagged();
    return false;
}
void BGSProcedureTravel::BGSProcedureTravel_InitActorAnimPose(Context_140702470* context)
{
    Actor_140702470* actor = context->holder->actor;
    if (!actor || !actor->v19())
        v9(context);
    if (HasFlag_140702470(array, context->entity->key))
    {
        Target_140702470* target = context->entity->target;
        if (Actor_CanUseMount(target))
            Actor_FindHorsetoRideOnLoad(target);
    }
}
}   // namespace f4m_140702470

// @f4 0x1407024f0
// BGSProcedureTravel::GetContinueWhenDone   bgsproceduretravel.cpp:208
namespace f4m_140702500 {
class BGSProcedureTravel;

bool BGSProcedureTravel_GetContinueWhenDone(const BGSProcedureTravel*)
{
    return true;
}
}   // namespace f4m_140702500

// @f4 0x140702500
// BGSProcedureTravel::InitSDM   bgsproceduretravel.cpp:95
namespace f4m_140702510 {
class BGSProcedureTravel; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureTravel, IProcedure>       ProcedureTravelCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureTravel_f;
extern "C" uint32_t      DAT_145a05918;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureTravel();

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

void RegisterProcedureTravelFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Travel" );

    if ( ( DAT_145a05918 & 1 ) == 0 )
    {
        DAT_145a05918 |= 1;
        void* self = new ( &autoRegBGSProcedureTravel_f )
            AutoRegisterFactory<ProcedureTravelCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureTravel_f ) AutoRegisterCreator<BGSProcedureTravel, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureTravel );
    }
}
}   // namespace f4m_140702510

// @f4 0x140702630
// BGSProcedureTravelExecState::BGSProcedureTravelExecState   bgsproceduretravel.cpp:259
namespace f4m_140702640 {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	volatile unsigned short u28;
};
extern void* DAT_142cf94b8[];

Object* BGSProcedureTravelExecState_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142cf94b8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u28 = 0;
	apThis->u20 = 1;
	return apThis;
}
}   // namespace f4m_140702640

// @f4 0x140702660
// BGSProcedureTravelExecState::~BGSProcedureTravelExecState   bgsproceduretravel.cpp:1136
namespace f4m_140702670 {
extern "C" void* DAT_142cf94b8;
extern "C" void* DAT_142c49808;
extern "C" void BGSProcedureTravelExecState_RecycleChildren(void* self);

struct RefCounted_140702670 {
    void* vtable;
    volatile long refCount;
};

struct BGSProcedureTravelExecState_140702670 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_140702670* unk18;
};

extern "C" void BGSProcedureTravelExecState_dtor(BGSProcedureTravelExecState_140702670* self)
{
    self->vtable = &DAT_142cf94b8;
    BGSProcedureTravelExecState_RecycleChildren(self);
    RefCounted_140702670* p = self->unk18;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*DtorFn)(RefCounted_140702670*, int);
            reinterpret_cast<DtorFn>(vt[0])(p, 1);
        }
    }
    self->vtable = &DAT_142c49808;
}
}   // namespace f4m_140702670

// @f4 0x1407026b0
// BGSProcedureTravelExecState::RecycleChildren   bgsproceduretravel.cpp:1146
namespace f4m_1407026c0 {
// Object held at this+8; its vtable slot 23 yields the pending travel handle.
class TravelPendingState {
public:
    virtual void* virt00();
    virtual void* virt01();
    virtual void* virt02();
    virtual void* virt03();
    virtual void* virt04();
    virtual void* virt05();
    virtual void* virt06();
    virtual void* virt07();
    virtual void* virt08();
    virtual void* virt09();
    virtual void* virt10();
    virtual void* virt11();
    virtual void* virt12();
    virtual void* virt13();
    virtual void* virt14();
    virtual void* virt15();
    virtual void* virt16();
    virtual void* virt17();
    virtual void* virt18();
    virtual void* virt19();
    virtual void* virt20();
    virtual void* virt21();
    virtual void* virt22();
    virtual void* TakePendingHandle();
};

// Handle returned by the travel lookup; its vtable slot 2 releases the pending state.
class TravelHandleOwner {
public:
    virtual void virt00();
    virtual void virt01();
    virtual void ReleasePending(TravelPendingState* pending);
};

extern "C" {
void* BSTSingletonImplicit_QInstance_2();
TravelHandleOwner* BSTFactoryManager_GetFactory(void* context, void* pendingHandle);
}

class BGSProcedureTravelExecState {
public:
    void* unk00;
    TravelPendingState* pending;
    char unk10[0x19];
    bool released;

    void ResetTravel();
};

// BGSProcedureTravelExecState, virtual function slot 2.  src: reasoned name
void BGSProcedureTravelExecState::ResetTravel()
{
    TravelPendingState* pending = this->pending;
    if (pending) {
        void* handle = pending->TakePendingHandle();
        void* context = BSTSingletonImplicit_QInstance_2();
        TravelHandleOwner* owner = BSTFactoryManager_GetFactory(context, handle);
        if (owner)
            owner->ReleasePending(pending);
        this->pending = nullptr;
        this->released = false;
        return;
    }

    this->pending = nullptr;
    this->released = false;
}
}   // namespace f4m_1407026c0

// @f4 0x140702740
// BGSProcedureTravelExecState::Init   bgsproceduretravel.cpp:262
namespace f4m_140702750 {
// The source object's vtable: slot 1 produces the value.  src: reasoned name
struct SourceVtbl {
    void* m_pad00;
    void* (*slot1)(void* self);   // +0x08
};

// The source object.  src: reasoned name
struct SourceObject {
    SourceVtbl* m_pVTable;   // +0x00
};

// The destination object.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x08];
    void* m_pField08;      // +0x08
    uint64_t m_uField10;   // +0x10
    uint8_t m_pad18[0x08];
    uint64_t m_uField20;   // +0x20
    bool m_bField28;       // +0x28
    bool m_bField29;       // +0x29
};

// Stores the produced value and resets the state fields.  src: reasoned name
//
// The two adjacent bools merge into the game's word store at +0x28, and their
// byte width is what keeps the two qword zero/one stores as immediates instead
// of a shared zero register.
void BGSProcedureTravelExecState_Init(Self* self, SourceObject* pSource)
{
    void* pResult = pSource->m_pVTable->slot1(pSource);

    self->m_uField10 = 0;
    self->m_uField20 = 1;
    self->m_pField08 = pResult;
    self->m_bField28 = false;
    self->m_bField29 = false;
}
}   // namespace f4m_140702750

// @f4 0x140702780
// BGSProcedureTravelExecState::Process   bgsproceduretravel.cpp:288
namespace f4m_140702790 {
struct Arg1;
struct Type1_0;
struct Type2_0;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0x300];
	unsigned __int64 u300;
};

unsigned int Actor_GetProcessLevel(Type2_0*);
unsigned __int64 BGSProcedureTravelExecState_ProcessLow(unsigned __int64, Arg1*, unsigned int);
unsigned __int64 BGSProcedureTravelExecState_ProcessMiddleHigh(unsigned __int64, Arg1*, unsigned int);
unsigned __int64 BGSProcedureTravelExecState_ProcessHigh(unsigned __int64, Arg1*, unsigned int);

unsigned __int64 BGSProcedureTravelExecState_Process(unsigned __int64 auiArg0, Arg1* apArg1, unsigned char auiArg2)
{
	Type2_0* v0 = (Type2_0*)apArg1->p0->p0;
	unsigned __int64 v1;
	v1 = (unsigned __int64)apArg1->p0;
	if (apArg1->p0->p0->u300)
	{
	unsigned int r0 = Actor_GetProcessLevel(v0);
	if ((unsigned int)r0)
	{
	if ((unsigned int)r0 != 1)
	{
	if (((unsigned int)r0 + 0xfffffffe) > 1)
	{
	return (unsigned int)r0 + 0xfffffffe;
	}
	return BGSProcedureTravelExecState_ProcessLow(auiArg0, apArg1, (unsigned char)((unsigned char)auiArg2));

	}
	return BGSProcedureTravelExecState_ProcessMiddleHigh(auiArg0, apArg1, (unsigned char)((unsigned char)auiArg2));

	}
	unsigned __int64 r3 = BGSProcedureTravelExecState_ProcessHigh(auiArg0, apArg1, (unsigned char)((unsigned char)auiArg2));
	v1 = r3;
	}
	return v1;
}
}   // namespace f4m_140702790

// @f4 0x140702820
// BGSProcedureTravelExecState::SaveGame   bgsproceduretravel.cpp:1061
namespace f4m_140702830 {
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

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t GetUIDForData(const IPackageData* data) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

class TESBoundObject : public TESForm
{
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

// src: PC_PDB_2019 (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pDestination;                       // 08
    const IPackageDataAIWorldLocationHandle* pPackLocData;      // 10
    BSTSmartPointer<BSPathingRequest> spRequest;                // 18
    bool bNewPackage;                                           // 20
    bool bDoneClothesChange;                                    // 21
    bool bPreferPreferredPath;                                  // 22
    bool bAtDestination;                                        // 23
    bool bForceSoftRadius;                                      // 24
    bool bForceHardRadius;                                      // 25
    bool bIgnoreHeading;                                        // 26
    bool bSearchForLandingSite;                                 // 27
    bool bAllowWarpingInDialogue;                               // 28
    bool bTriggeredLandingProcedure;                            // 29
};

// src: PC_PDB_2019 0x140702830
void BGSProcedureTravelExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    apSaveGameBuffer->Write(bNewPackage);
    apSaveGameBuffer->Write(bDoneClothesChange);
    apSaveGameBuffer->Write(bAtDestination);
    bool bhasDestination = pDestination != 0;
    apSaveGameBuffer->Write(bhasDestination);
    if (bhasDestination) {
        apSaveGameBuffer->SaveString(pDestination->GetSaveTypeName().QString(), 0);
        pDestination->SaveGame(apSaveGameBuffer);
    }
    uint8_t uipackDataUID = 0xff;
    if (apCustomData) {
        const BGSPackageDataList& list = apCustomData->PackageData;
        uipackDataUID = list.GetUIDForData(pPackLocData);
    }
    apSaveGameBuffer->Write(uipackDataUID);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(bTriggeredLandingProcedure);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_140702830

// @f4 0x1407029f0
// BGSProcedureTravelExecState::LoadGame   bgsproceduretravel.cpp:1090
namespace f4m_140702a00 {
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
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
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
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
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

// src: PC_PDB_2019 (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pDestination;                       // 08
    const IPackageDataAIWorldLocationHandle* pPackLocData;      // 10
    BSTSmartPointer<BSPathingRequest> spRequest;                // 18
    bool bNewPackage;                                           // 20
    bool bDoneClothesChange;                                    // 21
    bool bPreferPreferredPath;                                  // 22
    bool bAtDestination;                                        // 23
    bool bForceSoftRadius;                                      // 24
    bool bForceHardRadius;                                      // 25
    bool bIgnoreHeading;                                        // 26
    bool bSearchForLandingSite;                                 // 27
    bool bAllowWarpingInDialogue;                               // 28
    bool bTriggeredLandingProcedure;                            // 29
};

// src: PC_PDB_2019 0x140702a00
void BGSProcedureTravelExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    apLoadGameBuffer->LoadDataEndian(&bNewPackage, sizeof(bNewPackage), sizeof(bNewPackage));
    apLoadGameBuffer->LoadDataEndian(&bDoneClothesChange, sizeof(bDoneClothesChange), sizeof(bDoneClothesChange));
    apLoadGameBuffer->LoadDataEndian(&bAtDestination, sizeof(bAtDestination), sizeof(bAtDestination));
    bool bhasDestination;
    apLoadGameBuffer->LoadDataEndian(&bhasDestination, sizeof(bhasDestination), sizeof(bhasDestination));
    if (bhasDestination) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pDestination = location;
        string.BSFixedString_dtor();
    }
    uint8_t uipackDataUID = 0xff;
    apLoadGameBuffer->LoadDataEndian(&uipackDataUID, sizeof(uipackDataUID), sizeof(uipackDataUID));
    pPackLocData = 0;
    if (apCustomData)
        pPackLocData = static_cast<IPackageDataAIWorldLocationHandle*>(apCustomData->PackageData.GetByUID(uipackDataUID));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spRequest = sprequest;
    if (apLoadGameBuffer->GetVersion() >= 0x2d)
        apLoadGameBuffer->LoadDataEndian(&bTriggeredLandingProcedure, sizeof(bTriggeredLandingProcedure), sizeof(bTriggeredLandingProcedure));
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace f4m_140702a00

// @f4 0x140702c40
// BGSProcedureTravelExecState::InitLoadGame   bgsproceduretravel.cpp:1127
namespace f4m_140702c50 {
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

    void BGSProcedureTravelExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BGSProcedureTravelExecState_InitLoadGame(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_140702c50

// @f4 0x140704770
// BGSProcedureTravelExecState::UpdateActorSpeed   bgsproceduretravel.cpp:668
namespace f4m_140704780 {
class Actor;
class TESObjectREFR;
class AIProcess;

// The distance measure the visitor captures: slot 4 gives an actor's distance.
class ProcessLevelDistance {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual float GetDistance(Actor* actor);  // 4
};

// What the visitor captures (the distance measure at +0x08).
struct ProcessLevelCapture {
    void* unk00;                        // 00
    ProcessLevelDistance* distance;     // 08
};

// The process's current package data, as read here.
struct ProcessLevelPackage {
    char unk00[0x24];   // 00
    uint32_t flags;     // 24
    char unk28[0x03];   // 28
    uint8_t level;      // 2B
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;  // the player's reference
extern float DAT_14371a4f0;           // the fixed update distance setting value

ProcessLevelPackage* AIProcess_GetActorPackageThatIsRunning(AIProcess* process);   // the process's current package data
uint32_t AIProcess_QCommandType(AIProcess* process);               // whether the process uses the fixed distance
uint16_t ActorState_GetMoveModeForMaxSpeed(void* actorData, uint8_t level);   // the level for a package-set value
// The process level for a distance against the near/far limits.
uint32_t AIProcess_CalculateMoveMode(AIProcess* process, Actor* actor, float distance, float nearLimit, float farLimit, bool unk1,
                       bool unk2);
void AIProcess_SetActorsAnimation(AIProcess* process, Actor* actor, uint32_t level, bool unk);   // sets the process level

// Whether the package sets the level itself (bit 13 of its flags).
inline bool ProcessLevelFromPackage(const ProcessLevelPackage* package)
{
    return (package->flags >> 13) & 1;
}

// src: reasoned name (a capturing visitor over actors; the real name is not known yet).
// Updates an actor's process level (the player excepted): from its distance against the fixed limit when the process
// uses it, from the package when the package sets it, or from its distance against the given radius (and four times
// that) otherwise.
void BGSProcedureTravelExecState_UpdateActorSpeed(ProcessLevelCapture* capture, Actor*** item, float radius)
{
    Actor* actor = **item;
    if (reinterpret_cast<TESObjectREFR*>(actor) == TESObjectREFR_pPlayerRefr) {
        return;
    }
    AIProcess* process = *reinterpret_cast<AIProcess**>(reinterpret_cast<char*>(actor) + 0x300);
    ProcessLevelPackage* package = AIProcess_GetActorPackageThatIsRunning(process);
    uint32_t level;
    if (AIProcess_QCommandType(process)) {
        const float distance = capture->distance->GetDistance(actor);
        const float limit = DAT_14371a4f0 * DAT_14371a4f0;
        level = AIProcess_CalculateMoveMode(process, actor, distance, limit, limit, false, false);
    } else if (package && ProcessLevelFromPackage(package)) {
        level = ActorState_GetMoveModeForMaxSpeed(reinterpret_cast<char*>(actor) + 0x128, package->level);
    } else {
        const float distance = capture->distance->GetDistance(actor);
        const float nearLimit = radius * radius;
        level = AIProcess_CalculateMoveMode(process, actor, distance, nearLimit, nearLimit * 4.0f, false, true);
    }
    AIProcess_SetActorsAnimation(process, actor, level, true);
}
}   // namespace f4m_140704780

// @f4 0x140704880
// BGSProcedureTravelExecState::GetUseSoftRadius   bgsproceduretravel.cpp:278
namespace f4m_140704890 {
// What a context may be bound to; its fifteenth virtual function says whether it is ready.
class BoundObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual bool IsReady();
};

struct Context {
    uint64_t unk00;
    BoundObject* object;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    bool forced;
    bool disabled;
};

// Whether the context can be used: never when disabled; otherwise when forced, unbound, or bound to a ready object.
bool BGSProcedureTravelExecState_GetUseSoftRadius(Context* context)
{
    return context->disabled ? false : (context->forced || !context->object || context->object->IsReady());
}
}   // namespace f4m_140704890

// @f4 0x1407048d0
// <lambda_04b6ef105248d523f93545b1ef5017ad>::operator()   aiprocess.h:1380
namespace f4m_1407048e0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_04b6ef10_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1407048e0

// @f4 0x140704900
// <lambda_b182f6fb424f5ff6ab96bbda2db2ba38>::operator()   aiprocess.h:1395
namespace f4m_140704910 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b182f6fb_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140704910

// @f4 0x140704950
// UnitTestBGSProcedureTravel   bgsproceduretravel.cpp:1155
namespace f4m_140704960 {
struct BSFixedString_140704960 {
    const char* data;
};

struct _Obj_140704960 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140704960 {
    void** vtbl;
    _Obj_140704960* GetObj() {
        typedef _Obj_140704960* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140704960 {
    const char* key;
    _Val_140704960* val;
    _Entry_140704960* next;
};

extern "C" {
    extern BSFixedString_140704960 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140704960 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140704960* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140704960* entries;

    _Entry_140704960* Find(uint32_t h, const BSFixedString_140704960& key) {
        _Entry_140704960* res = 0;
        if (entries) {
            _Entry_140704960* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_140704960* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_140704960() {
    _Table_140704960* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_140704960& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_140704960* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140704960* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_140704960

// @f4 0x140704a10
// <lambda_83c4c54756c90959ec7140d62a8a6d49>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140704a20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_83c4c547_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140704a20

// @f4 0x140704a90
// <lambda_b127f499aed64c71c1c95cd7ffdf85ed>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140704aa0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b127f499_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140704aa0

// @f4 0x140704b40
// <lambda_d99b9e2f4c9b332d43f5105ec8b7a019>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140704b50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d99b9e2f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140704b50

// @f4 0x140704b60
// <lambda_d99b9e2f4c9b332d43f5105ec8b7a019>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140704b70 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_d99b9e2f(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140704b70

// @f4 0x140704bb0
// <lambda_1127fe56c1a0fee7b8fed88bf33d0423>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140704bc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140704bc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140704bc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140704bc0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140704bc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_1127fe56_op_call(void* context, Entry140704bc0** item)
{
    EntryManager140704bc0* manager = DAT_1438ccfd0;
    Entry140704bc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140704bc0

// @f4 0x140704c00
// <lambda_1127fe56c1a0fee7b8fed88bf33d0423>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140704c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1127fe56(ManagedObject* const& object)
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
}   // namespace f4m_140704c10

// @f4 0x140704c80
// <lambda_621980e017a72af71c3a0adde7bdf5db>::operator()   aiprocess.h:1441
namespace f4m_140704c90 {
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
int lambda_621980e0_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140704c90

// @f4 0x140704cc0
// <lambda_6dc1d65596be45472962c53f9bd7096e>::operator()   aiprocess.h:1453
namespace f4m_140704cd0 {
void BSTArray_Add_2(void* apArg1);

int lambda_6dc1d655_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140704cd0

// @f4 0x140704d50
// <lambda_3b1bb1991652f186ca3b7ee2d0a3b30d>::operator()   aiprocess.h:1441
namespace f4m_140704d60 {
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
int lambda_3b1bb199_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140704d60

// @f4 0x140704df0
// BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyLand>   bstsmartpointer.h:224
namespace f4m_140704e00 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_140704e00

// @f4 0x140704e30
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_621980e017a72af71c3a0adde7bdf5db> >   bstarray.h:712
namespace f4m_140704e40 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_Add(void* receiver, Element& element);

int BSTArray_ForEach(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            BSTArray_Add(*context->receiver, element);
    }
    return 1;
}
}   // namespace f4m_140704e40

// @f4 0x140704eb0
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_ab7e3d1753bb6c6bbe9ec567246844bd> >   bstarray.h:712
namespace f4m_140704ec0 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_2(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140704ec0

// @f4 0x140704f30
// BGSEquipSlot::ForEachBaseSlot<<lambda_6de19dfe36d615ea96ce9e7b43abd9c7>,<lambda_650ba21a67142562768d497462101141> >   bgsequipslot.h:126
namespace f4m_140704f40 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140704f40

// @f4 0x140705000
// AIProcess::ForEachEquippedItem<<lambda_04b6ef105248d523f93545b1ef5017ad> >   aiprocess.h:1438
namespace f4m_140705010 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_Add(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                BSTArray_Add(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace f4m_140705010

// @f4 0x1407050e0
// AutoRegisterCreator<BGSProcedureTravel,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureTravel,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1407050f0 {
class BGSProcedureTravel;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureTravel, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1407050f0

// @f4 0x140705130
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel,IProcedure>,BSTCr   bstfactory.h:205
namespace f4m_140705140 {
struct FixedString;
struct ProcedureFactoryTable;
struct TravelProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;

    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* DAT_142cf9588[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(ProcedureFactoryTable* table, const FixedString& name,
                   TravelProcedureCreator* const& creator);

struct TravelProcedureCreator
{
    const void* dispatch;
    TravelProcedureCreator* AutoRegisterFactory_ctor(const FixedString& name);
};

TravelProcedureCreator* TravelProcedureCreator::AutoRegisterFactory_ctor(const FixedString& name)
{
    dispatch = DAT_142cf9588;
    TravelProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl(manager->Table(), name, creator);
    return this;
}
}   // namespace f4m_140705140

// @f4 0x140705180
// BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>
namespace f4m_140705190 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureTravelParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_140705190 {
    ParamArray_140705190()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_140705190();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_140705190 {
    ParamList_140705190() { flag = false; }

    ParamArray_140705190 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_140705190  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::BGSProcedureTyped();
}   // namespace f4m_140705190

// @f4 0x1407051f0
// BGSProcedureTravel::BGSProcedureTravel   bgsproceduretravel.h:48
namespace f4m_140705200 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureTravel)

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
class BGSProcedureTravel : public BGSProcedureBase
{
public:
    BGSProcedureTravel();
};

BGSProcedureTravel::BGSProcedureTravel()
{
}
}   // namespace f4m_140705200

// @f4 0x1407052a0
// AutoRegisterCreator<BGSProcedureTravel,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1407052b0 {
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
}   // namespace f4m_1407052b0

// @f4 0x1407052f0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_140705300 {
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
}   // namespace f4m_140705300

// @f4 0x140705340
// BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::`scalar deleting destructor'
namespace f4m_140705350 {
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
}   // namespace f4m_140705350

// @f4 0x1407053a0
// BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1407053b0 {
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
}   // namespace f4m_1407053b0

// @f4 0x1407053f0
// BSTDerivedCreator<BGSProcedureTravel,IProcedure>::`scalar deleting destructor'
namespace f4m_140705400 {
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
//   BSTDerivedCreator<BGSProcedureTravel, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureTravel_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_140705400

// @f4 0x140705440
// BGSProcedureTravel::`scalar deleting destructor'
namespace f4m_140705450 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureTravel, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureTravel
{
public:
	virtual ~BGSProcedureTravel() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureTravel_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureTravel::BGSProcedureTravel_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureTravel::~BGSProcedureTravel();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140705450

// @f4 0x1407054a0
// BGSProcedureTravelExecState::`scalar deleting destructor'
namespace f4m_1407054b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cf94b8[];
extern unsigned char DAT_1438cc980[];
void* BGSProcedureTravelExecState_RecycleChildren(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTravelExecState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cf94b8;
    BGSProcedureTravelExecState_RecycleChildren(apArg1, apArg2);
    if (apArg1->m18 != 0)
    {
        Object2* value2 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c49808;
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
}   // namespace f4m_1407054b0

// @f4 0x1407055d0
// BSTDerivedCreator<BGSProcedureTravel,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1407055e0 {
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
}   // namespace f4m_1407055e0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1407055f0
// TESPackage::GetMustReachLocation   package.h:137
namespace f4m_140705600 {
// Stand-in for the object whose flags word sits at +0x20.
struct Unk705600 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    unsigned int unk20;
};

// src: reasoned name - returns bit 1 of the flags word at +0x20.
bool TESPackage_GetMustReachLocation(Unk705600* obj)
{
    return ((obj->unk20 >> 1) & 1) ? true : false;
}
}   // namespace f4m_140705600

// @f4 0x140705600
// BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_140705610 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_1437412c0[];

unsigned char BGSProcedureTyped_GetParamRequired(void* apThis, unsigned int auiIndex)
{
	return DAT_1437412c0[auiIndex].ucValue;
}
}   // namespace f4m_140705610

// @f4 0x140705620
// BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_140705630 {
extern "C" {
    extern void* kProcedureTravelParamTypes_f[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamName(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureTravelParamTypes_f[index];
}
}   // namespace f4m_140705630

// @f4 0x140705640
// BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_140705650 {
extern "C" {
    extern void* DAT_1437412b8[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_1437412b8[index];
}
}   // namespace f4m_140705650

// @f4 0x140705660
// BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_140705670 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_1437412b8.
// src: reasoned (name unknown)
class Inner_140705670 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140705670 {
    Inner_140705670* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140705670 DAT_1437412b8[];

struct Object_140705670 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_140705670::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_1437412b8[a_index].object->Unk01();
}
}   // namespace f4m_140705670

// @f4 0x140705680
// BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::QType   bgsprocedure.h:313
namespace f4m_140705690 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureTravelParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140705690

// @f4 0x140705690
// BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1407056a0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureTravelExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_1407056a0

// @f4 0x1407056a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1407056b0 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1407056b0

// @f4 0x1407056b0
// PathingRequestFly::SetHeightOffsetMax   pathingrequestfly.h:167
namespace f4m_1407056c0 {
void PathingRequestFly_SetHeightOffsetMax(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x158) = value;
}
}   // namespace f4m_1407056c0

// @f4 0x1407056c0
// PathingRequestFly::SetHeightOffsetMin   pathingrequestfly.h:154
namespace f4m_1407056d0 {
void PathingRequestFly_SetHeightOffsetMin(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x154) = value;
}
}   // namespace f4m_1407056d0

// @f4 0x1407056d0
// BGSVisitProceduresInitActorLocation::SetRandomizeLocationAtPerimeter   bgsprocesscontext.h:106
namespace f4m_1407056e0 {
// Stand-in for the object whose byte field at 0x1d is written.
struct UnkObject_1407056e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1c;
    uint8_t unk1d;
};

void BGSVisitProceduresInitActorLocation_SetRandomizeLocationAtPerimeter(UnkObject_1407056e0* self, char value) {
    self->unk1d = value;
}
}   // namespace f4m_1407056e0

// @f4 0x1407056e0
// PathingRequestFly::SetUseHeightOffset   pathingrequestfly.h:141
namespace f4m_1407056f0 {
struct Obj {
    char m_pad[0x15c];
    unsigned char m_value;
};

void PathingRequestFly_SetUseHeightOffset(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1407056f0

// @f4 0x142a5fe40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5fe50 {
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
}   // namespace f4m_142a5fe50

// @f4 0x142a5fe70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5fe80 {
// The callee clears both dwords of a BSSpinLock and returns the pointer: a lock initializer.  src: reasoned name
BSSpinLock* BSReadWriteLock_ctor(BSSpinLock* lock);

// The global lock initialized by this thunk.
extern BSSpinLock BSPointerHandleManager_HandleManagerLock;

BSSpinLock* init_HandleManagerLock()
{
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5fe80

// @f4 0x142a5fe80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5fe90 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a5fe90

// @f4 0x142a5fe90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5fea0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5fea0

// @f4 0x142a5fea0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5feb0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5feb0

// @f4 0x142a5feb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5fec0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5fec0

// @f4 0x142a5fec0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5fed0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5fed0

// @f4 0x142a5fee0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5fef0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5fef0

// @f4 0x142a5ff00
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ff10 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5ff10

// @f4 0x142a5ff20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ff30 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5ff30

// @f4 0x142a5ff40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ff50 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5ff50

// @f4 0x142a5ff60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ff70 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5ff70

// @f4 0x142a5ff80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ff90 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5ff90

// @f4 0x142a5ffa0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ffb0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5ffb0

// @f4 0x142a5ffc0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ffd0 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5ffd0

// @f4 0x142a5ffe0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fff0 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5fff0

// @f4 0x142a60000
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60010 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_9;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_9();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_9()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_9);
    return atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a60010

// @f4 0x142a60020
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60030 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_10;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_10();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_10()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_10);
    return atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a60030

// @f4 0x142a60040
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60050 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_11;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_11();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_11()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_11);
    return atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a60050

// @f4 0x142a60060
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60070 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_12;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_12();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_12()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_12);
    return atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a60070

// @f4 0x142a60080
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a60090 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a60090

// @f4 0x142a600a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a600b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a600b0

// @f4 0x142a600c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a600d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a600d0

// @f4 0x142a600d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a600e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a600e0

// @f4 0x142a600f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a60100 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a60100

// @f4 0x142a60110
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a60120 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a60120

// @f4 0x142a60130
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a60140 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a60140

// @f4 0x142a60150
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a60160 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a60160

// @f4 0x142a60170
// `dynamic initializer for 'kProcedureTravelParamTypes''   bgsproceduretravel.cpp:75
namespace f4m_142a60180 {
class BGSPackageDataBool;
class BGSPackageDataLocation;
class IPackageDataAIWorldLocationHandle;


class PackageTypeInfo;
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck();
    virtual const PackageTypeInfo* GetInputType() const = 0;
    virtual const PackageTypeInfo* GetStorageType() const = 0;
};

template<class Input, class Storage>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck {
public:
    virtual const PackageTypeInfo* GetInputType() const;
    virtual const PackageTypeInfo* GetStorageType() const;
};

struct PackageParameter {
    const char* name;
    const IPackageDataTypeCheck* checker;
    bool required;
};

extern int atexit_f(void (*cleanup)());
extern PackageParameter kProcedureTravelParamTypes_f[];

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> LocationTypeCheck;
extern LocationTypeCheck DAT_145a05130;
extern unsigned DAT_145a05138;
extern void QInstanceS_2_destroy_Instance();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck DAT_1458cd1b8;
extern unsigned DAT_1458cd1c0;
extern void QInstanceS_2_destroy_Instance_2();

void init_kProcedureTravelParamTypes()
{
    if (!(DAT_145a05138 & 1)) {
        DAT_145a05138 |= 1;
        new (&DAT_145a05130) LocationTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    kProcedureTravelParamTypes_f[0].checker = &DAT_145a05130;
    kProcedureTravelParamTypes_f[0].required = true;

    kProcedureTravelParamTypes_f[1].name = "RideHorseIfPossible";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureTravelParamTypes_f[1].checker = &DAT_1458cd1b8;
    kProcedureTravelParamTypes_f[1].required = false;

    kProcedureTravelParamTypes_f[2].name = "PreferPreferredPath";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureTravelParamTypes_f[2].checker = &DAT_1458cd1b8;
    kProcedureTravelParamTypes_f[2].required = false;

    kProcedureTravelParamTypes_f[3].name = "ForceSoftRadius";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureTravelParamTypes_f[3].checker = &DAT_1458cd1b8;
    kProcedureTravelParamTypes_f[3].required = false;

    kProcedureTravelParamTypes_f[4].name = "IgnoreHeading";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureTravelParamTypes_f[4].checker = &DAT_1458cd1b8;
    kProcedureTravelParamTypes_f[4].required = false;

    kProcedureTravelParamTypes_f[5].name = "SearchForLandingSite";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureTravelParamTypes_f[5].checker = &DAT_1458cd1b8;
    kProcedureTravelParamTypes_f[5].required = false;

    kProcedureTravelParamTypes_f[6].name = "ForceHardRadius";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureTravelParamTypes_f[6].checker = &DAT_1458cd1b8;
    kProcedureTravelParamTypes_f[6].required = false;

    kProcedureTravelParamTypes_f[7].name = "AllowWarpInDialogue";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureTravelParamTypes_f[7].checker = &DAT_1458cd1b8;
    kProcedureTravelParamTypes_f[7].required = false;
}
}   // namespace f4m_142a60180

// @f4 0x142a603b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a603c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05904;
extern float DAT_145a05908;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05904 = fBS2HkScaleSC_f;
    DAT_145a05908 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a603c0

// @f4 0x142a603e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a603f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a058f4;
extern float DAT_145a058f8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a058f4 = fHk2BSScaleSC;
    DAT_145a058f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a603f0

// @f4 0x142bbbbf0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbbc00 {
struct ReferenceObject
{
    virtual ~ReferenceObject();
    virtual void DeleteThis();

    long referenceState;

    void Release()
    {
        const long remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

struct ReferenceSlot
{
    ReferenceObject* object;
    uint32_t handle;
    uint32_t nextFree;
};

const int referenceSlotCount = 0x200000;
extern ReferenceSlot DAT_1438cd038[referenceSlotCount];

void destroy_HandleEntries()
{
    int index = referenceSlotCount - 1;
    ReferenceSlot* slot = DAT_1438cd038 + referenceSlotCount;
    do
    {
        ReferenceObject* object = (--slot)->object;
        if (object)
            object->Release();
    } while (--index >= 0);
}
}   // namespace f4m_142bbbc00

// @f4 0x142bbbc50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbbc60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbbc60

// @f4 0x142bbbc60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbbc70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbbc70

// @f4 0x142bbbc70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbbc80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbbc80

// @f4 0x142bbbc80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbbc90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbbc90

// @f4 0x142bbbc90
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbbca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbbca0

// @f4 0x142bbbca0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''
namespace f4m_142bbbcb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbbcb0

// @f4 0x142bbbcb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbbcc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbbcc0

// @f4 0x142bbbcc0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbbcd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbbcd0

// @f4 0x142bbbcd0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbbce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbbce0

// @f4 0x142bbbce0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbbcf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbbcf0

// @f4 0x142bbbcf0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbd00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbbd00

// @f4 0x142bbbd00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbd10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbbd10

// @f4 0x142bbbd10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbd20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbbd20

// @f4 0x142bbbd20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbd30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbbd30

// @f4 0x142bbbd30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbd40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbbd40

// @f4 0x142bbbd40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbbd50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbbd50

// @f4 0x142bbbd50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbd60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbbd60

// @f4 0x142bbbd60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbbd70

// @f4 0x142bbbd70
// `BGSProcedureTravel::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureTravel''
namespace f4m_142bbbd80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureTravel_f;

void InitSDM_2_destroy_autoRegBGSProcedureTravel_2()
{
    autoRegBGSProcedureTravel_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbbd80
