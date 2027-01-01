#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406d3c00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406d3c10 {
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
}   // namespace f4m_1406d3c10

// @f4 0x1406d3c20
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406d3c30 {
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
}   // namespace f4m_1406d3c30

// @f4 0x1406d3c60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406d3c70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406d3c70

// @f4 0x1406d3c70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406d3c80 {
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
}   // namespace f4m_1406d3c80

// @f4 0x1406d3cc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406d3cd0 {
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
}   // namespace f4m_1406d3cd0

// @f4 0x1406d3d10
// BGSProcedureFlee::GetNumParamsExpected   bgsprocedureflee.cpp:106
namespace f4m_1406d3d20 {
// src: RTTI .?AVBGSProcedureFlee@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlee {
public:
    virtual uint32_t BGSProcedureFlee_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 11 for this class.
uint32_t BGSProcedureFlee::BGSProcedureFlee_GetNumParamsExpected()
{
    return 11;
}
}   // namespace f4m_1406d3d20

// @f4 0x1406d3d20
// BGSProcedureFlee::Process   bgsprocedureflee.cpp:129
namespace f4m_1406d3d30 {
struct ActorProcess
{
    void AIProcess_SetFleeing(bool enabled);
};

struct Actor
{
    uint8_t actorState[0x300];
    ActorProcess* process;

    uint32_t Actor_GetProcessLevel();
};

struct PackageData;

struct ProcedureFlag
{
    void* dispatch;
    uint8_t flags;

    bool IsEnabled() const { return (flags & 2) ? true : false; }
};

struct ProcedureArgumentList
{
    ProcedureFlag* BGSProcedureBase_ParameterArray_GetParam(uint32_t index, PackageData* package);
};

struct ProcedureSubject
{
    Actor* actor;
    void* state;
    PackageData* package;
};

struct ProcedureContext
{
    ProcedureSubject* subject;
};

struct Procedure
{
    void* dispatch;
    ProcedureArgumentList arguments;

    void BGSProcedureFlee_ProcessHigh(ProcedureContext& context);
    void BGSProcedureFlee_ProcessLow(ProcedureContext& context);
    void BGSProcedureFlee_Process(ProcedureContext& context);
};

void Procedure::BGSProcedureFlee_Process(ProcedureContext& context)
{
    ProcedureSubject* subject = context.subject;
    Actor* actor = subject->actor;
    ActorProcess* process = actor->process;
    if (process)
    {
        ProcedureFlag* setting = arguments.BGSProcedureBase_ParameterArray_GetParam(9, subject->package);
        process->AIProcess_SetFleeing(setting ? setting->IsEnabled() : true);
        switch (actor->Actor_GetProcessLevel())
        {
        case 0:
            BGSProcedureFlee_ProcessHigh(context);
            break;
        case 1:
        case 2:
        case 3:
            BGSProcedureFlee_ProcessLow(context);
            break;
        }
    }
}
}   // namespace f4m_1406d3d30

// @f4 0x1406d3dc0
// BGSProcedureFlee::InitSDM   bgsprocedureflee.cpp:113
namespace f4m_1406d3dd0 {
class BGSProcedureFlee; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureFlee, IProcedure>         ProcedureFleeCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureFlee_f;
extern "C" uint32_t      DAT_145a05308;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureFlee();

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

void RegisterProcedureFleeFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Flee" );

    if ( ( DAT_145a05308 & 1 ) == 0 )
    {
        DAT_145a05308 |= 1;
        void* self = new ( &autoRegBGSProcedureFlee_f )
            AutoRegisterFactory<ProcedureFleeCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureFlee_f ) AutoRegisterCreator<BGSProcedureFlee, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureFlee );
    }
}
}   // namespace f4m_1406d3dd0

// @f4 0x1406d3ef0
// BGSProcedureFlee::UpdateExecState   bgsprocedureflee.cpp:162
namespace f4m_1406d3f00 {
class Actor;
class TESPackage;
class TESObjectREFR;
class ObjectListIterInterface;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package)
      : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &);
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual void TargetMethod8();
  virtual void TargetMethod9();
  virtual void TargetMethod10();
  virtual ObjectListIterInterface *GetObjectList();
};
class ObjectListItem : public IAITarget {
public:
  char itemData[40];
};
template <class T> class BSTArrayIterator {
public:
  T *current;
};
template <class T> class BSTArrayConstIterator {
public:
  const T *current;
};
class ObjectListIterInterface {
public:
  BSTArrayIterator<ObjectListItem> Begin();
  BSTArrayConstIterator<ObjectListItem> End() const;
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};
class FloatData : public IPackageData {
public:
  float value;
};

class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void LocationMethod1();
  virtual void LocationMethod2();
  virtual void LocationMethod3();
  virtual void LocationMethod4();
  virtual void LocationMethod5();
  virtual void LocationMethod6();
  virtual void LocationMethod7();
  virtual void LocationMethod8();
  virtual void LocationMethod9();
  virtual void LocationMethod10();
  virtual void LocationMethod11();
  virtual void LocationMethod12();
  virtual void LocationMethod13();
  virtual void LocationMethod14();
  virtual void LocationMethod15();
  virtual void LocationMethod16();
  virtual void LocationMethod17();
  virtual ObjectHandle GetReference() const;
  virtual bool IsValid() const;
  virtual void LocationMethod20();
  virtual void LocationMethod21();
  virtual void SetRadius(float);
  virtual const BSFixedString &GetTypeName() const;
};
struct LocationCreator {
  virtual ~LocationCreator();
  virtual IAIWorldLocation *Create() const;
  virtual void Destroy(const IAIWorldLocation *) const;
};
extern void *BSTSingletonImplicit_QInstance_2();
extern const LocationCreator *BSTFactoryManager_GetFactory(void *, const BSFixedString &);
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
};
class BGSProcedureFleeExecState {
public:
  void *typeInfo;
  const IAIWorldLocation *pLocation;
  class BGSProcedureTravelExecState *pTravelExecState;
  class BSPathingRequest *spRequest;
  NiPoint3 pFleePoint;
  float fFleeDist, fFleeDestinationRadius, fAvoidNodeRadius, fDialogueTimer,
      fMaxDistRemaining;
  struct AvoidList : BSTArrayHeapAllocator, BSTArrayBase {
  } AvoidRefsA;
  ObjectHandle hTeleportDoor, hRefFleeTo;
  bool bFleeSucceeded, bUseDynamicGoalLocation, bForgetDeadThreats, bQuiet,
      bFaceFleeTarget;

protected:
  void AddAvoidedRef(ObjectHandle ahRef);
  friend class BGSProcedureFlee;
};

class BGSPackageDataList;
struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureFleeExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *BGSProcedureBase_ParameterArray_GetParam(unsigned, BGSPackageDataList &) const;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  class IPackageDataAIWorldLocationHandle *
  AllocateLocation(BGSProcessContext &, unsigned,
                   const IAIWorldLocation *&) const;
};

extern const float DAT_14371b438, DAT_143727470;

class BGSProcedureFlee : public BGSProcedureBase {
  IPackageData *Param(const BGSProcessContext &context, unsigned index) const {
    return Parameters.BGSProcedureBase_ParameterArray_GetParam(index, context.Data());
  }

  float GetFloat(const BGSProcessContext &context, unsigned index,
                 float fallback) const {
    FloatData *param = static_cast<FloatData *>(Param(context, index));
    return param ? param->value : fallback;
  }
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Param(context, index);
    return pParam ? pParam->Boolean() : false;
  }

protected:
  void UpdateExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406d3f00
void BGSProcedureFlee::UpdateExecState(BGSProcessContext &arContext) const {
  BGSProcedureFleeExecState *pState = arContext.state;
  Actor &actor = *arContext.package->actor;
  BGSPackageDataList &data = *arContext.package->data;
  if (pState->AvoidRefsA.size == 0) {
    TargetData *pTarget =
        static_cast<TargetData *>(Parameters.BGSProcedureBase_ParameterArray_GetParam(0, data));
    if (pTarget) {
      TargetContext targContext(actor, arContext.package->package);
      ObjectListIterInterface *pList = pTarget->GetObjectList();
      if (pList) {
        BSTArrayIterator<ObjectListItem> iter = pList->Begin();
        BSTArrayConstIterator<ObjectListItem> end = pList->End();
        for (; iter.current != end.current; ++iter.current)
          pState->AddAvoidedRef(iter.current->GetTarget(targContext));
      } else {
        pState->AddAvoidedRef(pTarget->GetTarget(targContext));
      }
    }
  }
  const float minimumRadius = DAT_14371b438;
  pState->fFleeDestinationRadius = GetFloat(arContext, 3, minimumRadius);
  pState->fAvoidNodeRadius = GetFloat(arContext, 4, minimumRadius);
  pState->fFleeDist = GetFloat(arContext, 5, DAT_143727470);
  pState->bUseDynamicGoalLocation = GetBool(arContext, 2);
  pState->bForgetDeadThreats = GetBool(arContext, 7);
  pState->bQuiet = GetBool(arContext, 8);
  pState->bFaceFleeTarget = GetBool(arContext, 10);
  pState->fFleeDestinationRadius =
      pState->fFleeDestinationRadius > minimumRadius
          ? pState->fFleeDestinationRadius
          : minimumRadius;
  if (pState->bUseDynamicGoalLocation) {
    const IAIWorldLocation *location = pState->pLocation;
    if (location) {
      const BSFixedString &name = location->GetTypeName();
      const LocationCreator *factory = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance_2(), name);
      if (factory)
        factory->Destroy(location);
    }
    pState->pLocation = 0;
  } else if (!pState->pLocation || !pState->pLocation->IsValid()) {
    AllocateLocation(arContext, 1, pState->pLocation);
    if (pState->pLocation && pState->pLocation->IsValid())
      pState->hRefFleeTo = pState->pLocation->GetReference();
    else {
      pState->bUseDynamicGoalLocation = true;
      ObjectHandle cleared =
          BSPointerHandleManagerInterface<TESObjectREFR,
                                          HandleManager>::CreateHandle(0);
      pState->hRefFleeTo = cleared;
    }
  }
}
}   // namespace f4m_1406d3f00

// @f4 0x1406d4210
// BGSProcedureFlee::ProcessHigh   bgsprocedureflee.cpp:237
namespace f4m_1406d4220 {
class BSFixedString {
public:
  const char *data;
};
extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

class BGSPackageDataList;
class BGSProcessContext;
class AIProcess;

class IPackageData {
public:
  virtual ~IPackageData();
};
class BGSPackageDataBool : public IPackageData {
public:
  unsigned char bUnused : 1;
  bool bData : 1;
};

class RefrStub {
public:
  virtual void refr00();
  virtual void refr01();
  virtual void refr02();
  virtual void refr03();
  virtual void refr04();
  virtual void refr05();
  virtual void refr06();
  virtual void refr07();
  virtual void refr08();
  virtual void refr09();
  virtual void refr0a();
  virtual void refr0b();
  virtual void refr0c();
  virtual void refr0d();
  virtual void refr0e();
  virtual void refr0f();
  virtual void refr10();
  virtual void refr11();
  virtual void refr12();
  virtual void refr13();
  virtual void refr14();
  virtual void refr15();
  virtual void refr16();
  virtual void refr17();
  virtual void refr18();
  virtual void refr19();
  virtual void refr1a();
  virtual void refr1b();
  virtual void refr1c();
  virtual void refr1d();
  virtual void refr1e();
  virtual void refr1f();
  virtual void refr20();
  virtual void refr21();
  virtual void refr22();
  virtual void refr23();
  virtual void refr24();
  virtual void refr25();
  virtual void refr26();
  virtual void refr27();
  virtual void refr28();
  virtual void refr29();
  virtual void refr2a();
  virtual void refr2b();
  virtual void refr2c();
  virtual void refr2d();
  virtual void refr2e();
  virtual void refr2f();
  virtual void refr30();
  virtual void refr31();
  virtual void refr32();
  virtual void refr33();
  virtual void refr34();
  virtual void refr35();
  virtual void refr36();
  virtual void refr37();
  virtual void refr38();
  virtual void refr39();
  virtual void refr3a();
  virtual void refr3b();
  virtual void refr3c();
  virtual void refr3d();
  virtual void refr3e();
  virtual void refr3f();
  virtual void refr40();
  virtual void refr41();
  virtual void refr42();
  virtual void refr43();
  virtual void refr44();
  virtual void refr45();
  virtual void refr46();
  virtual void refr47();
  virtual void refr48();
  virtual void refr49();
  virtual void refr4a();
  virtual void refr4b();
  virtual void refr4c();
  virtual void refr4d();
  virtual void refr4e();
  virtual void refr4f();
  virtual void refr50();
  virtual void refr51();
  virtual void refr52();
  virtual void refr53();
  virtual void refr54();
  virtual void refr55();
  virtual void refr56();
  virtual void refr57();
  virtual void refr58();
  virtual void refr59();
  virtual void refr5a();
  virtual void refr5b();
  virtual void refr5c();
  virtual void refr5d();
  virtual void refr5e();
  virtual void refr5f();
  virtual void refr60();
  virtual void refr61();
  virtual void refr62();
  virtual void refr63();
  virtual void refr64();
  virtual void refr65();
  virtual void refr66();
  virtual void refr67();
  virtual void refr68();
  virtual void refr69();
  virtual void refr6a();
  virtual void refr6b();
  virtual void refr6c();
  virtual void refr6d();
  virtual void refr6e();
  virtual void refr6f();
  virtual void refr70();
  virtual void refr71();
  virtual void refr72();
  virtual void refr73();
  virtual void refr74();
  virtual void refr75();
  virtual void refr76();
  virtual void refr77();
  virtual void refr78();
  virtual void refr79();
  virtual void refr7a();
  virtual void refr7b();
  virtual void refr7c();
  virtual void refr7d();
  virtual void refr7e();
  virtual void refr7f();
  virtual void refr80();
  virtual void refr81();
  virtual void refr82();
  virtual void refr83();
  virtual void refr84();
  virtual void refr85();
  virtual void refr86();
  virtual void refr87();
  virtual void refr88();
  virtual void refr89();
  virtual void refr8a();
  virtual void refr8b();
  virtual void refr8c();
  virtual void refr8d();
  virtual void refr8e();
  virtual void refr8f();
  virtual void refr90();
  virtual void refr91();
  virtual void refr92();
  virtual void refr93();
  virtual void refr94();
  virtual void refr95();
  virtual void refr96();
  virtual void refr97();
  virtual void refr98();
  virtual void refr99();
  virtual void refr9a();
  virtual void refr9b();
  virtual void refr9c();
  virtual void refr9d();
  virtual void refr9e();
  virtual void refr9f();
  virtual void refra0();
  virtual void refra1();
  virtual void refra2();
  virtual void refra3();
  virtual void refra4();
  virtual void refra5();
  virtual void refra6();
  virtual void refra7();
  virtual void refra8();
  virtual void refra9();
  virtual void refraa();
  virtual void refrab();
  virtual void refrac();
  virtual void refrad();
  virtual void refrae();
  virtual void refraf();
  virtual void refrb0();
  virtual void refrb1();
  virtual void refrb2();
  virtual void refrb3();
  virtual void refrb4();
  virtual void refrb5();
  virtual void refrb6();
  virtual void refrb7();
  virtual void refrb8();
  virtual void refrb9();
  virtual void refrba();
  virtual void refrbb();
  virtual void refrbc();
  virtual void refrbd();
  virtual void refrbe();
  virtual void refrbf();
  virtual void refrc0();
  virtual void refrc1();
  virtual void refrc2();
  virtual void refrc3();
  virtual void refrc4();
  virtual void refrc5();
  virtual void refrc6();
  virtual void refrc7();
  virtual void refrc8();
  virtual void refrc9();
  virtual void refrca();
  virtual void refrcb();
  virtual void refrcc();
  virtual void refrcd();
  virtual void refrce();
  virtual void refrcf();
  virtual void refrd0();
  virtual void refrd1();
  virtual void refrd2();
  virtual void refrd3();
  virtual void refrd4();
  virtual void refrd5();
  virtual void refrd6();
  virtual void refrd7();
  virtual void refrd8();
  virtual void refrd9();
  virtual void refrda();
  virtual void refrdb();
  virtual void refrdc();
  virtual void refrdd();
  virtual void refrde();
  virtual void refrdf();
  virtual void refre0();
  virtual void refre1();
  virtual void refre2();
  virtual void refre3();
  virtual void refre4();
  virtual void refre5();
  virtual void refre6();
  virtual void refre7();
  virtual void refre8();
  virtual void refre9();
  virtual void refrea();
  virtual void refreb();
  virtual void refrec();
  virtual void refred();
  virtual void refree();
  virtual void refref();
  virtual void refrf0();
  virtual void refrf1();
  virtual void refrf2();
  virtual void refrf3();
  virtual void refrf4();
  virtual void refrf5();
  virtual void refrf6();
  virtual void refrf7();
  virtual void refrf8();
  virtual void InitiateGetUpPackage() throw();
  char refrData[0x120];
};
class ActorState {
public:
  virtual void state00();
  virtual void state01();
  virtual void state02();
  virtual void state03();
  virtual void state04();
  virtual void state05();
  virtual void state06();
  virtual void state07();
  virtual void state08();
  virtual void state09();
  virtual void state0a();
  virtual void state0b();
  virtual void state0c();
  virtual void state0d();
  virtual void state0e();
  virtual void state0f();
  virtual void state10();
  virtual void state11();
  virtual void state12();
  virtual void state13();
  virtual void state14();
  virtual void state15();
  virtual void state16();
  virtual void state17();
  virtual void state18();
  virtual void state19();
  virtual void state1a();
  virtual void state1b();
  virtual void state1c();
  virtual void state1d();
  virtual void state1e();
  virtual void state1f();
  virtual void state20();
  virtual void state21();
  virtual void state22();
  virtual void state23();
  virtual unsigned int DoGetSitSleepState() const throw();
  char stateData[8];
};
class Actor : public RefrStub, public ActorState {
public:
  bool IsInSittingSleepingState(bool abIncludeMount) throw();
  char actorData[0x1c8];
  AIProcess *currentProcess;
};

class IAIWorldLocation {
public:
  virtual void loc00();
  virtual void loc01();
  virtual void loc02();
  virtual bool IsAt(Actor *apActor) const throw();
  virtual void loc04();
  virtual void loc05();
  virtual void loc06();
  virtual void loc07();
  virtual void loc08();
  virtual void loc09();
  virtual void loc0a();
  virtual void loc0b();
  virtual void loc0c();
  virtual void loc0d();
  virtual void loc0e();
  virtual void loc0f();
  virtual void loc10();
  virtual void loc11();
  virtual void loc12();
  virtual bool IsValid() const throw();
};

class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
};
class BGSProcedureTravelExecState : public IProcedureTreeExecState {
public:
  void Init(const IAIWorldLocation *apDestination) throw();
  void Process(BGSProcessContext &arContext, bool abRideHorse) throw();
};
class BGSProcedureFleeExecState : public IProcedureTreeExecState {
public:
  void ProcessHigh(BGSProcessContext &arContext, bool abRideHorse) throw();
  IAIWorldLocation *pFleeLocation;
  BGSProcedureTravelExecState *pTravelExecState;
};

struct IBSTCreator {
  virtual ~IBSTCreator();
  virtual IProcedureTreeExecState *Create() throw();
};
struct FactoryEntry {
  const char *key;
  IBSTCreator *value;
  FactoryEntry *next;
};
struct BSTFactoryManager {
  char pad0[0xc];
  unsigned capacity;
  char pad10[8];
  FactoryEntry *sentinel;
  FactoryEntry local[256];
  FactoryEntry *entries;

  __forceinline FactoryEntry *Find(const BSFixedString &name) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, (unsigned __int64)name.data, 0);
    FactoryEntry *found = 0;
    if (entries) {
      FactoryEntry *e = entries + (hash & (capacity - 1));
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
extern BSTFactoryManager &BSTSingletonImplicit_QInstance_3() throw();
extern BSFixedString BGSTypedItem_TypeName;

struct ProcessContextData {
  Actor *pActor;
  void *pPackage;
  BGSPackageDataList *pDataList;
};
class BGSProcessContext {
public:
  BGSPackageDataList &GetDataList() const { return *pData->pDataList; }
  ProcessContextData *pData;
  IProcedureTreeExecState *pExecState;
};

class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    IPackageData *BGSProcedureBase_ParameterArray_GetParam(unsigned int aiIndex, BGSPackageDataList &aPackageDataList) const throw();
    void *pTypes;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Params;
};
class BGSProcedureFlee : public BGSProcedureBase {
protected:
  void UpdateExecState(BGSProcessContext &arContext) const throw();
  void ProcessHigh(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406d4220
void BGSProcedureFlee::ProcessHigh(BGSProcessContext &arContext) const {
  Actor *pactor = arContext.pData->pActor;
  if (pactor->currentProcess) {
    BGSProcedureFleeExecState *pexecState = static_cast<BGSProcedureFleeExecState *>(arContext.pExecState);
    UpdateExecState(arContext);
    unsigned int eSitSleepState = pactor->DoGetSitSleepState();
    if (pactor->IsInSittingSleepingState(false)) {
      pactor->InitiateGetUpPackage();
    } else if (pexecState->pFleeLocation && pexecState->pFleeLocation->IsValid() && !pexecState->pFleeLocation->IsAt(pactor)) {
      if (!pexecState->pTravelExecState) {
        IProcedureTreeExecState *pstate = 0;
        FactoryEntry *pentry = BSTSingletonImplicit_QInstance_3().Find(BGSTypedItem_TypeName);
        if (pentry && pentry->value)
          pstate = pentry->value->Create();
        BGSProcedureTravelExecState *ptravel = static_cast<BGSProcedureTravelExecState *>(pstate);
        pexecState->pTravelExecState = ptravel;
        ptravel->Init(pexecState->pFleeLocation);
      }
      if (pexecState->pTravelExecState) {
        BGSPackageDataBool *pparam = static_cast<BGSPackageDataBool *>(Params.BGSProcedureBase_ParameterArray_GetParam(6, arContext.GetDataList()));
        bool bRideHorse = pparam ? pparam->bData : false;
        pexecState->pTravelExecState->Process(arContext, bRideHorse);
      }
    } else if (!eSitSleepState) {
      BGSPackageDataBool *pparam = static_cast<BGSPackageDataBool *>(Params.BGSProcedureBase_ParameterArray_GetParam(6, arContext.GetDataList()));
      bool bRideHorse = pparam ? pparam->bData : false;
      pexecState->ProcessHigh(arContext, bRideHorse);
    }
  }
}
}   // namespace f4m_1406d4220

// @f4 0x1406d43e0
// BGSProcedureFlee::ProcessLow   bgsprocedureflee.cpp:471
namespace f4m_1406d43f0 {
class Actor;

// A procedure object made by a factory.
class D43F0Object;

// A factory filed in the registry: slot 1 makes an object.
class D43F0Factory {
public:
    virtual void Unk00();
    virtual D43F0Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct D43F0Entry {
    const void* key;            // 00
    D43F0Factory* factory;      // 08
    D43F0Entry* next;           // 10
};

// The procedure handler registry.
struct D43F0Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    D43F0Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    D43F0Entry* entries;         // 1820
};

// A pooled type name.
struct D43F0Name {
    void* data;
};

// The procedure's target: slot 5 says whether an actor rules it out, slot 19 whether it is usable.
class D43F0Target {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool Excludes(Actor* actor);  // 5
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
    virtual bool IsUsable();              // 19
};

// What runs the procedure: the actor at +0x00 and the package at +0x10.
struct D43F0Owner {
    Actor* actor;     // 00
    void* unk08;      // 08
    void* package;    // 10
};

// The procedure's running state: its target, the procedure object and a timer part.
struct D43F0State {
    char unk00[0x08];           // 00
    D43F0Target* target;        // 08
    D43F0Object* object;        // 10
    char timer[0x08];           // 18
};

// The procedure's execution context.
struct D43F0Context {
    D43F0Owner* owner;    // 00
    D43F0State* state;    // 08
};

// A package data entry: flags at +0x08 (bit 1).
struct D43F0PackageData {
    char unk00[0x08];   // 00
    uint8_t flags;      // 08
};

extern D43F0Name BGSTypedItem_TypeName;  // the registered procedure type name

void BGSProcedureFlee_UpdateExecState(void* procedure, D43F0Context* context);                          // updates the procedure
void BGSProcessContext_SetNodeSucceeded(D43F0Context* context);                                           // finishes the procedure
D43F0Registry* BSTSingletonImplicit_QInstance_3();                                                      // the handler registry
void BSCRC32_GenerateCRC(uint32_t* result, const void* key, uint32_t seed);               // hashes a key
void BGSProcedureTravelExecState_Init(D43F0Object* object, D43F0Target* target);                       // sets the object's target
D43F0PackageData* BGSProcedureBase_ParameterArray_GetParam(void* data, uint32_t index, void* package);          // a package data entry, or NULL
void BGSProcedureTravelExecState_Process(D43F0Object* object, D43F0Context* context, bool flag);           // runs the object
void Actor_GetCurrentPathingRequest(Actor* actor, void* timer);                                       // updates the actor's timer

// The registry entry filed under a key, or NULL.
__forceinline D43F0Entry* D43F0Find(D43F0Registry* registry, const D43F0Name& key)
{
    D43F0Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.data, 0);
    D43F0Entry* entries = registry->entries;
    if (entries) {
        D43F0Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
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
__forceinline D43F0Object* D43F0Make(const D43F0Name& name)
{
    D43F0Object* object = NULL;
    D43F0Entry* entry = D43F0Find(BSTSingletonImplicit_QInstance_3(), name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// The actor's +0x300 part.
inline void* D43F0ActorPart(Actor* actor)
{
    return *reinterpret_cast<void**>(reinterpret_cast<char*>(actor) + 0x300);
}

// src: reasoned name (a procedure update step; the real name is not known yet).
// For an actor with its +0x300 part: updates the procedure, then finishes it when the target is missing, unusable or
// rules the actor out; otherwise makes the procedure object on first use (aimed at the target), runs it with the
// package's flag (data entry 6, bit 1) and updates the actor's timer.
void BGSProcedureFlee_ProcessLow(void* procedure, D43F0Context* context)
{
    Actor* actor = context->owner->actor;
    if (!D43F0ActorPart(actor)) {
        return;
    }
    D43F0State* state = context->state;
    BGSProcedureFlee_UpdateExecState(procedure, context);
    if (!state->target || !state->target->IsUsable() || state->target->Excludes(actor)) {
        BGSProcessContext_SetNodeSucceeded(context);
        return;
    }
    if (!state->object) {
        state->object = D43F0Make(BGSTypedItem_TypeName);
        BGSProcedureTravelExecState_Init(state->object, state->target);
        if (!state->object) {
            return;
        }
    }
    void* package = context->owner->package;
    D43F0PackageData* data = BGSProcedureBase_ParameterArray_GetParam(static_cast<char*>(procedure) + 8, 6, package);
    const bool flag = data ? (data->flags >> 1) & 1 : false;
    BGSProcedureTravelExecState_Process(state->object, context, flag);
    Actor_GetCurrentPathingRequest(actor, state->timer);
}
}   // namespace f4m_1406d43f0

// @f4 0x1406d4570
// BGSProcedureFleeExecState::BGSProcedureFleeExecState   bgsprocedureflee.cpp:531
namespace f4m_1406d4580 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count, uint32_t itemSize);

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint32_t BSUntypedPointerHandle_hNull;
extern const void* const DAT_142cf40c8[];

// The engine's heap-backed array of handles.  src: reasoned name
class HandleArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10

    inline explicit HandleArray(uint32_t count)
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&base);
        HeapAllocatorFunctor allocator(this);
        BSTArrayBase_InitialReserve(&base, allocator, count, sizeof(uint32_t));
    }
};

// Where the actor starts running from.  src: reasoned name
struct InitialPosition {
    float x;
    float y;
    float z;

    inline InitialPosition() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
};

// How far the flee attempt has got.  src: reasoned name
struct FleeStatus {
    uint32_t flags;
    bool finished;

    inline FleeStatus() : flags(0x100), finished(false) {}
};

// The execution state of the flee procedure.  src: RTTI (vtable)
class BGSProcedureFleeExecState {
public:
    const void* dispatch;                 // 0x00
    void* path;                           // 0x08
    void* target;                         // 0x10
    void* controller;                     // 0x18
    InitialPosition initialPosition;      // 0x20
    float maximumDistance;                // 0x2C
    float minimumDistance;                // 0x30
    float searchDistance;                 // 0x34
    float elapsedTime;                    // 0x38
    uint32_t attemptCount;                // 0x3C
    HandleArray candidates;               // 0x40
    uint32_t threat;                      // 0x58
    uint32_t destination;                 // 0x5C
    FleeStatus status;                    // 0x60
};

BGSProcedureFleeExecState* BGSProcedureFleeExecState_ctor(BGSProcedureFleeExecState* state)
{
    state->dispatch = DAT_142cf40c8;
    state->path = 0;
    state->target = 0;
    state->controller = 0;
    state->initialPosition.InitialPosition::InitialPosition();
    state->maximumDistance = 512.0f;
    state->minimumDistance = 256.0f;
    state->searchDistance = 256.0f;
    state->elapsedTime = 0.0f;
    state->attemptCount = 0;
    state->candidates.HandleArray::HandleArray(4);
    state->threat = BSUntypedPointerHandle_hNull;
    state->destination = BSUntypedPointerHandle_hNull;
    state->status.FleeStatus::FleeStatus();
    return state;
}
}   // namespace f4m_1406d4580

// @f4 0x1406d4650
// BGSProcedureFleeExecState::~BGSProcedureFleeExecState   bgsprocedureflee.cpp:536
namespace f4m_1406d4660 {
uint64_t BGSProcedureFleeExecState_RecycleChildren();
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
class DispatchInterface1406d4660_5c {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

extern unsigned char DAT_142cf40c8[];
extern unsigned char DAT_142c49808[];

uint64_t BGSProcedureFleeExecState_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cf40c8);
    BGSProcedureFleeExecState_RecycleChildren();
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value281 == 0)) {
        BSTArrayHeapAllocator_Deallocate(arg1 + 0x40);
        *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0;
    }
    BSTArrayBase_dtor(arg1 + 0x50);
    BSTArrayHeapAllocator_dtor(arg1 + 0x40);
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value691 == 0)) {
        const uint32_t atomicValue781 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value691 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue781 != 0)) {
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(value691);
            reinterpret_cast<DispatchInterface1406d4660_5c*>(value691)->Invoke(1);
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
    return reinterpret_cast<uintptr_t>(DAT_142c49808);
}
}   // namespace f4m_1406d4660

// @f4 0x1406d4e30
// BGSProcedureFleeExecState::RecycleChildren   bgsprocedureflee.cpp:1185
namespace f4m_1406d4e40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

class MyArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data != 0)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Object
{
    void* m0;
    Object2* pLocation;
    Object4* pTravelExecState;
    void* spRequest;
    float pFleePointX;
    float pFleePointY;
    float pFleePointZ;
    float fFleeDist;
    float fFleeDestinationRadius;
    float fAvoidNodeRadius;
    float fDialogueTimer;
    float fMaxDistRemaining;
    MyArray AvoidRefsA;
    int hTeleportDoor;
    int hRefFleeTo;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void* vf23();
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5();
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

extern int BSUntypedPointerHandle_hNull;
Object3* BSTFactoryManager_GetFactory(void*, void*);
void* BSTSingletonImplicit_QInstance_2();
Object5* BSTFactoryManager_GetFactory_2(void*, void*);
void* BSTSingletonImplicit_QInstance_3();

void BGSProcedureFleeExecState_RecycleChildren(Object* apArg1)
{
    if (apArg1->pLocation != 0)
    {
        void* value = apArg1->pLocation;
        void* result = apArg1->pLocation->vf23();
        void* result2 = BSTSingletonImplicit_QInstance_2();
        Object3* result3 = (Object3*)(BSTFactoryManager_GetFactory(result2, result));
        if (result3 != 0)
        {
            result3->vf2(value);
        }
    }
    if (apArg1->pTravelExecState != 0)
    {
        void* value7 = apArg1->pTravelExecState;
        void* result5 = apArg1->pTravelExecState->vf5();
        void* result6 = BSTSingletonImplicit_QInstance_3();
        Object5* result7 = (Object5*)(BSTFactoryManager_GetFactory_2(result6, result5));
        if (result7 != 0)
        {
            result7->vf2(value7);
        }
    }
    apArg1->pLocation = 0;
    apArg1->pTravelExecState = 0;
    apArg1->hTeleportDoor = BSUntypedPointerHandle_hNull;
    apArg1->hRefFleeTo = BSUntypedPointerHandle_hNull;
    apArg1->AvoidRefsA.clear();
}
}   // namespace f4m_1406d4e40

// @f4 0x1406d4f00
// BGSProcedureFleeExecState::CleanUp   bgsprocedureflee.cpp:1163
namespace f4m_1406d4f10 {
struct Container
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

void AIProcess_StopCurrentIdle(void* item, Container* container, int index, bool flag);
void AIProcess_SetFleeing(void* item, int index);

void BGSProcedureFleeExecState_CleanUp(void* object, Container* const& containerRef)
{
    Container* container = containerRef;
    void* item = container->unknown300;
    if (item != NULL)
    {
        AIProcess_StopCurrentIdle(item, container, 0, true);
        AIProcess_SetFleeing(item, 0);
    }
}
}   // namespace f4m_1406d4f10

// @f4 0x1406d4f40
// BGSProcedureFleeExecState::SaveGame   bgsprocedureflee.cpp:1073
namespace f4m_1406d4f50 {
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
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSProcedureFleeExecState)
class BGSProcedureFleeExecState : public IProcedureTreeExecState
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

    const IAIWorldLocation* pLocation;                      // 08
    BGSProcedureTravelExecState* pTravelExecState;          // 10
    BSTSmartPointer<BSPathingRequest> spRequest;            // 18
    NiPoint3 pFleePoint;                                    // 20
    float fFleeDist;                                        // 2c
    float fFleeDestinationRadius;                           // 30
    float fAvoidNodeRadius;                                 // 34
    float fDialogueTimer;                                   // 38
    float fMaxDistRemaining;                                // 3c
    ObjectRefHandleArray AvoidRefsA;                        // 40
    ObjectRefHandle hTeleportDoor;                          // 58
    ObjectRefHandle hRefFleeTo;                             // 5c
    bool bFleeSucceeded;                                    // 60
    bool bUseDynamicGoalLocation;                           // 61
    bool bForgetDeadThreats;                                // 62
    bool bQuiet;                                            // 63
    bool bFaceFleeTarget;                                   // 64
};

// src: PC_PDB_2019 0x1406d4f50
void BGSProcedureFleeExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    bool btravelExecState = pTravelExecState != 0;
    apSaveGameBuffer->Write(btravelExecState);
    if (btravelExecState)
        pTravelExecState->SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->Write(pFleePoint);
    apSaveGameBuffer->Write(fFleeDist);
    apSaveGameBuffer->Write(fFleeDestinationRadius);
    apSaveGameBuffer->Write(fAvoidNodeRadius);
    apSaveGameBuffer->Write(fDialogueTimer);
    apSaveGameBuffer->Write(fMaxDistRemaining);
    const ObjectRefHandleArray* refs = &AvoidRefsA;
    const uint32_t count = refs ? AvoidRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveRef(apSaveGameBuffer, (*refs)[i]);
    SaveRef(apSaveGameBuffer, hTeleportDoor);
    SaveRef(apSaveGameBuffer, hRefFleeTo);
    apSaveGameBuffer->Write(bFleeSucceeded);
    apSaveGameBuffer->Write(bUseDynamicGoalLocation);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_1406d4f50

// @f4 0x1406d5350
// BGSProcedureFleeExecState::LoadGame   bgsprocedureflee.cpp:1111
namespace f4m_1406d5360 {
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

// src: PC_PDB_2019 (BGSProcedureFleeExecState)
class BGSProcedureFleeExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                                                  // 08
    BGSProcedureTravelExecState* pTravelExecState;                                      // 10
    BSTSmartPointer<BSPathingRequest> spRequest;                                        // 18
    NiPoint3 pFleePoint;                                                                // 20
    float fFleeDist;                                                                    // 2c
    float fFleeDestinationRadius;                                                       // 30
    float fAvoidNodeRadius;                                                             // 34
    float fDialogueTimer;                                                               // 38
    float fMaxDistRemaining;                                                            // 3c
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> AvoidRefsA;         // 40
    BSPointerHandle<TESObjectREFR> hTeleportDoor;                                       // 58
    BSPointerHandle<TESObjectREFR> hRefFleeTo;                                          // 5c
    bool bFleeSucceeded;                                                                // 60
    bool bUseDynamicGoalLocation;                                                       // 61
    bool bForgetDeadThreats;                                                            // 62
    bool bQuiet;                                                                        // 63
    bool bFaceFleeTarget;                                                               // 64
};

// src: PC_PDB_2019 0x1406d5360
void BGSProcedureFleeExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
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
    apLoadGameBuffer->LoadDataEndian(&pFleePoint, sizeof(pFleePoint), sizeof(pFleePoint.x));
    apLoadGameBuffer->LoadDataEndian(&fFleeDist, sizeof(fFleeDist), sizeof(fFleeDist));
    apLoadGameBuffer->LoadDataEndian(&fFleeDestinationRadius, sizeof(fFleeDestinationRadius), sizeof(fFleeDestinationRadius));
    apLoadGameBuffer->LoadDataEndian(&fAvoidNodeRadius, sizeof(fAvoidNodeRadius), sizeof(fAvoidNodeRadius));
    apLoadGameBuffer->LoadDataEndian(&fDialogueTimer, sizeof(fDialogueTimer), sizeof(fDialogueTimer));
    apLoadGameBuffer->LoadDataEndian(&fMaxDistRemaining, sizeof(fMaxDistRemaining), sizeof(fMaxDistRemaining));
    const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    AvoidRefsA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i)
        apLoadGameBuffer->LoadFormID(AvoidRefsA[i]);
    apLoadGameBuffer->LoadFormID(hTeleportDoor);
    apLoadGameBuffer->LoadFormID(hRefFleeTo);
    apLoadGameBuffer->LoadDataEndian(&bFleeSucceeded, sizeof(bFleeSucceeded), sizeof(bFleeSucceeded));
    apLoadGameBuffer->LoadDataEndian(&bUseDynamicGoalLocation, sizeof(bUseDynamicGoalLocation), sizeof(bUseDynamicGoalLocation));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    stream.Stream().ReadRequest(spRequest);
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace f4m_1406d5360

// @f4 0x1406d5630
// BGSProcedureFleeExecState::InitLoadGame   bgsprocedureflee.cpp:1153
namespace f4m_1406d5640 {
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

    void BGSProcedureFleeExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BGSProcedureFleeExecState_InitLoadGame(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_1406d5640

// @f4 0x1406d5d10
// BGSProcedureFleeExecState::FindTeleportDoor   bgsprocedureflee.cpp:544
namespace f4m_1406d5d20 {
// src: PC_PDB_2019 0x1406d5d20 (Shared/AI/BGSProcedureFlee.cpp)

// The value of a handle that refers to nothing.
extern uint32_t BSUntypedPointerHandle_hNull;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs)
    {
        this->uiHandle = aRhs.uiHandle;
        return *this;
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t QRefCount() const { return uiRefCount & 0x3ff; }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;   // 08
};

class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t unk030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // b8
    uint8_t unk0c0[0xd0 - 0xc0];
    NiPoint3 Location;            // d0 (OBJ_REFR::location)
    uint8_t unk0dc[0x110 - 0xdc];
};

class Actor : public TESObjectREFR {
};

// A smart pointer to a reference-counted handle object.
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject)
    {
        T* old = m_pObject;
        if (old != apObject) {
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && apObject->QRefCount() == 0)
            return BSPointerHandle<T>();
        return CreateHandle(apObject);
    }
};

class TESDataHandler {
public:
    void EnumReferencesCloseToPoint(TESObjectCELL* apCell, const NiPoint3& arPoint, float afRadius, const NiPoint3& arCenter,
                                    float afCenterRadius, bool (*apCallback)(TESObjectREFR*, __int64), __int64 aiUserData);
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler singleton
extern float DAT_142cf41fc;             // search radius for teleport doors

// TESObjectREFR::GetPersistFlagValue in the symbol map.
bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);

// TrySetReferenceTarget: keeps the nearest teleport door away from the threat.
bool BGSProcedureFleeExecState_EvaluateReferenceforTeleportDoor(TESObjectREFR* apRef, TESObjectREFR* apActor);

// The threat being fled from and the door found, shared with the search callback.
extern TESObjectREFR* pcombatActor;
extern NiPointer<TESObjectREFR> spstaticTeleportDoor_f;

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureFleeExecState : public IProcedureTreeExecState {
protected:
    bool FindTeleportDoor(Actor* apActor, TESObjectREFR* apThreat);

    uint8_t unk08[0x58 - 0x08];
    BSPointerHandle<TESObjectREFR> hTeleportDoor;   // 58
    BSPointerHandle<TESObjectREFR> hRefFleeTo;      // 5c
    bool bFleeSucceeded;                            // 60
    bool bUseDynamicGoalLocation;                   // 61
    bool bForgetDeadThreats;                        // 62
    bool bQuiet;                                    // 63
    bool bFaceFleeTarget;                           // 64
};

bool BGSProcedureFleeExecState::FindTeleportDoor(Actor* apActor, TESObjectREFR* apThreat)
{
    if (!bUseDynamicGoalLocation)
        return false;
    if (!apThreat)
        return false;

    pcombatActor = apThreat;
    if (TESObjectREFR_GetRefPersists(apActor)) {
        DAT_1458cf080->EnumReferencesCloseToPoint(apActor->pParentCell, apActor->Location, DAT_142cf41fc, apActor->Location,
                                                  DAT_142cf41fc, (bool (*)(TESObjectREFR*, __int64))BGSProcedureFleeExecState_EvaluateReferenceforTeleportDoor, (__int64)apActor);
    }

    hTeleportDoor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(spstaticTeleportDoor_f);
    bool found = spstaticTeleportDoor_f != 0;
    pcombatActor = 0;
    spstaticTeleportDoor_f = 0;
    return found;
}
}   // namespace f4m_1406d5d20

// @f4 0x1406d5e10
// BGSProcedureFleeExecState::UpdateAvoidedRefList   bgsprocedureflee.cpp:1057
namespace f4m_1406d5e20 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

struct Owner {
    char unknown000[0x40];
    Member member;

    void BGSProcedureFleeExecState_UpdateAvoidedRefList();
};

void BSTArray_ConditionalRemove(Member* member, Owner** owner, int flags);

// Registers this object with its member.
void Owner::BGSProcedureFleeExecState_UpdateAvoidedRefList()
{
    Owner* self = this;
    BSTArray_ConditionalRemove(&member, &self, 0);
}
}   // namespace f4m_1406d5e20

// @f4 0x1406d6060
// BGSProcedureFleeExecState::AddAvoidedRef   bgsprocedureflee.cpp:746
namespace f4m_1406d6070 {
extern void* DAT_142c4a948;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t nCapacity, uint32_t nElemSize);

struct Functor_1406d6070 {
    void* m_o0;
    void* m_o8;
};

struct Array_1406d6070 {
    uint32_t* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint32_t m_o10;
};

struct Obj_1406d6070 {
    uint8_t m_o0[0x40];
    Array_1406d6070 m_o40;
};

void BGSProcedureFleeExecState_AddAvoidedRef(Obj_1406d6070* pThis, const uint32_t* pVal) {
    Array_1406d6070* pArr = &pThis->m_o40;
    uint32_t found = static_cast<uint32_t>(-1);
    uint32_t size = pArr->m_o10;
    for (uint32_t i = 0; i < size && found == static_cast<uint32_t>(-1); ++i) {
        if (pArr->m_o0[i] == *pVal) {
            found = i;
        }
    }
    if (found == static_cast<uint32_t>(-1)) {
        Functor_1406d6070 functor;
        functor.m_o0 = &DAT_142c4a948;
        functor.m_o8 = pArr;
        uint32_t idx = BSTArrayBase_AddUninitialized(&pArr->m_o10, &functor, pArr->m_o8, 4);
        if (idx != static_cast<uint32_t>(-1)) {
            uint32_t* pDst = pArr->m_o0 + idx;
            if (pDst) {
                *pDst = *pVal;
            }
        }
    }
}
}   // namespace f4m_1406d6070

// @f4 0x1406d6100
// BGSProcedureFleeExecState::RemoveAvoidedRef   bgsprocedureflee.cpp:754
namespace f4m_1406d6110 {
class TESObjectREFR;

template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    uint32_t value;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT {
public:
    bool operator==(const BSPointerHandle& other) const {
        return this->value == other.value;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:

    uint32_t Find(const T& item) const {
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFFu; ++i) {
            if (static_cast<const T*>(data)[i] == item) {
                found = i;
            }
        }
        return found;
    }
    void RemoveFastUnchecked(uint32_t index, uint32_t count = 1) {
        uint32_t tail = size - index - 1;
        uint32_t toMove = (tail < count) ? tail : count;
        MoveItems(data, index, size - toMove, toMove, sizeof(T));
        size -= count;
    }

};

class BGSProcedureFleeExecState {
public:
    uint64_t vtable;
    const void* pLocation;
    void* pTravelExecState;
    void* spRequest;
    float pFleePoint[3];
    float fFleeDist;
    float fFleeDestinationRadius;
    float fAvoidNodeRadius;
    float fDialogueTimer;
    float fMaxDistRemaining;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;

protected:
    void RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// src: PC_PDB_2019 0x1406d6110
void BGSProcedureFleeExecState::RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {

    uint32_t index = AvoidRefsA.Find(ahRef);
    if (index < AvoidRefsA.size) {
        AvoidRefsA.RemoveFastUnchecked(index, 1);
    }

}
}   // namespace f4m_1406d6110

// @f4 0x1406d6190
// BGSProcedureFleeExecState::SetRefFleeTo   bgsprocedureflee.cpp:703
namespace f4m_1406d61a0 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object whose low 10 flag bits count something at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(Handle* handle, Target* target);

// An object holding a handle at +0x5c.  src: reasoned name
struct HandleHolder {
    char unknown000[0x5c];
    Handle handle;

    void BGSProcedureFleeExecState_SetRefFleeTo(Target* target);
};

// Stores the target's handle, or the null handle for a target with no low flag bits.
void HandleHolder::BGSProcedureFleeExecState_SetRefFleeTo(Target* target)
{
    HandleHolder* self = this;
    if (target && !(target->flags & 0x3ff)) {
        self->handle = BSUntypedPointerHandle_hNull;
    } else {
        Handle made;
        BSPointerHandleManagerInterface_CreateHandle(&made, target);
        self->handle = made;
    }
}
}   // namespace f4m_1406d61a0

// @f4 0x1406d61e0
// BGSProcedureFleeExecState::SetTeleportDoor   bgsprocedureflee.cpp:695
namespace f4m_1406d61f0 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BSPointerHandleManagerInterface_CreateHandle(uint32_t* out);

struct Cls_1406d61f0 {
    uint8_t unk00[0x58];
    uint32_t field58;
};

extern "C" void BGSProcedureFleeExecState_SetTeleportDoor(Cls_1406d61f0* self, void* obj)
{
    uint32_t value;
    if (obj != nullptr && (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x28) & 0x3FF) == 0) {
        value = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandleManagerInterface_CreateHandle(&value);
    }
    self->field58 = value;
}
}   // namespace f4m_1406d61f0

// @f4 0x1406d6450
// BGSProcedureFleeExecState::EvaluateReferenceforTeleportDoor   bgsprocedureflee.cpp:804
namespace f4m_1406d6460 {
struct TESObjectCELL;  // src: RTTI
struct NiAVObject;     // src: RTTI
struct ReferenceQuery; // src: reasoned name, supplies both operands for the spatial check.
struct TargetFilter;   // src: reasoned name, supplies the restrictions on the target.

// src: reasoned layout of the reference-counted base.
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI for the class name. The intervening reference fields are provisional.
struct TESObjectREFR {
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsExcluded() const { return (formFlags >> 14) & 1; }
    bool IsInitiallyDisabled() const { return (formFlags >> 11) & 1; }

    void* formVtable;
    void* formSource;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t formMetadata;
    BSHandleRefObject handleRefObject;
    void* animationEventSink;
    void* animationGraphHolder;
    void* keywordInterface;
    void* actorValueInterface;
    uint64_t referenceState;
    void* baseObject;
    void* loadedData;
    void* extraData;
    void* extraDataLock;
    uint64_t transformState;
    uint64_t rotationXY;
    uint64_t rotationZAndPositionX;
    uint64_t positionYZ;
    uint64_t referenceScaleAndFlags;
    void* inventoryList;
    void* referenceLinks;
    void* referenceLock;
    uint64_t referenceMetadata;
    uint64_t cellState;
    uint64_t locationState;
    uint64_t streamingState;
    uint64_t attachmentState;
    TESObjectCELL* parentCell;
};

// src: reasoned name, determines when the alternate filter must be used.
struct TargetRestrictions {
    void* type;
    TargetFilter* filter;
    uint8_t flags;
};

// src: reasoned name, position and associated reference used by the spatial query.
struct QueryPoint {
    float x;
    float y;
    float z;
    TESObjectREFR* reference;
};

// src: reasoned name for the spatial query operand. Its field names are provisional.
struct QueryLocation {
    double positionX;
    double positionY;
    double positionZ;
    void* reference;
    void* context;
    uint64_t state;
};

extern TESObjectREFR* pcombatActor;
extern TESObjectREFR* spstaticTeleportDoor_f;
extern TESObjectCELL* pJailMarker;
extern ReferenceQuery* DAT_1458cd038;
extern const float DAT_142c4cfe4;
extern const float DAT_142cf41f8;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

bool TESObjectREFR_GetInterior(TESObjectREFR* reference);
float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* reference, TESObjectREFR* other, bool useBounds, bool ignoreHeight,
    bool allowUnloaded);
bool TESObjectREFR_IsAnOwner(TESObjectREFR* reference, TESObjectREFR* other, bool checkDirectly, bool ignoreDisabled);
NiAVObject* TESObjectREFR_GetTeleport(TESObjectREFR* reference);
TargetRestrictions* TESObjectREFR_GetLock(TESObjectREFR* reference);
bool Actor_HasObjects(TESObjectREFR* other, TargetFilter* filter, void* context, int evaluateAll, int index,
    int* result);
void Pathing_MakePathingLocation(ReferenceQuery* query, QueryLocation* location, TESObjectREFR* reference);
void DoorTeleportData_GetTeleportWorldLocation(NiAVObject* object, QueryPoint* point);
void Pathing_MakePathingLocation_2(ReferenceQuery* query, QueryLocation* location, const QueryPoint* point);
bool BSPathing_CanCreatePath(ReferenceQuery* query, const QueryLocation* from, const QueryLocation* to, void* context);
void BSPathingLocation_dtor(QueryLocation* location);

// src: reasoned name, retains the reference after the eligibility and spatial checks.
bool TrySetReferenceTarget(TESObjectREFR* reference, TESObjectREFR* target)
{
    if (!reference || reference->IsDeleted() || reference->IsExcluded() || reference->IsInitiallyDisabled()) {
        return false;
    }

    int filterResult = 0;
    if (!target) {
        return false;
    }
    if (reference->parentCell == pJailMarker || !TESObjectREFR_GetTeleport(reference)) {
        return false;
    }

    float radius = pcombatActor && TESObjectREFR_GetInterior(pcombatActor) ? DAT_142c4cfe4 : DAT_142cf41f8;
    float targetDistanceSquared = TESObjectREFR_GetDistanceSqFromReference(reference, target, false, false, true);
    float playerDistanceSquared = TESObjectREFR_GetDistanceSqFromReference(reference, pcombatActor, false, false, true);
    if (!(playerDistanceSquared > radius * radius || playerDistanceSquared > targetDistanceSquared)) {
        return false;
    }

    TargetRestrictions* restrictions = TESObjectREFR_GetLock(reference);
    if (restrictions && (restrictions->flags & 1) && !TESObjectREFR_IsAnOwner(reference, target, true, false)) {
        if (!restrictions->filter || !Actor_HasObjects(target, restrictions->filter, 0, 1, 0, &filterResult)) {
            return false;
        }
    }

    QueryLocation targetLocation;
    Pathing_MakePathingLocation(DAT_1458cd038, &targetLocation, target);

    NiAVObject* object = TESObjectREFR_GetTeleport(reference);
    QueryPoint point = {NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8, 0};
    DoorTeleportData_GetTeleportWorldLocation(object, &point);

    QueryLocation referenceLocation;
    Pathing_MakePathingLocation_2(DAT_1458cd038, &referenceLocation, &point);

    bool accepted;
    if (!BSPathing_CanCreatePath(DAT_1458cd038, &targetLocation, &referenceLocation, 0)) {
        accepted = false;
    } else {
        TESObjectREFR* previous = spstaticTeleportDoor_f;
        if (previous != reference) {
            _InterlockedIncrement(&reference->handleRefObject.refCount);
            spstaticTeleportDoor_f = reference;
            if (previous) {
                BSHandleRefObject* handle = &previous->handleRefObject;
                if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0) {
                    handle->DeleteThis();
                }
            }
        }
        accepted = true;
    }

    BSPathingLocation_dtor(&referenceLocation);
    BSPathingLocation_dtor(&targetLocation);
    return accepted;
}
}   // namespace f4m_1406d6460

// @f4 0x1406d66d0
// BGSProcedureFleeExecState::StartFleeDialogue   bgsprocedureflee.cpp:858
namespace f4m_1406d66e0 {
struct Owner_1406d66e0
{
    char pad[0x300];
    void* target;               // 0x300
};

struct Settings_145aa4388
{
    char pad[0xdfd];
    uint8_t flags;              // 0xdfd
};

struct Handler_1406d66e0
{
    char pad0[0x38];
    float timer;                // 0x38
    char pad1[0x63 - 0x3c];
    uint8_t disabled;           // 0x63
};

extern Settings_145aa4388* pPlayer;
extern float DAT_1437262e8;
extern float DAT_1437262d0;

bool PlayerCharacter_IsImportantConversationRunning(Settings_145aa4388* s);
float CombatFormulas_GetRandomBetween(float a, float b);
void AIProcess_ProcessGreet(void* target, void* owner, int a, int b, Settings_145aa4388* s, void* p, uint8_t c, uint8_t d, uint8_t e, uint8_t f);

void BGSProcedureFleeExecState_StartFleeDialogue(Handler_1406d66e0* self, Owner_1406d66e0*** ref)
{
    Owner_1406d66e0* owner = **ref;
    void* target = owner->target;
    if (target && self->timer <= 0.0f)
    {
        if (!PlayerCharacter_IsImportantConversationRunning(pPlayer) && !(pPlayer->flags & 0x10))
        {
            self->timer = CombatFormulas_GetRandomBetween(DAT_1437262d0, DAT_1437262e8);
            if (!self->disabled)
                AIProcess_ProcessGreet(target, owner, 3, 0x1d, pPlayer, 0, 0, 0, 0, 0);
        }
    }
}
}   // namespace f4m_1406d66e0

// @f4 0x1406d7340
// <lambda_b7c15fa61af4270d51c027a77e02b813>::operator()   aiprocess.h:1380
namespace f4m_1406d7350 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b7c15fa6_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406d7350

// @f4 0x1406d7370
// <lambda_27db0b3f25829be4a8a637cdf3b69fec>::operator()   aiprocess.h:1395
namespace f4m_1406d7380 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_27db0b3f_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406d7380

// @f4 0x1406d7570
// <lambda_a3b4bc66211bc791090b3a886ac46aee>::operator()   bgsprocedureflee.cpp:1059
namespace f4m_1406d7580 {
struct SmartPtr_14000ac90 {
    void* ptr;
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& out);

struct RefCountBase {
    void** vtable;
    uint32_t refCount;
};

template <int N>
struct VTablePad : VTablePad<N - 1> {
    virtual void pad(char (*)[N]) {}
};

template <>
struct VTablePad<0> {
    virtual void pad() {}
};

struct TESForm : VTablePad<191> {
    uint64_t field08;
    uint32_t flags;
    uint32_t field14;
    uint64_t field18;
    RefCountBase refBase;

    virtual bool ShouldRemove(bool arg);

    bool IsDisabled() const { return (flags >> 0xB) & 1; }
    bool IsDeleted() const { return (flags >> 0x5) & 1; }
};

struct FleeProcedure {
    uint64_t field00[12];
    uint16_t field60;
    uint8_t flag62;
};

struct FleeFleeLambda {
    FleeProcedure* procedure;

    int lambda_a3b4bc66_op_call(const unsigned int* arIter, bool& abRemove);
};

int FleeFleeLambda::lambda_a3b4bc66_op_call(const unsigned int* arIter, bool& abRemove)
{
    int remove = 0;
    SmartPtr_14000ac90 spref;
    spref.ptr = nullptr;

    ResolveHandle_14000ac90(arIter, spref);
    TESForm* form = static_cast<TESForm*>(spref.ptr);
    if (!form || form->IsDisabled())
        remove = 1;
    else if ((procedure->flag62 != 0 && form->ShouldRemove(false)) || form->IsDeleted())
        remove = 1;
    abRemove = *reinterpret_cast<bool*>(&remove);

    if (form) {
        RefCountBase* ref = &form->refBase;
        long previous = _InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1);
        uint32_t remaining = static_cast<uint32_t>(previous) - 1;
        if ((remaining & 0x3FF) == 0) {
            typedef void(__cdecl* DestructorFn)(RefCountBase*);
            DestructorFn destroy = reinterpret_cast<DestructorFn>(ref->vtable[1]);
            destroy(ref);
        }
    }
    return 1;
}
}   // namespace f4m_1406d7580

// @f4 0x1406d7630
// UnitTestBGSProcedureFlee   bgsprocedureflee.cpp:1199
namespace f4m_1406d7640 {
struct BSFixedString_1406d7640 {
    const char* data;
};

struct _Obj_1406d7640 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406d7640 {
    void** vtbl;
    _Obj_1406d7640* GetObj() {
        typedef _Obj_1406d7640* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406d7640 {
    const char* key;
    _Val_1406d7640* val;
    _Entry_1406d7640* next;
};

extern "C" {
    extern BSFixedString_1406d7640 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406d7640 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406d7640* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406d7640* entries;

    _Entry_1406d7640* Find(uint32_t h, const BSFixedString_1406d7640& key) {
        _Entry_1406d7640* res = 0;
        if (entries) {
            _Entry_1406d7640* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406d7640* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406d7640() {
    _Table_1406d7640* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1406d7640& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406d7640* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406d7640* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406d7640

// @f4 0x1406d76f0
// <lambda_9a41e84812493409103a7043ec76e7d2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406d7700 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9a41e848_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d7700

// @f4 0x1406d7770
// <lambda_b987c32392bbf1e20607e88a132b3f0b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406d7780 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b987c323_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d7780

// @f4 0x1406d7820
// <lambda_67462bc7b19cdea934903b9892fd3a74>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406d7830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_67462bc7_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406d7830

// @f4 0x1406d7870
// <lambda_67462bc7b19cdea934903b9892fd3a74>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406d7880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_67462bc7(ManagedObject* const& object)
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
}   // namespace f4m_1406d7880

// @f4 0x1406d78f0
// <lambda_86939938bfb64e7a73c72eab9ff6bcde>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406d7900 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_86939938_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406d7900

// @f4 0x1406d7910
// <lambda_86939938bfb64e7a73c72eab9ff6bcde>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406d7920 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_86939938(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406d7920

// @f4 0x1406d79a0
// <lambda_0aeaf3834c0aa3a1ae3d20614d5bf1e4>::operator()   aiprocess.h:1441
namespace f4m_1406d79b0 {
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
int lambda_0aeaf383_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406d79b0

// @f4 0x1406d79e0
// <lambda_a9fa575c3ffbd1211f7e952126010161>::operator()   aiprocess.h:1453
namespace f4m_1406d79f0 {
void BSTArray_Add_2(void* apArg1);

int lambda_a9fa575c_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406d79f0

// @f4 0x1406d7a20
// <lambda_93b267aa67a435b44faec8653ca522ab>::operator()   aiprocess.h:1441
namespace f4m_1406d7a30 {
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
int lambda_93b267aa_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406d7a30

// @f4 0x1406d7a50
// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequest>   bstsmartpointer.h:224
namespace f4m_1406d7a60 {
extern "C" long _InterlockedIncrement(long* value);
extern "C" long _InterlockedDecrement(long* value);

struct SharedObject
{
    virtual void unknown000(int flag);
    long refCount;
};

struct SharedPointer
{
    SharedObject* object;
};

SharedPointer* BSTSmartPointer_op_assign(SharedPointer* destination, SharedPointer* source)
{
    SharedObject* newObject = source->object;
    SharedObject* oldObject = destination->object;
    if (newObject)
        _InterlockedIncrement(&newObject->refCount);
    destination->object = newObject;
    if (oldObject)
    {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->unknown000(1);
    }
    return destination;
}
}   // namespace f4m_1406d7a60

// @f4 0x1406d7a90
// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlee>   bstsmartpointer.h:224
namespace f4m_1406d7aa0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign_2(RefCounted** apThis, RefCounted* const* apOther)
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
}   // namespace f4m_1406d7aa0

// @f4 0x1406d7cd0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_fd6042d759cfc159b9459f558d788a84> >   bstarray.h:614
namespace f4m_1406d7ce0 {
extern "C" int lambda_fd6042d7_op_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_1406d7ce0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_1406d7ce0 {
    uint32_t* ptr;
    UInt32EndIter_1406d7ce0(const UInt32Array_1406d7ce0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_1406d7ce0() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_1406d7ce0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_1406d7ce0(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_fd6042d7_op_call(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1406d7ce0

// @f4 0x1406d7e40
// AutoRegisterCreator<BGSProcedureFlee,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureFlee,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406d7e50 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142cf41b8[];
extern const void* const DAT_142cf41d8[];

struct FixedString1406d7e50 {
    const char* data;
};

struct FactoryManager1406d7e50 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1406d7e50* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString1406d7e50& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1406d7e50 {
    const void* const* vftable;

    AutoRegisterCreator1406d7e50* AutoRegisterCreator_ctor(const FixedString1406d7e50& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1406d7e50* AutoRegisterCreator1406d7e50::AutoRegisterCreator_ctor(const FixedString1406d7e50& name)
{
    vftable = DAT_142cf41b8;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142cf41d8;
    return this;
}
}   // namespace f4m_1406d7e50

// @f4 0x1406d7e90
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlee,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlee,IProcedure>,BSTCreate   bstfactory.h:205
namespace f4m_1406d7ea0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf41b8;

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
    object->vtable = &DAT_142cf41b8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406d7ea0

// @f4 0x1406d7ee0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>
namespace f4m_1406d7ef0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFleeParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406d7ef0 {
    ParamArray_1406d7ef0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406d7ef0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406d7ef0 {
    ParamList_1406d7ef0() { flag = false; }

    ParamArray_1406d7ef0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406d7ef0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406d7ef0

// @f4 0x1406d7f90
// BGSProcedureFlee::BGSProcedureFlee   bgsprocedureflee.h:54
namespace f4m_1406d7fa0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFlee)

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
class BGSProcedureFlee : public BGSProcedureBase
{
public:
    BGSProcedureFlee();
};

BGSProcedureFlee::BGSProcedureFlee()
{
}
}   // namespace f4m_1406d7fa0

// @f4 0x1406d80c0
// NiPointer<BSPathingAvoidNodeArray>::operator=   nismartpointer.h:143
namespace f4m_1406d80d0 {
extern "C" void BSTArrayRefCounted_DecRefCount(void* self);

struct RefCounted_1406d80d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    volatile long refCount;
};

extern "C" RefCounted_1406d80d0** NiPointer_op_assign(RefCounted_1406d80d0** self, RefCounted_1406d80d0** other)
{
    RefCounted_1406d80d0* incoming = *other;
    RefCounted_1406d80d0* current = *self;
    if (current != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            BSTArrayRefCounted_DecRefCount(current);
        }
    }
    return self;
}
}   // namespace f4m_1406d80d0

// @f4 0x1406d8110
// AutoRegisterCreator<BGSProcedureFlee,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406d8120 {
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
//   AutoRegisterCreator<BGSProcedureFlee, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureFlee_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406d8120

// @f4 0x1406d8160
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlee,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406d8170 {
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
}   // namespace f4m_1406d8170

// @f4 0x1406d81b0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::`scalar deleting destructor'
namespace f4m_1406d81c0 {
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
}   // namespace f4m_1406d81c0

// @f4 0x1406d8210
// BGSTypedItem<BGSProcedureFleeExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406d8220 {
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
}   // namespace f4m_1406d8220

// @f4 0x1406d8260
// BSTArrayRefCounted<BSPathingAvoidNode,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1406d8270 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object*);
void* BSTArrayHeapAllocator_dtor(Object*);

Object* BSTArrayRefCounted_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        if (apArg1->m0 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
            apArg1->m10 = 0;
        }
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace f4m_1406d8270

// @f4 0x1406d82f0
// BSTDerivedCreator<BGSProcedureFlee,IProcedure>::`scalar deleting destructor'
namespace f4m_1406d8300 {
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
//   BSTDerivedCreator<BGSProcedureFlee, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFlee_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406d8300

// @f4 0x1406d8340
// BGSProcedureFlee::`scalar deleting destructor'
namespace f4m_1406d8350 {
extern const unsigned char DAT_142cf3f48[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void BGSProcedureBase_dtor(void* p);
extern void MemoryManager_Deallocate(void* mgr, void* p, bool release);
extern void MemoryManager_UpdateInitState(void* mgr, unsigned* state);

// BGSProcedureFlee: only the vtable pointer is needed here. // src: PDB 1.10.155
struct BGSProcedureFlee {
    const void* vftable;
};

// Scalar deleting destructor for BGSProcedureFlee. // src: PDB 1.10.155
BGSProcedureFlee* BGSProcedureFlee_scalar_deleting_destructor(BGSProcedureFlee* self, int flags)
{
    self->vftable = DAT_142cf3f48;
    BGSProcedureBase_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1406d8350

// @f4 0x1406d83a0
// BGSProcedureFleeExecState::`scalar deleting destructor'
namespace f4m_1406d83b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureFleeExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureFleeExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureFleeExecState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406d83b0

// @f4 0x1406d84c0
// BSTArrayRefCounted<BSPathingAvoidNode,BSTArrayHeapAllocator>::DecRefCount   bstarrayptr.h:95
namespace f4m_1406d84d0 {
struct BSPathingAvoidNode;

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* pool, uint32_t* initState);
extern "C" void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);

struct BSTArrayRefCounted1406d84d0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    uint8_t pad18[4];
    uint32_t m_uiRefCount;
};

// src: PC_PDB_2019 0x1406d84d0
void BSTArrayRefCounted_DecRefCount(BSTArrayRefCounted1406d84d0* obj)
{
    if (_InterlockedDecrement((long*)&obj->m_uiRefCount) == 0) {
        if (obj) {
            if (*(void**)obj) {
                BSTArrayHeapAllocator_Deallocate(&obj->allocator);
                obj->count.size = 0;
            }
            if (*(void**)obj) {
                BSTArrayHeapAllocator_Deallocate(&obj->allocator);
                obj->count.size = 0;
            }
            BSTArrayBase_dtor(&obj->count);
            BSTArrayHeapAllocator_dtor(&obj->allocator);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        }
    }
}
}   // namespace f4m_1406d84d0

// @f4 0x1406d8550
// BSTDerivedCreator<BGSProcedureFlee,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406d8560 {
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
}   // namespace f4m_1406d8560
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406d8570
// BGSProcedureFleeExecState::GetFleeSucceeded   bgsprocedureflee.h:100
namespace f4m_1406d8580 {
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
};

unsigned int BGSProcedureFleeExecState_GetFleeSucceeded(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_1406d8580

// @f4 0x1406d8580
// IMovementState::GetMovementRadius   imovementstate.h:81
namespace f4m_1406d8590 {
struct vc0 {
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
};


void IMovementState_GetMovementRadius(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace f4m_1406d8590

// @f4 0x1406d8590
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406d85a0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFleeParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureFleeParamTypes_f[index].type;
}
}   // namespace f4m_1406d85a0

// @f4 0x1406d85b0
// BSTArrayRefCounted<BSPathingAvoidNode,BSTArrayHeapAllocator>::IncRefCount   bstarrayptr.h:85
namespace f4m_1406d85c0 {
// Atomically bumps the reference count at +0x18 of the object.
// src: reasoned name

class RefCountedObject
{
public:
    void AddRef();

    char pad00[0x18];
    long m_refCount;   // +0x18
};

void RefCountedObject::AddRef()
{
    _InterlockedIncrement(&m_refCount);
}
}   // namespace f4m_1406d85c0

// @f4 0x1406d85c0
// IMovementQueryPathFollowing::QClassType   imovementquerypathfollowing.h:50
namespace f4m_1406d85d0 {
// src: reasoned name

extern unsigned char IMovementQueryPathFollowing_TypeString[];

void* IMovementQueryPathFollowing_QClassType()
{
    return IMovementQueryPathFollowing_TypeString;
}
}   // namespace f4m_1406d85d0

// @f4 0x1406d85d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406d85e0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFleeParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureFleeParamTypes_f[index].name;
}
}   // namespace f4m_1406d85e0

// @f4 0x1406d85f0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406d8600 {
extern "C" {
    extern void* DAT_14373d378[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373d378[index];
}
}   // namespace f4m_1406d8600

// @f4 0x1406d8610
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406d8620 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373d378.
// src: reasoned (name unknown)
class Inner_1406d8620 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406d8620 {
    Inner_1406d8620* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406d8620 DAT_14373d378[];

struct Object_1406d8620 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406d8620::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373d378[a_index].object->Unk01();
}
}   // namespace f4m_1406d8620

// @f4 0x1406d8630
// BGSProcedureFleeExecState::QRefFleeTo   bgsprocedureflee.h:107
namespace f4m_1406d8640 {
struct ObjectHandle
{
    uint32_t value;
};

struct HandleSource
{
    void* dispatch;
    void* owner;
    void* context;
    uint64_t stateAt18;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    uint64_t stateAt40;
    uint64_t stateAt48;
    uint64_t stateAt50;
    uint32_t stateAt58;
    ObjectHandle handle;

    ObjectHandle* BGSProcedureFleeExecState_QRefFleeTo(ObjectHandle* result) const;
};

ObjectHandle* HandleSource::BGSProcedureFleeExecState_QRefFleeTo(ObjectHandle* result) const
{
    *result = handle;
    return result;
}
}   // namespace f4m_1406d8640

// @f4 0x1406d8640
// BGSProcedureFleeExecState::QTeleportDoor   bgsprocedureflee.h:108
namespace f4m_1406d8650 {
// BGSProcedureFleeExecState_QTeleportDoor: returns the 32-bit handle at +0x58 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406d8650 {
    Handle_1406d8650(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406d8650 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint32_t handle;  // 58

    Handle_1406d8650 BGSProcedureFleeExecState_QTeleportDoor();
};

Handle_1406d8650 Object_1406d8650::BGSProcedureFleeExecState_QTeleportDoor()
{
    return Handle_1406d8650(handle);
}
}   // namespace f4m_1406d8650

// @f4 0x1406d8650
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406d8660 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFleeParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406d8660

// @f4 0x1406d8660
// BGSTypedItem<BGSProcedureFleeExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406d8670 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_2;

class BGSProcedureFleeExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName_2;
}
}   // namespace f4m_1406d8670

// @f4 0x1406d8670
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406d8680 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406d8680

// @f4 0x1406d8680
// BSTSmartPointerIntrusiveRefCount<PathingRequestFlee>::Release   bstsmartpointer.h:428
namespace f4m_1406d8690 {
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
}   // namespace f4m_1406d8690

// @f4 0x1406d86a0
// NiPointer<BSPathingAvoidNodeArray>::Release   nismartpointer.h:82
namespace f4m_1406d86b0 {
void BSTArrayRefCounted_DecRefCount(void* object);

// Reasoned: hands the object on when there is one (the owner is not used).
struct FUN_1406d86b0_Owner
{
    void NiPointer_Release(void* object);
};

void FUN_1406d86b0_Owner::NiPointer_Release(void* object)
{
    if (object)
        BSTArrayRefCounted_DecRefCount(object);
}
}   // namespace f4m_1406d86b0

// @f4 0x1406d86b0
// BSPathingRequest::SetAvoidNodeArray   bspathingrequest.h:185
namespace f4m_1406d86c0 {
struct RefCounted_1406d86c0 {
    uint8_t unk00[0x18];
    long refCount;
};

struct Owner_1406d86c0 {
    uint8_t unk00[0x98];
    RefCounted_1406d86c0* ptr;
};

extern "C" void BSTArrayRefCounted_DecRefCount(RefCounted_1406d86c0* self);

extern "C" void BSPathingRequest_SetAvoidNodeArray(Owner_1406d86c0* self, RefCounted_1406d86c0** src)
{
    RefCounted_1406d86c0* incoming = *src;
    RefCounted_1406d86c0* old = self->ptr;

    if (old != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        self->ptr = incoming;
        if (old != nullptr) {
            BSTArrayRefCounted_DecRefCount(old);
        }
    }
}
}   // namespace f4m_1406d86c0

// @f4 0x1406d86e0
// BSPathingRequest::SetCantOpenDoors   bspathingrequest.h:210
namespace f4m_1406d86f0 {
extern "C" void BSPathingRequest_SetCantOpenDoors(void* self, uint8_t r8)
{
    struct TargetStruct {
        uint8_t unk00[0xd8];
        uint32_t flags;
    };

    TargetStruct* target = (TargetStruct*)self;
    uint32_t mask_bits = (r8 != 0) ? 8 : 12;

    target->flags &= 0xFFFFFFF3;
    target->flags |= mask_bits;
}
}   // namespace f4m_1406d86f0

// @f4 0x1406d8700
// BGSProcedureFleeExecState::SetFleeSucceeded   bgsprocedureflee.h:101
namespace f4m_1406d8710 {
// An object with a byte field at 0x60; the words below it are not read here.
struct ByteSetter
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
    uint8_t value;   // 0x60
};

// Stores a byte into the object's field at 0x60.
void BGSProcedureFleeExecState_SetFleeSucceeded(ByteSetter* target, uint8_t value)
{
    target->value = value;
}
}   // namespace f4m_1406d8710

// @f4 0x1406d8710
// BSPathingGoal::SetLocationUnused   bspathinggoal.h:130
namespace f4m_1406d8720 {
// stand-in: only the flag byte at 0x3A is known; the fields before it are placeholders at their offsets
class UnknownFlagsOwner {
public:
    void BSPathingGoal_SetLocationUnused();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint8_t flags3A;
};

// sets bit 1 of the flag byte at 0x3A
void UnknownFlagsOwner::BSPathingGoal_SetLocationUnused()
{
    flags3A |= 2;
}
}   // namespace f4m_1406d8720

// @f4 0x1406d8720
// PathingRequestFlee::SetMinFleeDistance   pathingrequestflee.h:63
namespace f4m_1406d8730 {
void PathingRequestFlee_SetMinFleeDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x140) = value;
}
}   // namespace f4m_1406d8730

// @f4 0x1406d8730
// BSPathingRequest::SetNoDestination   bspathingrequest.h:135
namespace f4m_1406d8740 {
struct Record_1406d8740
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned short unk80;
    unsigned char flags;
};
void BSPathingRequest_SetNoDestination(Record_1406d8740* record)
{
    record->flags |= 0x2u;
}
}   // namespace f4m_1406d8740

// @f4 0x1406d8740
// BSPathingLocation::SetUnused   bspathinglocation.h:129
namespace f4m_1406d8750 {
// Sets bit 0x2 of a byte located at offset 0x2a in the object passed in rcx.
void BSPathingLocation_SetUnused(uint8_t* arg)
{
    arg[0x2a] |= 2;
}
}   // namespace f4m_1406d8750

// @f4 0x142a5a340
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5a350 {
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
}   // namespace f4m_142a5a350

// @f4 0x142a5a370
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5a380 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5a380

// @f4 0x142a5a380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5a390 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a5a390

// @f4 0x142a5a390
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a5a3a0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5a3a0

// @f4 0x142a5a3a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5a3b0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5a3b0

// @f4 0x142a5a3b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5a3c0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5a3c0

// @f4 0x142a5a3c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a5a3d0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a5a3d0

// @f4 0x142a5a3d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5a3e0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a5a3e0

// @f4 0x142a5a3e0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5a3f0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5a3f0

// @f4 0x142a5a400
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5a410 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5a410

// @f4 0x142a5a420
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5a430 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_3();

void init_ProcedureTypeName_3()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a5a430

// @f4 0x142a5a440
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a450 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5a450

// @f4 0x142a5a460
// `dynamic initializer for 'BGSTypedItem<BGSProcedureFleeExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a470 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5a470

// @f4 0x142a5a480
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a490 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5a490

// @f4 0x142a5a4a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a4b0 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5a4b0

// @f4 0x142a5a4c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a4d0 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5a4d0

// @f4 0x142a5a4e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a4f0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5a4f0

// @f4 0x142a5a500
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a510 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5a510

// @f4 0x142a5a520
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a530 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5a530

// @f4 0x142a5a540
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a550 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5a550

// @f4 0x142a5a560
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a570 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5a570

// @f4 0x142a5a580
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a590 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5a590

// @f4 0x142a5a5a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5a5b0 {
struct StaticObject_1458cd150;
extern StaticObject_1458cd150 BGSTypedItem_TypeName_12;

void BSFixedString_ctor_2(StaticObject_1458cd150* object); // its constructor
void destroy_TypeName_12();                                // its exit-time destructor
int  atexit_f(void (*function)());              // atexit

// Start-up initialiser: constructs a static object and registers its destructor to run at exit.
void init_TypeName_12()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5a5b0

// @f4 0x142a5a5c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5a5d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5a5d0

// @f4 0x142a5a5e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5a5f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5a5f0

// @f4 0x142a5a600
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5a610 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5a610

// @f4 0x142a5a610
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5a620 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5a620

// @f4 0x142a5a630
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5a640 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5a640

// @f4 0x142a5a650
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5a660 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5a660

// @f4 0x142a5a670
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5a680 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5a680

// @f4 0x142a5a690
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5a6a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5a6a0

// @f4 0x142a5a6b0
// `dynamic initializer for 'kProcedureFleeParamTypes''   bgsprocedureflee.cpp:89
namespace f4m_142a5a6c0 {
class BGSPackageDataBool;
class BGSPackageDataFloat;
class BGSPackageDataObjectList;
class BGSPackageDataLocation;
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
extern PackageParameter kProcedureFleeParamTypes_f[];

typedef BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList> TargetListCheck;
extern TargetListCheck DAT_1458cebc0;
extern unsigned DAT_1458cebc8;
extern void QInstanceS_2_destroy_Instance();

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> LocationCheck;
extern LocationCheck DAT_145a05130;
extern unsigned DAT_145a05138;
extern void QInstanceS_2_destroy_Instance_2();

typedef BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> FloatTypeCheck;
extern FloatTypeCheck DAT_1458cd1c8;
extern unsigned DAT_1458cd1d0;
extern void QInstanceS_2_destroy_Instance_3();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck DAT_1458cd1b8;
extern unsigned DAT_1458cd1c0;
extern void QInstanceS_2_destroy_Instance_4();


template<class Checker>
inline Checker* getPackageChecker(Checker& instance, unsigned& initialized, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        new (&instance) Checker;
        atexit_f(cleanup);
    }
    return &instance;
}

void init_kProcedureFleeParamTypes()
{
    kProcedureFleeParamTypes_f[0].checker = getPackageChecker(DAT_1458cebc0, DAT_1458cebc8, QInstanceS_2_destroy_Instance);
    kProcedureFleeParamTypes_f[0].required = false;
    kProcedureFleeParamTypes_f[1].name = "FleeTo";
    kProcedureFleeParamTypes_f[1].checker = getPackageChecker(DAT_145a05130, DAT_145a05138, QInstanceS_2_destroy_Instance_2);
    kProcedureFleeParamTypes_f[1].required = false;
    kProcedureFleeParamTypes_f[2].name = "UseDynamicGoalInstead";
    kProcedureFleeParamTypes_f[2].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, QInstanceS_2_destroy_Instance_4);
    kProcedureFleeParamTypes_f[2].required = true;
    kProcedureFleeParamTypes_f[3].name = "GoalRadius";
    kProcedureFleeParamTypes_f[3].checker = getPackageChecker(DAT_1458cd1c8, DAT_1458cd1d0, QInstanceS_2_destroy_Instance_3);
    kProcedureFleeParamTypes_f[3].required = true;
    kProcedureFleeParamTypes_f[4].name = "AvoidNodeRadius";
    kProcedureFleeParamTypes_f[4].checker = getPackageChecker(DAT_1458cd1c8, DAT_1458cd1d0, QInstanceS_2_destroy_Instance_3);
    kProcedureFleeParamTypes_f[4].required = true;
    kProcedureFleeParamTypes_f[5].name = "FleeDist";
    kProcedureFleeParamTypes_f[5].checker = getPackageChecker(DAT_1458cd1c8, DAT_1458cd1d0, QInstanceS_2_destroy_Instance_3);
    kProcedureFleeParamTypes_f[5].required = true;
    kProcedureFleeParamTypes_f[6].name = "RideHorseIfPossible";
    kProcedureFleeParamTypes_f[6].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, QInstanceS_2_destroy_Instance_4);
    kProcedureFleeParamTypes_f[6].required = false;
    kProcedureFleeParamTypes_f[7].name = "ForgetDeadThreats";
    kProcedureFleeParamTypes_f[7].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, QInstanceS_2_destroy_Instance_4);
    kProcedureFleeParamTypes_f[7].required = false;
    kProcedureFleeParamTypes_f[8].name = "Quiet";
    kProcedureFleeParamTypes_f[8].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, QInstanceS_2_destroy_Instance_4);
    kProcedureFleeParamTypes_f[8].required = false;
    kProcedureFleeParamTypes_f[9].name = "CountsAsIsFleeing";
    kProcedureFleeParamTypes_f[9].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, QInstanceS_2_destroy_Instance_4);
    kProcedureFleeParamTypes_f[9].required = false;
    kProcedureFleeParamTypes_f[10].name = "FaceFleeTarget";
    kProcedureFleeParamTypes_f[10].checker = getPackageChecker(DAT_1458cd1b8, DAT_1458cd1c0, QInstanceS_2_destroy_Instance_4);
    kProcedureFleeParamTypes_f[10].required = false;
}
}   // namespace f4m_142a5a6c0

// @f4 0x142a5a9f0
// `dynamic initializer for 'spstaticTeleportDoor''   bgsprocedureflee.cpp:120
namespace f4m_142a5aa00 {
extern uint8_t destroy_spstaticTeleportDoor;
void* atexit_f(void*);

void* init_spstaticTeleportDoor(void) {
    return atexit_f(&destroy_spstaticTeleportDoor);
}
}   // namespace f4m_142a5aa00

// @f4 0x142a5aa00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5aa10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a052f4;
extern float DAT_145a052f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a052f4 = fBS2HkScaleSC_f;
	DAT_145a052f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5aa10

// @f4 0x142a5aa30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5aa40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a052e4;
extern float DAT_145a052e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a052e4 = fHk2BSScaleSC;
	DAT_145a052e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5aa40

// @f4 0x142bb9da0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb9db0 {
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
void DestroyNiPtrArray_142bb9db0() {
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
}   // namespace f4m_142bb9db0

// @f4 0x142bb9e00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb9e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bb9e10

// @f4 0x142bb9e10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bb9e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bb9e20

// @f4 0x142bb9e20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb9e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bb9e30

// @f4 0x142bb9e30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb9e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bb9e40

// @f4 0x142bb9e40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bb9e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bb9e50

// @f4 0x142bb9e50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb9e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bb9e60

// @f4 0x142bb9e60
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bb9e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bb9e70

// @f4 0x142bb9e70
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::ProcedureTypeName''
namespace f4m_142bb9e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bb9e80

// @f4 0x142bb9e80
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''
namespace f4m_142bb9e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bb9e90

// @f4 0x142bb9e90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bb9ea0

// @f4 0x142bb9ea0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFleeExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bb9eb0

// @f4 0x142bb9eb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bb9ec0

// @f4 0x142bb9ec0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bb9ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bb9ed0

// @f4 0x142bb9ed0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bb9ee0

// @f4 0x142bb9ee0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bb9ef0

// @f4 0x142bb9ef0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bb9f00

// @f4 0x142bb9f00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bb9f10

// @f4 0x142bb9f10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bb9f20

// @f4 0x142bb9f20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bb9f30

// @f4 0x142bb9f30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bb9f40

// @f4 0x142bb9f40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bb9f50

// @f4 0x142bb9f50
// `BGSProcedureFlee::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureFlee''
namespace f4m_142bb9f60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureFlee_f;

void InitSDM_2_destroy_autoRegBGSProcedureFlee_2()
{
    autoRegBGSProcedureFlee_f = &DAT_142c49d38;
}
}   // namespace f4m_142bb9f60

// @f4 0x142bb9f60
// `dynamic atexit destructor for 'spstaticTeleportDoor''
namespace f4m_142bb9f70 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spstaticTeleportDoor_f;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_spstaticTeleportDoor_2()
{
    spstaticTeleportDoor_f.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bb9f70
