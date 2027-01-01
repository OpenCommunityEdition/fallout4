#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include "Actor.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"

// @f4 0x14070b810
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14070b820 {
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
}   // namespace f4m_14070b820

// @f4 0x14070b830
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14070b840 {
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
}   // namespace f4m_14070b840

// @f4 0x14070b870
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14070b880 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14070b880

// @f4 0x14070b880
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14070b890 {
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
}   // namespace f4m_14070b890

// @f4 0x14070b8d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14070b8e0 {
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
}   // namespace f4m_14070b8e0

// @f4 0x14070b920
// BGSProcedureUseMagic::GetNumParamsExpected   bgsprocedureusemagic.cpp:136
namespace f4m_14070b930 {
// src: RTTI .?AVBGSProcedureUseMagic@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseMagic {
public:
    virtual uint32_t BGSProcedureUseMagic_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 11 for this class.
uint32_t BGSProcedureUseMagic::BGSProcedureUseMagic_GetNumParamsExpected()
{
    return 11;
}
}   // namespace f4m_14070b930

// @f4 0x14070b930
// BGSProcedureUseMagic::InitExecState   bgsprocedureusemagic.cpp:191
namespace f4m_14070b940 {
class Actor;
class BGSProcedureUseMagic;

// The procedure's target as checked here: virtual slot 19 (vtable offset 0x98) says whether it is still usable.
class UseMagicTargetVirtuals19 {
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
    virtual bool IsUsable();  // 19
};

// What runs a procedure: the actor at +0x00 and the package data at +0x10.
struct UseMagicProcedureOwner {
    Actor* actor;   // 00
    void* unk08;    // 08
    void* package;  // 10
};

// The use-magic procedure's running state.
struct UseMagicExecState {
    char unk00[0x10];                   // 00
    uint32_t unk10;                     // 10
    uint32_t unk14;                     // 14
    char unk18[0x08];                   // 18
    UseMagicTargetVirtuals19* target;   // 20
    char unk28[0x10];                   // 28
    void* unk38;                        // 38
    char unk40[0x10];                   // 40
    uint16_t castCount;                 // 50
    char unk52[0x06];                   // 52
    uint32_t unk58;                     // 58
};

// The procedure's execution context.
struct UseMagicProcedureContext {
    UseMagicProcedureOwner* owner;  // 00
    UseMagicExecState* state;       // 08
};

// An integer package data entry (its value at +0x10).
struct UseMagicPackageInt {
    char unk00[0x10];  // 00
    int32_t value;     // 10
};

UseMagicPackageInt* BGSProcedureBase_ParameterArray_GetParam(void* data, uint32_t index, void* package);  // a package data entry
// Finds a target for the procedure.
void BGSProcedureBase_AllocateLocation(BGSProcedureUseMagic* procedure, UseMagicProcedureContext* context, uint32_t kind,
                   UseMagicTargetVirtuals19** target);
int32_t BSRandom_Int(int32_t low, int32_t high);   // a random integer in [low, high]
void BGSProcessContext_SetNodeFailed(UseMagicProcedureContext* context);  // ends the procedure

// src: RTTI .?AVBGSProcedureUseMagic@@, virtual function slot 9; the real name is not known yet.
// Starts a use-magic run when there is no usable target: resets the state, picks how many times to cast from the
// package's minimum/maximum entries (8 and 9, at least 1), finds a target and ends the procedure when there is none.
void BGSProcedureUseMagic_InitExecState(BGSProcedureUseMagic* procedure, UseMagicProcedureContext* context)
{
    if (!*reinterpret_cast<void**>(reinterpret_cast<char*>(context->owner->actor) + 0x300)) {
        return;
    }
    UseMagicExecState* state = context->state;
    if (state->target && state->target->IsUsable()) {
        return;
    }
    state->unk10 = 3;
    state->unk14 = 2;
    state->unk38 = NULL;
    state->unk58 = 0;
    void* package = context->owner->package;
    UseMagicPackageInt* minimum = BGSProcedureBase_ParameterArray_GetParam(reinterpret_cast<char*>(procedure) + 8, 8, package);
    UseMagicPackageInt* maximum = BGSProcedureBase_ParameterArray_GetParam(reinterpret_cast<char*>(procedure) + 8, 9, package);
    int32_t high = maximum->value;
    int32_t low = minimum->value;
    if (low > high) {
        const int32_t swap = high;
        high = low;
        low = swap;
    }
    if (high < 1) {
        high = 1;
    }
    if (low < 1) {
        low = 1;
    }
    const int32_t count = BSRandom_Int(low, high);
    state->castCount = static_cast<uint16_t>(count < 1 ? 1 : count);
    BGSProcedureBase_AllocateLocation(procedure, context, 0, &state->target);
    if (!state->target || !state->target->IsUsable()) {
        BGSProcessContext_SetNodeFailed(context);
    }
}
}   // namespace f4m_14070b940

// @f4 0x14070ba60
// BGSProcedureUseMagic::InitActorLocation   bgsprocedureusemagic.cpp:252
namespace f4m_14070ba70 {
class CheckTarget_14070ba70
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual bool unk98();
};

struct Holder_14070ba70
{
    uint64_t unk00;                        
    uint64_t unk08;                        
    uint64_t unk10;                        
    uint64_t unk18;                        
    CheckTarget_14070ba70* target;         
};

struct Arg2_14070ba70
{
    uint64_t unk00;                        
    Holder_14070ba70* holder;              
};

class Source_14070ba70
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(void* arg);
};

void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* context, CheckTarget_14070ba70* target);

void BGSProcedureUseMagic_InitActorLocation(Source_14070ba70* source, Arg2_14070ba70* arg2, void* context)
{
    Holder_14070ba70* holder = arg2->holder;
    if (holder->target == 0 || !holder->target->unk98())
    {
        source->unk48(arg2);
        if (holder->target == 0 || !holder->target->unk98())
            return;
    }
    BGSVisitProceduresInitActorLocation_SetInitialLocation(context, holder->target);
}
}   // namespace f4m_14070ba70

// @f4 0x14070bae0
// BGSProcedureUseMagic::Process   bgsprocedureusemagic.cpp:156
namespace f4m_14070baf0 {
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureUseMagic_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureUseMagic_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureUseMagic_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300) == nullptr) {
        return;
    }
    int result = Actor_GetProcessLevel(obj);
    if (result != 0) {
        uint32_t v = static_cast<uint32_t>(result) - 1;
        if (v <= 2) {
            BGSProcedureUseMagic_ProcessLow(self, arg);
        }
        return;
    }
    BGSProcedureUseMagic_ProcessHigh(self, arg);
}
}   // namespace f4m_14070baf0

// @f4 0x14070bb50
// BGSProcedureUseMagic::InitSDM   bgsprocedureusemagic.cpp:143
namespace f4m_14070bb60 {
class BGSProcedureUseMagic; // src: RTTI
class IProcedure;           // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>     ProcedureUseMagicCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureUseMagic_f;
extern "C" uint32_t      DAT_145a05a28;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureUseMagic();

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

void RegisterProcedureUseMagicFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "UseMagic" );

    if ( ( DAT_145a05a28 & 1 ) == 0 )
    {
        DAT_145a05a28 |= 1;
        void* self = new ( &autoRegBGSProcedureUseMagic_f )
            AutoRegisterFactory<ProcedureUseMagicCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureUseMagic_f ) AutoRegisterCreator<BGSProcedureUseMagic, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureUseMagic );
    }
}
}   // namespace f4m_14070bb60

// @f4 0x14070cc50
// BGSProcedureUseMagic::ProcessLow   bgsprocedureusemagic.cpp:921
namespace f4m_14070cc60 {
class BSFixedString {
public:
  const char *data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

class IAIWorldLocation {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual bool v3(Actor *apActor);
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual bool v19();
};

class BGSProcessContext;

class BGSProcedureTravelExecState {
public:
  void Init(const IAIWorldLocation *apDestination);
  void Process(BGSProcessContext &arContext, bool abRideHorse);
};

class IProcedureTreeExecState {
public:
  virtual void v0();
  virtual void v1();
};

struct ExecStateCreator {
  virtual void dummy();
  virtual IProcedureTreeExecState *Create();
};

template <class T> struct Entry {
  const char *key;
  T *value;
  Entry *next;
};
template <class T, unsigned N> struct FactoryManager {
  char pad0[0xc];
  unsigned capacity;
  char pad10[8];
  Entry<T> *sentinel;
  Entry<T> local[N];
  Entry<T> *entries;

  __forceinline Entry<T> *Find(const BSFixedString &name) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)name.data, 0);
    Entry<T> *found = 0;
    if (entries) {
      Entry<T> *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == name.data) {
            found = e;
            break;
          }
          e = e->next;
          if (!e)
            break;
        } while (e != sentinel);
      }
    }
    return found;
  }
};
extern FactoryManager<ExecStateCreator, 256> &BSTSingletonImplicit_QInstance_2();
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureUseMagicExecState {
public:
  void *vtbl;
  void *sink;
  char pad[0x10];
  IAIWorldLocation *pLocation;
  char pad28[8];
  BGSProcedureTravelExecState *pTravelExecState;
};

class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
  BGSProcedureUseMagicExecState *pExecState;
  void SetNodeFailed();
};

class BGSProcedureUseMagic {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9(BGSProcessContext &arContext);
protected:
  void ProcessLow(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x14070cc60
void BGSProcedureUseMagic::ProcessLow(BGSProcessContext &arContext) const {
  Actor *pActor = arContext.pData->pActor;
  if (!pActor->pCurrentProcess)
    return;
  BGSProcedureUseMagicExecState *pState = arContext.pExecState;
  IAIWorldLocation *pLocation = pState->pLocation;
  if (!pLocation || !pLocation->v19()) {
    const_cast<BGSProcedureUseMagic *>(this)->v9(arContext);
    pLocation = pState->pLocation;
  }
  if (pLocation && pLocation->v19()) {
    if (!pLocation->v3(pActor)) {
      if (!pState->pTravelExecState) {
        IProcedureTreeExecState *state = 0;
        Entry<ExecStateCreator> *it = BSTSingletonImplicit_QInstance_2().Find(BGSTypedItem_TypeName);
        if (it && it->value)
          state = it->value->Create();
        pState->pTravelExecState = static_cast<BGSProcedureTravelExecState *>(static_cast<void *>(state));
        pState->pTravelExecState->Init(pLocation);
      }
      if (pState->pTravelExecState)
        pState->pTravelExecState->Process(arContext, false);
    }
  } else {
    arContext.SetNodeFailed();
  }
}
}   // namespace f4m_14070cc60

// @f4 0x14070cdc0
// BGSProcedureUseMagicExecState::BGSProcedureUseMagicExecState   bgsprocedureusemagic.cpp:984
namespace f4m_14070cdd0 {
class IProcedureTreeExecState {public:virtual ~IProcedureTreeExecState();};
template<class T,class B> class BGSTypedItem:public B {};
template<class T> class BSTEventSink {public:virtual ~BSTEventSink();};
struct TESSpellCastEvent;
class TESObjectREFR;
class IAIWorldLocation;
class BGSProcedureTravelExecState;
class MagicItem;
extern unsigned int BSUntypedPointerHandle_hNull;
template<unsigned IndexBits,unsigned AgeBits> class BSUntypedPointerHandle {
public:unsigned int uiHandle;BSUntypedPointerHandle():uiHandle(BSUntypedPointerHandle_hNull) {}
};
template<class T,class H> class BSPointerHandle:public H {};
namespace MagicSystem {enum CastingSource {};}
extern "C" void TESObjectREFR_Events_RegisterForSpellCast(BSTEventSink<TESSpellCastEvent>* sink);
class BGSProcedureUseMagicExecState:public BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>,public BSTEventSink<TESSpellCastEvent> {
public:
    enum USEMAGIC_MOVEMENT_STATE {};
    enum USEMAGIC_CASTING_STATE {};
    enum USEMAGIC_FAILURE_REASON {};
    USEMAGIC_MOVEMENT_STATE eMovementState;
    USEMAGIC_CASTING_STATE eCastingState;
    USEMAGIC_FAILURE_REASON eCastFailureInfo;
    const IAIWorldLocation* pLocation;
    const IAIWorldLocation* pTargetLocation;
    BGSProcedureTravelExecState* pTravelExecState;
    MagicItem* pMagic;
    unsigned int uiSpellType;
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hCaster,hTarget;
    MagicSystem::CastingSource eCastingSource;
    short sSpellsToCast;
    float fTimer,fMaxRange;
    BGSProcedureUseMagicExecState();
    virtual ~BGSProcedureUseMagicExecState();
};
// src: PC_PDB_2019 0x14070cdd0
BGSProcedureUseMagicExecState::BGSProcedureUseMagicExecState()
    :eMovementState(static_cast<USEMAGIC_MOVEMENT_STATE>(3)),eCastingState(static_cast<USEMAGIC_CASTING_STATE>(2)),eCastFailureInfo(static_cast<USEMAGIC_FAILURE_REASON>(0)),
    pLocation(0),pTargetLocation(0),pTravelExecState(0),pMagic(0),uiSpellType(0),eCastingSource(static_cast<MagicSystem::CastingSource>(1)),sSpellsToCast(0),fTimer(0),fMaxRange(0) {
    TESObjectREFR_Events_RegisterForSpellCast(this);
}
}   // namespace f4m_14070cdd0

// @f4 0x14070ce40
// BGSProcedureUseMagicExecState::~BGSProcedureUseMagicExecState   bgsprocedureusemagic.cpp:991
namespace f4m_14070ce50 {
extern const void* DAT_142cfa188[];
extern const void* DAT_142cfa1d8[];
extern const void* DAT_142cfa168[];
extern const void* DAT_142c49808[];

struct SpellCastSink
{
    const void* dispatch;
};

struct UseMagicExecutionState
{
    const void* dispatch;
    SpellCastSink spellCastSink;

    void BGSProcedureUseMagicExecState_dtor();
};

void BGSProcedureUseMagicExecState_RecycleChildren(UseMagicExecutionState* state);
void TESObjectREFR_Events_UnregisterForSpellCast(SpellCastSink* sink);

void UseMagicExecutionState::BGSProcedureUseMagicExecState_dtor()
{
    dispatch = DAT_142cfa188;
    spellCastSink.dispatch = DAT_142cfa1d8;
    BGSProcedureUseMagicExecState_RecycleChildren(this);
    TESObjectREFR_Events_UnregisterForSpellCast(&spellCastSink);
    spellCastSink.dispatch = DAT_142cfa168;
    dispatch = DAT_142c49808;
}
}   // namespace f4m_14070ce50

// @f4 0x14070cea0
// BGSProcedureUseMagicExecState::ProcessEvent   bgsprocedureusemagic.cpp:1001
namespace f4m_14070ceb0 {
// src: RTTI (BGSProcedureUseMagicExecState). Virtual slot 1, an event handler: resolves the procedure's target
// handle (+0x3c); when the event is about that target and the procedure's spell (+0x30, id at +0x14) and the
// state is 6 (casting), one cast is used up (+0x48) and the state becomes 5. Always continues (returns 0).

// src: modding community (BSHandleRefObject: reference count in the low 10 bits)
class BSHandleRefObject14070ceb0
{
public:
    virtual ~BSHandleRefObject14070ceb0();
    virtual void DeleteThis();

    void DecRefHandle() throw()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject, ...)
struct TESObjectREFR14070ceb0
{
    char formPart[0x20];
    BSHandleRefObject14070ceb0 handleRefObject;   // 20
};

// src: Gamebryo (NiPointer<T>), with the reference's handle count
struct RefPtr14070ceb0
{
    RefPtr14070ceb0() : object(0) {}
    ~RefPtr14070ceb0() throw()
    {
        if (object)
            object->handleRefObject.DecRefHandle();
    }

    TESObjectREFR14070ceb0* object;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, RefPtr14070ceb0& out) throw();   // look up a reference by handle

struct MagicItem14070ceb0
{
    char unk00[0x14];
    uint32_t id;   // 14
};

struct SpellEvent14070ceb0
{
    TESObjectREFR14070ceb0* caster;   // 00
    uint32_t spellID;                 // 08
};

// src: RTTI (BGSProcedureUseMagicExecState)
class BGSProcedureUseMagicExecState
{
public:
    virtual ~BGSProcedureUseMagicExecState();
    virtual int ProcessEvent(const SpellEvent14070ceb0& event, void* source);   // slot 1

    char unk08[0x0c - 0x08];
    int32_t state;                 // 0c
    char unk10[0x30 - 0x10];
    MagicItem14070ceb0* spell;     // 30
    char unk38[0x3c - 0x38];
    uint32_t targetHandle;         // 3c
    char unk40[0x48 - 0x40];
    int16_t castsLeft;             // 48
};

int BGSProcedureUseMagicExecState::ProcessEvent(const SpellEvent14070ceb0& event, void* source)
{
    RefPtr14070ceb0 target;
    BSPointerHandleManagerInterface_GetSmartPointer(&targetHandle, target);
    if (target.object) {
        if (spell && target.object == event.caster && event.spellID == spell->id && state == 6) {
            --castsLeft;
            state = 5;
        }
    }
    return 0;
}
}   // namespace f4m_14070ceb0

// @f4 0x14070cf30
// BGSProcedureUseMagicExecState::CleanUp   bgsprocedureusemagic.cpp:1021
namespace f4m_14070cf40 {
struct ActorStuff_14070cf40;

struct Ref_14070cf40 {
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24(void* p);
};

struct Process_14070cf40 {
	uint8_t pad[0x300];
	void* high;
};

struct Actor_14070cf40 : Ref_14070cf40 {
	uint8_t pad[0x130 - sizeof(void*)];
	uint32_t flags;
	uint8_t pad2[0x300 - 0x134];
	void* high;
};

struct Exec_14070cf40 {
	virtual void v0();
	uint8_t pad[0x38 - 8];
	void* item;
	uint8_t pad2[0x4c - 0x40];
	uint32_t index;
	void BGSProcedureUseMagicExecState_CleanUp(Actor_14070cf40** pActor);
};

void Actor_ClearLookAtTarget(Actor_14070cf40* a);
void Actor_SetLooking(Actor_14070cf40* a, float f);
Ref_14070cf40* Actor_GetMagicCasterAt(Actor_14070cf40* a, uint32_t idx);
void MagicCaster_InterruptCast(Ref_14070cf40* r, int z);
void AIProcess_ClearProcedureHeadTrackTarget(void* h, Actor_14070cf40* a, bool b);
void AIProcess_SetAlwaysHit(void* h, int z);
void AIProcess_SetDoNoDamage(void* h, int z);
void AIProcess_SetDetectAlert(void* h, int z);
void AIProcess_SetProcedureDoesEquip(void* h, int z);

void Exec_14070cf40::BGSProcedureUseMagicExecState_CleanUp(Actor_14070cf40** pActor)
{
	Actor_14070cf40* actor = *pActor;
	Actor_ClearLookAtTarget(actor);
	Actor_SetLooking(actor, 0.0f);
	actor->flags &= 0xbfffffff;
	if (item) {
		Ref_14070cf40* r = Actor_GetMagicCasterAt(actor, index);
		if (r) {
			MagicCaster_InterruptCast(r, 0);
			r->v24(0);
		}
	}
	void* h = actor->high;
	if (h) {
		AIProcess_ClearProcedureHeadTrackTarget(h, actor, true);
		AIProcess_SetAlwaysHit(h, 0);
		AIProcess_SetDoNoDamage(h, 0);
		AIProcess_SetDetectAlert(h, 0);
		AIProcess_SetProcedureDoesEquip(h, 0);
	}
}
}   // namespace f4m_14070cf40

// @f4 0x14070cff0
// BGSProcedureUseMagicExecState::RecycleChildren   bgsprocedureusemagic.cpp:1165
namespace f4m_14070d000 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t);
typedef void (*StoredCallback6)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_3();
uint64_t BSTFactoryManager_GetFactory(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_2();
uint64_t BSTFactoryManager_GetFactory_2(uint64_t, uint64_t);

void BGSProcedureUseMagicExecState_RecycleChildren(int64_t argument1)



{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  

  value1 = *(int64_t **)(argument1 + 0x20);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_3();

    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x28);

  *(uint64_t *)(argument1 + 0x20) = 0;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_3();

    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x30);

  *(uint64_t *)(argument1 + 0x28) = 0;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x28)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_2();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_2((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback6*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)(argument1 + 0x30) = 0;

  return;

}
}   // namespace f4m_14070d000

// @f4 0x14070d0e0
// BGSProcedureUseMagicExecState::SaveGame   bgsprocedureusemagic.cpp:1063
namespace f4m_14070d0f0 {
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
            _InterlockedIncrement(&m_pointer->m_uiRefCount);
    }

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_uiRefCount);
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
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: RTTI (MagicItem)
class MagicItem : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<TESSpellCastEvent>)
class TESSpellCastEventSink
{
public:
    virtual ~TESSpellCastEventSink();
};

// src: PC_PDB_2019 (BGSProcedureUseMagicExecState)
class BGSProcedureUseMagicExecState : public IProcedureTreeExecState, public TESSpellCastEventSink
{
public:
    enum USEMAGIC_MOVEMENT_STATE { };
    enum USEMAGIC_CASTING_STATE { };
    enum USEMAGIC_FAILURE_REASON { };
    enum CastingSource { };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefCount();
    }

    USEMAGIC_MOVEMENT_STATE eMovementState;                 // 10
    USEMAGIC_CASTING_STATE eCastingState;                   // 14
    USEMAGIC_FAILURE_REASON eCastFailureInfo;               // 18
    const IAIWorldLocation* pLocation;                      // 20
    const IAIWorldLocation* pTargetLocation;                // 28
    BGSProcedureTravelExecState* pTravelExecState;          // 30
    MagicItem* pMagic;                                      // 38
    uint32_t uiSpellType;                                   // 40
    ObjectRefHandle hCaster;                                // 44
    ObjectRefHandle hTarget;                                // 48
    CastingSource eCastingSource;                           // 4c
    int16_t sSpellsToCast;                                  // 50
    float fTimer;                                           // 54
    float fMaxRange;                                        // 58
};

// src: PC_PDB_2019 0x14070d0f0
void BGSProcedureUseMagicExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    bool bhasTargetLocation = pTargetLocation != 0;
    apSaveGameBuffer->Write(bhasTargetLocation);
    if (bhasTargetLocation) {
        apSaveGameBuffer->SaveString(pTargetLocation->GetSaveTypeName().QString(), 0);
        pTargetLocation->SaveGame(apSaveGameBuffer);
    }
    bool btravelExecState = pTravelExecState != 0;
    apSaveGameBuffer->Write(btravelExecState);
    if (btravelExecState)
        pTravelExecState->SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->SaveFormID(pMagic, 0);
    apSaveGameBuffer->Write(uiSpellType);
    apSaveGameBuffer->SaveDataEndian(&eCastFailureInfo, sizeof(eCastFailureInfo), sizeof(eCastFailureInfo), 0);
    SaveRef(apSaveGameBuffer, hCaster);
    SaveRef(apSaveGameBuffer, hTarget);
    apSaveGameBuffer->Write(sSpellsToCast);
    apSaveGameBuffer->Write(fTimer);
    apSaveGameBuffer->SaveDataEndian(&eMovementState, sizeof(eMovementState), sizeof(eMovementState), 0);
    apSaveGameBuffer->SaveDataEndian(&eCastingState, sizeof(eCastingState), sizeof(eCastingState), 0);
    apSaveGameBuffer->SaveDataEndian(&eCastingSource, sizeof(eCastingSource), sizeof(eCastingSource), 0);
}
}   // namespace f4m_14070d0f0

// @f4 0x14070d3d0
// BGSProcedureUseMagicExecState::LoadGame   bgsprocedureusemagic.cpp:1103
namespace f4m_14070d3e0 {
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

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString BGSTypedItem_TypeName;      // type name of the travel exec state

// src: RTTI (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (MagicItem)
class MagicItem : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<TESSpellCastEvent>)
class TESSpellCastEventSink
{
public:
    virtual ~TESSpellCastEventSink();
};

// src: reasoned name (reads a form ID and looks the form up)
template <class T>
inline T* LoadForm(BGSLoadGameBuffer* buffer)
{
    uint32_t formID = 0;
    buffer->LoadFormID(formID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(formID));
}

namespace MagicSystem
{
    // src: PC_PDB_2019 (MagicSystem::CastingSource)
    enum CastingSource
    {
        CS_LEFT_HAND,
    };
}

// src: PC_PDB_2019 (BGSProcedureUseMagicExecState)
class BGSProcedureUseMagicExecState : public IProcedureTreeExecState, public TESSpellCastEventSink
{
public:
    // src: PC_PDB_2019 (BGSProcedureUseMagicExecState::USEMAGIC_MOVEMENT_STATE)
    enum USEMAGIC_MOVEMENT_STATE
    {
        USEMAGIC_MOVEMENT_NONE,
    };
    // src: PC_PDB_2019 (BGSProcedureUseMagicExecState::USEMAGIC_CASTING_STATE)
    enum USEMAGIC_CASTING_STATE
    {
        USEMAGIC_CASTING_NONE,
    };
    // src: PC_PDB_2019 (BGSProcedureUseMagicExecState::USEMAGIC_FAILURE_REASON)
    enum USEMAGIC_FAILURE_REASON
    {
        USEMAGIC_FAILURE_NONE,
    };

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    USEMAGIC_MOVEMENT_STATE eMovementState;                 // 10
    USEMAGIC_CASTING_STATE eCastingState;                   // 14
    USEMAGIC_FAILURE_REASON eCastFailureInfo;               // 18
    const IAIWorldLocation* pLocation;                      // 20
    const IAIWorldLocation* pTargetLocation;                // 28
    BGSProcedureTravelExecState* pTravelExecState;          // 30
    MagicItem* pMagic;                                      // 38
    uint32_t uiSpellType;                                   // 40
    BSPointerHandle<TESObjectREFR> hCaster;                 // 44
    BSPointerHandle<TESObjectREFR> hTarget;                 // 48
    MagicSystem::CastingSource eCastingSource;              // 4c
    int16_t sSpellsToCast;                                  // 50
    float fTimer;                                           // 54
    float fMaxRange;                                        // 58
};

// src: PC_PDB_2019 0x14070d3e0
void BGSProcedureUseMagicExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.BSFixedString_dtor();
    }
    bool bhasTargetLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasTargetLocation, sizeof(bhasTargetLocation), sizeof(bhasTargetLocation));
    if (bhasTargetLocation) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pTargetLocation = location;
        string.BSFixedString_dtor();
    }
    bool btravelExecState;
    apLoadGameBuffer->LoadDataEndian(&btravelExecState, sizeof(btravelExecState), sizeof(btravelExecState));
    if (btravelExecState) {
        IProcedureTreeExecState* state = 0;
        IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ProcedureTreeExecStateFactory>::QInstance().GetCreator(BGSTypedItem_TypeName);
        if (creator)
            state = creator->Create();
        pTravelExecState = static_cast<BGSProcedureTravelExecState*>(state);
        pTravelExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }
    pMagic = LoadForm<MagicItem>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&uiSpellType, sizeof(uiSpellType), sizeof(uiSpellType));
    apLoadGameBuffer->LoadDataEndian(&eCastFailureInfo, sizeof(eCastFailureInfo), sizeof(eCastFailureInfo));
    apLoadGameBuffer->LoadFormID(hCaster);
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&sSpellsToCast, sizeof(sSpellsToCast), sizeof(sSpellsToCast));
    apLoadGameBuffer->LoadDataEndian(&fTimer, sizeof(fTimer), sizeof(fTimer));
    apLoadGameBuffer->LoadDataEndian(&eMovementState, sizeof(eMovementState), sizeof(eMovementState));
    apLoadGameBuffer->LoadDataEndian(&eCastingState, sizeof(eCastingState), sizeof(eCastingState));
    apLoadGameBuffer->LoadDataEndian(&eCastingSource, sizeof(eCastingSource), sizeof(eCastingSource));
}
}   // namespace f4m_14070d3e0

// @f4 0x14070d730
// BGSProcedureUseMagicExecState::InitLoadGame   bgsprocedureusemagic.cpp:1151
namespace f4m_14070d740 {
struct Cls_14070d740 {
    uint8_t unk00[0x20];
    void* ptr20;
    void* ptr28;
};

extern "C" void BGSProcedureUseMagicExecState_InitLoadGame(Cls_14070d740* self, void* arg)
{
    void* p = self->ptr20;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vt[0x1a])(p, arg);
    }
    void* q = self->ptr28;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        reinterpret_cast<void(*)(void*, void*)>(vt[0x1a])(q, arg);
    }
}
}   // namespace f4m_14070d740

// @f4 0x14070d790
// <lambda_17cffbbd4c0ed074ad6327e68d58f63a>::operator()   aiprocess.h:1380
namespace f4m_14070d7a0 {
void BSTArray_Add(void* object);

int lambda_17cffbbd_op_call(void** object) {
    BSTArray_Add(*object);
    return 1;
}
}   // namespace f4m_14070d7a0

// @f4 0x14070d7c0
// <lambda_150b65a184253a17ebfce18b01032145>::operator()   aiprocess.h:1395
namespace f4m_14070d7d0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_150b65a1_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14070d7d0

// @f4 0x14070d810
// <lambda_11e8970145f07caf34d7d3242ed568ed>::operator()   bgsbasealias.h:166
namespace f4m_14070d820 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_11e89701_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14070d820

// @f4 0x14070d840
// <lambda_11e8970145f07caf34d7d3242ed568ed>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14070d850 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_11e89701(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14070d850

// @f4 0x14070da40
// UnitTestBGSProcedureUseMagic   bgsprocedureusemagic.cpp:1179
namespace f4m_14070da50 {
struct BSFixedString_14070da50 {
    const char* data;
};

struct _Obj_14070da50 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_14070da50 {
    void** vtbl;
    _Obj_14070da50* GetObj() {
        typedef _Obj_14070da50* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_14070da50 {
    const char* key;
    _Val_14070da50* val;
    _Entry_14070da50* next;
};

extern "C" {
    extern BSFixedString_14070da50 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_14070da50 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_14070da50* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_14070da50* entries;

    _Entry_14070da50* Find(uint32_t h, const BSFixedString_14070da50& key) {
        _Entry_14070da50* res = 0;
        if (entries) {
            _Entry_14070da50* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_14070da50* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_14070da50() {
    _Table_14070da50* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_14070da50& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_14070da50* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_14070da50* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_14070da50

// @f4 0x14070db00
// <lambda_1b3996f3ba73acc96a16b39610655ba2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14070db10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1b3996f3_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14070db10

// @f4 0x14070db80
// <lambda_70fcc99665472badfd532a131107d74e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14070db90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_70fcc996_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14070db90

// @f4 0x14070dc00
// <lambda_ffdc6cd4ae748921eafcf45650ab28ad>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14070dc10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ffdc6cd4_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14070dc10

// @f4 0x14070dcb0
// <lambda_d0411e155e486f196bafc6fc25d4560e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14070dcc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d0411e15_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14070dcc0

// @f4 0x14070dcd0
// <lambda_d0411e155e486f196bafc6fc25d4560e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14070dce0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_d0411e15(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14070dce0

// @f4 0x14070dd00
// <lambda_990a531eb03a4fda0232002d80889641>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14070dd10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_990a531e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14070dd10

// @f4 0x14070dd50
// <lambda_990a531eb03a4fda0232002d80889641>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14070dd60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_990a531e(ManagedObject* const& object)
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
}   // namespace f4m_14070dd60

// @f4 0x14070ddd0
// <lambda_24b9299af6361255f5d2d569eaf3bfc3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14070dde0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_24b9299a_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14070dde0

// @f4 0x14070de20
// <lambda_24b9299af6361255f5d2d569eaf3bfc3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14070de30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_24b9299a(ManagedObject* const& object)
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
}   // namespace f4m_14070de30

// @f4 0x14070dea0
// <lambda_51d412c591c96748bd468261ae0181e2>::operator()   aiprocess.h:1441
namespace f4m_14070deb0 {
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
int lambda_51d412c5_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14070deb0

// @f4 0x14070dee0
// <lambda_e9235cfdaa094831f27fb3a06ad1a5f5>::operator()   aiprocess.h:1453
namespace f4m_14070def0 {
void BSTArray_Add_2(void* apArg1);

int lambda_e9235cfd_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14070def0

// @f4 0x14070e070
// <lambda_2d0189154f25afc8b7cefa9a845c80eb>::operator()   aiprocess.h:1441
namespace f4m_14070e080 {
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
int lambda_2d018915_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14070e080

// @f4 0x14070e110
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_b6486154d19ee31ddd0bce25bef717f4> >   bstarray.h:712
namespace f4m_14070e120 {
struct Procedure;
struct Actor;
struct ProcedureContext;

struct ProcedureVisitor
{
    Actor* actor;
    ProcedureContext* context;
};

struct ProcedureList
{
    Procedure** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Procedure** Iterator(uint32_t index, uint32_t entryCount) const
    {
        Procedure** iterator = 0;
        if (entryCount)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

uint32_t BGSEquipSlot_ForEachBaseSlot(Procedure* procedure, Actor* actor, ProcedureContext* context);

uint32_t BSTArray_ForEach(const ProcedureList* procedures, const ProcedureVisitor* visitor)
{
    uint32_t status = 1;
    const uint32_t count = procedures->count;
    Procedure** current = procedures->Iterator(0, count);
    Procedure** end = procedures->Iterator(count, count);
    for (; current != end; ++current)
    {
        status = BGSEquipSlot_ForEachBaseSlot(*current, visitor->actor, visitor->context);
        if (status != 1)
        {
            break;
        }
    }
    return status;
}
}   // namespace f4m_14070e120

// @f4 0x14070e1a0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<GetObjectbyPackObjTypeFunctor>   bstarray.h:688
namespace f4m_14070e1b0 {
// A 16-byte element of the visited array.
struct VisitedPair14070e1b0 {
    void* first;
    void* second;
};

struct VisitedPairArray14070e1b0 {
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator {
        VisitedPair14070e1b0* current;
        Iterator(VisitedPair14070e1b0* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        VisitedPair14070e1b0* operator*() const { return current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<VisitedPair14070e1b0*>(items.data)); }
    Iterator end()
    {
        return Iterator(itemCount.size == 0 ? 0 : static_cast<VisitedPair14070e1b0*>(items.data) + itemCount.size);
    }
};

int GetObjectbyPackObjTypeFunctor_op_call(void* visitor, VisitedPair14070e1b0* item);

// src: reasoned name (passes each element to the visitor; stops at the first result other than continue)
int BSTArray_ForEach_2(VisitedPairArray14070e1b0* array, void* visitor)
{
    int result = 1;
    for (VisitedPairArray14070e1b0::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
        result = GetObjectbyPackObjTypeFunctor_op_call(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14070e1b0

// @f4 0x14070e210
// BGSInventoryList::ForEach<GetObjectbyPackObjTypeFunctor>   bgsinventorylist.h:147
namespace f4m_14070e220 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14070e220 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock14070e220* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock14070e220* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14070e220 {
    explicit ReadLockGuard14070e220(ReadWriteLock14070e220* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard14070e220() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock14070e220* lock;
};

struct Collection14070e220 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14070e220 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection14070e220::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard14070e220 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_14070e220

// @f4 0x14070e260
// BGSEquipSlot::ForEachBaseSlot<<lambda_4f5e9e35d5480582dbe92c17a11fea95>,<lambda_e66c48023818e17c0ea473e67d2d6c02> >   bgsequipslot.h:126
namespace f4m_14070e270 {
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
}   // namespace f4m_14070e270

// @f4 0x14070e330
// TESContainer::ForEachContainerObject<<lambda_53eb7f7a50bfbe2be6e81b7d1be6836d> >   tescontainer.h:183
namespace f4m_14070e340 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t GetObjectbyPackObjTypeFunctor_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = GetObjectbyPackObjTypeFunctor_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14070e340

// @f4 0x14070e540
// LoadedReferenceMap::ForEachRef<<lambda_3dd6173c0e87827f7583dc3424c5616a> >   bgsloadedreferencecollection.h:59
namespace f4m_14070e550 {
class LockedKeyCollection;
class KeyTable14070e550;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl(KeyTable14070e550* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_14070e550(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable14070e550* table = reinterpret_cast<KeyTable14070e550*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace f4m_14070e550

// @f4 0x14070e580
// BGSLoadGameBuffer::LoadFormID<MagicItem>   bgsloadgamebuffer.h:123
namespace f4m_14070e590 {
// BGSLoadGameBuffer_LoadFormID: reads a form ID from the save stream and resolves it to a MagicItem (null when
// the form is missing or not a MagicItem). Returns whether the read succeeded.

class MagicItem : public TESForm
{
};

class LoadStream;

bool BGSLoadGameBuffer_LoadFormID_2(LoadStream* a_stream, unsigned int* a_formID);
TESForm* TESForm_GetFormByNumericID(unsigned int a_formID);

bool BGSLoadGameBuffer_LoadFormID(LoadStream* a_stream, MagicItem** a_item)
{
    unsigned int formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID_2(a_stream, &formID);
    *a_item = dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_14070e590

// @f4 0x14070e5e0
// AutoRegisterCreator<BGSProcedureUseMagic,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureUseMagic,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_14070e5f0 {
class BGSProcedureUseMagic;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureUseMagic, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_14070e5f0

// @f4 0x14070e630
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic,IProcedure>,B   bstfactory.h:205
namespace f4m_14070e640 {
// The constructor of the factory that registers the BGSProcedureUseMagic creator with the procedure factory
// manager under its name (class names from RTTI).

class BSFixedString;
class IProcedure;
class BGSProcedureUseMagic;

template <class Derived, class Base>
struct BSTDerivedCreator  // src: RTTI
{
    virtual Base* Create() const;
};

class CreatorTable
{
public:
    void BSTScatterTableBase_SetAtImpl(const BSFixedString& name, const void* const& creator);  // inserts name -> creator
};

template <class Key, class Base, int Size>
class BSTCreateFactoryManager  // src: RTTI
{
public:
    void* unknown000;
    CreatorTable creators;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;

ProcedureFactoryManager* BSTSingletonImplicit_QInstance();  // the manager singleton

template <class Creator, class Manager>
class AutoRegisterFactory : public Creator  // src: RTTI
{
public:
    AutoRegisterFactory(const BSFixedString& name);
};

template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>, ProcedureFactoryManager>::AutoRegisterFactory(
    const BSFixedString& name)
{
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(name, this);
}
}   // namespace f4m_14070e640

// @f4 0x14070e680
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>
namespace f4m_14070e690 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUseMagicParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_14070e690 {
    ParamArray_14070e690()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_14070e690();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_14070e690 {
    ParamList_14070e690() { flag = false; }

    ParamArray_14070e690 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_14070e690  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::BGSProcedureTyped();
}   // namespace f4m_14070e690

// @f4 0x14070e700
// BGSProcedureUseMagic::BGSProcedureUseMagic   bgsprocedureusemagic.h:66
namespace f4m_14070e710 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureUseMagic)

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
class BGSProcedureUseMagic : public BGSProcedureBase
{
public:
    BGSProcedureUseMagic();
};

BGSProcedureUseMagic::BGSProcedureUseMagic()
{
}
}   // namespace f4m_14070e710

// @f4 0x14070e7e0
// AutoRegisterCreator<BGSProcedureUseMagic,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_14070e7f0 {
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
}   // namespace f4m_14070e7f0

// @f4 0x14070e830
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_14070e840 {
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
}   // namespace f4m_14070e840

// @f4 0x14070e880
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::`scalar deleting destructor'
namespace f4m_14070e890 {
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
}   // namespace f4m_14070e890

// @f4 0x14070e8e0
// BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_14070e8f0 {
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
}   // namespace f4m_14070e8f0

// @f4 0x14070e930
// BSTDerivedCreator<BGSProcedureUseMagic,IProcedure>::`scalar deleting destructor'
namespace f4m_14070e940 {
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
//   BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureUseMagic_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_14070e940

// @f4 0x14070e980
// BSTEventSink<TESSpellCastEvent>::`scalar deleting destructor'
namespace f4m_14070e990 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfa168;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfa168;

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
}   // namespace f4m_14070e990

// @f4 0x14070e9d0
// BGSProcedureUseMagic::`scalar deleting destructor'
namespace f4m_14070e9e0 {
class BGSProcedureUseMagic;
void BGSProcedureBase_dtor(BGSProcedureUseMagic* procedure);   // base procedure destructor

// src: RTTI BGSProcedureUseMagic
class BGSProcedureUseMagic {
public:
    virtual ~BGSProcedureUseMagic() { BGSProcedureBase_dtor(this); }
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BGSProcedureUseMagic vtable slot 0, the scalar deleting destructor)
BGSProcedureUseMagic* BGSProcedureUseMagic_ScalarDeletingDestructor(BGSProcedureUseMagic* procedure, uint32_t flags)
{
    procedure->BGSProcedureUseMagic::~BGSProcedureUseMagic();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, procedure, 0);
    }
    return procedure;
}
}   // namespace f4m_14070e9e0

// @f4 0x14070ea30
// BGSProcedureUseMagicExecState::`scalar deleting destructor'
namespace f4m_14070ea40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cfa168[];
extern unsigned char DAT_142cfa188[];
extern unsigned char DAT_142cfa1d8[];
extern unsigned char DAT_1438cc980[];
void* TESObjectREFR_Events_UnregisterForSpellCast(void*);
void* BGSProcedureUseMagicExecState_RecycleChildren(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureUseMagicExecState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfa188;
    apArg1->m8 = DAT_142cfa1d8;
    BGSProcedureUseMagicExecState_RecycleChildren(apArg1, apArg2);
    TESObjectREFR_Events_UnregisterForSpellCast(&apArg1->m8);
    apArg1->m8 = DAT_142cfa168;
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
}   // namespace f4m_14070ea40

// @f4 0x14070eb70
// BSTDerivedCreator<BGSProcedureUseMagic,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_14070eb80 {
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
}   // namespace f4m_14070eb80
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x14070eb90
// Actor::GetMagicCaster   actor.h:2183
namespace f4m_14070eba0 {
uint64_t Actor_GetMagicCastingSource();
typedef uint64_t (*HelperCallback14070eba0_2b)(uint64_t, uint32_t);

void Actor_GetMagicCaster(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = Actor_GetMagicCastingSource();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x3e0);
    reinterpret_cast<HelperCallback14070eba0_2b>(value3)(arg1, static_cast<uint32_t>(callResult1));
    return;
}
}   // namespace f4m_14070eba0

// @f4 0x14070ebc0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_14070ebd0 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143741b50[];

unsigned char BGSProcedureTyped_GetParamRequired(void* apThis, unsigned int auiIndex)
{
	return DAT_143741b50[auiIndex].ucValue;
}
}   // namespace f4m_14070ebd0

// @f4 0x14070ebe0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_14070ebf0 {
extern "C" {
    extern void* kProcedureUseMagicParamTypes_f[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamName(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureUseMagicParamTypes_f[index];
}
}   // namespace f4m_14070ebf0

// @f4 0x14070ec00
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_14070ec10 {
extern "C" {
    extern void* DAT_143741b48[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143741b48[index];
}
}   // namespace f4m_14070ec10

// @f4 0x14070ec20
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_14070ec30 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_143741b48.
// src: reasoned (name unknown)
class Inner_14070ec30 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_14070ec30 {
    Inner_14070ec30* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_14070ec30 DAT_143741b48[];

struct Object_14070ec30 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_14070ec30::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_143741b48[a_index].object->Unk01();
}
}   // namespace f4m_14070ec30

// @f4 0x14070ec40
// GetObjectbyPackObjTypeFunctor::QFoundObj   package.h:608
namespace f4m_14070ec50 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* GetObjectbyPackObjTypeFunctor_QFoundObj(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14070ec50

// @f4 0x14070ec50
// MagicCaster::QIsCasting   magiccaster.h:186
namespace f4m_14070ec60 {
// MagicCaster_QIsCasting: whether the pointer at +0x28 is set.
// src: reasoned (name unknown)
struct Object_14070ec60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    void*    value;  // 28

    bool MagicCaster_QIsCasting();
};

bool Object_14070ec60::MagicCaster_QIsCasting()
{
    return value != 0;
}
}   // namespace f4m_14070ec60

// @f4 0x14070ec60
// MagicCaster::QMagicCasterState   magiccaster.h:127
namespace f4m_14070ec70 {
struct Object_14070ec70
{
    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Returns the 32-bit field at offset 0x30.
uint32_t MagicCaster_QMagicCasterState(const Object_14070ec70* object)
{
    return object->value;
}
}   // namespace f4m_14070ec70

// @f4 0x14070ec70
// BGSEquipSlot::QParent   bgsequipslot.h:99
namespace f4m_14070ec80 {
// BGSEquipSlot_QParent: returns entry a_index of the pointer array whose data is at +0x20.
// src: reasoned (name unknown)
struct Object_14070ec80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void**   data;  // 20

    void* BGSEquipSlot_QParent(uint32_t a_index);
};

void* Object_14070ec80::BGSEquipSlot_QParent(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_14070ec80

// @f4 0x14070ec80
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::QType   bgsprocedure.h:313
namespace f4m_14070ec90 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUseMagicParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_14070ec90

// @f4 0x14070ec90
// BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_14070eca0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_2;

class BGSProcedureUseMagicExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName_2;
}
}   // namespace f4m_14070eca0

// @f4 0x14070eca0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_14070ecb0 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_14070ecb0

// @f4 0x142a60b00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a60b10 {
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
}   // namespace f4m_142a60b10

// @f4 0x142a60b30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a60b40 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a60b40

// @f4 0x142a60b40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a60b50 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a60b50

// @f4 0x142a60b50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a60b60 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a60b60

// @f4 0x142a60b60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a60b70 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a60b70

// @f4 0x142a60b70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a60b80 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a60b80

// @f4 0x142a60b80
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a60b90 {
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
}   // namespace f4m_142a60b90

// @f4 0x142a60ba0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a60bb0 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_3);
    return atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a60bb0

// @f4 0x142a60bc0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a60bd0 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName_3();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName_3()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    return atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a60bd0

// @f4 0x142a60be0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60bf0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_3;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    return atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a60bf0

// @f4 0x142a60c00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60c10 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_2()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    return atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a60c10

// @f4 0x142a60c20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60c30 {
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
}   // namespace f4m_142a60c30

// @f4 0x142a60c40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60c50 {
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
}   // namespace f4m_142a60c50

// @f4 0x142a60c60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60c70 {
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
}   // namespace f4m_142a60c70

// @f4 0x142a60c80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60c90 {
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
}   // namespace f4m_142a60c90

// @f4 0x142a60ca0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60cb0 {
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
}   // namespace f4m_142a60cb0

// @f4 0x142a60cc0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60cd0 {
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
}   // namespace f4m_142a60cd0

// @f4 0x142a60ce0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60cf0 {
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
}   // namespace f4m_142a60cf0

// @f4 0x142a60d00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60d10 {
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
}   // namespace f4m_142a60d10

// @f4 0x142a60d20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60d30 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_12;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_11();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_11()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_12);
    return atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a60d30

// @f4 0x142a60d40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a60d50 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_2;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_12();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_12()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    return atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a60d50

// @f4 0x142a60d60
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142a60d70 {
void BSAttachTechniques_destroy_AttachTechniqueM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142a60d70

// @f4 0x142a60d70
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a60d80 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a60d80

// @f4 0x142a60d90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a60da0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a60da0

// @f4 0x142a60db0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a60dc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a60dc0

// @f4 0x142a60dc0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a60dd0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a60dd0

// @f4 0x142a60de0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a60df0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a60df0

// @f4 0x142a60e00
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a60e10 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a60e10

// @f4 0x142a60e20
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a60e30 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a60e30

// @f4 0x142a60e40
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a60e50 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a60e50

// @f4 0x142a60e60
// `dynamic initializer for 'kProcedureUseMagicParamTypes''   bgsprocedureusemagic.cpp:115
namespace f4m_142a60e70 {
class BGSPackageDataBool;
class BGSPackageDataFloat;
class BGSPackageDataInt;
class BGSPackageDataLocation;
class BGSPackageDataRef;
class BGSPackageDataTargetSelector;
class IAITarget;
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
extern PackageParameter kProcedureUseMagicParamTypes_f[];

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> LocationTypeCheck;
extern LocationTypeCheck DAT_145a05130;
extern unsigned DAT_145a05138;
extern void QInstanceS_2_destroy_Instance();

typedef BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector> TargetSelectorTypeCheck;
extern TargetSelectorTypeCheck DAT_1458cea80;
extern unsigned DAT_1458cea88;
extern void QInstanceS_2_destroy_Instance_2();

typedef BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> RefTypeCheck;
extern RefTypeCheck DAT_1458cd1a8;
extern unsigned DAT_1458cd1b0;
extern void QInstanceS_2_destroy_Instance_3();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck DAT_1458cd1b8;
extern unsigned DAT_1458cd1c0;
extern void QInstanceS_2_destroy_Instance_4();

typedef BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> FloatTypeCheck;
extern FloatTypeCheck DAT_1458cd1c8;
extern unsigned DAT_1458cd1d0;
extern void QInstanceS_2_destroy_Instance_5();

typedef BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> IntTypeCheck;
extern IntTypeCheck DAT_1458ceb08;
extern unsigned DAT_1458ceb10;
extern void QInstanceS_2_destroy_Instance_6();

void init_kProcedureUseMagicParamTypes()
{
    if (!(DAT_145a05138 & 1)) {
        DAT_145a05138 |= 1;
        new (&DAT_145a05130) LocationTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    kProcedureUseMagicParamTypes_f[0].checker = &DAT_145a05130;
    kProcedureUseMagicParamTypes_f[0].required = true;

    kProcedureUseMagicParamTypes_f[1].name = "Spell";
    if (!(DAT_1458cea88 & 1)) {
        DAT_1458cea88 |= 1;
        new (&DAT_1458cea80) TargetSelectorTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureUseMagicParamTypes_f[1].checker = &DAT_1458cea80;
    kProcedureUseMagicParamTypes_f[1].required = true;

    kProcedureUseMagicParamTypes_f[2].name = "Target";
    if (!(DAT_1458cd1b0 & 1)) {
        DAT_1458cd1b0 |= 1;
        new (&DAT_1458cd1a8) RefTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedureUseMagicParamTypes_f[2].checker = &DAT_1458cd1a8;
    kProcedureUseMagicParamTypes_f[2].required = true;

    kProcedureUseMagicParamTypes_f[3].name = "HoldWhenBlocked";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureUseMagicParamTypes_f[3].checker = &DAT_1458cd1b8;
    kProcedureUseMagicParamTypes_f[3].required = true;

    kProcedureUseMagicParamTypes_f[4].name = "CastTimeMin";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    kProcedureUseMagicParamTypes_f[4].checker = &DAT_1458cd1c8;
    kProcedureUseMagicParamTypes_f[4].required = true;

    kProcedureUseMagicParamTypes_f[5].name = "CastTimeMax";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    kProcedureUseMagicParamTypes_f[5].checker = &DAT_1458cd1c8;
    kProcedureUseMagicParamTypes_f[5].required = true;

    kProcedureUseMagicParamTypes_f[6].name = "CooldownTimeMin";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    kProcedureUseMagicParamTypes_f[6].checker = &DAT_1458cd1c8;
    kProcedureUseMagicParamTypes_f[6].required = true;

    kProcedureUseMagicParamTypes_f[7].name = "CooldownTimeMax";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    kProcedureUseMagicParamTypes_f[7].checker = &DAT_1458cd1c8;
    kProcedureUseMagicParamTypes_f[7].required = true;

    kProcedureUseMagicParamTypes_f[8].name = "NumToCastMin";
    if (!(DAT_1458ceb10 & 1)) {
        DAT_1458ceb10 |= 1;
        new (&DAT_1458ceb08) IntTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_6);
    }
    kProcedureUseMagicParamTypes_f[8].checker = &DAT_1458ceb08;
    kProcedureUseMagicParamTypes_f[8].required = true;

    kProcedureUseMagicParamTypes_f[9].name = "NumToCastMax";
    if (!(DAT_1458ceb10 & 1)) {
        DAT_1458ceb10 |= 1;
        new (&DAT_1458ceb08) IntTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_6);
    }
    kProcedureUseMagicParamTypes_f[9].checker = &DAT_1458ceb08;
    kProcedureUseMagicParamTypes_f[9].required = true;

    kProcedureUseMagicParamTypes_f[10].name = "DualCast";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureUseMagicParamTypes_f[10].checker = &DAT_1458cd1b8;
    kProcedureUseMagicParamTypes_f[10].required = false;
}
}   // namespace f4m_142a60e70

// @f4 0x142a611b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a611c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05a14;
extern float DAT_145a05a18;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05a14 = fBS2HkScaleSC_f;
    DAT_145a05a18 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a611c0

// @f4 0x142a611e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a611f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05a04;
extern float DAT_145a05a08;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05a04 = fHk2BSScaleSC;
    DAT_145a05a08 = fHk2BSScaleSC;
}
}   // namespace f4m_142a611f0

// @f4 0x142bbc050
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbc060 {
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
void DestroyNiPtrArray_142bbc060() {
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
}   // namespace f4m_142bbc060

// @f4 0x142bbc0b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbc0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbc0c0

// @f4 0x142bbc0c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbc0d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbc0d0

// @f4 0x142bbc0d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbc0e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbc0e0

// @f4 0x142bbc0e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbc0f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbc0f0

// @f4 0x142bbc0f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbc100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbc100

// @f4 0x142bbc100
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''
namespace f4m_142bbc110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bbc110

// @f4 0x142bbc110
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::ProcedureTypeName''
namespace f4m_142bbc120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbc120

// @f4 0x142bbc120
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbc130

// @f4 0x142bbc130
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbc140

// @f4 0x142bbc140
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbc150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbc150

// @f4 0x142bbc150
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbc160

// @f4 0x142bbc160
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbc170

// @f4 0x142bbc170
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbc180

// @f4 0x142bbc180
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbc190

// @f4 0x142bbc190
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc1a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbc1a0

// @f4 0x142bbc1a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbc1b0

// @f4 0x142bbc1b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbc1c0

// @f4 0x142bbc1c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc1d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbc1d0

// @f4 0x142bbc1d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbc1e0

// @f4 0x142bbc1e0
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bbc1f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143741c80;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_143741c80); }
}   // namespace f4m_142bbc1f0

// @f4 0x142bbc1f0
// `BGSProcedureUseMagic::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureUseMagic''
namespace f4m_142bbc200 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureUseMagic_f;

void InitSDM_2_destroy_autoRegBGSProcedureUseMagic_2()
{
    autoRegBGSProcedureUseMagic_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbc200
