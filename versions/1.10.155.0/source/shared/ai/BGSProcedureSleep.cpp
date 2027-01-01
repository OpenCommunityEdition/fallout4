#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "Actor.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1406febe0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406febf0 {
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
}   // namespace f4m_1406febf0

// @f4 0x1406fec00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406fec10 {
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
}   // namespace f4m_1406fec10

// @f4 0x1406fec40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406fec50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406fec50

// @f4 0x1406fec50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406fec60 {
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
}   // namespace f4m_1406fec60

// @f4 0x1406feca0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406fecb0 {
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
}   // namespace f4m_1406fecb0

// @f4 0x1406fecf0
// BGSProcedureSit::GetNumParamsExpected   bgsproceduresleep.cpp:67
namespace f4m_1406fed00 {
// src: RTTI .?AVBGSProcedureSit@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSit {
public:
    virtual uint32_t BGSProcedureSit_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureSit_GetCanSucceed();  // vtable slot 21
    virtual bool BGSProcedureSit_GetContinueWhenDone();  // vtable slot 23
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureSit::BGSProcedureSit_GetNumParamsExpected()
{
    return 1;
}
}   // namespace f4m_1406fed00

// @f4 0x1406fed00
// BGSProcedureSit::GetCanSucceed   bgsproceduresleep.cpp:74
namespace f4m_1406fed10 {
class BGSProcedureSit;

bool BGSProcedureSit_GetCanSucceed(const BGSProcedureSit*)
{
    return true;
}
}   // namespace f4m_1406fed10

// @f4 0x1406fed10
// BGSProcedureSit::CreateExecState   bgsproceduresleep.cpp:95
namespace f4m_1406fed20 {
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

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* BGSProcedureSit_CreateExecState(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::BGSProcedureSit_CreateExecState()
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
}   // namespace f4m_1406fed20

// @f4 0x1406fedb0
// BGSProcedureSit::ValidateExecState   bgsproceduresleep.cpp:104
namespace f4m_1406fedc0 {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* BGSTypedItem_TypeName;

bool BGSProcedureSit_ValidateExecState(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == BGSTypedItem_TypeName;
}
}   // namespace f4m_1406fedc0

// @f4 0x1406ff1f0
// BGSProcedureSit::InitExecState   bgsproceduresleep.cpp:115
namespace f4m_1406ff200 {
class TESForm;
class TESFile;
class BGSPackageDataValidationContext;
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem(TESForm* owner) = 0;
    virtual void Load(TESFile* file) = 0;
    virtual void CopyFrom(IPackageData* source) = 0;
    virtual bool Compare(const IPackageData* other) const = 0;
    virtual bool Validate(BGSPackageDataValidationContext& context) const = 0;
};
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};
class BGSPackageDataList;

class TESPackage {
public:
    BGSPackageDataList* GetPackageData() const { return packageData; }
private:
    virtual ~TESPackage();
    uint32_t formFlags;
    uint32_t formID;
    BGSPackageDataList* packageData;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

template <class T, class Base> class BGSTypedItem : public Base {};
template <class T, class RefCount> class BSTSmartPointer { T* object; };
struct BSTSmartPointerIntrusiveRefCount;
class BSPathingRequest;

class BGSProcedureSitSleepExecState : public BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState> {
public:
    IAITarget* target;
    IProcedureTreeExecState* subProcedureState;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> pathRequest;
    bool sleep;
};

class BGSProcessContext {
public:
    TESPackage* package;
    IProcedureTreeExecState* execState;
};

void* PackageDataArray_GetAt_1406c09e0(void* parameters, unsigned int index, void* packageData);

class IProcedure {
public:
    virtual ~IProcedure();
};
class BGSProcedureBase : public IProcedure {
protected:
    template <class T> T* GetParam(BGSProcessContext& context, unsigned int index) const
    {
        return static_cast<T*>(static_cast<IPackageData*>(PackageDataArray_GetAt_1406c09e0(
            const_cast<ParameterArray*>(&parameters), index, context.package->GetPackageData())));
    }

private:
    class ParameterArray : private BSTArrayHeapAllocator, private BSTArrayBase {
        bool usesPackageDataIDs;
    };
    ParameterArray parameters;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSitParamTypes[];
template <class Base, const BGSProcedureParamInfo* Parameters> class BGSProcedureTyped : public Base {};
class BGSProcedureSit : public BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes> {
public:
    virtual void InitExecState(BGSProcessContext& context) const;
};

// src: PC_PDB_2019 0x1406ff200
void BGSProcedureSit::InitExecState(BGSProcessContext& context) const
{
    BGSProcedureSitSleepExecState& state = static_cast<BGSProcedureSitSleepExecState&>(*context.execState);
    if (!state.target) {
        state.target = GetParam<IAITarget>(context, 0);
        state.sleep = false;
    }
}
}   // namespace f4m_1406ff200

// @f4 0x1406ff440
// BGSProcedureSit::GetContinueWhenDone   bgsproceduresleep.cpp:207
namespace f4m_1406ff450 {
class BGSProcedureSit;

bool BGSProcedureSit_GetContinueWhenDone(const BGSProcedureSit*)
{
    return true;
}
}   // namespace f4m_1406ff450

// @f4 0x1406ff450
// BGSProcedureSit::Process   bgsproceduresleep.cpp:356
namespace f4m_1406ff460 {
// BGSProcedureSit::Process  // src: PDB 1.10.155
// Resolves the furniture target once, then lets the sleep state's processing level do the work.

// src: PDB 1.10.155
struct IAIWorldLocationHandle
{
    void* __vftable;
};

// src: PDB 1.10.155
struct IPackageData
{
    void* __vftable;
};

// src: PDB 1.10.155
struct IPackageDataAIWorldLocationHandle : IAIWorldLocationHandle, IPackageData
{
};

// src: PDB 1.10.155
struct IAITarget : IPackageDataAIWorldLocationHandle
{
};

struct BGSProcedureActivateExecState;
struct BGSPackageDataList;
struct IProcedureTreeExecState;
struct TESQuest;

// src: PDB 1.10.155
struct BGSProcessParams
{
    Actor* rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList* PackageData;
};

// src: PDB 1.10.155
struct BGSProcessContext
{
    BGSProcessParams* rParams;
    IProcedureTreeExecState* rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

// src: PDB 1.10.155
struct BGSProcedureSitSleepExecState
{
    void* __vftable;
    IAITarget* pFurniture;
    BGSProcedureActivateExecState* pActivateExecState;
    void* spPathRequest;
    bool bSleep;
    bool bIgnoreReservations;
};

// src: PDB 1.10.155
struct ParameterArray
{
    void* pArray;
};

// src: PDB 1.10.155
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3,
    PROCESS_TYPE_COUNT = 4
};

// The procedure; only its embedded parameter array is used here.  src: PDB 1.10.155
struct BGSProcedureSit
{
    void* __vftable;
    ParameterArray Parameters;

    void Process(BGSProcessContext* arContext);
};

IPackageData* __fastcall BGSProcedureBase_ParameterArray_GetParam(ParameterArray* pParameters, unsigned int aiIndex,
                                       BGSPackageDataList* apPackageData); // BGSProcedureBase::ParameterArray::GetParam
PROCESS_TYPE __fastcall Actor_GetProcessLevel(Actor* apActor);                 // Actor::GetProcessLevel
void __fastcall BGSProcedureSitSleepExecState_ProcessHigh(BGSProcedureSitSleepExecState* rExecState,
                              BGSProcessContext* arContext);            // BGSProcedureSitSleepExecState::ProcessHigh
void __fastcall BGSProcedureSitSleepExecState_ProcessLow(BGSProcedureSitSleepExecState* rExecState,
                              BGSProcessContext* arContext);            // BGSProcedureSitSleepExecState::ProcessLow

void BGSProcedureSit::Process(BGSProcessContext* arContext)
{
    BGSProcedureSitSleepExecState* rExecState = (BGSProcedureSitSleepExecState*)arContext->rExecState;
    if (rExecState->pFurniture == nullptr)
    {
        BGSProcessParams* rParams = arContext->rParams;
        BGSPackageDataList* pPackageData = rParams->PackageData;
        IPackageData* pParam = BGSProcedureBase_ParameterArray_GetParam(&this->Parameters, 0, pPackageData);
        rExecState->pFurniture = pParam != nullptr ? (IAITarget*)pParam : nullptr;
        rExecState->bSleep = false;
    }

    Actor* rProcessingActor = arContext->rParams->rProcessingActor;
    if (rProcessingActor->pCurrentProcess != nullptr)
    {
        PROCESS_TYPE eProcessLevel = Actor_GetProcessLevel(rProcessingActor);
        if (eProcessLevel >= PROCESS_TYPE_HIGH)
        {
            if (eProcessLevel > PROCESS_TYPE_MIDDLE_HIGH)
            {
                if (eProcessLevel <= PROCESS_TYPE_LOW)
                    BGSProcedureSitSleepExecState_ProcessLow(rExecState, arContext);
            }
            else
            {
                BGSProcedureSitSleepExecState_ProcessHigh(rExecState, arContext);
            }
        }
    }
}
}   // namespace f4m_1406ff460

// @f4 0x1406ff4e0
// BGSProcedureSit::InitSDM   bgsproceduresleep.cpp:83
namespace f4m_1406ff4f0 {
class BGSProcedureSit; // src: RTTI
class IProcedure;      // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureSit, IProcedure>          ProcedureSitCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();

extern "C" const char    DAT_142cdf4f0[];
extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureSit_f;
extern "C" uint32_t      DAT_145a058a8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureSit();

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

void RegisterProcedureSitFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( DAT_142cdf4f0 );

    if ( ( DAT_145a058a8 & 1 ) == 0 )
    {
        DAT_145a058a8 |= 1;
        void* self = new ( &autoRegBGSProcedureSit_f )
            AutoRegisterFactory<ProcedureSitCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureSit_f ) AutoRegisterCreator<BGSProcedureSit, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureSit );
    }
}
}   // namespace f4m_1406ff4f0

// @f4 0x1406ff610
// BGSProcedureSleep::GetNumParamsExpected   bgsproceduresleep.cpp:401
namespace f4m_1406ff620 {
// src: RTTI .?AVBGSProcedureSleep@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSleep {
public:
    virtual uint32_t BGSProcedureSleep_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureSleep_GetCanSucceed();  // vtable slot 21
    virtual bool BGSProcedureSleep_GetContinueWhenDone();  // vtable slot 23
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureSleep::BGSProcedureSleep_GetNumParamsExpected()
{
    return 1;
}
}   // namespace f4m_1406ff620

// @f4 0x1406ff620
// BGSProcedureSleep::GetCanSucceed   bgsproceduresleep.cpp:408
namespace f4m_1406ff630 {
class BGSProcedureSleep;

bool BGSProcedureSleep_GetCanSucceed(const BGSProcedureSleep*)
{
    return true;
}
}   // namespace f4m_1406ff630

// @f4 0x1406ff630
// BGSProcedureSleep::CreateExecState   bgsproceduresleep.cpp:429
namespace f4m_1406ff640 {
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

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* BGSProcedureSleep_CreateExecState(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::BGSProcedureSleep_CreateExecState()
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
}   // namespace f4m_1406ff640

// @f4 0x1406ff6d0
// BGSProcedureSleep::ValidateExecState   bgsproceduresleep.cpp:438
namespace f4m_1406ff6e0 {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* BGSTypedItem_TypeName;

bool BGSProcedureSleep_ValidateExecState(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == BGSTypedItem_TypeName;
}
}   // namespace f4m_1406ff6e0

// @f4 0x1406ffb20
// BGSProcedureSleep::InitExecState   bgsproceduresleep.cpp:449
namespace f4m_1406ffb30 {
// The first base of a procedure object.
struct ProcedureHeader {
    uint64_t unk00;
};

// The tree part of a procedure object, which can produce its counterpart for a target.
struct ProcedureTreeItem {
    ProcedureTreeItem* BGSProcedureBase_ParameterArray_GetParam(void* parent, void* target);
};

class BGSProcedureSleep;

struct ProcedureState {
    uint64_t unk00;
    BGSProcedureSleep* instance;
    uint64_t unk10;
    uint64_t unk18;
    bool instanceCreated;
};

struct ProcedureOwner {
    uint64_t unk00;
    uint64_t unk08;
    void* target;
};

struct ProcedureContext {
    ProcedureOwner* owner;
    ProcedureState* state;
};

// The sleep procedure.  src: RTTI (the class owning this virtual function)
class BGSProcedureSleep : public ProcedureHeader, public ProcedureTreeItem {
public:
    void BGSProcedureSleep_InitExecState(ProcedureContext* context);
};

// Makes sure the context's state has its procedure instance: creates it for the owner's target when it is missing.
void BGSProcedureSleep::BGSProcedureSleep_InitExecState(ProcedureContext* context)
{
    ProcedureState* state = context->state;
    if (!state->instance) {
        void* target = context->owner->target;
        state->instance = static_cast<BGSProcedureSleep*>(BGSProcedureBase_ParameterArray_GetParam(0, target));
        state->instanceCreated = true;
    }
}
}   // namespace f4m_1406ffb30

// @f4 0x1406ffb70
// BGSProcedureSleep::InitActorLocation   bgsproceduresleep.cpp:473
namespace f4m_1406ffb80 {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedureSleep_InitActorLocation(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            BGSVisitProceduresInitActorLocation_SetInitialTarget(out, obj);
        }
    }
}
}   // namespace f4m_1406ffb80

// @f4 0x1406ffbc0
// BGSProcedureSleep::GetContinueWhenDone   bgsproceduresleep.cpp:496
namespace f4m_1406ffbd0 {
class BGSProcedureSleep;

bool BGSProcedureSleep_GetContinueWhenDone(const BGSProcedureSleep*)
{
    return true;
}
}   // namespace f4m_1406ffbd0

// @f4 0x1406ffbd0
// BGSProcedureSleep::Process   bgsproceduresleep.cpp:644
namespace f4m_1406ffbe0 {
// src: PC_PDB_2019 0x1406ffbe0 (declaration types; members are read and written at byte offsets)

uint64_t Actor_GetProcessLevel();
uint8_t* BGSProcedureBase_ParameterArray_GetParam(uint8_t*, uint32_t, uint8_t*);
void BGSProcedureSitSleepExecState_ProcessHigh(uint8_t*, uint8_t*);
void BGSProcedureSitSleepExecState_ProcessLow(uint8_t*, uint8_t*);

void BGSProcedureSleep_Process(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    uint64_t r4;
    t0 = *(uint64_t*)(a1 + 0x8);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) == (uint64_t)0)) {
        t1 = *(uint64_t*)(a1);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10);
        r3 = BGSProcedureBase_ParameterArray_GetParam((uint8_t*)((uint64_t)self + (uint64_t)8), 0, (uint8_t*)t2);
        if (((uint64_t)r3 != (uint64_t)0)) {
            v0 = (uint8_t*)((uint64_t)r3 + 0xfffffffffffffff8ull);
        } else {
            v0 = 0;
        }
        *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (uint64_t)v0;
        *(uint8_t*)((uint8_t*)(uint8_t*)t0 + 0x20) = (uint8_t)0x1;
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1)) + 0x300) != (uint64_t)0)) {
        r4 = Actor_GetProcessLevel();
        if (((int32_t)r4 >= 0)) {
            if (((int32_t)r4 > 1)) {
                if (((int32_t)r4 <= 3)) {
                    BGSProcedureSitSleepExecState_ProcessLow((uint8_t*)t0, a1);
                    return;
                } else {
                    return;
                }
            } else {
                BGSProcedureSitSleepExecState_ProcessHigh((uint8_t*)t0, a1);
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_1406ffbe0

// @f4 0x1406ffc60
// BGSProcedureSleep::InitSDM   bgsproceduresleep.cpp:417
namespace f4m_1406ffc70 {
class BGSProcedureSleep; // src: RTTI
class IProcedure;        // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureSleep, IProcedure>        ProcedureSleepCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_2;
extern "C" uint64_t      autoRegBGSProcedureSleep_f;
extern "C" uint32_t      DAT_145a058b8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureSleep();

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

void RegisterProcedureSleepFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_2.Assign( "Sleep" );

    if ( ( DAT_145a058b8 & 1 ) == 0 )
    {
        DAT_145a058b8 |= 1;
        void* self = new ( &autoRegBGSProcedureSleep_f )
            AutoRegisterFactory<ProcedureSleepCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName_2.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_2, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureSleep_f ) AutoRegisterCreator<BGSProcedureSleep, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureSleep );
    }
}
}   // namespace f4m_1406ffc70

// @f4 0x1406ffd90
// BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState   bgsproceduresleep.cpp:1117
namespace f4m_1406ffda0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct BGSProcedureSitSleepExecState { virtual ~BGSProcedureSitSleepExecState(); W<unsigned __int64> m8; W<unsigned __int64> m10; W<unsigned __int64> m18; W<unsigned char> m20; W<unsigned char> m21; BGSProcedureSitSleepExecState(); };
// src: RTTI
BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState() : m8(0), m10(0), m18(0), m20(1), m21(0) {}
}   // namespace f4m_1406ffda0

// @f4 0x1406ffdc0
// BGSProcedureSitSleepExecState::InitSit   bgsproceduresleep.cpp:1122
namespace f4m_1406ffdd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    Object2* m10; // +0x10
    Object4* m18; // +0x18
    uint8_t m20;
    uint8_t m20_hi; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object4
{
    virtual void* vf0(int);
    int m8; // +0x8
};


Object3* BSTFactoryManager_GetFactory(void*, void*);
void* BSTSingletonImplicit_QInstance();

void BGSProcedureSitSleepExecState_InitSit(Object* apArg1, void* apArg2)
{
    void* value6 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        void* result = apArg1->m10->vf5(apArg2);
        void* result2 = BSTSingletonImplicit_QInstance();
        Object3* result3 = (Object3*)(BSTFactoryManager_GetFactory(result2, result));
        if (result3 != 0)
        {
            result3->vf2(value);
        }
        value6 = value;
    }
    apArg1->m8 = apArg2;
    (&apArg1->m10)[0] = 0;
    if (apArg1->m18 != 0)
    {
        Object4* value7 = apArg1->m18;
        apArg1->m18 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf0(1);
            apArg1->m20 = 0x0; apArg1->m20_hi = 0x0;
            return;
        }
    }
    apArg1->m20 = 0x0; apArg1->m20_hi = 0x0;
}
}   // namespace f4m_1406ffdd0

// @f4 0x1406ffe70
// BGSProcedureSitSleepExecState::InitSleep   bgsproceduresleep.cpp:1135
namespace f4m_1406ffe80 {
struct Owner_1406beae0;
void* ScatterTableFindValue_1406beae0(Owner_1406beae0* owner, const uint64_t& key);
Owner_1406beae0* BSTSingletonImplicit_QInstance();

class KeyedObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual const uint64_t& GetKey();  // slot 5
};

class KeyedHandler
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Release(KeyedObject* object);  // slot 2
};

class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    long refCount;  // 08
};

struct RefPointer
{
    RefCountedObject* object;

    void Reset()
    {
        RefCountedObject* current = object;
        if (current)
        {
            object = 0;
            if (_InterlockedDecrement(&current->refCount) == 0)
                delete current;
        }
    }
};

struct KeyedSlot
{
    void* unk00;              // 00
    void* owner;              // 08
    KeyedObject* object;      // 10
    RefPointer reference;     // 18
    bool unk20;               // 20
    bool unk21;               // 21

    void BGSProcedureSitSleepExecState_InitSleep(void* newOwner);
};

// Hands the held object back to its handler, then resets the slot for a new owner.
void KeyedSlot::BGSProcedureSitSleepExecState_InitSleep(void* newOwner)
{
    KeyedObject* current = object;
    if (current)
    {
        const uint64_t& key = current->GetKey();
        KeyedHandler* handler = static_cast<KeyedHandler*>(ScatterTableFindValue_1406beae0(BSTSingletonImplicit_QInstance(), key));
        if (handler)
            handler->Release(current);
    }
    owner = newOwner;
    object = 0;
    reference.Reset();
    unk20 = true;
    unk21 = false;
}
}   // namespace f4m_1406ffe80

// @f4 0x1406fff10
// BGSProcedureSitSleepExecState::SetExternalTarget   bgsproceduresleep.cpp:1151
namespace f4m_1406fff20 {
extern "C" void BGSProcedureActivateExecState_SetExternalTarget(void* self, void* arg);
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void* BSTFactoryManager_GetFactory(void* a, void* b);

struct Cls_1406fff20 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BGSProcedureSitSleepExecState_SetExternalTarget(Cls_1406fff20* self, void* arg)
{
    void* rdi = self->unk10;
    self->unk08 = arg;
    if (rdi != nullptr) {
        if (arg != nullptr) {
            BGSProcedureActivateExecState_SetExternalTarget(rdi, arg);
            return;
        }
        void** vtbl = *reinterpret_cast<void***>(rdi);
        void* rbx = reinterpret_cast<void*(*)(void*)>(vtbl[5])(rdi);
        void* rax = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), rbx);
        if (rax != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(rax);
            reinterpret_cast<void(*)(void*, void*)>(vtbl2[2])(rax, rdi);
        }
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_1406fff20

// @f4 0x1406fff90
// BGSProcedureSitSleepExecState::SetPathRequest   bgsproceduresleep.cpp:1176
namespace f4m_1406fffa0 {
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

template <class T>
struct SmartPointer {
    SmartPointer& operator=(const SmartPointer& other) {
        T* incoming = other.object;
        T* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct Listener;
void BGSProcedureActivateExecState_SetPathRequest(Listener* listener, const SmartPointer<RefCounted>* value);

struct Binding {
    void BGSProcedureSitSleepExecState_SetPathRequest(const SmartPointer<RefCounted>* value);

    uint8_t unk00[0x10];
    Listener* listener;
    SmartPointer<RefCounted> value;
};

// Stores value and notifies the listener.
void Binding::BGSProcedureSitSleepExecState_SetPathRequest(const SmartPointer<RefCounted>* incoming) {
    value = *incoming;
    if (listener) {
        BGSProcedureActivateExecState_SetPathRequest(listener, incoming);
    }
}
}   // namespace f4m_1406fffa0

// @f4 0x1406ffff0
// BGSProcedureSitSleepExecState::~BGSProcedureSitSleepExecState   bgsproceduresleep.cpp:1188
namespace f4m_140700000 {
// BGSProcedureSitSleepExecState_dtor: BGSProcedureSitSleepExecState destructor body. Stops the sit/sleep state,
// releases the furniture reference and unwinds to IProcedureTreeExecState.

class RefCountedObject
{
public:
    virtual ~RefCountedObject() throw();

    volatile long refCount;
};

struct ObjectRef
{
    ~ObjectRef() throw()
    {
        RefCountedObject* counted = object;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            delete counted;
        }
    }

    RefCountedObject* object;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() throw() {}
};

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    virtual ~BGSProcedureSitSleepExecState() throw()
    {
        BGSProcedureSitSleepExecState_RecycleChildren();
    }

    void BGSProcedureSitSleepExecState_RecycleChildren() throw();
    void BGSProcedureSitSleepExecState_dtor();

    unsigned char pad08[0x10];
    ObjectRef furniture;
};

void BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState_dtor()
{
    this->BGSProcedureSitSleepExecState::~BGSProcedureSitSleepExecState();
}
}   // namespace f4m_140700000

// @f4 0x140700040
// BGSProcedureSitSleepExecState::RecycleChildren   bgsproceduresleep.cpp:1198
namespace f4m_140700050 {
// Object with a virtual table; slot 0x28 yields the lookup key.
struct KeyOwner;
struct KeyOwnerVtbl {
    char pad00[0x28];
    void* (*getKey)(KeyOwner* self);   // +0x28
};
struct KeyOwner {
    KeyOwnerVtbl* vtbl;   // +0x00
};

// Entry returned by the lookup; slot 0x10 finishes it with the owner.
struct Entry;
struct EntryVtbl {
    char pad00[0x10];
    void (*finish)(Entry* self, KeyOwner* owner);   // +0x10
};
struct Entry {
    EntryVtbl* vtbl;   // +0x00
};

// The manager whose current object is being dropped.  src: reasoned name
struct Manager {
    char     pad00[0x08];
    void*    field08;    // +0x08
    KeyOwner* current;   // +0x10
    char     pad18[0x08];
    uint8_t  field20;    // +0x20
};

void* BSTSingletonImplicit_QInstance();
Entry* BSTFactoryManager_GetFactory(void* map, void* key);

// Clears the manager's current object and unregisters it from the global
// table.  src: reasoned name
void BGSProcedureSitSleepExecState_RecycleChildren(Manager* self)
{
    KeyOwner* owner = self->current;
    self->field08 = NULL;
    self->field20 = 1;

    if (owner) {
        void* key = owner->vtbl->getKey(owner);
        Entry* entry = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), key);
        if (entry)
            entry->vtbl->finish(entry, owner);
    }

    self->current = NULL;
}
}   // namespace f4m_140700050

// @f4 0x1407000d0
// BGSProcedureSitSleepExecState::Process   bgsproceduresleep.cpp:779
namespace f4m_1407000e0 {
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureSitSleepExecState_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureSitSleepExecState_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureSitSleepExecState_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300) == nullptr) {
        return;
    }
    int result = Actor_GetProcessLevel(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        BGSProcedureSitSleepExecState_ProcessLow(self, arg);
        return;
    }
    BGSProcedureSitSleepExecState_ProcessHigh(self, arg);
}
}   // namespace f4m_1407000e0

// @f4 0x140700140
// BGSProcedureSitSleepExecState::SaveGame   bgsproceduresleep.cpp:1055
namespace f4m_140700150 {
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

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};

// src: RTTI (IAITarget)
class IAITarget : public IAITargetBase, public IPackageData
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

// src: PC_PDB_2019 (BSTEventSink<AttachReference::Event>)
class AttachReferenceEventSink
{
public:
    virtual ~AttachReferenceEventSink();
};

// src: PC_PDB_2019 (BSTEventSink<TESFurnitureEvent>)
class TESFurnitureEventSink
{
public:
    virtual ~TESFurnitureEventSink();
};

// src: PC_PDB_2019 (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState, public AttachReferenceEventSink, public TESFurnitureEventSink
{
public:
    // src: PC_PDB_2019 (BGSProcedureActivateExecState::ActivationCompletionInfo)
    struct ActivationCompletionInfo
    {
        void SaveGame(BGSSaveFormBuffer* buffer);
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    uint8_t DeferredPathHelper[0x30 - 0x18];                // 18
    IAITarget* pActivateItem;                               // 30
    TESBoundObject* pActivateObject;                        // 38
    const IAIWorldLocation* pLocation;                      // 40
    BSTSmartPointer<BSPathingRequest> spRequest;            // 48
    ActivationCompletionInfo* pCompletionInfo;              // 50
    int32_t iNumToActivate;                                 // 58
    float fActivateAnimTimer;                               // 5c
    bool bActivateAnim;                                     // 60
    bool bLocationIsExactForFurniture;                      // 61
    bool bCheckedIfCanMaintainSpeedAtGoal;                  // 62
    bool bWalkingEnterFailed;                               // 63
    bool bFailedPathingToFurniture;                         // 64
};

// src: PC_PDB_2019 (BGSProcedureSitSleepExecState)
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    IAITarget* pFurniture;                                  // 08
    BGSProcedureActivateExecState* pActivateExecState;      // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 18
    bool bSleep;                                            // 20
    bool bIgnoreReservations;                               // 21
};

// src: PC_PDB_2019 0x140700150
void BGSProcedureSitSleepExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    uint8_t uifurnDataUID = 0xff;
    if (apCustomData) {
        const BGSPackageDataList& list = apCustomData->PackageData;
        uifurnDataUID = list.GetUIDForData(pFurniture);
    }
    apSaveGameBuffer->Write(uifurnDataUID);
    apSaveGameBuffer->Write(bSleep);
    apSaveGameBuffer->Write(bIgnoreReservations);
    bool bactivateExecState = pActivateExecState != 0;
    apSaveGameBuffer->Write(bactivateExecState);
    if (bactivateExecState)
        pActivateExecState->SaveGame(apSaveGameBuffer, apCustomData);
}
}   // namespace f4m_140700150

// @f4 0x140700250
// BGSProcedureSitSleepExecState::LoadGame   bgsproceduresleep.cpp:1077
namespace f4m_140700260 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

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
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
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

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};

// src: RTTI (IAITarget)
class IAITarget : public IAITargetBase, public IPackageData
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
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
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

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString BGSTypedItem_TypeName_2;      // type name of the activate exec state

// src: RTTI (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSProcedureSitSleepExecState)
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    IAITarget* pFurniture;                                  // 08
    BGSProcedureActivateExecState* pActivateExecState;      // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 18
    bool bSleep;                                            // 20
    bool bIgnoreReservations;                               // 21
};

// src: PC_PDB_2019 0x140700260
void BGSProcedureSitSleepExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    uint8_t uifurnDataUID = 0xff;
    apLoadGameBuffer->LoadDataEndian(&uifurnDataUID, sizeof(uifurnDataUID), sizeof(uifurnDataUID));
    pFurniture = 0;
    if (apCustomData)
        pFurniture = static_cast<IAITarget*>(apCustomData->PackageData.GetByUID(uifurnDataUID));
    apLoadGameBuffer->LoadDataEndian(&bSleep, sizeof(bSleep), sizeof(bSleep));
    if (apLoadGameBuffer->GetVersion() >= 0x29)
        apLoadGameBuffer->LoadDataEndian(&bIgnoreReservations, sizeof(bIgnoreReservations), sizeof(bIgnoreReservations));
    bool buseActivateExecState;
    apLoadGameBuffer->LoadDataEndian(&buseActivateExecState, sizeof(buseActivateExecState), sizeof(buseActivateExecState));
    if (buseActivateExecState) {
        IProcedureTreeExecState* state = 0;
        IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ProcedureTreeExecStateFactory>::QInstance().GetCreator(BGSTypedItem_TypeName_2);
        if (creator)
            state = creator->Create();
        pActivateExecState = static_cast<BGSProcedureActivateExecState*>(state);
        pActivateExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }
}
}   // namespace f4m_140700260

// @f4 0x1407003b0
// BGSProcedureSitSleepExecState::InitLoadGame   bgsproceduresleep.cpp:1105
namespace f4m_1407003c0 {
// src: RTTI
__int64 BGSProcedureSitSleepExecState_SetExternalTarget(void*, void*);

// src: RTTI
class BGSProcedureSitSleepExecState
{
public:
    void* unk08;

    virtual __int64 BGSProcedureSitSleepExecState_InitLoadGame();
};

__int64 BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState_InitLoadGame()
{
    return BGSProcedureSitSleepExecState_SetExternalTarget(this, unk08);
}
}   // namespace f4m_1407003c0

// @f4 0x140700ff0
// <lambda_4ff4e78fb7ce590c6b28848437b8f95b>::operator()   aiprocess.h:1380
namespace f4m_140701000 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_4ff4e78f_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140701000

// @f4 0x140701020
// <lambda_5a40a908af639c66981d9097ee301881>::operator()   aiprocess.h:1395
namespace f4m_140701030 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5a40a908_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140701030

// @f4 0x140701040
// UnitTestBGSProcedureSitSleep   bgsproceduresleep.cpp:1210
namespace f4m_140701050 {
// An object made by a factory (deleted through its virtual destructor).
class D1050Object {
public:
    virtual ~D1050Object();
};

// A factory filed in the registry: slot 1 makes an object.
class D1050Factory {
public:
    virtual void Unk00();
    virtual D1050Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct D1050Entry {
    const void* key;            // 00
    D1050Factory* factory;      // 08
    D1050Entry* next;           // 10
};

// The factory registry.
struct D1050Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    D1050Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    D1050Entry* entries;         // 1820
};

extern void* BGSProcedureTyped_ProcedureTypeName;   // the first registered type name (pooled text)
extern void* BGSProcedureTyped_ProcedureTypeName_2;   // the second registered type name (pooled text)

D1050Registry* BSTSingletonImplicit_QInstance_2();                                        // the factory registry
void BSCRC32_GenerateCRC(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline D1050Entry* D1050Find(D1050Registry* registry, void* const& key)
{
    D1050Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    D1050Entry* entries = registry->entries;
    if (entries) {
        D1050Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline D1050Object* D1050Make(D1050Registry* registry, void* const& name)
{
    D1050Object* object = NULL;
    D1050Entry* entry = D1050Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (touches two registered types; the real name is not known yet).
// Makes and at once deletes one object of each of the two registered types.
void UnitTestBGSProcedureSitSleep()
{
    delete D1050Make(BSTSingletonImplicit_QInstance_2(), BGSProcedureTyped_ProcedureTypeName);
    delete D1050Make(BSTSingletonImplicit_QInstance_2(), BGSProcedureTyped_ProcedureTypeName_2);
}
}   // namespace f4m_140701050

// @f4 0x140701180
// <lambda_2fcc54d8baf5ed55815bf7c7be4df24b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140701190 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2fcc54d8_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140701190

// @f4 0x140701200
// <lambda_43f7606719a14cd2713b850be9f336de>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140701210 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_43f76067_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140701210

// @f4 0x1407012b0
// <lambda_a4c30ab0411ee7dfb954a2b92b7abe58>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407012c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a4c30ab0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407012c0

// @f4 0x1407012d0
// <lambda_a4c30ab0411ee7dfb954a2b92b7abe58>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407012e0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_a4c30ab0(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407012e0

// @f4 0x140701320
// <lambda_c44ef9a03af87479aaba6d3f4ed070be>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140701330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c44ef9a0_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140701330

// @f4 0x140701370
// <lambda_c44ef9a03af87479aaba6d3f4ed070be>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140701380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c44ef9a0(ManagedObject* const& object)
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
}   // namespace f4m_140701380

// @f4 0x140701430
// <lambda_6e49583784421e24d199618e11da0336>::operator()   aiprocess.h:1441
namespace f4m_140701440 {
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
int lambda_6e495837_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140701440

// @f4 0x140701470
// <lambda_b0376677ee154559a3c4e8028778e51a>::operator()   aiprocess.h:1453
namespace f4m_140701480 {
void BSTArray_Add_2(void* apArg1);

int lambda_b0376677_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140701480

// @f4 0x1407014b0
// <lambda_42c335c234e1d84f9815de8ec4343609>::operator()   aiprocess.h:1441
namespace f4m_1407014c0 {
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
int lambda_42c335c2_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1407014c0

// @f4 0x1407014e0
// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyLand>   bstsmartpointer.h:224
namespace f4m_1407014f0 {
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
}   // namespace f4m_1407014f0

// @f4 0x140701520
// AutoRegisterCreator<BGSProcedureSit,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureSit,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_140701530 {
class BGSProcedureSit;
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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSit, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_140701530

// @f4 0x140701570
// AutoRegisterCreator<BGSProcedureSleep,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureSleep,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_140701580 {
class BGSProcedureSleep;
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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSleep, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_140701580

// @f4 0x1407015c0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit,IProcedure>,BSTCreateFa   bstfactory.h:205
namespace f4m_1407015d0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf9048;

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
    object->vtable = &DAT_142cf9048;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1407015d0

// @f4 0x140701610
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep,IProcedure>,BSTCrea   bstfactory.h:205
namespace f4m_140701620 {
struct FixedString;
struct ProcedureFactoryTable;
struct SleepProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;

    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* DAT_142cf90a8[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl(ProcedureFactoryTable* table, const FixedString& name,
                   SleepProcedureCreator* const& creator);

struct SleepProcedureCreator
{
    const void* dispatch;
    SleepProcedureCreator* AutoRegisterFactory_ctor_2(const FixedString& name);
};

SleepProcedureCreator* SleepProcedureCreator::AutoRegisterFactory_ctor_2(const FixedString& name)
{
    dispatch = DAT_142cf90a8;
    SleepProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance_2();
    BSTScatterTableBase_SetAtImpl(manager->Table(), name, creator);
    return this;
}
}   // namespace f4m_140701620

// @f4 0x140701660
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>
namespace f4m_140701670 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureSitParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_140701670 {
    ParamArray_140701670()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_140701670();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_140701670 {
    ParamList_140701670() { flag = false; }

    ParamArray_140701670 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_140701670  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::BGSProcedureTyped();
}   // namespace f4m_140701670

// @f4 0x1407016b0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>
namespace f4m_1407016c0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureSleepParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1407016c0 {
    ParamArray_1407016c0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1407016c0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1407016c0 {
    ParamList_1407016c0() { flag = false; }

    ParamArray_1407016c0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1407016c0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1407016c0

// @f4 0x140701750
// BGSProcedureSit::BGSProcedureSit   bgsproceduresleep.h:49
namespace f4m_140701760 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSit)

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
class BGSProcedureSit : public BGSProcedureBase
{
public:
    BGSProcedureSit();
};

BGSProcedureSit::BGSProcedureSit()
{
}
}   // namespace f4m_140701760

// @f4 0x1407017a0
// BGSProcedureSleep::BGSProcedureSleep   bgsproceduresleep.h:74
namespace f4m_1407017b0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSleep)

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
class BGSProcedureSleep : public BGSProcedureBase
{
public:
    BGSProcedureSleep();
};

BGSProcedureSleep::BGSProcedureSleep()
{
}
}   // namespace f4m_1407017b0

// @f4 0x1407018d0
// AutoRegisterCreator<BGSProcedureSit,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1407018e0 {
class IProcedure;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureSit_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407018e0

// @f4 0x140701920
// AutoRegisterCreator<BGSProcedureSleep,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_140701930 {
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
}   // namespace f4m_140701930

// @f4 0x140701970
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_140701980 {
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
}   // namespace f4m_140701980

// @f4 0x1407019c0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1407019d0 {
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
}   // namespace f4m_1407019d0

// @f4 0x140701a10
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::`scalar deleting destructor'
namespace f4m_140701a20 {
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
}   // namespace f4m_140701a20

// @f4 0x140701a70
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::`scalar deleting destructor'
namespace f4m_140701a80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_140701a80

// @f4 0x140701ad0
// BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_140701ae0 {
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
}   // namespace f4m_140701ae0

// @f4 0x140701b20
// BSTDerivedCreator<BGSProcedureSit,IProcedure>::`scalar deleting destructor'
namespace f4m_140701b30 {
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
//   BSTDerivedCreator<BGSProcedureSit, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSit_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_140701b30

// @f4 0x140701b70
// BSTDerivedCreator<BGSProcedureSleep,IProcedure>::`scalar deleting destructor'
namespace f4m_140701b80 {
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
//   BSTDerivedCreator<BGSProcedureSleep, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSleep_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_140701b80

// @f4 0x140701bc0
// BGSProcedureSit::`scalar deleting destructor'
namespace f4m_140701bd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureSit, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSit
{
public:
	virtual ~BGSProcedureSit() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureSit_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureSit::BGSProcedureSit_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureSit::~BGSProcedureSit();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140701bd0

// @f4 0x140701c20
// BGSProcedureSitSleepExecState::`scalar deleting destructor'
namespace f4m_140701c30 {
extern "C" void BGSProcedureSitSleepExecState_RecycleChildren(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142cf8fd8;
extern "C" void* DAT_142c49808;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct RefCounted_140701c30 {
    void (__fastcall **vtable)(RefCounted_140701c30*, uint32_t);
    volatile long refCount;
};

struct BGSProcedureSitSleepExecState_140701c30 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_140701c30* ref18;
};

extern "C" BGSProcedureSitSleepExecState_140701c30* BGSProcedureSitSleepExecState_scalar_deleting_destructor(BGSProcedureSitSleepExecState_140701c30* self, uint32_t flags)
{
    self->vtable = &DAT_142cf8fd8;
    BGSProcedureSitSleepExecState_RecycleChildren(self);
    RefCounted_140701c30* ref = self->ref18;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0](ref, 1);
        }
    }
    self->vtable = &DAT_142c49808;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140701c30

// @f4 0x140701cb0
// BGSProcedureSleep::`scalar deleting destructor'
namespace f4m_140701cc0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureSleep, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSleep
{
public:
	virtual ~BGSProcedureSleep() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureSleep_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureSleep::BGSProcedureSleep_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureSleep::~BGSProcedureSleep();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140701cc0

// @f4 0x140701e60
// BSTDerivedCreator<BGSProcedureSit,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_140701e70 {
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
}   // namespace f4m_140701e70
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140701e80
// BSTDerivedCreator<BGSProcedureSleep,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_140701e90 {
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
}   // namespace f4m_140701e90
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140701ea0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_140701eb0 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x17];
};

extern Entry DAT_143740d58[];

uint8_t BGSProcedureTyped_GetParamRequired(void* object, uint32_t index)
{
    return DAT_143740d58[index].unknown000;
}
}   // namespace f4m_140701eb0

// @f4 0x140701ec0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_140701ed0 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143740d70[];

unsigned char BGSProcedureTyped_GetParamRequired_2(void* apThis, unsigned int auiIndex)
{
	return DAT_143740d70[auiIndex].ucValue;
}
}   // namespace f4m_140701ed0

// @f4 0x140701ee0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_140701ef0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureSitParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureSitParamTypes_f[index].name;
}
}   // namespace f4m_140701ef0

// @f4 0x140701f00
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_140701f10 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo kProcedureSleepParamTypes_f[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamName_2(const void* object, uint32_t index)
{
    return kProcedureSleepParamTypes_f[index].name;
}
}   // namespace f4m_140701f10

// @f4 0x140701f20
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_140701f30 {
extern "C" {
    extern void* DAT_143740d50[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143740d50[index];
}
}   // namespace f4m_140701f30

// @f4 0x140701f40
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_140701f50 {
extern "C" {
    extern void* DAT_143740d68[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_2(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143740d68[index];
}
}   // namespace f4m_140701f50

// @f4 0x140701f60
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_140701f70 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_143740d50.
// src: reasoned (name unknown)
class Inner_140701f70 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140701f70 {
    Inner_140701f70* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140701f70 DAT_143740d50[];

struct Object_140701f70 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_140701f70::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_143740d50[a_index].object->Unk01();
}
}   // namespace f4m_140701f70

// @f4 0x140701f80
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_140701f90 {
// BGSProcedureTyped_QExpectedParamTypeName_2: calls virtual function 1 of the object in entry a_index of the table DAT_143740d68.
// src: reasoned (name unknown)
class Inner_140701f90 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140701f90 {
    Inner_140701f90* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140701f90 DAT_143740d68[];

struct Object_140701f90 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_2(uint32_t a_index);
};

void Object_140701f90::BGSProcedureTyped_QExpectedParamTypeName_2(uint32_t a_index)
{
    DAT_143740d68[a_index].object->Unk01();
}
}   // namespace f4m_140701f90

// @f4 0x140701fa0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::QType   bgsprocedure.h:313
namespace f4m_140701fb0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSitParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140701fb0

// @f4 0x140701fb0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::QType   bgsprocedure.h:313
namespace f4m_140701fc0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_2;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSleepParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType_2() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::BGSProcedureTyped_QType_2() const
{
    return BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace f4m_140701fc0

// @f4 0x140701fc0
// BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_140701fd0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureSitSleepExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_140701fd0

// @f4 0x140701fd0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_140701fe0 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140701fe0

// @f4 0x140701fe0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_140701ff0 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];

void* BGSProcedureTyped_QTypeS_2()
{
    return BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace f4m_140701ff0

// @f4 0x140701ff0
// BSTSmartPointerIntrusiveRefCount<PathingRequestFlyLand>::Release   bstsmartpointer.h:428
namespace f4m_140702000 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_140702000

// @f4 0x140702010
// PathingRequestFlyLand::SetLandingRef   pathingrequestflyland.h:108
namespace f4m_140702020 {
struct Object_140702020
{
    void PathingRequestFlyLand_SetLandingRef(const uint32_t& value);

    uint8_t unk00[0x160];
    uint32_t value; // 0x160
};

// Sets the value.
void Object_140702020::PathingRequestFlyLand_SetLandingRef(const uint32_t& value)
{
    this->value = value;
}
}   // namespace f4m_140702020

// @f4 0x140702020
// PathingRequestFlyLand::SetLandingType   pathingrequestflyland.h:136
namespace f4m_140702030 {
struct Obj {
    char m_pad[0x170];
    int m_value;
};

void PathingRequestFlyLand_SetLandingType(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140702030

// @f4 0x142a5f990
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5f9a0 {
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
}   // namespace f4m_142a5f9a0

// @f4 0x142a5f9c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5f9d0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5f9d0

// @f4 0x142a5f9d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5f9e0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a5f9e0

// @f4 0x142a5f9e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a5f9f0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5f9f0

// @f4 0x142a5f9f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5fa00 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5fa00

// @f4 0x142a5fa00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5fa10 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5fa10

// @f4 0x142a5fa10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a5fa20 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a5fa20

// @f4 0x142a5fa20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5fa30 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a5fa30

// @f4 0x142a5fa30
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureActivateParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5fa40 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5fa40

// @f4 0x142a5fa50
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5fa60 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_4);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5fa60

// @f4 0x142a5fa70
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5fa80 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_3();

void init_ProcedureTypeName_3()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a5fa80

// @f4 0x142a5fa90
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5faa0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_4();

void init_ProcedureTypeName_4()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_4);
}
}   // namespace f4m_142a5faa0

// @f4 0x142a5fab0
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fac0 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5fac0

// @f4 0x142a5fad0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fae0 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5fae0

// @f4 0x142a5faf0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fb00 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5fb00

// @f4 0x142a5fb10
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fb20 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5fb20

// @f4 0x142a5fb30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fb40 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5fb40

// @f4 0x142a5fb50
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fb60 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5fb60

// @f4 0x142a5fb70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fb80 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5fb80

// @f4 0x142a5fb90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fba0 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5fba0

// @f4 0x142a5fbb0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fbc0 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5fbc0

// @f4 0x142a5fbd0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fbe0 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5fbe0

// @f4 0x142a5fbf0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fc00 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5fc00

// @f4 0x142a5fc10
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fc20 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5fc20

// @f4 0x142a5fc30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5fc40 {
extern unsigned char BGSTypedItem_TypeName_13[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_13();

void init_TypeName_13()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_13);
    atexit_f(destroy_TypeName_13);
}
}   // namespace f4m_142a5fc40

// @f4 0x142a5fc50
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5fc60 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5fc60

// @f4 0x142a5fc70
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5fc80 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5fc80

// @f4 0x142a5fc90
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5fca0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5fca0

// @f4 0x142a5fca0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5fcb0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5fcb0

// @f4 0x142a5fcc0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5fcd0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5fcd0

// @f4 0x142a5fce0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5fcf0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5fcf0

// @f4 0x142a5fd00
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5fd10 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5fd10

// @f4 0x142a5fd20
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5fd30 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5fd30

// @f4 0x142a5fd40
// `dynamic initializer for 'kProcedureSitParamTypes''   bgsproceduresleep.cpp:59
namespace f4m_142a5fd50 {
extern int DAT_1458cd1b0;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_143740d58;
extern void* DAT_143740d50;
extern void* DAT_1458cd1a8;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();

void* init_kProcedureSitParamTypes()
{
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_143740d58 = 1;
    DAT_143740d50 = &DAT_1458cd1a8;
    return &DAT_1458cd1a8;
}
}   // namespace f4m_142a5fd50

// @f4 0x142a5fd90
// `dynamic initializer for 'kProcedureSleepParamTypes''   bgsproceduresleep.cpp:393
namespace f4m_142a5fda0 {
extern int DAT_1458cd1b0;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_143740d70;
extern void* DAT_143740d68;
extern void* DAT_1458cd1a8;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();

void* init_kProcedureSleepParamTypes()
{
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_143740d70 = 1;
    DAT_143740d68 = &DAT_1458cd1a8;
    return &DAT_1458cd1a8;
}
}   // namespace f4m_142a5fda0

// @f4 0x142a5fde0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5fdf0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05894;
extern float DAT_145a05898;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05894 = fBS2HkScaleSC_f;
	DAT_145a05898 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5fdf0

// @f4 0x142a5fe10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5fe20 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05884;
extern float DAT_145a05888;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05884 = fHk2BSScaleSC;
	DAT_145a05888 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5fe20

// @f4 0x142bbba00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbba10 {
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
}   // namespace f4m_142bbba10

// @f4 0x142bbba60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbba70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbba70

// @f4 0x142bbba70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbba80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbba80

// @f4 0x142bbba80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbba90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbba90

// @f4 0x142bbba90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbbaa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbbaa0

// @f4 0x142bbbaa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbbab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbbab0

// @f4 0x142bbbab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbbac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbbac0

// @f4 0x142bbbac0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureActivateParamTypes>::ProcedureTypeName''
namespace f4m_142bbbad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bbbad0

// @f4 0x142bbbad0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbbae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_4;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_4); }
}   // namespace f4m_142bbbae0

// @f4 0x142bbbae0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::ProcedureTypeName''
namespace f4m_142bbbaf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbbaf0

// @f4 0x142bbbaf0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::ProcedureTypeName''
namespace f4m_142bbbb00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbbb00

// @f4 0x142bbbb00
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbbb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbbb10

// @f4 0x142bbbb10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbbb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbbb20

// @f4 0x142bbbb20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbbb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbbb30

// @f4 0x142bbbb30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbbb40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbbb40

// @f4 0x142bbbb40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbbb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbbb50

// @f4 0x142bbbb50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbb60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbbb60

// @f4 0x142bbbb60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbb70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbbb70

// @f4 0x142bbbb70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbb80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbbb80

// @f4 0x142bbbb80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbb90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbbb90

// @f4 0x142bbbb90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbbba0

// @f4 0x142bbbba0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbbbb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbbbb0

// @f4 0x142bbbbb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbbc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbbbc0

// @f4 0x142bbbbc0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbbd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_13;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_13); }
}   // namespace f4m_142bbbbd0

// @f4 0x142bbbbd0
// `BGSProcedureSit::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureSit''
namespace f4m_142bbbbe0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureSit_f;

void InitSDM_2_destroy_autoRegBGSProcedureSit_2()
{
    autoRegBGSProcedureSit_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbbbe0

// @f4 0x142bbbbe0
// `BGSProcedureSleep::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureSleep''
namespace f4m_142bbbbf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureSleep_f;

void InitSDM_2_destroy_autoRegBGSProcedureSleep_2()
{
    autoRegBGSProcedureSleep_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbbbf0
