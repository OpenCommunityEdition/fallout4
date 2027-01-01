#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140b85ba0
// LocalMapPostRendered::Notify   pipboymapmenu.cpp:150
namespace f4m_140b85bb0 {
struct Vec3_140b85bb0 {
    float x;
    float y;
    float z;
};

struct EventData_140b85bb0 {
    Vec3_140b85bb0 a;
    Vec3_140b85bb0 b;
    Vec3_140b85bb0 c;
};

void* LocalMapPostRendered_QEventSource();
void BSTEventSource_Notify_3(void* source, EventData_140b85bb0* data);

void LocalMapPostRendered_Notify(const Vec3_140b85bb0* a, const Vec3_140b85bb0* b, const Vec3_140b85bb0* c)
{
    EventData_140b85bb0 data;
    data.a.x = a->x;
    data.a.y = a->y;
    data.a.z = a->z;
    data.b.x = b->x;
    data.b.y = b->y;
    data.b.z = b->z;
    data.c.x = c->x;
    data.c.y = c->y;
    data.c.z = c->z;
    BSTEventSource_Notify_3(LocalMapPostRendered_QEventSource(), &data);
}
}   // namespace f4m_140b85bb0

// @f4 0x140b85f20
// PipboyMapMenu::CheckPlayerMarker   pipboymapmenu.cpp:1037
namespace f4m_140b85f30 {
extern __declspec(thread) int32_t etMemContextS;
extern uint32_t BSUntypedPointerHandle_hNull;

struct PlayerMarkerOwner
{
    uint8_t* padding[0x178];
    uint32_t padBC0;
    uint32_t playerMarkerHandle;
};

extern PlayerMarkerOwner* pPlayer_f;

namespace Scaleform
{
namespace GFx
{

class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        void ObjectRelease(Value* pval, void* pdata);
    };

    union ValueUnion
    {
        bool BValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    uint32_t pad0C;
    ValueUnion mValue;

    Value()
        : pObjectInterface(0), Type(0)
    {
    }

    void SetBoolean(bool val)
    {
        Type = 2;
        mValue.BValue = val;
    }

    void Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs)
    {
        pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, (Type & 0x8F) == 0x0A);
    }

    void ReleaseManaged()
    {
        if ((static_cast<uint8_t>(Type >> 6) & 1) != 0)
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
        }
    }
};

}
}

struct AllocContextGuard
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

class PipboySubMenu
{
public:
    void* vftable;
    uint64_t subMenuField08;
    uint64_t subMenuField10;
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    uint64_t worldMapTexture00;
    uint64_t worldMapTexture08;
    uint64_t worldMapTexture10;
    Scaleform::GFx::Value MapPageObj;

    void CheckPlayerMarker();
};

// src: PC_PDB_2019 0x140b85f30
void PipboyMapMenu::CheckPlayerMarker()
{
    AllocContextGuard guard;
    guard.Enter(0x44);

    Scaleform::GFx::Value hasPlayerMarker;
    hasPlayerMarker.SetBoolean(pPlayer_f->playerMarkerHandle != BSUntypedPointerHandle_hNull);
    MapPageObj.Invoke("HasSetPlayerMarker", 0, &hasPlayerMarker, 1);

    hasPlayerMarker.ReleaseManaged();
    guard.Leave();
}
}   // namespace f4m_140b85f30

// @f4 0x140b86610
// PipboyMapMenu::UpdateMarkers   pipboymapmenu.cpp:452
namespace f4m_140b86620 {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct Source {
    void* data;
    void* unk08;
    void* range;
};

struct Builder {
    void PipboyMapMenu_UpdateMarkers(Source* source, int32_t mode);
};

void Value_ObjectInterface_RemoveElements(void* data, void* range, uint32_t a, int32_t b);
void PipboyMapMenu_UpdateDoorMarkers(Builder* self, Source* source, void* inner);
void PipboyMapMenu_UpdateTravelLocationMarkers(Builder* self, Source* source, void* inner);
void PipboyMapMenu_UpdateQuestMarkers(Builder* self, Source* source, void* inner, int32_t mode);
void PipboyMapMenu_UpdatePlayerMarker(Builder* self, Source* source, void* inner, int32_t mode);
void PipboyMapMenu_UpdateCustomMarker(Builder* self, Source* source, void* inner, int32_t mode);
void PipboyMapMenu_UpdatePowerArmorMarker(Builder* self, Source* source, void* inner, int32_t mode);

void Builder::PipboyMapMenu_UpdateMarkers(Source* source, int32_t mode)
{
    ContextSave context(0x44);
    Value_ObjectInterface_RemoveElements(source->data, source->range, 0, -1);
    void* inner = ((void**)source->data)[1];
    switch (mode) {
    case 0:
        PipboyMapMenu_UpdateTravelLocationMarkers(this, source, inner);
        break;
    case 1:
        PipboyMapMenu_UpdateDoorMarkers(this, source, inner);
        break;
    }
    PipboyMapMenu_UpdateQuestMarkers(this, source, inner, mode);
    PipboyMapMenu_UpdatePlayerMarker(this, source, inner, mode);
    PipboyMapMenu_UpdateCustomMarker(this, source, inner, mode);
    PipboyMapMenu_UpdatePowerArmorMarker(this, source, inner, mode);
    context.Restore();
}
}   // namespace f4m_140b86620

// @f4 0x140b87b10
// PipboyMapMenu::CheckForMapTexturesLoaded   pipboymapmenu.cpp:859
namespace f4m_140b87b20 {
// src: PC_PDB_2019 0x140b87b20
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    uint32_t previous;
};

class NiTexture;

class BSScaleformExternalTexture
{
public:
    NiTexture* QGamebryoTexture() const throw();
    char data[0x18];
};

namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj) throw();
    };
    enum { VT_DisplayObject = 0x0a, VTC_TypeMask = 0x8f };
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* presult = 0)
    {
        return pObjectInterface->Invoke(pData, presult, name, 0, 0, IsDisplayObject());
    }
    ObjectInterface* pObjectInterface; // +0x00
    unsigned int Type;                 // +0x08
    void* pData;                       // +0x10
    void* pad18;
};
} }

extern BSScaleformExternalTexture* nsPipboy_LocalMap_LocalMapTexture;

class PipboySubMenu
{
public:
    char pad[0x18];
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    void CheckForMapTexturesLoaded();
    BSScaleformExternalTexture WorldMapTexture; // +0x18
    Scaleform::GFx::Value MapPageObj;           // +0x30
    unsigned int CenteredQuestMarkerID;         // +0x50
    unsigned int CenteredMapMarkerID;           // +0x54
    unsigned int uiQueuedFastTravelId;          // +0x58
    bool bMapTexturesSentToMenu;                // +0x5c
    bool bRequestedDelayedLocalMapRender;       // +0x5d
};

void PipboyMapMenu::CheckForMapTexturesLoaded()
{
    MemoryContextScope kContext(0x44);
    if (!bMapTexturesSentToMenu && WorldMapTexture.QGamebryoTexture() && nsPipboy_LocalMap_LocalMapTexture && nsPipboy_LocalMap_LocalMapTexture->QGamebryoTexture()
        && MapPageObj.IsDisplayObject())
    {
        MapPageObj.Invoke("onMapTexturesLoaded");
        bMapTexturesSentToMenu = true;
    }
}
}   // namespace f4m_140b87b20

// @f4 0x140b88530
// LocalMapCameraUpdate::`anonymous namespace'::QEventSource   pipboymapmenu.cpp:87
namespace f4m_140b88540 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140b88540 {
public:
    BSTEventSource_140b88540() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a67f98;
extern BSTEventSource_140b88540 evtSource_f;
void QEventSource_2_destroy_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140b88540* GetEventSource_140b88540()
{
    if (!(DAT_145a67f98 & 1)) {
        DAT_145a67f98 |= 1;
        evtSource_f.BSTEventSource_140b88540::BSTEventSource_140b88540();
        atexit_f(QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_140b88540

// @f4 0x140b885d0
// LocalMapRendered::`anonymous namespace'::QEventSource   pipboymapmenu.cpp:111
namespace f4m_140b885e0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140b885e0 {
public:
    BSTEventSource_140b885e0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a67ff8;
extern BSTEventSource_140b885e0 evtSource_2;
void QEventSource_2_destroy_evtSource_2();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140b885e0* GetEventSource_140b885e0()
{
    if (!(DAT_145a67ff8 & 1)) {
        DAT_145a67ff8 |= 1;
        evtSource_2.BSTEventSource_140b885e0::BSTEventSource_140b885e0();
        atexit_f(QEventSource_2_destroy_evtSource_2);
    }
    return &evtSource_2;
}
}   // namespace f4m_140b885e0

// @f4 0x140b88670
// LocalMapPostRendered::`anonymous namespace'::QEventSource   pipboymapmenu.cpp:135
namespace f4m_140b88680 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140b88680 {
public:
    BSTEventSource_140b88680() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a68058;
extern BSTEventSource_140b88680 evtSource_3;
void QEventSource_2_destroy_evtSource_3();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140b88680* GetEventSource_140b88680()
{
    if (!(DAT_145a68058 & 1)) {
        DAT_145a68058 |= 1;
        evtSource_3.BSTEventSource_140b88680::BSTEventSource_140b88680();
        atexit_f(QEventSource_2_destroy_evtSource_3);
    }
    return &evtSource_3;
}
}   // namespace f4m_140b88680

// @f4 0x140b88a90
// nsPipboy_LocalMap::GetLoadedAreaExtents   pipboymapmenu.cpp:196
namespace f4m_140b88aa0 {
class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class TESWorldSpace : public TESForm {
public:
    void AdjustMapMarkerCoord(NiPoint3& position, bool toWorld);
    bool HasOwnMapData() const { return (worldFlags & 0x40) != 0; }

private:
    unsigned char worldData[0x68];
    unsigned char worldFlags;
};

class TESObjectREFR : public TESForm {
public:
    bool GetInterior() const;
    TESWorldSpace* GetWorldspace();
    const NiPoint3& GetPosition() const { return position; }

private:
    unsigned char referenceData[0xb0];
    NiPoint3 position;
};

class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter* pPlayer_f;
extern SettingT<INISettingCollection> fLocalMapLoadedAreaRadius;
extern SettingT<INISettingCollection> fLocalMapLoadedAreaRadius_Interior;
extern SettingT<INISettingCollection> fLocalCompanionMapRatio;
extern SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius;
extern SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius_Interior;

namespace nsPipboy_LocalMap {
// src: PC_PDB_2019 0x140b88aa0
void GetLoadedAreaExtents(NiPoint3& minimum, NiPoint3& maximum, bool companionMap)
{
    NiPoint3 center = pPlayer_f->GetPosition();
    float radius;
    if (pPlayer_f->GetInterior()) {
        radius = companionMap ? fLocalCompanionMapRatio.uValue.f * fLocalCompanionMapLoadedAreaRadius_Interior.uValue.f
                              : fLocalMapLoadedAreaRadius_Interior.uValue.f;
    } else {
        radius = companionMap ? fLocalCompanionMapLoadedAreaRadius.uValue.f * fLocalCompanionMapRatio.uValue.f
                              : fLocalMapLoadedAreaRadius.uValue.f;
    }
    if (pPlayer_f->GetWorldspace() && !pPlayer_f->GetWorldspace()->HasOwnMapData())
        pPlayer_f->GetWorldspace()->AdjustMapMarkerCoord(center, false);

    minimum.x = center.x - radius;
    minimum.y = center.y - radius;
    minimum.z = center.z - radius;
    maximum.x = center.x + radius;
    maximum.y = center.y + radius;
    maximum.z = center.z + radius;
}
}
}   // namespace f4m_140b88aa0

// @f4 0x140b88bf0
// nsPipboy_LocalMap::InitRenderer   pipboymapmenu.cpp:224
namespace f4m_140b88c00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x1a0];
    unsigned char m1a0;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct Object3
{
    uint8_t pad0[0xd0];
    float md0;
    float md4;
    float md8;
};

struct Object4
{
    uint8_t pad0[0x88];
    unsigned char m88;
    uint8_t pad89[0x2f];
    void* mb8;
};

extern "C" {
    extern int DAT_1438cce00;
    extern unsigned char DAT_1438cc980[];
    extern void* pPlayer_f;
    extern float DAT_1437813a8;
    extern float DAT_143781408;
    extern float DAT_143781390;
    extern float DAT_1437813f0;
    extern float DAT_143781378;
}
extern unsigned char DAT_142c49190[];

extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void* LocalMapRenderer_ctor(void*, bool);
extern "C" bool TESObjectREFR_GetInterior(void*);
extern "C" void* TESObjectREFR_GetWorldSpace(void*);
extern "C" void TESWorldSpace_AdjustMapMarkerCoord(void*, void*, bool);
extern "C" void LocalMapCamera_SetInitialPosition(void*, Object2*);
extern "C" void LocalMapCamera_SetMinFrustum(void*, float, float);
extern "C" void nsPipboy_LocalMap_GetLoadedAreaExtents(Object2*, Object2*, int);
extern "C" void LocalMapCamera_SetExtents(void*, Object2*, Object2*);
extern "C" float TESObjectCELL_GetNorthRotation(void*);
extern "C" void LocalMapCamera_SetZRotation(void*, float);

Object* nsPipboy_LocalMap_InitRenderer(bool abIsCompanion)
{
    Object* renderer;
    Object2 playerLoc;
    Object2 minExtent;
    Object2 maxExtent;
    float minFrustum;

    if (2 != DAT_1438cce00)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x2b0, 0, 0);
    if (mem != 0)
    {
        renderer = (Object*)LocalMapRenderer_ctor(mem, abIsCompanion);
    }
    else
    {
        renderer = 0;
    }
    if (TESObjectREFR_GetInterior(pPlayer_f))
    {
        if (abIsCompanion)
        {
            minFrustum = DAT_143781408 * DAT_1437813a8;
        }
        else
        {
            minFrustum = DAT_143781390;
        }
    }
    else
    {
        if (abIsCompanion)
        {
            minFrustum = DAT_1437813f0 * DAT_1437813a8;
        }
        else
        {
            minFrustum = DAT_143781378;
        }
    }
    Object3* player = (Object3*)pPlayer_f;
    playerLoc.m0 = player->md0;
    playerLoc.m4 = player->md4;
    playerLoc.m8 = player->md8;
    void* worldspace = TESObjectREFR_GetWorldSpace(pPlayer_f);
    if (worldspace != 0)
    {
        if ((((Object4*)TESObjectREFR_GetWorldSpace(pPlayer_f))->m88 & 0x40) == 0)
        {
            TESWorldSpace_AdjustMapMarkerCoord(TESObjectREFR_GetWorldSpace(pPlayer_f), &playerLoc, false);
        }
    }
    auto t1 = (uint8_t*)renderer;
    LocalMapCamera_SetInitialPosition(t1 + 0x1a0, &playerLoc);
    LocalMapCamera_SetMinFrustum((uint8_t*)renderer + 0x1a0, minFrustum, minFrustum * 0.5625f);
    nsPipboy_LocalMap_GetLoadedAreaExtents(&minExtent, &maxExtent, abIsCompanion);
    LocalMapCamera_SetExtents((uint8_t*)renderer + 0x1a0, &maxExtent, &minExtent);
    Object4* __restrict playerObj = (Object4*)pPlayer_f;
    if (playerObj->mb8 != 0)
    {
        float rot = TESObjectCELL_GetNorthRotation(playerObj->mb8);
        LocalMapCamera_SetZRotation((uint8_t*)renderer + 0x1a0, -rot);
    }
    return renderer;
}
}   // namespace f4m_140b88c00

// @f4 0x140b88db0
// nsPipboy_LocalMap::CreateCompanionMapRenderer   pipboymapmenu.cpp:254
namespace f4m_140b88dc0 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// nsPipboy_LocalMap::InitRenderer  // src: PDB 1.10.155
extern void* nsPipboy_LocalMap_InitRenderer(bool enabled);

// nsPipboy_LocalMap statics  // src: PDB 1.10.155
extern int nsPipboy_LocalMap_companionRenderDoneCounter;
extern void* nsPipboy_LocalMap_pCompanionMapRenderer;
extern BSSpinLock nsPipboy_LocalMap_RendererLock;

// nsPipboy_LocalMap::CreateCompanionMapRenderer  // src: PDB 1.10.155
void nsPipboy_LocalMap_CreateCompanionMapRenderer()
{
    BSSpinLock_Lock(&nsPipboy_LocalMap_RendererLock, nullptr);

    if (nsPipboy_LocalMap_pCompanionMapRenderer == nullptr && nsPipboy_LocalMap_companionRenderDoneCounter == -1)
        nsPipboy_LocalMap_pCompanionMapRenderer = nsPipboy_LocalMap_InitRenderer(true);

    long lockCount = nsPipboy_LocalMap_RendererLock.lockCount;
    if (lockCount - 1 == 0) {
        nsPipboy_LocalMap_RendererLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&nsPipboy_LocalMap_RendererLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&nsPipboy_LocalMap_RendererLock.lockCount);
    }
}
}   // namespace f4m_140b88dc0

// @f4 0x140b88ea0
// nsPipboy_LocalMap::DestroyRenderer   pipboymapmenu.cpp:276
namespace f4m_140b88eb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern uint32_t nsPipboy_LocalMap_RendererLock;
extern long DAT_145a67eec;
extern void* nsPipboy_LocalMap_pMapRenderer;
void BSSpinLock_Lock(void*, int);
void LocalMapRenderer_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void nsPipboy_LocalMap_DestroyRenderer()
{
    BSSpinLock_Lock(&nsPipboy_LocalMap_RendererLock, 0);
    void* obj = nsPipboy_LocalMap_pMapRenderer;
    if (obj != nullptr)
    {
        LocalMapRenderer_dtor(obj);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
    }
    long count = DAT_145a67eec;
    nsPipboy_LocalMap_pMapRenderer = nullptr;
    if (count - 1 == 0)
    {
        nsPipboy_LocalMap_RendererLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a67eec, 0, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_145a67eec);
    }
}
}   // namespace f4m_140b88eb0

// @f4 0x140b88f40
// nsPipboy_LocalMap::RenderLocalMap   pipboymapmenu.cpp:284
namespace f4m_140b88f50 {
struct FixedString_140b88f50
{
    void* unk00;                       
};

struct Object_140b88f50
{
    uint8_t unk00[0x10];               
    FixedString_140b88f50 name;        
};

struct Manager_140b88f50
{
    uint8_t unk00;                     
};

struct CallbackTarget_140b88f50
{
    uint8_t unk00;                     
};

extern "C" uint32_t nsPipboy_LocalMap_RendererLock;
extern "C" uint32_t DAT_145a67eec;
extern "C" void* nsPipboy_LocalMap_pMapRenderer;
extern "C" uint32_t DAT_145a68068;
extern "C" FixedString_140b88f50 localMapTextureID_f;
extern "C" const char DAT_142c5fd90[];
extern "C" CallbackTarget_140b88f50 RenderLocalMap_8_destroy_localMapTextureID;
extern "C" Manager_140b88f50* nsPipboy_LocalMap_LocalMapTexture;
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;

extern "C" void BSSpinLock_Lock(void* lock, uint32_t mode);
extern "C" Object_140b88f50* LocalMapRenderer_Render(void* source, bool flag);
extern "C" void BSFixedString_ctor(FixedString_140b88f50* self, const char* text);
extern "C" void atexit_f(CallbackTarget_140b88f50* target);
extern "C" void BSFixedString_op_assign(FixedString_140b88f50* dest, FixedString_140b88f50* src);
extern "C" void MemoryManager_UpdateInitState(void* allocator, int* lockState);
extern "C" Manager_140b88f50* BSScaleformExternalTexture_ctor(void* storage);
extern "C" void BSScaleformExternalTexture_SetTexture(Manager_140b88f50* manager, Object_140b88f50* object);

void nsPipboy_LocalMap_RenderLocalMap()
{
    BSSpinLock_Lock(&nsPipboy_LocalMap_RendererLock, 0);

    void* source = nsPipboy_LocalMap_pMapRenderer;
    if (source != 0) {
        Object_140b88f50* object = LocalMapRenderer_Render(source, true);
        if (object != 0) {
            if ((DAT_145a68068 & 1) == 0) {
                DAT_145a68068 |= 1;
                BSFixedString_ctor(&localMapTextureID_f, DAT_142c5fd90);
                atexit_f(&RenderLocalMap_8_destroy_localMapTextureID);
            }
            BSFixedString_op_assign(&object->name, &localMapTextureID_f);

            Manager_140b88f50* manager = nsPipboy_LocalMap_LocalMapTexture;
            if (manager == 0) {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                void* storage = DAT_1438cc980.Allocate(0x18, 0, false);
                if (storage != 0)
                    manager = BSScaleformExternalTexture_ctor(storage);
                else
                    manager = 0;
                nsPipboy_LocalMap_LocalMapTexture = manager;
            }
            BSScaleformExternalTexture_SetTexture(manager, object);
        }
    }

    const uint32_t count = DAT_145a67eec;
    const uint32_t remaining = count - 1;
    if (remaining == 0) {
        nsPipboy_LocalMap_RendererLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a67eec, static_cast<long>(remaining), static_cast<long>(count));
    } else {
        _InterlockedDecrement((long*)&DAT_145a67eec);
    }
}
}   // namespace f4m_140b88f50

// @f4 0x140b8a040
// <lambda_90dd128dba981d05bc9a9901f6621187>::operator()   pipboymapmenu.cpp:903
namespace f4m_140b8a050 {
// lambda_90dd128d_op_call: a Pip-Boy array visitor that finds the element whose form ID member matches a form and records the
// element's ID.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};


class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void SetDirtyToGame();      // 28

    unsigned int GetId() const;

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (aValue != Value)
        {
            Value = aValue;
            SetDirtyToGame();
        }
        return *this;
    }

    T Value;    // 18
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
};

// the element member holding a form ID
extern BSFixedString PipboyMapData_LocationMarkerFormIdKeySC;

class TESForm
{
public:
    char cPad00[0x54];
    unsigned int uiFormID;  // 54
};

// Finds the array element that stands for a form.
class FindFormElementFunctor
{
public:
    BSContainer::ForEachResult lambda_90dd128d_op_call(unsigned int auiIndex, PipboyObject* apElement);

    void SetFound(unsigned int auiID) { *puiID = auiID; }

    TESForm* pForm;         // 00
    unsigned int* puiID;    // 08
};

BSContainer::ForEachResult FindFormElementFunctor::lambda_90dd128d_op_call(unsigned int auiIndex, PipboyObject* apElement)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (apElement->GetMember<unsigned int>(PipboyMapData_LocationMarkerFormIdKeySC)->Value == pForm->uiFormID)
    {
        SetFound(apElement->GetId());
        eResult = BSContainer::kStop;
    }
    return eResult;
}
}   // namespace f4m_140b8a050

// @f4 0x140b8a8f0
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1505
namespace f4m_140b8a900 {
extern "C" uint32_t lambda_ccbe45fa_op_call(void* visitor, uint64_t key, uint64_t val);

struct _140b8a900_Entry {
    uint64_t key;
    uint64_t val;
    _140b8a900_Entry* next;
};

struct _140b8a900_Iter {
    _140b8a900_Entry* cur;
    _140b8a900_Entry* end;

    _140b8a900_Iter(_140b8a900_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140b8a900_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140b8a900_Entry* entries;

    _140b8a900_Iter Begin() const {
        return _140b8a900_Iter(entries, cap);
    }

    _140b8a900_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140b8a900_TraverseEntries(_140b8a900_Table* table, void* visitor) {
    _140b8a900_Iter it = table->Begin();
    _140b8a900_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_ccbe45fa_op_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140b8a900

// @f4 0x140b8ab00
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1505
namespace f4m_140b8ab10 {
extern "C" uint32_t lambda_f1f1bb7a_op_call(void* visitor, uint64_t key, uint64_t val);

struct _140b8ab10_Entry {
    uint64_t key;
    uint64_t val;
    _140b8ab10_Entry* next;
};

struct _140b8ab10_Iter {
    _140b8ab10_Entry* cur;
    _140b8ab10_Entry* end;

    _140b8ab10_Iter(_140b8ab10_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140b8ab10_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140b8ab10_Entry* entries;

    _140b8ab10_Iter Begin() const {
        return _140b8ab10_Iter(entries, cap);
    }

    _140b8ab10_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140b8ab10_TraverseEntries(_140b8ab10_Table* table, void* visitor) {
    _140b8ab10_Iter it = table->Begin();
    _140b8ab10_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_f1f1bb7a_op_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140b8ab10

// @f4 0x140b8b510
// BSTEventSource<LocalMapCameraUpdate::Event>::~BSTEventSource<LocalMapCameraUpdate::Event>
namespace f4m_140b8b520 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140b8b520

// @f4 0x140b8b5b0
// BSTEventSource<LocalMapPostRendered::Event>::~BSTEventSource<LocalMapPostRendered::Event>
namespace f4m_140b8b5c0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140b8b5c0

// @f4 0x140b8b650
// BSTEventSource<LocalMapRendered::Event>::~BSTEventSource<LocalMapRendered::Event>
namespace f4m_140b8b660 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_3(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140b8b660

// @f4 0x140b8b970
// LocalMapRenderer::`scalar deleting destructor'
namespace f4m_140b8b980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void LocalMapRenderer_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LocalMapRenderer_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    LocalMapRenderer_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b8b980

// @f4 0x142a87120
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a87130 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a87130()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a87130

// @f4 0x142a87220
// nsPipboy_LocalMap::`dynamic initializer for 'RendererLock''   pipboymapmenu.cpp:160
namespace f4m_142a87230 {
extern uint32_t DAT_145a67eec;

void nsPipboy_LocalMap_init_RendererLock() { DAT_145a67eec = 0; }
}   // namespace f4m_142a87230

// @f4 0x142bce720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bce730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bce730

// @f4 0x142bce730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bce740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bce740

// @f4 0x142bce740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bce750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bce750

// @f4 0x142bce750
// `LocalMapCameraUpdate::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bce760 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145a67f78;
extern ElementArray DAT_145a67f60;
extern ElementArray DAT_145a67f48;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145a67f78);
    DestroyArray(&DAT_145a67f60);
    DestroyArray(&DAT_145a67f48);
}
}   // namespace f4m_142bce760

// @f4 0x142bce840
// `LocalMapPostRendered::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bce850 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145a68038;
extern ElementArray DAT_145a68020;
extern ElementArray DAT_145a68008;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_2(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource_3() {
    DestroyArray(&DAT_145a68038);
    DestroyArray(&DAT_145a68020);
    DestroyArray(&DAT_145a68008);
}
}   // namespace f4m_142bce850

// @f4 0x142bce930
// `LocalMapRendered::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bce940 {
struct EntryBuffer
{
    void* entries;
    uint32_t capacity;
};

extern EntryBuffer DAT_145a67fd8;
extern EntryBuffer DAT_145a67fc0;
extern EntryBuffer DAT_145a67fa8;
extern uint32_t DAT_145a67fe8;
extern uint32_t DAT_145a67fd0;
extern uint32_t DAT_145a67fb8;

void BSTArray_DestructItems_3(EntryBuffer* buffer, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(EntryBuffer* buffer);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(EntryBuffer* buffer);

__forceinline void DestroyEntryBuffer(EntryBuffer& buffer, uint32_t& count)
{
    if (buffer.entries)
    {
        BSTArray_DestructItems_3(&buffer, 0, count);
        BSTArrayHeapAllocator_Deallocate(&buffer);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
    return BSTArrayHeapAllocator_dtor(&buffer);
}

void QEventSource_2_destroy_evtSource_2()
{
    DestroyEntryBuffer(DAT_145a67fd8, DAT_145a67fe8);
    DestroyEntryBuffer(DAT_145a67fc0, DAT_145a67fd0);
    return DestroyEntryBuffer(DAT_145a67fa8, DAT_145a67fb8);
}
}   // namespace f4m_142bce940

// @f4 0x142bceca0
// `nsPipboy_LocalMap::RenderLocalMap'::`8'::`dynamic atexit destructor for 'localMapTextureID''
namespace f4m_142bcecb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char localMapTextureID_f;
void BSFixedString_dtor(void *object);

void RenderLocalMap_8_destroy_localMapTextureID_2() { BSFixedString_dtor(&localMapTextureID_f); }
}   // namespace f4m_142bcecb0

// @f4 0x142bcecf0
// `PipboyMapMenu::InitMapTextures'::`5'::`dynamic atexit destructor for 'worldMapTextureID''
namespace f4m_142bced00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char worldMapTextureID_f;
void BSFixedString_dtor(void *object);

void InitMapTextures_5_destroy_worldMapTextureID() { BSFixedString_dtor(&worldMapTextureID_f); }
}   // namespace f4m_142bced00
