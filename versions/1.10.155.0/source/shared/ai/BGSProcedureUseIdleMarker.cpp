#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <math.h>

// @f4 0x140709440
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140709450 {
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
}   // namespace f4m_140709450

// @f4 0x140709490
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407094a0 {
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
}   // namespace f4m_1407094a0

// @f4 0x1407094e0
// BGSProcedureUseIdleMarker::GetNumParamsExpected   bgsprocedureuseidlemarker.cpp:69
namespace f4m_1407094f0 {
// src: RTTI .?AVBGSProcedureUseIdleMarker@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarker {
public:
    virtual uint32_t BGSProcedureUseIdleMarker_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureUseIdleMarker::BGSProcedureUseIdleMarker_GetNumParamsExpected()
{
    return 1;
}
}   // namespace f4m_1407094f0

// @f4 0x1407094f0
// BGSProcedureUseIdleMarker::InitExecState   bgsprocedureuseidlemarker.cpp:84
namespace f4m_140709500 {
// src: PC_PDB_2019 0x140709500
// virtual void BGSProcedureUseIdleMarker::InitExecState(BGSProcessContext& arContext) const
// (Shared/AI/BGSProcedureUseIdleMarker.cpp): when the execution state holds no valid idle marker yet, asks the
// procedure's target parameter (parameter 0) for it; fails the node when there is no target parameter.

// src: PC_PDB_2019 (BSHandleRefObject, reduced: the handle index lives above bit 11 of the count word)
class BSHandleRefObject
{
public:
    void* vtable;           // 00
    uint32_t uiRefCount;    // 08
};

// src: PC_PDB_2019 (HandleManager entry: in-use bit 26, age bits 21-25, next-free index bits 0-20)
struct HandleEntry
{
    uint32_t uiFlags;               // 00
    BSHandleRefObject* pPointer;    // 08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];     // the reference handle table

// src: PC_PDB_2019 (BSUntypedPointerHandle / ObjectRefHandle)
struct ObjectRefHandle
{
    enum
    {
        INDEX_MASK = 0x1fffff,
        AGE_MASK = 0x3e00000,
        ACTIVE_BIT = 26,
        INDEX_SHIFT = 11
    };

    ObjectRefHandle() : uiHandle(0) {}

    bool IsValid() const
    {
        uint32_t index = uiHandle & INDEX_MASK;
        HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        if ((entry.uiFlags & (1 << ACTIVE_BIT)) && !((uiHandle ^ entry.uiFlags) & AGE_MASK))
            return (entry.pPointer->uiRefCount >> INDEX_SHIFT) == index;
        return false;
    }

    uint32_t uiHandle;
};

class Actor;
class TESPackage;

// src: PC_PDB_2019 (BGSProcessParams, reduced)
struct BGSProcessParams
{
    Actor* pActor;          // 00
    void* pPackageData;     // 08
    TESPackage* pPackage;   // 10
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

// Reasoned: the execution state of a use-idle-marker procedure, holding the marker it uses.
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    char unk08[0x18 - 0x08];
    ObjectRefHandle hIdleMarker;    // 18
};

// src: PC_PDB_2019 (BGSProcessContext)
struct BGSProcessContext
{
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: PC_PDB_2019 (BGSProcedureBase::ParameterArray::GetParam, bound under this name)
void* PackageDataArray_GetAt_1406c09e0(void* apArray, unsigned int auiIndex, void* apPackage);

// src: PC_PDB_2019 (IPackageData, reduced: the package data interface the parameter array stores)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// Reasoned: the context a target is evaluated in (the acting actor and its package data).
struct AITargetContext
{
    AITargetContext(Actor* apActor, void* apPackageData) : pActor(apActor), pPackageData(apPackageData) {}

    Actor* pActor;          // 00
    void* pPackageData;     // 08
};

// src: PC_PDB_2019 (IAITarget, reduced; IPackageData sits at +8)
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    // Reasoned: the reference the target resolves to in the given context (virtual slot 4).
    virtual ObjectRefHandle GetTargetRef(const AITargetContext& arContext) const;
};

class IAITarget : public IAITargetBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSProcedureBase, reduced)
class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();

    // src: PC_PDB_2019 (BGSProcedureBase::ParameterArray)
    struct ParameterArray
    {
        IPackageData* GetParam(unsigned int auiIndex, BGSProcessParams& arParams) const
        {
            return (IPackageData*)PackageDataArray_GetAt_1406c09e0((void*)this, auiIndex, arParams.pPackage);
        }
        IPackageData* GetParam(unsigned int auiIndex, TESPackage* apPackage) const
        {
            return (IPackageData*)PackageDataArray_GetAt_1406c09e0((void*)this, auiIndex, apPackage);
        }

        char unk00[0x10];
    };

    template <class T>
    T* GetParam(BGSProcessContext& arContext, unsigned int auiIndex) const
    {
        return static_cast<T*>(Params.GetParam(auiIndex, arContext.rParams.pPackage));
    }

    ParameterArray Params;  // 08
};

// src: PC_PDB_2019 (BGSProcedureUseIdleMarker)
class BGSProcedureUseIdleMarker : public BGSProcedureBase
{
public:
    virtual void InitExecState(BGSProcessContext& arContext) const;
};

void BGSProcedureUseIdleMarker::InitExecState(BGSProcessContext& arContext) const
{
    BGSProcedureUseIdleMarkerExecState& rState = static_cast<BGSProcedureUseIdleMarkerExecState&>(arContext.rExecState);
    if (!rState.hIdleMarker.IsValid()) {
        IAITarget* pTarget = GetParam<IAITarget>(arContext, 0);
        if (pTarget) {
            AITargetContext targContext(arContext.rParams.pActor, arContext.rParams.pPackageData);
            rState.hIdleMarker = pTarget->GetTargetRef(targContext);
        } else {
            arContext.SetNodeFailed();
        }
    }
}
}   // namespace f4m_140709500

// @f4 0x1407095c0
// BGSProcedureUseIdleMarker::InitActorLocation   bgsprocedureuseidlemarker.cpp:115
namespace f4m_1407095d0 {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedureUseIdleMarker_InitActorLocation(void* self, void* keyPtr, void* out)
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
}   // namespace f4m_1407095d0

// @f4 0x140709610
// BGSProcedureUseIdleMarker::Process   bgsprocedureuseidlemarker.cpp:131
namespace f4m_140709620 {
struct HandleObject
{
    const void* const* vtable;  // 00
    uint32_t handleAndRefCount;  // 08
};

struct HandleEntry
{
    uint32_t state;  // 00
    HandleObject* object;  // 08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

// True when the handle's slot is in use, its age bits agree and the slot's object points back at it.
inline bool IsHandleValid(const uint32_t& handle)
{
    uint32_t index = handle & 0x1fffff;
    HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
    uint32_t state = entry.state;
    if ((state & 0x4000000) && ((handle ^ state) & 0x3e00000) == 0)
        return (entry.object->handleAndRefCount >> 11) == index;
    return false;
}

struct UseIdleMarkerExecState
{
    const void* const* vtable;  // 00
    void* unk08;  // 08
    uint32_t unk10;  // 10
    uint32_t unk14;  // 14
    uint32_t markerHandle;  // 18
};

struct ProcedureContext
{
    void* actor;  // 00
    UseIdleMarkerExecState* state;  // 08
    bool failed;  // 10
};

void BGSProcedureUseIdleMarkerExecState_Process(UseIdleMarkerExecState* state, ProcedureContext* context);
void BGSProcessContext_SetNodeFailed(ProcedureContext* context);

class BGSProcedureUseIdleMarker  // src: RTTI
{
public:
    virtual ~BGSProcedureUseIdleMarker();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void BGSProcedureUseIdleMarker_InitExecState(ProcedureContext* context);
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void BGSProcedureUseIdleMarker_Process(ProcedureContext* context);
};

// Uses the idle marker once its handle is valid (refreshing it once if needed), otherwise marks the procedure failed.
void BGSProcedureUseIdleMarker::BGSProcedureUseIdleMarker_Process(ProcedureContext* context)
{
    UseIdleMarkerExecState* state = context->state;
    if (IsHandleValid(state->markerHandle))
    {
        BGSProcedureUseIdleMarkerExecState_Process(state, context);
        return;
    }
    BGSProcedureUseIdleMarker_InitExecState(context);
    if (IsHandleValid(state->markerHandle))
        BGSProcedureUseIdleMarkerExecState_Process(state, context);
    else
        BGSProcessContext_SetNodeFailed(context);
}
}   // namespace f4m_140709620

// @f4 0x1407096f0
// BGSProcedureUseIdleMarker::InitSDM   bgsprocedureuseidlemarker.cpp:74
namespace f4m_140709700 {
class BGSProcedureUseIdleMarker; // src: RTTI
class IProcedure;                // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>
    ProcedureUseIdleMarkerCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureUseIdleMarker_f;
extern "C" uint32_t      DAT_145a059c8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureUseIdleMarker();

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

void RegisterProcedureUseIdleMarkerFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "UseIdleMarker" );

    if ( ( DAT_145a059c8 & 1 ) == 0 )
    {
        DAT_145a059c8 |= 1;
        void* self = new ( &autoRegBGSProcedureUseIdleMarker_f )
            AutoRegisterFactory<ProcedureUseIdleMarkerCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureUseIdleMarker_f )
            AutoRegisterCreator<BGSProcedureUseIdleMarker, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureUseIdleMarker );
    }
}
}   // namespace f4m_140709700

// @f4 0x140709890
// BGSProcedureUseIdleMarkerExecState::Init   bgsprocedureuseidlemarker.cpp:607
namespace f4m_1407098a0 {
class BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(int aiFlags);
    volatile long uiRefCount;
};

template <class T> struct BSTSmartPointer
{
    void reset()
    {
        if (pObject)
        {
            T* pOld = pObject;
            pObject = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                pOld->DeleteThis(1);
        }
    }
    T* pObject;
};

struct ObjectHandle { uint32_t uiHandle; };

class BGSProcedureUseIdleMarkerExecState
{
public:
    void Init(const ObjectHandle& ahTarget, bool abSkipMovement);

    char pad0[0x10];
    bool bInitialized;
    char pad11[7];
    ObjectHandle hTarget;
    uint32_t pad1c;
    struct MarkerRef
    {
        void* pMarker;
        int32_t iIndex;
        void Clear() { iIndex = -1; pMarker = 0; }
    } kMarker;
    BSTSmartPointer<BSIntrusiveRefCounted> spIdle;
    uint32_t pad38;
    uint32_t uiState;
    bool bSkipMovement;
};

// src: PC_PDB_2019 0x1407098a0
void BGSProcedureUseIdleMarkerExecState::Init(const ObjectHandle& ahTarget, bool abSkipMovement)
{
    bInitialized = true;
    hTarget = ahTarget;
    kMarker.Clear();
    spIdle.reset();
    uiState = 0;
    bSkipMovement = abSkipMovement;
}
}   // namespace f4m_1407098a0

// @f4 0x140709900
// BGSProcedureUseIdleMarkerExecState::~BGSProcedureUseIdleMarkerExecState   bgsprocedureuseidlemarker.cpp:639
namespace f4m_140709910 {
uint64_t TESObjectREFR_Events_UnregisterForPickNewIdleEvent(uint64_t);
class DispatchInterface140709910_42 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cf9bf8[];
extern unsigned char DAT_142cf9c48[];
extern unsigned char DAT_142c4a1e8[];
extern unsigned char DAT_142c49808[];

uint64_t BGSProcedureUseIdleMarkerExecState_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cf9bf8);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = reinterpret_cast<uintptr_t>(DAT_142cf9c48);
    TESObjectREFR_Events_UnregisterForPickNewIdleEvent((arg1 + 8));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142c4a1e8);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
        return reinterpret_cast<uintptr_t>(DAT_142c49808);
    }
    const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue5 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142c4a1e8);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
        return reinterpret_cast<uintptr_t>(DAT_142c49808);
    }
    reinterpret_cast<DispatchInterface140709910_42*>(value4)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142c4a1e8);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
    return reinterpret_cast<uintptr_t>(DAT_142c49808);
}
}   // namespace f4m_140709910

// @f4 0x140709970
// BGSProcedureUseIdleMarkerExecState::Process   bgsprocedureuseidlemarker.cpp:166
namespace f4m_140709980 {
template <uint32_t Bits, uint32_t Age>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};

class Actor : public TESObjectREFR
{
public:
    char pad00[0x300];
    void* process;                      // 0x300
};

class BGSProcessParams
{
public:
    Actor* actor;                       // 0x00
};

class BGSProcessContext
{
public:
    BGSProcessParams* params;           // 0x00
};

class BGSProcedureUseIdleMarkerExecState;
int Actor_GetProcessLevel(Actor* actor) throw();
void BGSProcedureUseIdleMarkerExecState_ProcessHigh(BGSProcedureUseIdleMarkerExecState* self, BGSProcessContext& context);   // ProcessHigh
void BGSProcedureUseIdleMarkerExecState_ProcessLow(BGSProcedureUseIdleMarkerExecState* self, BGSProcessContext& context);   // ProcessLow

class BGSProcedureUseIdleMarkerExecState
{
public:
    char pad00[0x14];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;   // 0x14

    // src: PC_PDB_2019 0x140709980
    void Process(BGSProcessContext& arContext);
};

void BGSProcedureUseIdleMarkerExecState::Process(BGSProcessContext& arContext)
{
    Actor* actor = arContext.params->actor;
    hActorRef = actor->GetHandle();
    if (actor->process)
    {
        switch (Actor_GetProcessLevel(actor))
        {
        case 0:
        case 1:
            BGSProcedureUseIdleMarkerExecState_ProcessHigh(this, arContext);
            break;
        case 2:
        case 3:
            BGSProcedureUseIdleMarkerExecState_ProcessLow(this, arContext);
            break;
        }
    }
}
}   // namespace f4m_140709980

// @f4 0x140709a00
// BGSProcedureUseIdleMarkerExecState::CleanUp   bgsprocedureuseidlemarker.cpp:621
namespace f4m_140709a10 {
extern "C" void AIProcess_StopCurrentIdle(void* self, void* obj, uint32_t flags, uint8_t flag);
extern "C" void AIProcess_SetIdleTarget(void* self, uint32_t* value);
extern "C" uint32_t BSUntypedPointerHandle_hNull;

extern "C" void BGSProcedureUseIdleMarkerExecState_CleanUp(void* self, void** objPtr)
{
    void* obj = *objPtr;
    void* handle = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300);
    if (handle != nullptr) {
        AIProcess_StopCurrentIdle(handle, obj, 0, 1);
        uint32_t value = BSUntypedPointerHandle_hNull;
        handle = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300);
        AIProcess_SetIdleTarget(handle, &value);
    }
}
}   // namespace f4m_140709a10

// @f4 0x140709a50
// BGSProcedureUseIdleMarkerExecState::RecycleChildren   bgsprocedureuseidlemarker.cpp:679
namespace f4m_140709a60 {
// src: RTTI .?AVBGSProcedureUseIdleMarkerExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarkerExecState {
public:
    virtual void BGSProcedureUseIdleMarkerExecState_RecycleChildren();  // vtable slot 2
    virtual void BGSProcedureUseIdleMarkerExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureUseIdleMarkerExecState::BGSProcedureUseIdleMarkerExecState_RecycleChildren()
{
}
}   // namespace f4m_140709a60

// @f4 0x140709a60
// BGSProcedureUseIdleMarkerExecState::ProcessEvent   bgsprocedureuseidlemarker.cpp:649
namespace f4m_140709a70 {
struct HandleRef_140709a70
{
    virtual void V0();
    virtual void DeleteThis();
    long refCount;

    void Release() throw()
    {
        if (!(_InterlockedDecrement(&refCount) & 0x3ff))
            DeleteThis();
    }
};

struct Process_140709a70
{
    char pad00[0xd0];
    float delay;            // 0xd0
};

struct Reference_140709a70
{
    char pad00[0x1a];
    uint8_t formType;       // 0x1a
    char pad1b[0x20 - 0x1b];
    HandleRef_140709a70 handle;     // 0x20
    char pad30[0xe0 - 0x30];
    Process_140709a70* process;     // 0xe0
};

struct RefPtr_140709a70
{
    RefPtr_140709a70() throw() : ptr(0) {}
    ~RefPtr_140709a70() throw()
    {
        if (ptr)
            ptr->handle.Release();
    }
    Reference_140709a70* ptr;
};

bool __declspec(noalias) BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, RefPtr_140709a70* out) throw();

extern "C" float DAT_142c4b1f4;
extern "C" float AITimer_fTimer;     // current game time
extern "C" float DAT_142c4b1f0;
extern "C" float DAT_102c8ab24;

struct Event_140709a70
{
    Reference_140709a70* ref;
};

class IExecState_140709a70
{
public:
    virtual void V0();
    virtual int BGSProcedureUseIdleMarkerExecState_ProcessEvent(Event_140709a70* ev, void* __formal);
};

// src: PC_PDB_2019 0x140709a70
class BGSProcedureUseIdleMarkerExecState : public IExecState_140709a70
{
public:
    virtual int BGSProcedureUseIdleMarkerExecState_ProcessEvent(Event_140709a70* ev, void* __formal);

    uint32_t pad08;
    uint32_t markerHandle;      // 0x0c
    uint32_t actorHandle;       // 0x10
    uint32_t pad14;
    uint64_t pending;           // 0x18
    char pad20[0x10];
    float nextTime;             // 0x30
};

int BGSProcedureUseIdleMarkerExecState::BGSProcedureUseIdleMarkerExecState_ProcessEvent(Event_140709a70* ev, void* __formal)
{
    RefPtr_140709a70 marker;
    BSPointerHandleManagerInterface_GetSmartPointer(&markerHandle, &marker);
    Reference_140709a70* markerRef = marker.ptr;
    if (markerRef)
    {
        if (markerRef == ev->ref)
        {
            RefPtr_140709a70 actor;
            BSPointerHandleManagerInterface_GetSmartPointer(&actorHandle, &actor);
            float gameTime;
                    if (actor.ptr && nextTime > DAT_142c4b1f4 && !(nextTime - (gameTime = _mm_cvtss_f32(_mm_load_ss(&AITimer_fTimer))) > 0.0f))
            {
                Reference_140709a70* furniture = markerRef->formType == 0x41 ? markerRef : 0;
                if (furniture)
                {
                    float delay = actor.ptr->process ? actor.ptr->process->delay : 0.0f;
                    std::atomic_signal_fence(std::memory_order_seq_cst);
                    nextTime = (delay > 0.0f ? delay : DAT_142c4b1f0) + gameTime;
                }
            }
            pending = 0;
        }
    }
    return 0;
}
}   // namespace f4m_140709a70

// @f4 0x140709b80
// BGSProcedureUseIdleMarkerExecState::SaveGame   bgsprocedureuseidlemarker.cpp:550
namespace f4m_140709b90 {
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

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: RTTI (TESIdleForm)
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<TESPickNewIdleEvent>)
class TESPickNewIdleEventSink
{
public:
    virtual ~TESPickNewIdleEventSink();
};

// src: PC_PDB_2019 (BGSProcedureUseIdleMarkerExecState)
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState, public TESPickNewIdleEventSink
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    bool bNewPackage;                                           // 10
    ObjectRefHandle hActorRef;                                  // 14
    ObjectRefHandle hTarget;                                    // 18
    TESIdleForm* pCurrentIdle;                                  // 20
    int32_t iPackageIdleNumber;                                 // 28
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 30
    AITimeStamp AllowIdleTimer;                                 // 38
    int32_t PathingFailedCounter;                               // 3c
    bool bSkipMovement;                                         // 40
};

// src: PC_PDB_2019 0x140709b90
void BGSProcedureUseIdleMarkerExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    apSaveGameBuffer->Write(bNewPackage);
    ObjectRefPointer target = LookupRef(hTarget);
    apSaveGameBuffer->SaveFormID(target.m_pointer, 0);
    if (target.m_pointer)
        target.m_pointer->DecRefHandle();
    apSaveGameBuffer->SaveFormID(pCurrentIdle, 0);
    apSaveGameBuffer->Write(iPackageIdleNumber);
    AllowIdleTimer.SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(bSkipMovement);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_140709b90

// @f4 0x140709cf0
// BGSProcedureUseIdleMarkerExecState::LoadGame   bgsprocedureuseidlemarker.cpp:567
namespace f4m_140709d00 {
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
    bool LoadFormID(uint32_t& formID);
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

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (TESIdleForm)
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<TESPickNewIdleEvent>)
class TESPickNewIdleEventSink
{
public:
    virtual ~TESPickNewIdleEventSink();
};

// src: PC_PDB_2019 (BGSProcedureUseIdleMarkerExecState)
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState, public TESPickNewIdleEventSink
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    bool bNewPackage;                                           // 10
    BSPointerHandle<TESObjectREFR> hActorRef;                   // 14
    BSPointerHandle<TESObjectREFR> hTarget;                     // 18
    TESIdleForm* pCurrentIdle;                                  // 20
    int32_t iPackageIdleNumber;                                 // 28
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 30
    AITimeStamp AllowIdleTimer;                                 // 38
    int32_t PathingFailedCounter;                               // 3c
    bool bSkipMovement;                                         // 40
};

// src: PC_PDB_2019 0x140709d00
void BGSProcedureUseIdleMarkerExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    apLoadGameBuffer->LoadDataEndian(&bNewPackage, sizeof(bNewPackage), sizeof(bNewPackage));
    apLoadGameBuffer->LoadFormID(hTarget);
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pCurrentIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(formID));
    apLoadGameBuffer->LoadDataEndian(&iPackageIdleNumber, sizeof(iPackageIdleNumber), sizeof(iPackageIdleNumber));
    AllowIdleTimer.LoadGame(apLoadGameBuffer);
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spPathRequest = sprequest;
    apLoadGameBuffer->LoadDataEndian(&bSkipMovement, sizeof(bSkipMovement), sizeof(bSkipMovement));
    PathingFailedCounter = 0;
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace f4m_140709d00

// @f4 0x140709e30
// BGSProcedureUseIdleMarkerExecState::InitLoadGame   bgsprocedureuseidlemarker.cpp:587
namespace f4m_140709e40 {
// src: RTTI .?AVBGSProcedureUseIdleMarkerExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarkerExecState {
public:
    virtual void BGSProcedureUseIdleMarkerExecState_RecycleChildren();  // vtable slot 2
    virtual void BGSProcedureUseIdleMarkerExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureUseIdleMarkerExecState::BGSProcedureUseIdleMarkerExecState_InitLoadGame()
{
}
}   // namespace f4m_140709e40

// @f4 0x140709e40
// BGSProcedureUseIdleMarkerExecState::ProcessHigh   bgsprocedureuseidlemarker.cpp:198
namespace f4m_140709e50 {
class Actor;
class TESObjectREFR;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
template<unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Base> class BSPointerHandle : public Base {
public:
    BSPointerHandle() throw() { this->value = 0; }
    BSPointerHandle(const BSPointerHandle& other) throw() { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESForm {
public:
    virtual ~TESForm() throw();
    char formData[8];
    unsigned formFlags, formID;
    char formState[2];
    unsigned char formType;
    char formEnd[5];
};
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xe0 - 0x30];
    TESBoundObject* pObjectReference;       // 0xe0
};

template <class T> class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    ~NiPointer() throw() { if (ptr) ptr->DecRefCount(); }
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

struct BSTSmartPointerIntrusiveRefCount;
class BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(unsigned int auiFlags) throw();
    long refCount;
};
class BSPathingSolution : public BSIntrusiveRefCounted {};
class PathingRequest : public BSIntrusiveRefCounted {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
    void Reset() throw() {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
    }
};

class AIProcess {
public:
    void SetTarget(Actor* apActor, ObjectHandle ahRef) throw();
};

class Actor : public TESObjectREFR {
public:
    char actorData[0x2d0 - 0xe8];
    unsigned uiFlags2d0;                    // 0x2d0
    char pad2d4[0x300 - 0x2d4];
    AIProcess* currentProcess;              // 0x300
};

extern bool Actor_GetCurrentPathingRequest(const Actor* self, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspRetPathingSolution) throw();
extern bool Actor_DidPathingFail(const Actor* self) throw();
extern bool Actor_IsPathing(const Actor* self) throw();
extern bool Actor_IsPathingComplete(const Actor* self) throw();

class BGSProcessContext {
public:
    struct Data { Actor* pActor; }* pData;
    void SetNodeFailed() throw();
};

class AITimeStamp { public: float fTime; };
class TESIdleForm;

class BGSProcedureUseIdleMarkerExecState {
public:
    void* vtbl;
    void* sinkVtbl;
    bool bNewPackage;                       // 0x10
    ObjectHandle hActorRef;                 // 0x14
    ObjectHandle hTarget;                   // 0x18
    TESIdleForm* pCurrentIdle;              // 0x20
    int iPackageIdleNumber;                 // 0x28
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x30
    AITimeStamp AllowIdleTimer;             // 0x38
    int PathingFailedCounter;               // 0x3c
    bool bSkipMovement;                     // 0x40
protected:
    void ProcessHigh(BGSProcessContext& arContext);
    void UpdateAtTarget(BGSProcessContext& arContext) throw();
    void UpdateMovingToTarget(BGSProcessContext& arContext) throw();
    void StartMoving(BGSProcessContext& arContext) throw();
};

// src: PC_PDB_2019 0x140709e50
void BGSProcedureUseIdleMarkerExecState::ProcessHigh(BGSProcessContext& arContext)
{
    Actor* pActor = arContext.pData->pActor;
    pActor->uiFlags2d0 &= ~0x400000u;
    if (bNewPackage)
        bNewPackage = false;
    AIProcess* pProcess = pActor->currentProcess;
    if (!pProcess) {
        arContext.SetNodeFailed();
        return;
    }
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget.ptr && sptarget.ptr->pObjectReference && sptarget.ptr->pObjectReference->formType == 0x31) {
        pProcess->SetTarget(pActor, hTarget);
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spactorCurrentRequest;
        Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest);
        if ((void*)spPathRequest.ptr != (void*)spactorCurrentRequest.ptr)
            spPathRequest.Reset();
        if (spPathRequest.ptr && Actor_DidPathingFail(pActor) && PathingFailedCounter < 60) {
            ++PathingFailedCounter;
            arContext.SetNodeFailed();
        } else {
            PathingFailedCounter = 0;
            if (bSkipMovement)
                UpdateAtTarget(arContext);
            else if (spPathRequest.ptr) {
                if (Actor_IsPathing(pActor))
                    UpdateMovingToTarget(arContext);
                else if (Actor_IsPathingComplete(pActor))
                    UpdateAtTarget(arContext);
                else
                    StartMoving(arContext);
            } else
                StartMoving(arContext);
        }
    } else
        arContext.SetNodeFailed();
}
}   // namespace f4m_140709e50

// @f4 0x14070aa90
// <lambda_dfe311b78aff9af568e861c5e699a15b>::operator()   aiprocess.h:1380
namespace f4m_14070aaa0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_dfe311b7_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14070aaa0

// @f4 0x14070aac0
// <lambda_6dba9fb1a5d08068a242f755397cc757>::operator()   aiprocess.h:1395
namespace f4m_14070aad0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_6dba9fb1_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14070aad0

// @f4 0x14070aae0
// UnitTestBGSProcedureUseIdleMarker   bgsprocedureuseidlemarker.cpp:686
namespace f4m_14070aaf0 {
struct BSFixedString_14070aaf0 {
    const char* data;
};

struct _Obj_14070aaf0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_14070aaf0 {
    void** vtbl;
    _Obj_14070aaf0* GetObj() {
        typedef _Obj_14070aaf0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_14070aaf0 {
    const char* key;
    _Val_14070aaf0* val;
    _Entry_14070aaf0* next;
};

extern "C" {
    extern BSFixedString_14070aaf0 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_14070aaf0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_14070aaf0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_14070aaf0* entries;

    _Entry_14070aaf0* Find(uint32_t h, const BSFixedString_14070aaf0& key) {
        _Entry_14070aaf0* res = 0;
        if (entries) {
            _Entry_14070aaf0* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_14070aaf0* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_14070aaf0() {
    _Table_14070aaf0* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_14070aaf0& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_14070aaf0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_14070aaf0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_14070aaf0

// @f4 0x14070aba0
// <lambda_fe16c2acdfbb9deaf9574d30c1624446>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14070abb0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_fe16c2ac_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14070abb0

// @f4 0x14070ac20
// <lambda_57df57c82811e6de79025bd0ef5b7b52>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14070ac30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_57df57c8_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14070ac30

// @f4 0x14070acd0
// <lambda_fdd39f857ffccf547327c3a01a6fed85>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14070ace0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14070ace0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14070ace0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14070ace0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry14070ace0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_fdd39f85_op_call(void* context, Entry14070ace0** item)
{
    EntryManager14070ace0* manager = DAT_1438ccfd0;
    Entry14070ace0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14070ace0

// @f4 0x14070ad20
// <lambda_fdd39f857ffccf547327c3a01a6fed85>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14070ad30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fdd39f85(ManagedObject* const& object)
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
}   // namespace f4m_14070ad30

// @f4 0x14070ada0
// <lambda_8f6aa29f2d1c50cf47a6c6a714d86fa4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14070adb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8f6aa29f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14070adb0

// @f4 0x14070adc0
// <lambda_8f6aa29f2d1c50cf47a6c6a714d86fa4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14070add0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_8f6aa29f(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14070add0

// @f4 0x14070ae10
// <lambda_f1740ad7860f4203c37cbb50bacc1e07>::operator()   aiprocess.h:1441
namespace f4m_14070ae20 {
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
int lambda_f1740ad7_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14070ae20

// @f4 0x14070ae50
// <lambda_dd72e9b44316d8cb29487a85b03ab453>::operator()   aiprocess.h:1453
namespace f4m_14070ae60 {
void BSTArray_Add_2(void* apArg1);

int lambda_dd72e9b4_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14070ae60

// @f4 0x14070ae90
// <lambda_af51ae248d9d4b86d7f25c7fa3d15b98>::operator()   aiprocess.h:1441
namespace f4m_14070aea0 {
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
int lambda_af51ae24_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14070aea0

// @f4 0x14070aec0
// BGSLoadGameBuffer::LoadFormID<TESIdleForm>   bgsloadgamebuffer.h:123
namespace f4m_14070aed0 {
class TESIdleForm : public TESForm
{
public:
	virtual ~TESIdleForm();
};

bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

bool BGSLoadGameBuffer_LoadFormID_2(void* a_stream, TESIdleForm** a_spell)
{
	uint32_t formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
	*a_spell = dynamic_cast<TESIdleForm*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace f4m_14070aed0

// @f4 0x14070af20
// AutoRegisterCreator<BGSProcedureUseIdleMarker,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureUseIdleMarker,BSTCreateFactoryManager<BSFixedString,IProcedure,25   bstcreatefactory.h:124
namespace f4m_14070af30 {
class BGSProcedureUseIdleMarker;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_14070af30

// @f4 0x14070af70
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker,IPr   bstfactory.h:205
namespace f4m_14070af80 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf9c80;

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
    object->vtable = &DAT_142cf9c80;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_14070af80

// @f4 0x14070afc0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>
namespace f4m_14070afd0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUseIdleMarkerParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_14070afd0 {
    ParamArray_14070afd0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_14070afd0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_14070afd0 {
    ParamList_14070afd0() { flag = false; }

    ParamArray_14070afd0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_14070afd0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::BGSProcedureTyped();
}   // namespace f4m_14070afd0

// @f4 0x14070b020
// BSScrapArray<TESIdleForm *>::BSScrapArray<TESIdleForm *>   bsscraparray.inl:48
namespace f4m_14070b030 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14070b030

// @f4 0x14070b040
// BSTArray<TESIdleForm *,BSScrapArrayAllocator>::BSTArray<TESIdleForm *,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_14070b050 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

// Stand-in for the array base; its default constructor is BSTArrayBase_ctor (listed in BSTArray.h).
class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

bool BSTArrayBase_InitialReserve(ArrayBase_FUN_141b10d00* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

class ScrapArray_14070b050 : public BSScrapArrayAllocator
{
public:
    ScrapArray_14070b050(uint32_t a, uint32_t count);

    ArrayBase_FUN_141b10d00 base;   // 0x18
};

ScrapArray_14070b050::ScrapArray_14070b050(uint32_t a, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    if (BSTArrayBase_InitialReserve(&base, functor, a > count ? a : count, 8) && count)
        base.size = count;
}
}   // namespace f4m_14070b050

// @f4 0x14070b0e0
// BGSProcedureUseIdleMarker::BGSProcedureUseIdleMarker   bgsprocedureuseidlemarker.h:59
namespace f4m_14070b0f0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureUseIdleMarker)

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
class BGSProcedureUseIdleMarker : public BGSProcedureBase
{
public:
    BGSProcedureUseIdleMarker();
};

BGSProcedureUseIdleMarker::BGSProcedureUseIdleMarker()
{
}
}   // namespace f4m_14070b0f0

// @f4 0x14070b170
// BSScrapArray<TESIdleForm *>::~BSScrapArray<TESIdleForm *>
namespace f4m_14070b180 {
struct TESIdleForm;  // TESIdleForm
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESIdleForm*, BSScrapArrayAllocator>
struct TESIdleFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESIdleFormPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14070b180

// @f4 0x14070b1a0
// BSTArray<TESIdleForm *,BSScrapArrayAllocator>::~BSTArray<TESIdleForm *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14070b1b0 {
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
}   // namespace f4m_14070b1b0

// @f4 0x14070b210
// AutoRegisterCreator<BGSProcedureUseIdleMarker,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_14070b220 {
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
//   AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureUseIdleMarker_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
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
}   // namespace f4m_14070b220

// @f4 0x14070b260
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_14070b270 {
class IProcedure;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Creator base for IProcedure factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterFactory_scalar_deleting_destructor(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<IProcedure>;
}   // namespace f4m_14070b270

// @f4 0x14070b2b0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::`scalar deleting destructor'
namespace f4m_14070b2c0 {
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
}   // namespace f4m_14070b2c0

// @f4 0x14070b310
// BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_14070b320 {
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
}   // namespace f4m_14070b320

// @f4 0x14070b360
// BSTDerivedCreator<BGSProcedureUseIdleMarker,IProcedure>::`scalar deleting destructor'
namespace f4m_14070b370 {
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
void* BSTDerivedCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_14070b370

// @f4 0x14070b3b0
// BGSProcedureUseIdleMarker::`scalar deleting destructor'
namespace f4m_14070b3c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureUseIdleMarker, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureUseIdleMarker
{
public:
	virtual ~BGSProcedureUseIdleMarker() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureUseIdleMarker_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureUseIdleMarker::BGSProcedureUseIdleMarker_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureUseIdleMarker::~BGSProcedureUseIdleMarker();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14070b3c0

// @f4 0x14070b410
// BGSProcedureUseIdleMarkerExecState::`scalar deleting destructor'
namespace f4m_14070b420 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x20];
    Object3* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142c4a1e8[];
extern unsigned char DAT_142cf9bf8[];
extern unsigned char DAT_142cf9c48[];
extern unsigned char DAT_1438cc980[];
void* TESObjectREFR_Events_UnregisterForPickNewIdleEvent(Object2*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureUseIdleMarkerExecState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cf9bf8;
    Object2* sub = (Object2*)&apArg1->m8;
    sub->m0 = DAT_142cf9c48;
    TESObjectREFR_Events_UnregisterForPickNewIdleEvent(sub, apArg2);
    if (apArg1->m30 != 0)
    {
        Object3* value3 = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    apArg1->m8 = DAT_142c4a1e8;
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
}   // namespace f4m_14070b420

// @f4 0x14070b4c0
// BSAngleWrap   movementdefines.h:279
namespace f4m_14070b4d0 {
// src: PC_PDB_2019 0x14070b4d0
float BSAngleWrap(float angle)
{
    if (angle > 3.1415927f) {
        return fmodf(angle - -3.1415927f, 6.2831855f) - 3.1415927f;
    } else if (!(angle >= -3.1415927f)) {
        return fmodf(angle - -3.1415927f, 6.2831855f) + 3.1415927f;
    }
    return angle;
}
}   // namespace f4m_14070b4d0

// @f4 0x14070b590
// BSTArray<TESIdleForm *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14070b5a0 {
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
}   // namespace f4m_14070b5a0

// @f4 0x14070b670
// BSTDerivedCreator<BGSProcedureUseIdleMarker,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_14070b680 {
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
}   // namespace f4m_14070b680
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x14070b690
// BSTArray<TESIdleForm *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14070b6a0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14070b6a0

// @f4 0x14070b6a0
// BGSIdleCollection::GetDoOnce   bgsidlecollection.h:100
namespace f4m_14070b6b0 {
struct Object_14070b6b0
{
    uint32_t BGSIdleCollection_GetDoOnce() const;

    uint8_t unk00[0x8];
    uint8_t unkBits : 2; // 0x08
    uint8_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t Object_14070b6b0::BGSIdleCollection_GetDoOnce() const
{
    return flag;
}
}   // namespace f4m_14070b6b0

// @f4 0x14070b6b0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_14070b6c0 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143741770[];

unsigned char BGSProcedureTyped_GetParamRequired(void* apThis, unsigned int auiIndex)
{
	return DAT_143741770[auiIndex].ucValue;
}
}   // namespace f4m_14070b6c0

// @f4 0x14070b6d0
// BSTArray<TESIdleForm *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14070b6e0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14070b6e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14070b6e0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14070b6e0

// @f4 0x14070b710
// BSTArray<TESIdleForm *,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_14070b720 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_14070b720

// @f4 0x14070b780
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_14070b790 {
extern "C" {
    extern void* kProcedureUseIdleMarkerParamTypes_f[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamName(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureUseIdleMarkerParamTypes_f[index];
}
}   // namespace f4m_14070b790

// @f4 0x14070b7a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_14070b7b0 {
extern "C" {
    extern void* DAT_143741768[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143741768[index];
}
}   // namespace f4m_14070b7b0

// @f4 0x14070b7c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_14070b7d0 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_143741768.
// src: reasoned (name unknown)
class Inner_14070b7d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_14070b7d0 {
    Inner_14070b7d0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_14070b7d0 DAT_143741768[];

struct Object_14070b7d0 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_14070b7d0::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_143741768[a_index].object->Unk01();
}
}   // namespace f4m_14070b7d0

// @f4 0x14070b7e0
// BGSIdleCollection::QTimerCheckForIdle   bgsidlecollection.h:105
namespace f4m_14070b7f0 {
struct Self14070b7f0 {
    void* f000; void* f008; void* f010;
    float value;
};

// src: reasoned - field accessor at offset 0x18
float BGSIdleCollection_QTimerCheckForIdle(Self14070b7f0* self)
{
    return self->value;
}
}   // namespace f4m_14070b7f0

// @f4 0x14070b7f0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::QType   bgsprocedure.h:313
namespace f4m_14070b800 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUseIdleMarkerParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_14070b800

// @f4 0x14070b800
// BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_14070b810 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureUseIdleMarkerExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_14070b810

// @f4 0x142a60740
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a60750 {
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
}   // namespace f4m_142a60750

// @f4 0x142a60770
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a60780 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a60780

// @f4 0x142a60780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a60790 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a60790

// @f4 0x142a60790
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a607a0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a607a0

// @f4 0x142a607a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a607b0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a607b0

// @f4 0x142a607b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a607c0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a607c0

// @f4 0x142a607c0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a607d0 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_2);
    return atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a607d0

// @f4 0x142a607e0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a607f0 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    return atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a607f0

// @f4 0x142a60800
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60810 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_2;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    return atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a60810

// @f4 0x142a60820
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60830 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_3;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_2()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    return atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a60830

// @f4 0x142a60840
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60850 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_4;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_3();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_3()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    return atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a60850

// @f4 0x142a60860
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60870 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_5;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_4();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_4()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    return atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a60870

// @f4 0x142a60880
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60890 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_6;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_5();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_5()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_6);
    return atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a60890

// @f4 0x142a608a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a608b0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_7;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_6();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_6()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    return atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a608b0

// @f4 0x142a608c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a608d0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_8;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_7();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_7()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    return atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a608d0

// @f4 0x142a608e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a608f0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_9;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_8();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_8()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_9);
    return atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a608f0

// @f4 0x142a60900
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60910 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_10;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_9();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_9()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_10);
    return atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a60910

// @f4 0x142a60920
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60930 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_11;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_10();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_10()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_11);
    return atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a60930

// @f4 0x142a60940
// `dynamic initializer for 'BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60950 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_11();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_11()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    return atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a60950

// @f4 0x142a60960
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a60970 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a60970

// @f4 0x142a60980
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a60990 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a60990

// @f4 0x142a609a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a609b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a609b0

// @f4 0x142a609b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a609c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a609c0

// @f4 0x142a609d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a609e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a609e0

// @f4 0x142a609f0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a60a00 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a60a00

// @f4 0x142a60a10
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a60a20 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a60a20

// @f4 0x142a60a30
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a60a40 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a60a40

// @f4 0x142a60a50
// `dynamic initializer for 'kProcedureUseIdleMarkerParamTypes''   bgsprocedureuseidlemarker.cpp:65
namespace f4m_142a60a60 {
extern int DAT_1458cd1b0;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_143741770;
extern void* DAT_143741768;
extern void* DAT_1458cd1a8;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();

void* init_kProcedureUseIdleMarkerParamTypes()
{
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_143741770 = 1;
    DAT_143741768 = &DAT_1458cd1a8;
    return &DAT_1458cd1a8;
}
}   // namespace f4m_142a60a60

// @f4 0x142a60aa0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a60ab0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a059b4;
extern float DAT_145a059b8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a059b4 = fBS2HkScaleSC_f;
    DAT_145a059b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a60ab0

// @f4 0x142a60ad0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a60ae0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a059a4;
extern float DAT_145a059a8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a059a4 = fHk2BSScaleSC;
    DAT_145a059a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a60ae0

// @f4 0x142bbbed0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbbee0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142bbbee0

// @f4 0x142bbbf30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbbf40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbbf40

// @f4 0x142bbbf40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbbf50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbbf50

// @f4 0x142bbbf50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbbf60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbbf60

// @f4 0x142bbbf60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbbf70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbbf70

// @f4 0x142bbbf70
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbbf80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbbf80

// @f4 0x142bbbf80
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName''
namespace f4m_142bbbf90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbbf90

// @f4 0x142bbbf90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbbfa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbbfa0

// @f4 0x142bbbfa0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbbfb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbbfb0

// @f4 0x142bbbfb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbfc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbbfc0

// @f4 0x142bbbfc0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbfd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbbfd0

// @f4 0x142bbbfd0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbbfe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbbfe0

// @f4 0x142bbbfe0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbbff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbbff0

// @f4 0x142bbbff0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbc000

// @f4 0x142bbc000
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbc010

// @f4 0x142bbc010
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbc020

// @f4 0x142bbc020
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbc030

// @f4 0x142bbc030
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbc040

// @f4 0x142bbc040
// `BGSProcedureUseIdleMarker::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureUseIdleMarker''
namespace f4m_142bbc050 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureUseIdleMarker_f;

void InitSDM_2_destroy_autoRegBGSProcedureUseIdleMarker_2()
{
    autoRegBGSProcedureUseIdleMarker_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbc050
