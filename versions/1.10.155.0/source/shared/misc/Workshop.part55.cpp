#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <functional>
#include "MemoryManager.h"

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
