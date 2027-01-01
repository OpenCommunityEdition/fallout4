#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1406e0c00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406e0c10 {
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
}   // namespace f4m_1406e0c10

// @f4 0x1406e0c20
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406e0c30 {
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
}   // namespace f4m_1406e0c30

// @f4 0x1406e0c60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406e0c70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e0c70

// @f4 0x1406e0c70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e0c80 {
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
}   // namespace f4m_1406e0c80

// @f4 0x1406e0cc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e0cd0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406e0cd0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406e0cd0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406e0cd0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1406e0cd0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1406e0cd0** item)
{
    EntryManager1406e0cd0* manager = DAT_1458cd0a0;
    Entry1406e0cd0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406e0cd0

// @f4 0x1406e0d10
// BGSProcedureForceGreet::GetNumParamsExpected   bgsprocedureforcegreet.cpp:62
namespace f4m_1406e0d20 {
// src: RTTI .?AVBGSProcedureForceGreet@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureForceGreet {
public:
    virtual uint32_t BGSProcedureForceGreet_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureForceGreet_IsForceGreet();  // vtable slot 26
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureForceGreet::BGSProcedureForceGreet_GetNumParamsExpected()
{
    return 3;
}
}   // namespace f4m_1406e0d20

// @f4 0x1406e0d20
// BGSProcedureForceGreet::CreateExecState   bgsprocedureforcegreet.cpp:81
namespace f4m_1406e0d30 {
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

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* BGSProcedureForceGreet_CreateExecState(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::BGSProcedureForceGreet_CreateExecState()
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
}   // namespace f4m_1406e0d30

// @f4 0x1406e0dc0
// BGSProcedureForceGreet::ValidateExecState   bgsprocedureforcegreet.cpp:90
namespace f4m_1406e0dd0 {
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

bool BGSProcedureForceGreet_ValidateExecState(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == BGSTypedItem_TypeName;
}
}   // namespace f4m_1406e0dd0

// @f4 0x1406e0df0
// BGSProcedureForceGreet::InitExecState   bgsprocedureforcegreet.cpp:101
namespace f4m_1406e0e00 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class Actor
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t unk30[0x300 - 0x30];
    void* currentProcess; // 0x300
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        ptr->handleRef.DecRefCount();
    }
};

class TESPackage;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;

struct BGSProcessParams
{
    Actor* actor;        // 0x00
    uint64_t unk08;      // 0x08
    TESPackage* package; // 0x10
};

struct IProcedureTreeExecState
{
    virtual ~IProcedureTreeExecState();
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;

    TESPackage* GetPackage() const { return rParams.package; }
};

struct BGSProcedureDialogueActivateExecState : IProcedureTreeExecState
{
    const IAIWorldLocation* loc1; // 0x08
    const IAIWorldLocation* loc2; // 0x10
    uint64_t unk18;               // 0x18
    uint32_t targetHandle;        // 0x20
    uint32_t pad24;
    void* topic;                  // 0x28
    uint64_t unk30;               // 0x30
    bool active;                  // 0x38

    void Process(BGSProcessContext& arContext);
};

struct TopicParam
{
    uint64_t unk00;
    uint64_t unk08;
    void* topic; // 0x10
};

struct MenuTopicManager
{
    uint8_t unk00[0x5a];
    bool forceGreet; // 0x5a
};

extern uint32_t hPlayer;
extern MenuTopicManager* DAT_1458ceb30;

bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t& handle, Actor*& outActor);
TopicParam* BGSProcedureBase_ParameterArray_GetParam(const void* paramArray, uint32_t index, TESPackage* package);

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void InitExecState(BGSProcessContext& arContext) const;

    IPackageDataAIWorldLocationHandle* AllocateLocation(
        BGSProcessContext& arContext,
        uint32_t paramIndex,
        const IAIWorldLocation*& outLocation) const;

    uint64_t paramArray[6]; // +0x08
};

class BGSProcedureForceGreet : public BGSProcedureBase
{
public:
    virtual void InitExecState(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406e0e00
void BGSProcedureForceGreet::InitExecState(BGSProcessContext& arContext) const
{
    if (arContext.rParams.actor->currentProcess)
    {
        BGSProcedureDialogueActivateExecState& state =
            static_cast<BGSProcedureDialogueActivateExecState&>(arContext.rExecState);

        Actor* sptarget = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(state.targetHandle, sptarget);
        NiPointerHolder<Actor> target = { sptarget };
        if (target.ptr)
        {
            state.Process(arContext);
            target.Release();
        }
        else
        {
            state.targetHandle = hPlayer;
            AllocateLocation(arContext, 1, state.loc1);
            AllocateLocation(arContext, 2, state.loc2);
            state.active = true;
            TopicParam* param = BGSProcedureBase_ParameterArray_GetParam(&paramArray, 0, arContext.GetPackage());
            state.topic = param->topic;
            DAT_1458ceb30->forceGreet = true;
        }
    }
}
}   // namespace f4m_1406e0e00

// @f4 0x1406e0ef0
// BGSProcedureForceGreet::InitActorLocation   bgsprocedureforcegreet.cpp:150
namespace f4m_1406e0f00 {
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* self, void* ptr);

struct VTable_1406c97c0 {
    uint64_t unk_field_1[9];
    void* (__fastcall* func48)(void* self);
};

struct Obj_1406c97c0 {
    VTable_1406c97c0* vtable;
};

struct Inner_1406c97c0 {
    uint64_t unk_field_2;
    void* ptr;
};

struct Arg_1406c97c0 {
    uint64_t unk_field_3;
    Inner_1406c97c0* inner;
};

extern "C" void BGSProcedureForceGreet_InitActorLocation(Obj_1406c97c0* self, Arg_1406c97c0* arg, void* out)
{
    Inner_1406c97c0* inner = arg->inner;
    if (inner->ptr == nullptr) {
        self->vtable->func48(self);
    }
    void* ptr = inner->ptr;
    if (ptr != nullptr) {
        BGSVisitProceduresInitActorLocation_SetInitialLocation(out, ptr);
    }
}
}   // namespace f4m_1406e0f00

// @f4 0x1406e0f30
// BGSProcedureForceGreet::Process   bgsprocedureforcegreet.cpp:179
namespace f4m_1406e0f40 {
// addr: 0x1406e0f40
// src: reasoned name, force greet procedure process from PC_PDB_2019 0x1406e0f40

struct HandleObject_1406e0f40
{
    void* vtbl;
    unsigned int uiHandleBits;
};

struct HandleEntry_1406e0f40
{
    unsigned int uiBits;
    unsigned int uiPad;
    HandleObject_1406e0f40* pObject;
};

extern HandleEntry_1406e0f40 BSPointerHandleManager_HandleEntries[];

struct ObjectRefHandle_1406e0f40
{
    unsigned int uiHandle;
    bool IsValid() const
    {
        unsigned int idx = uiHandle & 0x1fffff;
        HandleEntry_1406e0f40& e = BSPointerHandleManager_HandleEntries[idx];
        unsigned int bits = e.uiBits;
        if ((bits & 0x4000000) && !((uiHandle ^ bits) & 0x3e00000))
            return (e.pObject->uiHandleBits >> 11) == idx;
        return false;
    }
};

class BGSProcessContext_1406e0f40;

class BGSProcedureDialogueActivateExecState_1406e0f40
{
public:
    char pad00[0x20];
    ObjectRefHandle_1406e0f40 hActorToSpeakTo;  // 0x20
};

void BGSProcedureDialogueActivateExecState_Process(BGSProcedureDialogueActivateExecState_1406e0f40* pState, BGSProcessContext_1406e0f40& arContext);

struct ProcessOwner_1406e0f40
{
    char pad00[0x300];
    void* pField300;  // 0x300
};

struct BGSProcessParams_1406e0f40
{
    ProcessOwner_1406e0f40* pOwner;
};

class BGSProcessContext_1406e0f40
{
public:
    BGSProcessParams_1406e0f40* pParams;
    BGSProcedureDialogueActivateExecState_1406e0f40* pExecState;
};

class BGSProcedureForceGreet_1406e0f40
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
    virtual void Prepare(BGSProcessContext_1406e0f40& arContext);
    void BGSProcedureForceGreet_Process(BGSProcessContext_1406e0f40& arContext);
};

void BGSProcedureForceGreet_1406e0f40::BGSProcedureForceGreet_Process(BGSProcessContext_1406e0f40& arContext)
{
    if (arContext.pParams->pOwner->pField300)
    {
        BGSProcedureDialogueActivateExecState_1406e0f40* pState = arContext.pExecState;
        if (pState->hActorToSpeakTo.IsValid())
        {
            BGSProcedureDialogueActivateExecState_Process(pState, arContext);
            return;
        }
        Prepare(arContext);
        if (pState->hActorToSpeakTo.IsValid())
            BGSProcedureDialogueActivateExecState_Process(pState, arContext);
    }
}
}   // namespace f4m_1406e0f40

// @f4 0x1406e1010
// BGSProcedureForceGreet::InitSDM   bgsprocedureforcegreet.cpp:69
namespace f4m_1406e1020 {
class BGSProcedureForceGreet; // src: RTTI
class IProcedure;             // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>   ProcedureForceGreetCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureForceGreet_f;
extern "C" uint32_t      DAT_145a05448;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureForceGreet();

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

void RegisterProcedureForceGreetFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "ForceGreet" );

    if ( ( DAT_145a05448 & 1 ) == 0 )
    {
        DAT_145a05448 |= 1;
        void* self = new ( &autoRegBGSProcedureForceGreet_f )
            AutoRegisterFactory<ProcedureForceGreetCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureForceGreet_f )
            AutoRegisterCreator<BGSProcedureForceGreet, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureForceGreet );
    }
}
}   // namespace f4m_1406e1020

// @f4 0x1406e1150
// <lambda_d1445dc64224344765cad9ecb2f62ad0>::operator()   aiprocess.h:1380
namespace f4m_1406e1160 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d1445dc6_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406e1160

// @f4 0x1406e1180
// <lambda_011dd6297e2529cd095d1a6ccddeae04>::operator()   aiprocess.h:1395
namespace f4m_1406e1190 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_011dd629_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406e1190

// @f4 0x1406e11a0
// UnitTestBGSProcedureForceGreet   bgsprocedureforcegreet.cpp:211
namespace f4m_1406e11b0 {
struct BSFixedString_1406e11b0 {
    const char* data;
};

struct _Obj_1406e11b0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406e11b0 {
    void** vtbl;
    _Obj_1406e11b0* GetObj() {
        typedef _Obj_1406e11b0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406e11b0 {
    const char* key;
    _Val_1406e11b0* val;
    _Entry_1406e11b0* next;
};

extern "C" {
    extern BSFixedString_1406e11b0 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406e11b0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406e11b0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406e11b0* entries;

    _Entry_1406e11b0* Find(uint32_t h, const BSFixedString_1406e11b0& key) {
        _Entry_1406e11b0* res = 0;
        if (entries) {
            _Entry_1406e11b0* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406e11b0* BSTSingletonImplicit_QInstance_2();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406e11b0() {
    _Table_1406e11b0* tbl = BSTSingletonImplicit_QInstance_2();
    const BSFixedString_1406e11b0& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406e11b0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406e11b0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406e11b0

// @f4 0x1406e1260
// <lambda_ef4575171c6e6f48da974568dd0304e3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e1270 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ef457517_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e1270

// @f4 0x1406e12e0
// <lambda_354d1bf3cece25cf061586e2a30cddfd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e12f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_354d1bf3_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e12f0

// @f4 0x1406e1390
// <lambda_035f08171fb6fc19ae6dfea2831e1e75>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e13a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_035f0817_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e13a0

// @f4 0x1406e13b0
// <lambda_035f08171fb6fc19ae6dfea2831e1e75>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406e13c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_035f0817(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e13c0

// @f4 0x1406e1400
// <lambda_749864dde76cfc5e1fef3d24cb6cc55d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e1410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_749864dd_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406e1410

// @f4 0x1406e1450
// <lambda_749864dde76cfc5e1fef3d24cb6cc55d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406e1460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_749864dd(ManagedObject* const& object)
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
}   // namespace f4m_1406e1460

// @f4 0x1406e14d0
// <lambda_9e5c04287655141143dc65c6abd6ed9c>::operator()   aiprocess.h:1441
namespace f4m_1406e14e0 {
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
int lambda_9e5c0428_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e14e0

// @f4 0x1406e1510
// <lambda_245c930756c15645864362b72dca0599>::operator()   aiprocess.h:1453
namespace f4m_1406e1520 {
void BSTArray_Add_2(void* apArg1);

int lambda_245c9307_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406e1520

// @f4 0x1406e1550
// <lambda_37d78912227675f2e1f60fcd2e159f5c>::operator()   aiprocess.h:1441
namespace f4m_1406e1560 {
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
int lambda_37d78912_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e1560

// @f4 0x1406e1590
// AutoRegisterCreator<BGSProcedureForceGreet,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureForceGreet,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406e15a0 {
class BGSProcedureForceGreet;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureForceGreet, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406e15a0

// @f4 0x1406e15e0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet,IProcedur   bstfactory.h:205
namespace f4m_1406e15f0 {
class BSFixedString;
class IProcedure;
class BGSProcedureForceGreet;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    struct FactoryMap
    {
        void BSTScatterTableBase_SetAtImpl(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_2();
    void* dispatch;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance_2()->factories.BSTScatterTableBase_SetAtImpl(key, factory);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor(const BSFixedString& key);
};

typedef AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>,
    BSTCreateFactoryManager<BSFixedString, IProcedure, 256> > ForceGreetFactory;

template <>
ForceGreetFactory* ForceGreetFactory::AutoRegisterFactory_ctor(const BSFixedString& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_1406e15f0

// @f4 0x1406e1630
// BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>
namespace f4m_1406e1640 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e1640 {
    ParamArray_1406e1640()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406e1640();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e1640 {
    ParamList_1406e1640() { flag = false; }

    ParamArray_1406e1640 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e1640  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e1640

// @f4 0x1406e1690
// BGSProcedureForceGreet::BGSProcedureForceGreet   bgsprocedureforcegreet.h:49
namespace f4m_1406e16a0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureForceGreet)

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
class BGSProcedureForceGreet : public BGSProcedureBase
{
public:
    BGSProcedureForceGreet();
};

BGSProcedureForceGreet::BGSProcedureForceGreet()
{
}
}   // namespace f4m_1406e16a0

// @f4 0x1406e1730
// AutoRegisterCreator<BGSProcedureForceGreet,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e1740 {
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
//   AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureForceGreet_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e1740

// @f4 0x1406e1780
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e1790 {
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
}   // namespace f4m_1406e1790

// @f4 0x1406e17d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::`scalar deleting destructor'
namespace f4m_1406e17e0 {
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
}   // namespace f4m_1406e17e0

// @f4 0x1406e1830
// BSTDerivedCreator<BGSProcedureForceGreet,IProcedure>::`scalar deleting destructor'
namespace f4m_1406e1840 {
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
//   BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureForceGreet_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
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
}   // namespace f4m_1406e1840

// @f4 0x1406e1880
// BGSProcedureForceGreet::`scalar deleting destructor'
namespace f4m_1406e1890 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureForceGreet, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureForceGreet
{
public:
	virtual ~BGSProcedureForceGreet() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureForceGreet_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureForceGreet::BGSProcedureForceGreet_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureForceGreet::~BGSProcedureForceGreet();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e1890

// @f4 0x1406e1980
// BSTDerivedCreator<BGSProcedureForceGreet,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e1990 {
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
}   // namespace f4m_1406e1990
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e19a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406e19b0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureForceGreetParamTypes_f[index].type;
}
}   // namespace f4m_1406e19b0

// @f4 0x1406e19c0
// BGSProcedureForceGreet::IsForceGreet   bgsprocedureforcegreet.h:59
namespace f4m_1406e19d0 {
// src: RTTI .?AVBGSProcedureForceGreet@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureForceGreet {
public:
    virtual uint32_t BGSProcedureForceGreet_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureForceGreet_IsForceGreet();  // vtable slot 26
};

// Always answers true for this class.
bool BGSProcedureForceGreet::BGSProcedureForceGreet_IsForceGreet()
{
    return true;
}
}   // namespace f4m_1406e19d0

// @f4 0x1406e19d0
// BGSPackageDataTopic::QData   bgspackagedatatopic.h:65
namespace f4m_1406e19e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BGSPackageDataTopic_QData(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1406e19e0

// @f4 0x1406e19e0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406e19f0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureForceGreetParamTypes_f[index].name;
}
}   // namespace f4m_1406e19f0

// @f4 0x1406e1a00
// BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406e1a10 {
extern "C" {
    extern void* DAT_14373e338[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373e338[index];
}
}   // namespace f4m_1406e1a10

// @f4 0x1406e1a20
// BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406e1a30 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373e338.
// src: reasoned (name unknown)
class Inner_1406e1a30 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e1a30 {
    Inner_1406e1a30* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e1a30 DAT_14373e338[];

struct Object_1406e1a30 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406e1a30::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373e338[a_index].object->Unk01();
}
}   // namespace f4m_1406e1a30

// @f4 0x1406e1a40
// BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406e1a50 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406e1a50

// @f4 0x1406e1a50
// BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406e1a60 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406e1a60

// @f4 0x1406e1a60
// MenuTopicManager::SetForceCameraRotation   menutopic.h:145
namespace f4m_1406e1a70 {
// An object with a byte field at 0x5a; the words below it are not read here.
struct FlagSetter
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
    uint16_t unk58;
    uint8_t value;   // 0x5a
};

// Stores a byte into the object's field at 0x5a.
void MenuTopicManager_SetForceCameraRotation(FlagSetter* target, uint8_t value)
{
    target->value = value;
}
}   // namespace f4m_1406e1a70

// @f4 0x142a5bbb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5bbc0 {
struct HandleTarget;

struct HandleEntry {
    HandleTarget* target;
    uint32_t generation;
    uint32_t state;
};

enum { kHandleCount = 0x200000 };
extern HandleEntry DAT_1438cd038[kHandleCount];

void destroy_HandleEntries();
int atexit_f(void (*cleanup)());

int init_HandleEntries()
{
    int remaining = kHandleCount - 1;
    HandleEntry* entry = DAT_1438cd038;
    do {
        --remaining;
        entry->target = 0;
        ++entry;
    } while (remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a5bbc0

// @f4 0x142a5bbe0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5bbf0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5bbf0

// @f4 0x142a5bbf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5bc00 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a5bc00

// @f4 0x142a5bc00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5bc10 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5bc10

// @f4 0x142a5bc10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5bc20 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5bc20

// @f4 0x142a5bc20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5bc30 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5bc30

// @f4 0x142a5bc30
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5bc40 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5bc40

// @f4 0x142a5bc50
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5bc60 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5bc60

// @f4 0x142a5bc70
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5bc80 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_3();

void init_ProcedureTypeName_3()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a5bc80

// @f4 0x142a5bc90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bca0 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5bca0

// @f4 0x142a5bcb0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bcc0 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5bcc0

// @f4 0x142a5bcd0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bce0 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5bce0

// @f4 0x142a5bcf0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bd00 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5bd00

// @f4 0x142a5bd10
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bd20 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5bd20

// @f4 0x142a5bd30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bd40 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5bd40

// @f4 0x142a5bd50
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bd60 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5bd60

// @f4 0x142a5bd70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bd80 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5bd80

// @f4 0x142a5bd90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bda0 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5bda0

// @f4 0x142a5bdb0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bdc0 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5bdc0

// @f4 0x142a5bdd0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5bde0 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5bde0

// @f4 0x142a5bdf0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5be00 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5be00

// @f4 0x142a5be10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5be20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5be20

// @f4 0x142a5be30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5be40 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5be40

// @f4 0x142a5be40
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5be50 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5be50

// @f4 0x142a5be60
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5be70 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5be70

// @f4 0x142a5be80
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5be90 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5be90

// @f4 0x142a5bea0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5beb0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5beb0

// @f4 0x142a5bec0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5bed0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5bed0

// @f4 0x142a5bee0
// `dynamic initializer for 'kProcedureForceGreetParamTypes''   bgsprocedureforcegreet.cpp:54
namespace f4m_142a5bef0 {
class BGSPackageDataTopic;
class IPackageDataAIWorldLocationHandle;
class BGSPackageDataLocation;

// src: RTTI
template <class Handle, class Data>
struct BGSPackageDataTypeCheck {
    virtual ~BGSPackageDataTypeCheck() {}
};

struct PackageDataType {
    void* checker;
    bool enabled;
    const char* name;
};

extern uint32_t DAT_145a050b8;
extern BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic> DAT_145a050b0;
extern uint32_t DAT_145a05138;
extern BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> DAT_145a05130;
extern PackageDataType DAT_14373e338;
extern PackageDataType DAT_14373e350;
extern PackageDataType DAT_14373e368;
extern void QInstanceS_2_destroy_Instance();
extern void QInstanceS_2_destroy_Instance_2();

int atexit_f(void (*callback)());

void init_kProcedureForceGreetParamTypes()
{
    if ((DAT_145a050b8 & 1) == 0) {
        DAT_145a050b8 |= 1;
        new (&DAT_145a050b0) BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic>;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373e338.checker = &DAT_145a050b0;
    DAT_14373e338.enabled = true;
    DAT_14373e338.name = "NpcWaitLocation";

    if ((DAT_145a05138 & 1) == 0) {
        DAT_145a05138 |= 1;
        new (&DAT_145a05130) BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373e350.checker = &DAT_145a05130;
    DAT_14373e350.enabled = true;
    DAT_14373e350.name = "TargetTriggerLocation";

    if ((DAT_145a05138 & 1) == 0) {
        DAT_145a05138 |= 1;
        new (&DAT_145a05130) BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373e368.checker = &DAT_145a05130;
    DAT_14373e368.enabled = true;
}
}   // namespace f4m_142a5bef0

// @f4 0x142a5bfd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5bfe0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05434;
extern float DAT_145a05438;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05434 = fBS2HkScaleSC_f;
	DAT_145a05438 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5bfe0

// @f4 0x142a5c000
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5c010 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05424;
extern float DAT_145a05428;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05424 = fHk2BSScaleSC;
	DAT_145a05428 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5c010

// @f4 0x142bba630
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bba640 {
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
}   // namespace f4m_142bba640

// @f4 0x142bba690
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bba6a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bba6a0

// @f4 0x142bba6a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bba6b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bba6b0

// @f4 0x142bba6b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bba6c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bba6c0

// @f4 0x142bba6c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bba6d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bba6d0

// @f4 0x142bba6d0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::ProcedureTypeName''
namespace f4m_142bba6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bba6e0

// @f4 0x142bba6e0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bba6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bba6f0

// @f4 0x142bba6f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::ProcedureTypeName''
namespace f4m_142bba700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bba700

// @f4 0x142bba700
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bba710

// @f4 0x142bba710
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bba720

// @f4 0x142bba720
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bba730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bba730

// @f4 0x142bba730
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bba740

// @f4 0x142bba740
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bba750

// @f4 0x142bba750
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bba760

// @f4 0x142bba760
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bba770

// @f4 0x142bba770
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bba780

// @f4 0x142bba780
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bba790

// @f4 0x142bba790
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bba7a0

// @f4 0x142bba7a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba7b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bba7b0

// @f4 0x142bba7b0
// `BGSProcedureForceGreet::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureForceGreet''
namespace f4m_142bba7c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureForceGreet_f;

void InitSDM_2_destroy_autoRegBGSProcedureForceGreet_2()
{
    autoRegBGSProcedureForceGreet_f = &DAT_142c49d38;
}
}   // namespace f4m_142bba7c0
