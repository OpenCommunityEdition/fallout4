#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <functional>
#include "MemoryManager.h"

// @f4 0x140201000
// <lambda_29e03b8854a5590ee1e24692737b2f74>::operator()   workshop.cpp:1823
namespace f4m_140201010 {
struct HandleRefObject_140201010
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08 in this base: low 10 bits are the count
};

class Reference_140201010
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void SetFlags(uint32_t flags);   // 0x68

    char pad008[0x18];
    HandleRefObject_140201010 handleRef;     // 0x20
    char pad030[0x100 - 0x30];
    void* parent;                            // 0x100
};

struct Visitor_140201010
{
    void* argument;

    int lambda_29e03b88_op_call(const uint32_t* handle, void* unused);
};

struct ReferencePtr_140201010
{
    Reference_140201010* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, ReferencePtr_140201010* reference);
void ExtraDataList_RemovePowerLink(void* parent, void* argument);

// Visitor: for a handle that resolves, runs ExtraDataList_RemovePowerLink on its parent and sets flag 0x200. Always continues.
int Visitor_140201010::lambda_29e03b88_op_call(const uint32_t* handle, void* unused)
{
    ReferencePtr_140201010 found;
    found.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &found);
    Reference_140201010* reference = found.pointer;
    if (reference)
    {
        ExtraDataList_RemovePowerLink(reference->parent, argument);
        reference->SetFlags(0x200);
        HandleRefObject_140201010* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return 1;
}
}   // namespace f4m_140201010

// @f4 0x140201080
// PowerUtils::SetInitialState   workshop.cpp:1917
namespace f4m_140201090 {
extern uint8_t SendPoweredOnC;
extern uint8_t SendPoweredOffC;
// src: reasoned — selects one of two shared notifications for the embedded
// interface.
void DispatchSelectedNotification(void *object, bool first) {
  void *component = static_cast<uint8_t *>(object) + 0x48;
  typedef void (*Dispatch)(void *, const void *);
  Dispatch *methods = *static_cast<Dispatch **>(component);
  if (first) {
    methods[1](component, &SendPoweredOnC);
  } else {
    methods[1](component, &SendPoweredOffC);
  }
}
}   // namespace f4m_140201090

// @f4 0x1402010b0
// PowerUtils::SetInitialState   workshop.cpp:1930
namespace f4m_1402010c0 {
typedef uint64_t (*MemberCallback1402010c0_35)(uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback1402010c0_53)(uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback1402010c0_69)(uint64_t, uint64_t);

extern uint64_t DAT_1458dfa70;
extern uint64_t DAT_1458dfa38;
extern unsigned char SendPoweredOffC[];
extern unsigned char SendPoweredOnC[];

void PowerUtils_SetInitialState(uint64_t arg1)
{
    const uint64_t value101 = DAT_1458dfa70;
    const uint64_t value171 = DAT_1458dfa38;
    if (!(value101 == 0)) {
        if (!(value171 == 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
            const uint64_t callResult531 = (*reinterpret_cast<const MemberCallback1402010c0_35*>(value371 + 0x8))((arg1 + 0x50), value171, 0);
            if (!(static_cast<uint8_t>(callResult531) == 0)) {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
                const uint64_t callResult1051 = (*reinterpret_cast<const MemberCallback1402010c0_69*>(value971 + 0x8))(arg1 + 0x48, reinterpret_cast<uintptr_t>(SendPoweredOnC));
            } else {
                const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
                const uint64_t callResult831 = (*reinterpret_cast<const MemberCallback1402010c0_53*>(value691 + 0x8))(arg1 + 0x50, value101, 0);
                if (!(static_cast<uint8_t>(callResult831) == 0)) {
                    const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
                    const uint64_t callResult1051 = (*reinterpret_cast<const MemberCallback1402010c0_69*>(value971 + 0x8))(arg1 + 0x48, reinterpret_cast<uintptr_t>(SendPoweredOffC));
                }
            }
        }
    }
}
}   // namespace f4m_1402010c0

// @f4 0x140201200
// PowerUtils::ItemGeneratesPower   workshop.cpp:1984
namespace f4m_140201210 {
char *BSTSingletonImplicit_QInstance(void *object);

struct VirtualObject {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual float Slot18(void *value);
};

bool PowerUtils_ItemGeneratesPower(void *object) {
  char *global = BSTSingletonImplicit_QInstance(object);
  VirtualObject *nested =
      reinterpret_cast<VirtualObject *>(static_cast<char *>(object) + 0x58);
  void *value = *reinterpret_cast<void **>(global + 0x340);
  return nested->Slot18(value) > 0.0f;
}
}   // namespace f4m_140201210

// @f4 0x140201240
// PowerUtils::ItemRadiatesPower   workshop.cpp:1994
namespace f4m_140201250 {
extern void *BSTSingletonImplicit_QInstance();

// src: reasoned positive-value test for a registry property.
bool HasPositiveRegistryScalar(void *object) {
  void *registry = BSTSingletonImplicit_QInstance();
  void *property = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(registry) + 0x348);
  void *component = static_cast<uint8_t *>(object) + 0x58;
  typedef float (*Query)(void *, void *);
  return (*static_cast<Query **>(component))[3](component, property) > 0.0f;
}
}   // namespace f4m_140201250

// @f4 0x140201280
// PowerUtils::IsConnectedToOutput   workshop.cpp:2050
namespace f4m_140201290 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x100];
    void* m100;
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj38
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* ExtraDataList_ForEachPowerLink(void*, void*);
void* TESObjectREFR_GetHandle(void*, void*);

bool PowerUtils_IsConnectedToOutput(void* apThis, void* arLogicGate)
{
    unsigned char tmp[4];
    int tmp2;
    int tmp3;
    unsigned char tmp4[4];
    Object* tmp5;
    unsigned char tmp6;
    StackObj38 tmp7;
    tmp2 = 0;
    tmp3 = 0;
    void* result = TESObjectREFR_GetHandle(arLogicGate, tmp);
    void* result2 = TESObjectREFR_GetHandle(apThis, tmp4);
    tmp6 = 0;
    tmp5 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(result2, &tmp5);
    void* value10 = tmp5;
    if (tmp5 != 0)
    {
        void* value4 = tmp5->m100;
        tmp7.m10 = &tmp2;
        tmp7.m0 = result2;
        tmp7.m18 = &tmp3;
        tmp7.m8 = result;
        tmp7.m20 = &tmp6;
        Object2* value5 = (Object2*)tmp5;
        ExtraDataList_ForEachPowerLink(value4, &tmp7);
        Object3* sub = (Object3*)&value5->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value10 = value5;
    }
    return (tmp2 == 2);
}
}   // namespace f4m_140201290

// @f4 0x140201380
// <lambda_0befc65de982dd902e1be74fb222ff89>::operator()   workshop.cpp:2125
namespace f4m_140201390 {
class DispatchInterface140201390_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t lambda_0befc65d_op_call(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    if (!(value2 != 0)) {
        std::_Xbad_function_call();
    }
    return reinterpret_cast<DispatchInterface140201390_1e*>(value2)->Invoke();
}
}   // namespace f4m_140201390

// @f4 0x1402013b0
// PowerUtils::EnableSparks   workshop.cpp:3688
namespace f4m_1402013c0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList*) throw();
class ExtraDataList {
public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            ExtraDataList_dtor(this);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            DAT_1438cc980.Deallocate(this, false);
        }
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {
public:
    BSPointerHandle() {}
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void Release() {
        unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned flags;
    unsigned formID;
    char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void Enable(bool aResetInventory) throw();
};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->Release(); }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
    NiPointer& operator=(T* apObject) {
        T* pold = ptr;
        if (pold != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->refCount);
            ptr = apObject;
            if (pold)
                pold->Release();
        }
        return *this;
    }
};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut) throw() {
    const unsigned iBits = aHandle.value;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
            aHandle.value = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
struct TESObjectCELL;
struct TESWorldSpace;
class TESBoundObject;
struct NEW_REFR_DATA {
    NEW_REFR_DATA(const NiPoint3& arLocation, const NiPoint3& arDirection, TESBoundObject* apObject, TESObjectCELL* apInterior, TESWorldSpace* apWorld)
        : location(arLocation), direction(arDirection), object(apObject), interior(apInterior), world(apWorld), reference(0), addPrimitive(0), additionalData(0), instanceFilter(0),
          modExtra(0), maxLevel(0), forcePersist(false), clearStillLoadingFlag(true), initializeScripts(true),
          initiallyDisabled(false) {}
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 location, direction;
    TESBoundObject* object;
    TESObjectCELL* interior;
    TESWorldSpace* world;
    TESObjectREFR* reference;
    void* addPrimitive;
    void* additionalData;
    struct ExtraOwner { ExtraDataList* ptr; ExtraOwner() : ptr(0) {} ~ExtraOwner() { if (ptr) ptr->release(); } } extra;
    void* instanceFilter;
    void* modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;
};
class TESDataHandler { public: ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA&) throw(); };
class TaskQueueInterface { public: void QueueDisableReference(TESObjectREFR* apReference) throw(); };
extern TESDataHandler* DAT_1458cf080;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern ObjectRefHandle PowerUtils_hSparksRefr;
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;
extern TESBoundObject* DAT_1458df990;
extern NiPoint3 NiPoint3_ZERO;

namespace Workshop {
struct ContextData {
    NiPoint3 kPosition;
    NiPoint3 kDirection;
    char pad18[8];
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
};
}
namespace PowerUtils {
void EnableSparks(bool abEnable, const Workshop::ContextData& arContext);
}

// src: PC_PDB_2019 0x1402013c0
void PowerUtils::EnableSparks(bool abEnable, const Workshop::ContextData& arContext)
{
    if (PowerUtils_hSparksRefr.value == BSUntypedPointerHandle_hNull.value && DAT_1458df990) {
        NEW_REFR_DATA refData(arContext.kPosition, NiPoint3_ZERO, DAT_1458df990, arContext.pInterior, arContext.pWorld);
        PowerUtils_hSparksRefr = DAT_1458cf080->CreateReferenceAtLocation(refData);
    }
    NiPointer<TESObjectREFR> spsparksRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(PowerUtils_hSparksRefr, spsparksRef);
    if (spsparksRef) {
        if (abEnable)
            spsparksRef->Enable(true);
        else
            TaskQueueInterface_pInstance->QueueDisableReference(spsparksRef);
    }
}
}   // namespace f4m_1402013c0

// @f4 0x140201560
// PowerUtils::SyncSparks   workshop.cpp:3717
namespace f4m_140201570 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char Workshop_UpdatePositionItemsA[];
extern unsigned char PowerUtils_hSparksRefr[];
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* AddUnique(void*, void*);
void* TESObjectREFR_SetAngleOnReferenceZ(void*, float);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TESObjectREFR_GetHandle(void*, void*);

void PowerUtils_SyncSparks(void* apArg1, float apArg2)
{
    void* tmp;
    int tmp2;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(PowerUtils_hSparksRefr, &tmp);
    void* value10 = tmp;
    if (tmp != 0)
    {
        Object* value2 = (Object*)tmp;
        TESObjectREFR_SetLocationOnReference(tmp, apArg1);
        TESObjectREFR_SetAngleOnReferenceZ(value2, apArg2);
        void* result4 = TESObjectREFR_GetHandle(value2, &tmp2);
        AddUnique(Workshop_UpdatePositionItemsA, result4);
        Object2* sub = (Object2*)&value2->m20;
        long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value10 = value2;
    }
}
}   // namespace f4m_140201570

// @f4 0x140201920
// PowerUtils::IsWithinRadiatorRange   workshop.cpp:3773
namespace f4m_140201930 {
class SubObject_140201930 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual float unk18(void* arg);
};

struct Entity_140201930 {
    uint8_t unk00[0x58];          
    SubObject_140201930 unk58;    
    uint8_t unk60[0x70];          
    __m128 unkd0;                 
};

struct QueryResult_140201930 {
    uint8_t unk00[0x348];         
    void* unk348;                 
};

QueryResult_140201930* BSTSingletonImplicit_QInstance(Entity_140201930* entity);
float TESObjectREFR_GetModelBoundSize(Entity_140201930* entity);

bool PowerUtils_IsWithinRadiatorRange(Entity_140201930* first, Entity_140201930* second)
{
    QueryResult_140201930* result = BSTSingletonImplicit_QInstance(first);
    float radius = first->unk58.unk18(result->unk348);
    if (radius > 0.0f) {
        __m128 delta = _mm_sub_ps(first->unkd0, second->unkd0);
        float reach = TESObjectREFR_GetModelBoundSize(second) + radius;
        float dy = delta.m128_f32[1];
        float dx = delta.m128_f32[0];
        float dz = delta.m128_f32[2];
        float distanceSquared = dx * dx + dy * dy + dz * dz;
        return reach * reach >= distanceSquared ? true : false;
    }
    return false;
}
}   // namespace f4m_140201930

// @f4 0x1402019d0
// PowerUtils::UpdatePowerOnItems   workshop.cpp:3877
namespace f4m_1402019e0 {
struct Object_1402019e0;

struct Capture1_1402019e0
{
    Object_1402019e0* other;
    void** extra;
};

struct Functor1_1402019e0
{
    Capture1_1402019e0* capture;
};

struct Capture2_1402019e0
{
    Object_1402019e0* self;
    void** extra;
};

struct Functor2_1402019e0
{
    Capture2_1402019e0* capture;
};

void BSTBTreePolicy_IterateNode(void* list, Functor1_1402019e0* functor);
void BSTBTreePolicy_IterateNode_2(void* list, Functor2_1402019e0* functor);

struct Object_1402019e0
{
    char pad[0x10];
    void* list;     // 0x10
    void PowerUtils_UpdatePowerOnItems(Object_1402019e0* other, void* extra);
};

void Object_1402019e0::PowerUtils_UpdatePowerOnItems(Object_1402019e0* other, void* extra)
{
    {
        Capture1_1402019e0 capture = { other, &extra };
        Functor1_1402019e0 functor = { &capture };
        if (list)
            BSTBTreePolicy_IterateNode(list, &functor);
    }
    {
        Capture2_1402019e0 capture = { this, &extra };
        Functor2_1402019e0 functor = { &capture };
        if (other->list)
            BSTBTreePolicy_IterateNode_2(other->list, &functor);
    }
}
}   // namespace f4m_1402019e0

// @f4 0x140201a50
// PowerUtils::MakeConnectionsForRadiator   workshop.cpp:3925
namespace f4m_140201a60 {
struct TESObjectREFR;
struct WorkshopExtraData;

struct PowerRoot {
    TESObjectREFR* entries[6];
    TESObjectREFR* nodes[7];
    uint32_t uiUsedEntries;
};

struct PowerSet {
    char pad0[0x10];
    PowerRoot* pRoot;
};

struct RadiatorCapture {
    TESObjectREFR* radiator;
    WorkshopExtraData* extra;
};

struct IterateFunctor {
    RadiatorCapture* capture;
};

extern "C" {
int BSTBTreePolicy_IterateNode_3(TESObjectREFR* node, IterateFunctor* functor);
void PowerUtils_ConnectToRadiator(TESObjectREFR* radiator, TESObjectREFR* item, WorkshopExtraData* extra);
}

// Connects every item in the potentially-powered set to the radiator.
namespace PowerUtils {
void MakeConnectionsForRadiator(TESObjectREFR* arPowerRadiator,
                                const PowerSet* arPotentiallyPoweredSet,
                                WorkshopExtraData* arExtra) // src: PDB 1.10.155
{
    RadiatorCapture capture;
    capture.radiator = arPowerRadiator;
    capture.extra = arExtra;

    IterateFunctor functor;
    functor.capture = &capture;

    PowerRoot* pRoot = arPotentiallyPoweredSet->pRoot;
    if (pRoot == nullptr)
        return;

    uint32_t uiUsedEntries = pRoot->uiUsedEntries;
    if (uiUsedEntries == 0)
        return;

    TESObjectREFR** pEntries = pRoot->entries;
    TESObjectREFR** pNodes = pRoot->nodes;
    while (true) {
        TESObjectREFR* node = *pNodes;
        if (node != nullptr) {
            if (BSTBTreePolicy_IterateNode_3(node, &functor) != 1)
                return;
        }
        PowerUtils_ConnectToRadiator(functor.capture->radiator, *pEntries, functor.capture->extra);
        ++pNodes;
        ++pEntries;
        if (--uiUsedEntries == 0)
            break;
    }

    TESObjectREFR* last = *pNodes;
    if (last != nullptr)
        BSTBTreePolicy_IterateNode_3(last, &functor);
}
} // namespace PowerUtils
}   // namespace f4m_140201a60
