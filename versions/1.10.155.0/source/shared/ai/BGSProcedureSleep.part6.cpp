#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "Actor.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <stdint.h>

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

// @f4 0x142bbbb00
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbbb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbbb10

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
