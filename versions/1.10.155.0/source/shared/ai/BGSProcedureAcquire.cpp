#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiPointer.h"

// @f4 0x1406c1a40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406c1a50 {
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
}   // namespace f4m_1406c1a50

// @f4 0x1406c1a90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406c1aa0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c1aa0

// @f4 0x1406c1af0
// <lambda_a01fbd8867be0e157e6a7223e59dc36f>::operator()   aiprocess.h:1380
namespace f4m_1406c1b00 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a01fbd88_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406c1b00

// @f4 0x1406c1b20
// <lambda_1618569011786550655c9cf47777dda1>::operator()   aiprocess.h:1395
namespace f4m_1406c1b30 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_16185690_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406c1b30

// @f4 0x1406c1b40
// BGSProcedureAcquire::GetNumParamsExpected   bgsprocedureacquire.cpp:68
namespace f4m_1406c1b50 {
// src: RTTI .?AVBGSProcedureAcquire@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureAcquire {
public:
    virtual uint32_t BGSProcedureAcquire_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureAcquire::BGSProcedureAcquire_GetNumParamsExpected()
{
    return 5;
}
}   // namespace f4m_1406c1b50

// @f4 0x1406c1d70
// BGSProcedureAcquire::Process   bgsprocedureacquire.cpp:302
namespace f4m_1406c1d80 {
class DispatchInterface1406c1d80_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSProcessContext_SetNodeFailed(uint64_t);
uint64_t BGSProcedureAcquire_ProcessHigh(uint64_t, uint64_t, uint64_t);

uint64_t BGSProcedureAcquire_Process(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    reinterpret_cast<DispatchInterface1406c1d80_1c*>(arg1)->Invoke();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
    if (!(value4 == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + 0x300);
        if (!(value7 == 0)) {
            return BGSProcedureAcquire_ProcessHigh(arg1, arg2, value6);
        }
        return value5;
    }
    const uint64_t callResult2 = BGSProcessContext_SetNodeFailed(arg2);
    return callResult2;
}
}   // namespace f4m_1406c1d80

// @f4 0x1406c1de0
// BGSProcedureAcquire::InitSDM   bgsprocedureacquire.cpp:76
namespace f4m_1406c1df0 {
class BGSProcedureAcquire;
class IProcedure;

class BSFixedString {
public:
    uint64_t data;

    void Assign(const char* text);
};

template <class Derived, class Base>
struct BSTDerivedCreator {};

struct ProcedureFactoryTable;

extern "C" BSFixedString* BSFixedString_ctor(BSFixedString* outStr, const char* text);
extern "C" void BSFixedString_op_assign(BSFixedString* dst, const BSFixedString* src);
extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt(
    ProcedureFactoryTable* table,
    void* entries,
    uint32_t hash,
    const BSFixedString* key,
    void* const* value,
    bool* existingOut);
extern "C" void BSTScatterTableBase_Rehash(ProcedureFactoryTable* table);
extern "C" int atexit_f(void (*func)());

inline void BSFixedString::Assign(const char* text) {
    BSFixedString temp;
    BSFixedString_op_assign(this, BSFixedString_ctor(&temp, text));
    BSFixedString_dtor(&temp);
}

struct ProcedureFactoryTable {
    uint8_t headerBytes[0x1818];
    void* entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager {
public:
    uint64_t headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureAcquire, IProcedure> ProcedureAcquireCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t autoRegBGSProcedureAcquire_f;
extern "C" uint32_t DAT_145a04fe8;
extern "C" void InitSDM_2_destroy_autoRegBGSProcedureAcquire();

// AutoRegisterFactory / AutoRegisterCreator  // src: RTTI
template <class Creator, class FactoryManager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager> {
public:
    AutoRegisterCreator() {}
};

// RegisterProcedureAcquireFactory  // src: RTTI
void RegisterProcedureAcquireFactory() {
    BGSProcedureTyped_ProcedureTypeName.Assign("Acquire");

    if ((DAT_145a04fe8 & 1) == 0) {
        DAT_145a04fe8 |= 1;
        void* self = new (&autoRegBGSProcedureAcquire_f) AutoRegisterFactory<ProcedureAcquireCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t crc;
        BSCRC32_GenerateCRC(&crc, BGSProcedureTyped_ProcedureTypeName.data, 0);
        uint32_t hash = crc;
        bool existing;
        while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing)) {
            BSTScatterTableBase_Rehash(table);
        }
        new (&autoRegBGSProcedureAcquire_f) AutoRegisterCreator<BGSProcedureAcquire, ProcedureFactoryManager>();
        atexit_f(&InitSDM_2_destroy_autoRegBGSProcedureAcquire);
    }
}
}   // namespace f4m_1406c1df0

// @f4 0x1406c2330
// BGSProcedureAcquire::SubProcessSneakAndActivate   bgsprocedureacquire.cpp:431
namespace f4m_1406c2340 {
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
};

class ActorState {
public:
    virtual ~ActorState();

    bool IsMoveModeSneaking() const { return DoGetMoveModeBits(0x400); }
    void SetUnknown08Bit30(bool abSet) { uiUnknown08Bit30 = abSet; }
    uint32_t GetUnknown0CBits11() const { return uiUnknown0CBits11; }

protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;

public:
    uint32_t uiUnknown08Bits0 : 30;
    uint32_t uiUnknown08Bit30 : 1;
    uint32_t uiUnknown08Bit31 : 1;
    uint32_t uiUnknown0CBits0 : 11;
    uint32_t uiUnknown0CBits11 : 3;
    uint32_t uiUnknown0CBits14 : 18;
};

class Actor : public TESObjectREFR, public ActorState {
public:
    bool IsOnMount() const;
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
}

class BGSProcessParams {
public:
    Actor* pUnknownActor00;
};

class IProcedureTreeExecState;

class BGSProcessContext {
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureAcquire {
public:
    virtual ~BGSProcedureAcquire();

protected:
    void SubProcessActivate(BGSProcessContext& arContext) const;
    void SubProcessSneakAndActivate(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406c2340
void BGSProcedureAcquire::SubProcessSneakAndActivate(BGSProcessContext& arContext) const {
    Actor* pActor = arContext.rParams.pUnknownActor00;
    pActor->SetUnknown08Bit30(true);
    if (pActor->GetUnknown0CBits11() == 1 &&
        (!pActor->IsMoveModeSneaking() || PowerArmor::QActorInPowerArmor(*pActor)) && !pActor->IsOnMount()) {
        SubProcessActivate(arContext);
    }
    if (arContext.bNodeDone) {
        pActor->SetUnknown08Bit30(false);
    }
}
}   // namespace f4m_1406c2340

// @f4 0x1406c23d0
// BGSProcedureAcquire::SubProcedureComplete   bgsprocedureacquire.cpp:333
namespace f4m_1406c23e0 {
class Actor;
class TESQuest;
class TESObjectREFR;
class TESBoundObject;
class BGSPackageDataList;
class IAIWorldLocation;
class AIWorldLocationContext;
class AITargetContext;
class PackageTarget;

class BGSProcessParams {
public:
    Actor& rActor;
    TESQuest* pQuest;
    BGSPackageDataList& rPackageData;
};

class IProcedureTreeExecState {
public:
    const BSFixedString& QType() const { return vtable->qType(this); }

private:
    struct VTable {
        const void* precedingMethods[5];
        const BSFixedString& (*qType)(const IProcedureTreeExecState*);
    };
    const VTable* vtable;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle();

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle {
public:
    BSPointerHandle() : handle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        handle = other.handle;
        return *this;
    }

    static const BSPointerHandle BSUntypedPointerHandle_hNull;

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

enum PACK_TARG_TYPE {
    kTargetReference
};

class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE type);
    void SetTargReference(ObjectRefHandle reference);
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
    virtual void ReleaseLocation(const IAIWorldLocation*) const = 0;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const = 0;
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {
public:
    virtual ObjectRefHandle GetRef(AITargetContext&) const = 0;
    virtual TESBoundObject* GetObjectA(AITargetContext&) const = 0;
    virtual int GetTargetType() const = 0;
    virtual bool IsValidTarget(AITargetContext&, const TESObjectREFR&) const = 0;
    virtual bool HasNext() const = 0;
    virtual void Next() = 0;
    virtual int GetCount() const = 0;
};

class BGSPackageDataRef : public IAITarget {
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const;
    virtual void ReleaseLocation(const IAIWorldLocation*) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const;
    virtual ObjectRefHandle GetRef(AITargetContext&) const;
    virtual TESBoundObject* GetObjectA(AITargetContext&) const;
    virtual int GetTargetType() const;
    virtual bool IsValidTarget(AITargetContext&, const TESObjectREFR&) const;
    virtual bool HasNext() const;
    virtual void Next();
    virtual int GetCount() const;

    void SetReference(const ObjectRefHandle& reference)
    {
        PackageTarget* target = packageTarget;
        target->SetTargType(kTargetReference);
        target->SetTargReference(reference);
    }

    const char* name;
    PackageTarget* packageTarget;
};

class BGSProcedureAcquireExecState : public IProcedureTreeExecState {
public:
    void ResetActivation()
    {
        acquireRef = ObjectRefHandle::BSUntypedPointerHandle_hNull;
        targetObject = 0;
        targetType = 0;
        activateState = 0;
        activateTarget.SetReference(ObjectRefHandle::BSUntypedPointerHandle_hNull);
    }

    unsigned int remainingCount;
    ObjectRefHandle acquireRef;
    unsigned int targetType;
    TESBoundObject* targetObject;
    IProcedureTreeExecState* activateState;
    BGSPackageDataRef activateTarget;
};

void* PackageDataArray_GetAt_1406c09e0(void*, unsigned int, void*);

class BGSProcedureBase {
public:
    virtual ~BGSProcedureBase();

protected:
    class ParameterArray {
    public:
        IPackageData* GetParam(unsigned int index, BGSPackageDataList& data) const
        {
            return static_cast<IPackageData*>(
                PackageDataArray_GetAt_1406c09e0(const_cast<ParameterArray*>(this), index, &data));
        }

    private:
        BSTArrayHeapAllocator allocator;
        BSTArrayBase count;
        bool usesDataUIDs;
    } parameters;

    template <class T> T* GetParam(BGSProcessContext& context, unsigned int index) const
    {
        return static_cast<T*>(parameters.GetParam(index, context.rParams.rPackageData));
    }
};

struct Owner_1406beae0;
void* ScatterTableFindValue_1406beae0(Owner_1406beae0*, const uint64_t&);

template <class T> struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
    virtual void Recycle(T* object) const = 0;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int InlineCapacity, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, InlineCapacity, Singleton>> {
public:
    template <class T> static void Recycle(T* object)
    {
        const Key& name = object->QType();
        BSTFactoryManager& factory = BSTFactoryManager::QInstance();
        const Creator* creator = static_cast<const Creator*>(ScatterTableFindValue_1406beae0(
            reinterpret_cast<Owner_1406beae0*>(&factory), reinterpret_cast<const uint64_t&>(name.pData)));
        if (creator)
            creator->Recycle(object);
    }
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit>
    BGSProcedureTreeExecStateFactory;

class BGSProcedureAcquire : public BGSProcedureBase {
protected:
    void SubProcedureComplete(BGSProcessContext& context, bool succeeded) const;
};

// src: PC_PDB_2019 0x1406c23e0
void BGSProcedureAcquire::SubProcedureComplete(BGSProcessContext& context, bool succeeded) const
{
    BGSProcedureAcquireExecState& state = static_cast<BGSProcedureAcquireExecState&>(context.rExecState);
    IAITarget* target = GetParam<IAITarget>(context, 0);
    const unsigned int count = target->GetCount();
    if (succeeded && count >= state.remainingCount) {
        state.remainingCount = 0;
        context.SetNodeSucceeded();
    } else {
        if (succeeded)
            state.remainingCount -= count;
        if (target->HasNext())
            target->Next();
        else
            context.SetNodeFailed();
    }

    if (state.activateState)
        BGSProcedureTreeExecStateFactory::Recycle(state.activateState);
    state.ResetActivation();
}
}   // namespace f4m_1406c23e0

// @f4 0x1406c24e0
// BGSProcedureAcquireExecState::BGSProcedureAcquireExecState   bgsprocedureacquire.cpp:559
namespace f4m_1406c24f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};

extern int BSUntypedPointerHandle_hNull;
extern unsigned char DAT_142cef2d8[];
extern unsigned char DAT_142cef348[];
extern unsigned char DAT_142cf1f88[];
void BGSPackageDataPointerTemplate_ctor(void*);

Object* BGSProcedureAcquireExecState_ctor(Object* apArg1)
{
    apArg1->m8 = 0x7fffffff;
    (&apArg1->m0)[0] = DAT_142cf1f88;
    apArg1->mc = BSUntypedPointerHandle_hNull;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    BGSPackageDataPointerTemplate_ctor(&apArg1->m28);
    apArg1->m28 = DAT_142cef2d8;
    apArg1->m30 = DAT_142cef348;
    return apArg1;
}
}   // namespace f4m_1406c24f0

// @f4 0x1406c2550
// BGSProcedureAcquireExecState::~BGSProcedureAcquireExecState   bgsprocedureacquire.cpp:635
namespace f4m_1406c2560 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
extern void* DAT_142cf1f88[];
void BGSProcedureAcquireExecState_RecycleChildren(Object* apThis);
void BGSPackageDataPointerTemplate_dtor(void* apThis);
extern void* DAT_142c49808[];

void BGSProcedureAcquireExecState_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cf1f88;
	BGSProcedureAcquireExecState_RecycleChildren(apThis);
	BGSPackageDataPointerTemplate_dtor(&apThis->k28);
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406c2560

// @f4 0x1406c2590
// BGSProcedureAcquireExecState::CleanUp   bgsprocedureacquire.cpp:620
namespace f4m_1406c25a0 {
struct Arg1;
struct Type1_0;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x130];
	unsigned int u130;
};



void BGSProcedureAcquireExecState_CleanUp(void*, Arg1* apArg1)
{
	Type1_0* v0 = apArg1->p0;
	apArg1->p0->u130 = apArg1->p0->u130 & 0xbfffffff;
}
}   // namespace f4m_1406c25a0

// @f4 0x1406c25b0
// BGSProcedureAcquireExecState::RecycleChildren   bgsprocedureacquire.cpp:645
namespace f4m_1406c25c0 {
struct Object_1406c25c0;
struct Object2_1406c25c0;
struct Object3_1406c25c0;

struct Object_1406c25c0
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object2_1406c25c0* m20; // +0x20
};

struct Object2_1406c25c0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28();
};

struct Object3_1406c25c0
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(void*);
};

Object3_1406c25c0* BSTFactoryManager_GetFactory(void*, void*);
void* BSTSingletonImplicit_QInstance_2();

void BGSProcedureAcquireExecState_RecycleChildren(Object_1406c25c0* apArg1)
{
    Object2_1406c25c0* value = apArg1->m20;
    apArg1->m18 = 0;
    if (value != 0)
    {
        void* result = value->unk28();
        void* result2 = BSTSingletonImplicit_QInstance_2();
        Object3_1406c25c0* result3 = (Object3_1406c25c0*)(BSTFactoryManager_GetFactory(result2, result));
        if (result3 != 0)
        {
            result3->unk10(value);
        }
    }
    apArg1->m20 = 0;
}
}   // namespace f4m_1406c25c0

// @f4 0x1406c2a50
// BGSProcedureAcquireExecState::SaveGame   bgsprocedureacquire.cpp:565
namespace f4m_1406c2a60 {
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

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: RTTI (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSPackageDataRef)
struct BGSPackageDataRef
{
    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (BGSProcedureAcquireExecState)
class BGSProcedureAcquireExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    uint32_t uiAcquireCount;                                // 08
    ObjectRefHandle hAcquireRef;                            // 0c
    uint32_t uiAcquireType;                                 // 10
    TESBoundObject* pAcquireObject;                         // 18
    BGSProcedureActivateExecState* pActivateExecState;      // 20
    BGSPackageDataRef TargetWrapper;                        // 28
};

// src: PC_PDB_2019 0x1406c2a60
void BGSProcedureAcquireExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bactivateExecState = pActivateExecState != 0;
    apSaveGameBuffer->Write(uiAcquireCount);
    ObjectRefPointer ref = LookupRef(hAcquireRef);
    apSaveGameBuffer->SaveFormID(ref.m_pointer, 0);
    if (ref.m_pointer)
        ref.m_pointer->DecRefCount();
    apSaveGameBuffer->Write(uiAcquireType);
    apSaveGameBuffer->SaveFormID(pAcquireObject, 0);
    apSaveGameBuffer->Write(bactivateExecState);
    if (bactivateExecState)
        pActivateExecState->SaveGame(apSaveGameBuffer, apCustomData);
}
}   // namespace f4m_1406c2a60

// @f4 0x1406c2b80
// BGSProcedureAcquireExecState::LoadGame   bgsprocedureacquire.cpp:583
namespace f4m_1406c2b90 {
class L2B90Loader;

// src: RTTI .?AVTESBoundObject@@ (a TESForm)
class TESBoundObject : public TESForm {
};

// An object made by a factory: slot 7 (vtable offset 0x38) loads it.
class L2B90Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Load(L2B90Loader* loader, void* unk);  // 7
};

// A factory filed in the registry: slot 1 makes an object.
class L2B90Factory {
public:
    virtual void Unk00();
    virtual L2B90Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct L2B90Entry {
    const void* key;            // 00
    L2B90Factory* factory;      // 08
    L2B90Entry* next;           // 10
};

// The procedure handler registry.
struct L2B90Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    L2B90Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    L2B90Entry* entries;         // 1820
};

// The data loaded here.
struct L2B90Data {
    char unk00[0x08];            // 00
    uint32_t unk08;              // 08
    uint32_t handle;             // 0C
    uint32_t unk10;              // 10
    char unk14[0x04];            // 14
    TESBoundObject* object;      // 18
    L2B90Object* procedure;      // 20
};

// A pooled type name.
struct L2B90Name {
    void* data;
};

extern L2B90Name BGSTypedItem_TypeName;  // the registered type name

void BGSLoadGameBuffer_LoadDataEndian(L2B90Loader* loader, void* value, uint32_t size, uint32_t count);  // reads raw values
void BGSLoadGameBuffer_LoadFormID(L2B90Loader* loader, uint32_t* handle);                           // reads a reference handle
void BGSLoadGameBuffer_LoadFormID_2(L2B90Loader* loader, uint32_t* formID);                           // reads a form id
TESForm* TESForm_GetFormByNumericID(uint32_t formID);                                             // looks a form up
L2B90Registry* BSTSingletonImplicit_QInstance_2();                                                      // the handler registry
void BSCRC32_GenerateCRC(uint32_t* result, const void* key, uint32_t seed);               // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline L2B90Entry* L2B90Find(L2B90Registry* registry, const L2B90Name& key)
{
    L2B90Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.data, 0);
    L2B90Entry* entries = registry->entries;
    if (entries) {
        L2B90Entry* entry = &entries[hash & (registry->capacity - 1)];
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
__forceinline L2B90Object* L2B90Make(L2B90Registry* registry, const L2B90Name& name)
{
    L2B90Object* object = NULL;
    L2B90Entry* entry = L2B90Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (loads procedure data; the real name is not known yet).
// Reads the data's values, handle and bound object; when the save says it had a procedure object, makes one of the
// registered type and lets it load itself.
void BGSProcedureAcquireExecState_LoadGame(L2B90Data* data, L2B90Loader* loader, void* unk)
{
    bool hasProcedure = false;
    BGSLoadGameBuffer_LoadDataEndian(loader, &data->unk08, 4, 4);
    BGSLoadGameBuffer_LoadFormID(loader, &data->handle);
    BGSLoadGameBuffer_LoadDataEndian(loader, &data->unk10, 4, 4);
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID_2(loader, &formID);
        data->object = dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(formID));
    }
    data->procedure = NULL;
    BGSLoadGameBuffer_LoadDataEndian(loader, &hasProcedure, 1, 1);
    if (hasProcedure) {
        data->procedure = L2B90Make(BSTSingletonImplicit_QInstance_2(), BGSTypedItem_TypeName);
        data->procedure->Load(loader, unk);
    }
}
}   // namespace f4m_1406c2b90

// @f4 0x1406c2ce0
// BGSProcedureAcquireExecState::InitLoadGame   bgsprocedureacquire.cpp:604
namespace f4m_1406c2cf0 {
extern "C" void PackageTarget_SetTargType(void* self, uint32_t value);
extern "C" void PackageTarget_SetTargReference(void* self, void* value);
extern "C" void BGSProcedureActivateExecState_SetExternalTarget(void* self, void* value);

struct Cls_1406c2cf0 {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
    uint8_t unk28[0x18];
    void* unk40;
};

extern "C" void BGSProcedureAcquireExecState_InitLoadGame(Cls_1406c2cf0* self)
{
    void* rbx = self->unk40;
    PackageTarget_SetTargType(rbx, 0);
    uint32_t value = self->unk0c;
    PackageTarget_SetTargReference(rbx, &value);
    void* p = self->unk20;
    if (p != nullptr) {
        BGSProcedureActivateExecState_SetExternalTarget(p, &self->unk28);
    }
}
}   // namespace f4m_1406c2cf0

// @f4 0x1406c2d40
// UnitTestBGSProcedureAcquire   bgsprocedureacquire.cpp:657
namespace f4m_1406c2d50 {
struct BSFixedString_1406c2d50 {
    const char* data;
};

struct _Obj_1406c2d50 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406c2d50 {
    void** vtbl;
    _Obj_1406c2d50* GetObj() {
        typedef _Obj_1406c2d50* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406c2d50 {
    const char* key;
    _Val_1406c2d50* val;
    _Entry_1406c2d50* next;
};

extern "C" {
    extern BSFixedString_1406c2d50 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406c2d50 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406c2d50* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406c2d50* entries;

    _Entry_1406c2d50* Find(uint32_t h, const BSFixedString_1406c2d50& key) {
        _Entry_1406c2d50* res = 0;
        if (entries) {
            _Entry_1406c2d50* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406c2d50* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406c2d50() {
    _Table_1406c2d50* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1406c2d50& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406c2d50* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406c2d50* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406c2d50

// @f4 0x1406c2e00
// <lambda_4eb79e91222a2ae7262ae456e3021fc4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406c2e10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_4eb79e91_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c2e10

// @f4 0x1406c2e80
// <lambda_6fd5f9011788b838ed61b38d69f2b55d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406c2e90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6fd5f901_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c2e90

// @f4 0x1406c2f30
// <lambda_7ba7a750103f6ea449d3e80072aba564>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406c2f40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7ba7a750_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406c2f40

// @f4 0x1406c2f50
// <lambda_7ba7a750103f6ea449d3e80072aba564>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406c2f60 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_7ba7a750(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406c2f60

// @f4 0x1406c2fa0
// <lambda_d34d70f19919ae8ba0e618824a492138>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406c2fb0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_d34d70f1_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c2fb0

// @f4 0x1406c2ff0
// <lambda_d34d70f19919ae8ba0e618824a492138>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406c3000 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d34d70f1(ManagedObject* const& object)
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
}   // namespace f4m_1406c3000

// @f4 0x1406c3070
// <lambda_130e9b4b78178fd3561125e0a00328e6>::operator()   aiprocess.h:1441
namespace f4m_1406c3080 {
class TESForm;
class FormEntryArray;

struct FormEntry1406c3080 {
    TESForm* form;
};

struct FormTypeCollector1406c3080 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1406c3080* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406c3080(FormTypeCollector1406c3080* collector, const FormEntry1406c3080& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406c3080

// @f4 0x1406c30b0
// <lambda_a50944399b69eec743238c9ff54f0247>::operator()   aiprocess.h:1453
namespace f4m_1406c30c0 {
void BSTArray_Add_2(void* apArg1);

int lambda_a5094439_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406c30c0

// @f4 0x1406c30f0
// <lambda_3d375df3d514a33c16161e173264ecb2>::operator()   aiprocess.h:1441
namespace f4m_1406c3100 {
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
int lambda_3d375df3_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406c3100

// @f4 0x1406c3130
// BGSProcedureBase::GetParam<IAITarget>   bgsprocedure.h:180
namespace f4m_1406c3140 {
class IAITarget;

void* PackageDataArray_GetAt_1406c09e0(void* array, uint32_t index, void* package);

// What a procedure runs with.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BGSProcessContext {
    struct Data {
        uint8_t pad00[0x10];
        void* package;  // src: reasoned
    };

    Data* data;
};

// A package procedure.  src: modding community (Buffout 4 PDB)
class BGSProcedureBase {
public:
    template <class T>
    T* GetParam(BGSProcessContext& context, uint32_t index);

    void* vtable;  // src: reasoned
    uint8_t parameters[8];  // src: reasoned
};

// One parameter as a target (the target interface sits 8 bytes into the parameter object).  src: modding community
// (Buffout 4 PDB, name); body src: reasoned
template <>
IAITarget* BGSProcedureBase::GetParam<IAITarget>(BGSProcessContext& context, uint32_t index)
{
    void* package = context.data->package;
    void* parameter = PackageDataArray_GetAt_1406c09e0(parameters, index, package);
    if (parameter) {
        return reinterpret_cast<IAITarget*>(static_cast<uint8_t*>(parameter) - 8);
    }
    return 0;
}
}   // namespace f4m_1406c3140

// @f4 0x1406c3160
// AutoRegisterCreator<BGSProcedureAcquire,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureAcquire,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406c3170 {
class BSFixedString;
class IProcedure;
class BGSProcedureAcquire;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();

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
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor(const BSFixedString& key);
};

typedef AutoRegisterCreator<BGSProcedureAcquire,
    BSTCreateFactoryManager<BSFixedString, IProcedure, 256> > AcquireCreator;

template <>
AcquireCreator* AcquireCreator::AutoRegisterCreator_ctor(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1406c3170

// @f4 0x1406c31b0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquire,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquire,IProcedure>,BST   bstfactory.h:205
namespace f4m_1406c31c0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf2040;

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
    object->vtable = &DAT_142cf2040;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406c31c0

// @f4 0x1406c3200
// BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>
namespace f4m_1406c3210 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureAcquireParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406c3210 {
    ParamArray_1406c3210()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406c3210();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406c3210 {
    ParamList_1406c3210() { flag = false; }

    ParamArray_1406c3210 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406c3210  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406c3210

// @f4 0x1406c3260
// BSTArray<TESFaction *,BSTSmallArrayHeapAllocator<1024> >::BSTArray<TESFaction *,BSTSmallArrayHeapAllocator<1024> >   bstarray.inl:56
namespace f4m_1406c3270 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c58b88;

struct BSTSmallArrayHeapAllocator_1406c3270 {
    uint32_t capacity;
    uint32_t pad04;
    uint64_t unk08[0x7f];
    uint64_t unk400;
    BSTArrayBase array;
};

struct Functor_1406c3270 {
    void* vtable;
    void* allocator;
};

extern "C" BSTSmallArrayHeapAllocator_1406c3270* BSTArray_ctor(BSTSmallArrayHeapAllocator_1406c3270* self, uint32_t count)
{
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(&self->array);
    Functor_1406c3270 functor;
    functor.vtable = &DAT_142c58b88;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, count, 8);
    return self;
}
}   // namespace f4m_1406c3270

// @f4 0x1406c32e0
// BSTSmallArray<TESFaction *,128>::BSTSmallArray<TESFaction *,128>   bstsmallarray.inl:141
namespace f4m_1406c32f0 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c58b88;

struct BSTSmallArrayHeapAllocator_1406c3270 {
    uint32_t capacity;
    uint32_t pad04;
    uint64_t unk08[0x7f];
    uint64_t unk400;
    BSTArrayBase array;
};

struct Functor_1406c3270 {
    void* vtable;
    void* allocator;
};

extern "C" BSTSmallArrayHeapAllocator_1406c3270* BSTSmallArray_ctor(BSTSmallArrayHeapAllocator_1406c3270* self, uint32_t count)
{
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(&self->array);
    Functor_1406c3270 functor;
    functor.vtable = &DAT_142c58b88;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, count, 8);
    return self;
}
}   // namespace f4m_1406c32f0

// @f4 0x1406c3350
// BGSProcedureAcquire::BGSProcedureAcquire   bgsprocedureacquire.h:56
namespace f4m_1406c3360 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureAcquire)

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
class BGSProcedureAcquire : public BGSProcedureBase
{
public:
    BGSProcedureAcquire();
};

BGSProcedureAcquire::BGSProcedureAcquire()
{
}
}   // namespace f4m_1406c3360

// @f4 0x1406c3430
// AutoRegisterCreator<BGSProcedureAcquire,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406c3440 {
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
//   AutoRegisterCreator<BGSProcedureAcquire, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureAcquire_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406c3440

// @f4 0x1406c3480
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquire,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406c3490 {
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
}   // namespace f4m_1406c3490

// @f4 0x1406c34d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::`scalar deleting destructor'
namespace f4m_1406c34e0 {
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
}   // namespace f4m_1406c34e0

// @f4 0x1406c3530
// BGSTypedItem<BGSProcedureAcquireExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406c3540 {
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
}   // namespace f4m_1406c3540

// @f4 0x1406c3580
// BSTDerivedCreator<BGSProcedureAcquire,IProcedure>::`scalar deleting destructor'
namespace f4m_1406c3590 {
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
//   BSTDerivedCreator<BGSProcedureAcquire, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureAcquire_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406c3590

// @f4 0x1406c35d0
// BGSProcedureAcquire::`scalar deleting destructor'
namespace f4m_1406c35e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureAcquire, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureAcquire
{
public:
	virtual ~BGSProcedureAcquire() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureAcquire_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureAcquire::BGSProcedureAcquire_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureAcquire::~BGSProcedureAcquire();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406c35e0

// @f4 0x1406c3630
// BGSProcedureAcquireExecState::`scalar deleting destructor'
namespace f4m_1406c3640 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142cf1f88[];
extern uint8_t DAT_142c49808[];
void BGSProcedureAcquireExecState_RecycleChildren(void* ptr);
void BGSPackageDataPointerTemplate_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BGSProcedureAcquireExecState_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142cf1f88;
    BGSProcedureAcquireExecState_RecycleChildren(self);
    BGSPackageDataPointerTemplate_dtor(reinterpret_cast<uint8_t*>(self) + 40);
    self[0] = DAT_142c49808;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1406c3640

// @f4 0x1406c3750
// BSTDerivedCreator<BGSProcedureAcquire,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406c3760 {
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
}   // namespace f4m_1406c3760
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406c3770
// BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406c3780 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureAcquireParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureAcquireParamTypes_f[index].type;
}
}   // namespace f4m_1406c3780

// @f4 0x1406c3790
// BSTArray<TESFaction *,BSTSmallArrayHeapAllocator<1024> >::InitialReserve   bstarray.inl:1486
namespace f4m_1406c37a0 {
// A small-buffer heap allocator: a flag/capacity word, then a block that is
// either the heap pointer or the N bytes of inline storage.  src: RTTI (the
// class key of the allocator functor's vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t flags;      // 0x00
    uint32_t capacity;   // 0x04
    union {
        void* data;      // 0x08, when the block lives on the heap
        char buffer[N];  // 0x08, otherwise
    };
};

// An 8-byte-element array whose allocator is stored first and whose element
// count follows it.  src: reasoned name (0x410-byte array object)
struct SmallPointerArray {
    BSTSmallArrayHeapAllocator<0x400> alloc;   // 0x00
    BSTArrayBase base;                         // 0x408
};

extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t capacity, uint32_t itemSize);

// Reserves room for capacity pointers in the array's small-buffer allocator.
// src: reasoned name (array reservation)
void SmallPointerArray_Reserve(SmallPointerArray* self, uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(&self->alloc);
    BSTArrayBase_InitialReserve(&self->base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1406c37a0

// @f4 0x1406c37d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406c37e0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureAcquireParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureAcquireParamTypes_f[index].name;
}
}   // namespace f4m_1406c37e0

// @f4 0x1406c37f0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406c3800 {
extern "C" {
    extern void* DAT_14373b9e8[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373b9e8[index];
}
}   // namespace f4m_1406c3800

// @f4 0x1406c3810
// BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406c3820 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373b9e8.
// src: reasoned (name unknown)
class Inner_1406c3820 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406c3820 {
    Inner_1406c3820* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406c3820 DAT_14373b9e8[];

struct Object_1406c3820 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406c3820::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373b9e8[a_index].object->Unk01();
}
}   // namespace f4m_1406c3820

// @f4 0x1406c3830
// BGSProcessContext::QIsNodeDone   bgsprocesscontext.h:250
namespace f4m_1406c3840 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int BGSProcessContext_QIsNodeDone(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1406c3840

// @f4 0x1406c3840
// BGSProcessContext::QNodeSucceeded   bgsprocesscontext.h:251
namespace f4m_1406c3850 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
};

unsigned int BGSProcessContext_QNodeSucceeded(UnkObject* self) {
    return self->unk11;
}
}   // namespace f4m_1406c3850

// @f4 0x1406c3850
// BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406c3860 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureAcquireParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406c3860

// @f4 0x1406c3860
// BGSTypedItem<BGSProcedureAcquireExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406c3870 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_2;

class BGSProcedureAcquireExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureAcquireExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureAcquireExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName_2;
}
}   // namespace f4m_1406c3870

// @f4 0x1406c3870
// BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406c3880 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406c3880

// @f4 0x1406c3880
// AITargetContext::QUser   iaitarget.h:56
namespace f4m_1406c3890 {
// Reads the pointer the object keeps at offset 0; no other part of the type is visible here.
void* AITargetContext_QUser(void** object)
{
    return *object;
}
}   // namespace f4m_1406c3890

// @f4 0x142a57d00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a57d10 {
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
}   // namespace f4m_142a57d10

// @f4 0x142a57d30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a57d40 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a57d40

// @f4 0x142a57d40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a57d50 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a57d50

// @f4 0x142a57d50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a57d60 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a57d60

// @f4 0x142a57d60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a57d70 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a57d70

// @f4 0x142a57d70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a57d80 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a57d80

// @f4 0x142a57d80
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57d90 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a57d90

// @f4 0x142a57da0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureActivateParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57db0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_2() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a57db0

// @f4 0x142a57dc0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57dd0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_3();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_3() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a57dd0

// @f4 0x142a57de0
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57df0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a57df0

// @f4 0x142a57e00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureAcquireExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57e10 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a57e10

// @f4 0x142a57e20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57e30 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_3();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_3() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a57e30

// @f4 0x142a57e40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57e50 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a57e50

// @f4 0x142a57e60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57e70 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a57e70

// @f4 0x142a57e80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57e90 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_6();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_6() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a57e90

// @f4 0x142a57ea0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57eb0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_7();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_7() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a57eb0

// @f4 0x142a57ec0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57ed0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_8();
extern uint64_t BGSTypedItem_TypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_8() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a57ed0

// @f4 0x142a57ee0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57ef0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_9();
extern uint64_t BGSTypedItem_TypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_9() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a57ef0

// @f4 0x142a57f00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57f10 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_10();
extern uint64_t BGSTypedItem_TypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_10() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a57f10

// @f4 0x142a57f20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57f30 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_11();
extern uint64_t BGSTypedItem_TypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_11() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a57f30

// @f4 0x142a57f40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57f50 {
extern char BGSTypedItem_TypeName_12[8];
void BSFixedString_ctor_2(void* str);
void destroy_TypeName_12();
int atexit_f(void (*fn)());

// Constructs a global string and registers its exit-time destructor.
int init_TypeName_12()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_12);
    return atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a57f50

// @f4 0x142a57f60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57f70 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_13();
extern uint64_t BGSTypedItem_TypeName_13;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_13() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_13);
    atexit_f(destroy_TypeName_13);
}
}   // namespace f4m_142a57f70

// @f4 0x142a57f80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a57f90 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a57f90

// @f4 0x142a57fa0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a57fb0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a57fb0

// @f4 0x142a57fc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a57fd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a57fd0

// @f4 0x142a57fd0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a57fe0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a57fe0

// @f4 0x142a57ff0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a58000 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a58000

// @f4 0x142a58010
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a58020 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a58020

// @f4 0x142a58030
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a58040 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a58040

// @f4 0x142a58050
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a58060 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a58060

// @f4 0x142a58070
// `dynamic initializer for 'kProcedureAcquireParamTypes''   bgsprocedureacquire.cpp:60
namespace f4m_142a58080 {
class IAITarget;
class BGSPackageDataRef;
class BGSPackageDataInt;
class BGSPackageDataBool;

void atexit_f(void (*fn)());

template <class T, class U>
class BGSPackageDataTypeCheck {
public:
    virtual ~BGSPackageDataTypeCheck() {}
};

struct PackageDataEntry {
    void* typeCheck;
    bool isOptional;
    const char* name;
};

extern PackageDataEntry DAT_14373b9e8;
extern PackageDataEntry DAT_14373ba00;
extern PackageDataEntry DAT_14373ba18;
extern PackageDataEntry DAT_14373ba30;
extern PackageDataEntry DAT_14373ba48;

extern BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> DAT_1458cd1a8;
extern unsigned DAT_1458cd1b0;
extern BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> DAT_1458ceb08;
extern unsigned DAT_1458ceb10;
extern BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> DAT_1458cd1b8;
extern unsigned DAT_1458cd1c0;
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();
void QInstanceS_2_destroy_Instance_3();

template <class T>
static T* Init(T& inst, unsigned& guard, void (*dtor)())
{
    if (!(guard & 1)) {
        guard |= 1;
        new (&inst) T();
        atexit_f(dtor);
    }
    return &inst;
}

// src: reasoned name
void init_kProcedureAcquireParamTypes()
{
    DAT_14373b9e8.typeCheck = Init(DAT_1458cd1a8, DAT_1458cd1b0, QInstanceS_2_destroy_Instance);
    DAT_14373b9e8.isOptional = true;
    DAT_14373b9e8.name = "NumToAcquire";
    DAT_14373ba00.typeCheck = Init(DAT_1458ceb08, DAT_1458ceb10, QInstanceS_2_destroy_Instance_2);
    DAT_14373ba00.isOptional = false;
    DAT_14373ba00.name = "AllowStealing";
    DAT_14373ba18.typeCheck = Init(DAT_1458cd1b8, DAT_1458cd1c0, QInstanceS_2_destroy_Instance_3);
    DAT_14373ba18.isOptional = false;
    DAT_14373ba18.name = "AllowPickpocketing";
    DAT_14373ba30.typeCheck = Init(DAT_1458cd1b8, DAT_1458cd1c0, QInstanceS_2_destroy_Instance_3);
    DAT_14373ba30.isOptional = false;
    DAT_14373ba30.name = "AllowKilling";
    DAT_14373ba48.typeCheck = Init(DAT_1458cd1b8, DAT_1458cd1c0, QInstanceS_2_destroy_Instance_3);
    DAT_14373ba48.isOptional = false;
}
}   // namespace f4m_142a58080

// @f4 0x142a581f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a58200 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a04fd4;
extern float DAT_145a04fd8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a04fd4 = fBS2HkScaleSC_f;
	DAT_145a04fd8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a58200

// @f4 0x142a58220
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a58230 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a04fc4;
extern float DAT_145a04fc8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a04fc4 = fHk2BSScaleSC;
	DAT_145a04fc8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a58230

// @f4 0x142bb91d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb91e0 {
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
void DestroyNiPtrArray_142bb91e0() {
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
}   // namespace f4m_142bb91e0

// @f4 0x142bb9230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb9240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bb9240

// @f4 0x142bb9240
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb9250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb9250

// @f4 0x142bb9250
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb9260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bb9260

// @f4 0x142bb9260
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb9270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bb9270

// @f4 0x142bb9270
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::ProcedureTypeName''
namespace f4m_142bb9280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bb9280

// @f4 0x142bb9280
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureActivateParamTypes>::ProcedureTypeName''
namespace f4m_142bb9290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_5() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bb9290

// @f4 0x142bb9290
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bb92a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_6() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bb92a0

// @f4 0x142bb92a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb92b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bb92b0

// @f4 0x142bb92b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureAcquireExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb92c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bb92c0

// @f4 0x142bb92c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb92d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_16() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bb92d0

// @f4 0x142bb92d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb92e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bb92e0

// @f4 0x142bb92e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bb92f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bb92f0

// @f4 0x142bb92f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_19() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bb9300

// @f4 0x142bb9300
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bb9310

// @f4 0x142bb9310
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_21() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bb9320

// @f4 0x142bb9320
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_22() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bb9330

// @f4 0x142bb9330
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_23() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bb9340

// @f4 0x142bb9340
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_24() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bb9350

// @f4 0x142bb9350
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_25() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bb9360

// @f4 0x142bb9360
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_13;
void BSFixedString_dtor(void *object);

void destroy_TypeName_26() { BSFixedString_dtor(&BGSTypedItem_TypeName_13); }
}   // namespace f4m_142bb9370

// @f4 0x142bb9370
// `BGSProcedureAcquire::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureAcquire''
namespace f4m_142bb9380 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureAcquire_f;

void InitSDM_2_destroy_autoRegBGSProcedureAcquire_2()
{
    autoRegBGSProcedureAcquire_f = &DAT_142c49d38;
}
}   // namespace f4m_142bb9380
