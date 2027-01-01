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

// @f4 0x140b85980
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b85990 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b85990

// @f4 0x140b859d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b859e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b859e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b859e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b859e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b859e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140b859e0** item)
{
    EntryManager140b859e0* manager = DAT_1458cd0a0;
    Entry140b859e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b859e0

// @f4 0x140b85a20
// LocalMapCameraUpdate::RegisterSink   pipboymapmenu.cpp:93
namespace f4m_140b85a30 {
struct Object;
struct Owner;
Owner* LocalMapCameraUpdate_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapCameraUpdate_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(LocalMapCameraUpdate_QEventSource(object), object);
}
}   // namespace f4m_140b85a30

// @f4 0x140b85a50
// LocalMapCameraUpdate::UnregisterSink   pipboymapmenu.cpp:98
namespace f4m_140b85a60 {
struct Object;
struct Owner;
Owner* LocalMapCameraUpdate_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapCameraUpdate_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(LocalMapCameraUpdate_QEventSource(object), object);
}
}   // namespace f4m_140b85a60

// @f4 0x140b85a80
// LocalMapCameraUpdate::Notify   pipboymapmenu.cpp:102
namespace f4m_140b85a90 {
// An empty tag object.
struct Tag140b85a90 {
};
// Get the target.
void* LocalMapCameraUpdate_QEventSource();
void BSTEventSource_Notify(void* target, const Tag140b85a90& tag);

void LocalMapCameraUpdate_Notify()
{
    BSTEventSource_Notify(LocalMapCameraUpdate_QEventSource(), Tag140b85a90());
}
}   // namespace f4m_140b85a90

// @f4 0x140b85ab0
// LocalMapRendered::RegisterSink   pipboymapmenu.cpp:117
namespace f4m_140b85ac0 {
struct Object;
struct Owner;
Owner* LocalMapRendered_QEventSource(Object* object);
void BSTEventSource_RegisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapRendered_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_2(LocalMapRendered_QEventSource(object), object);
}
}   // namespace f4m_140b85ac0

// @f4 0x140b85ae0
// LocalMapRendered::UnregisterSink   pipboymapmenu.cpp:122
namespace f4m_140b85af0 {
struct Object;
struct Owner;
Owner* LocalMapRendered_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapRendered_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_2(LocalMapRendered_QEventSource(object), object);
}
}   // namespace f4m_140b85af0

// @f4 0x140b85b10
// LocalMapRendered::Notify   pipboymapmenu.cpp:126
namespace f4m_140b85b20 {
// An empty tag object.
struct Tag140b85b20 {
};
// Get the target.
void* LocalMapRendered_QEventSource();
void BSTEventSource_Notify_2(void* target, const Tag140b85b20& tag);

void LocalMapRendered_Notify()
{
    BSTEventSource_Notify_2(LocalMapRendered_QEventSource(), Tag140b85b20());
}
}   // namespace f4m_140b85b20

// @f4 0x140b85b40
// LocalMapPostRendered::RegisterSink   pipboymapmenu.cpp:141
namespace f4m_140b85b50 {
struct Object;
struct Owner;
Owner* LocalMapPostRendered_QEventSource(Object* object);
void BSTEventSource_RegisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapPostRendered_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_3(LocalMapPostRendered_QEventSource(object), object);
}
}   // namespace f4m_140b85b50

// @f4 0x140b85b70
// LocalMapPostRendered::UnregisterSink   pipboymapmenu.cpp:146
namespace f4m_140b85b80 {
struct Object;
struct Owner;
Owner* LocalMapPostRendered_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapPostRendered_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_3(LocalMapPostRendered_QEventSource(object), object);
}
}   // namespace f4m_140b85b80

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

// @f4 0x140b85c20
// PipboyMapMenu::PipboyMapMenu   pipboymapmenu.cpp:361
namespace f4m_140b85c30 {
extern uint8_t DAT_142d221c8[];
void PipboySubMenu_ctor();
void BSScaleformExternalTexture_ctor(uint64_t);
void nsPipboy_LocalMap_CreateRenderer();

uint64_t * PipboyMapMenu_ctor(uint64_t *argument1)

{
  PipboySubMenu_ctor();
  *argument1 = (uint64_t)DAT_142d221c8;
  BSScaleformExternalTexture_ctor((uint64_t)(argument1 + 3));
  argument1[6] = 0;
  *(uint32_t *)(argument1 + 7) = 0;
  argument1[10] = 0;
  *(uint32_t *)(argument1 + 0xb) = 0xffffffff;
  *(uint16_t *)((int64_t)argument1 + 0x5c) = 0;
  nsPipboy_LocalMap_CreateRenderer();
  return argument1;
}
}   // namespace f4m_140b85c30

// @f4 0x140b85c70
// PipboyMapMenu::~PipboyMapMenu   pipboymapmenu.cpp:368
namespace f4m_140b85c80 {
// The event-sink handle embedded in the menu.  src: reasoned name
struct EventSinkHandle
{
    void* m_pObject;        // +0x00
    uint8_t m_auGap08[0x10];
};

// Pipboy map menu layout; the name comes from its RTTI vtable.  src: RTTI
struct PipboyMapMenu
{
    void* m_pVtable;              // +0x00
    uint8_t m_auGap08[0x10];
    EventSinkHandle m_sink;       // +0x18
    void* m_pOverflowList;        // +0x30
    uint32_t m_uiFlags;           // +0x38
    uint8_t m_auGap3c[0x04];
    void* m_pOverflowExtra;       // +0x40
};

extern "C" void nsPipboy_LocalMap_DestroyRenderer(void* self);
extern "C" void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern "C" void* Value_ObjectInterface_ObjectRelease(void* value, void** ppSlot, void* extra);
extern "C" void BSScaleformExternalTexture_ReleaseTexture(void* obj);
extern "C" void BSScaleformExternalTexture_dtor(void* obj);
extern "C" void MemoryManager_Deallocate(void* heap, void* p, bool aFlag);

extern "C" unsigned char DAT_142d221c8[];  // ??_7PipboyMapMenu@@6B@
extern "C" unsigned char DAT_142d22028[];  // ??_7?$BSTEventSink@UPipboyValueChangedEvent@@@@6B@
extern "C" void* nsPipboy_LocalMap_LocalMapTexture;            // the menu currently owned by the map
extern "C" uint32_t DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];

// Tears the menu down: detaches its sink, releases the owned menu instance,
// frees the overflow list when the flag says so and finally restores the
// event-sink vtable.  src: RTTI + reasoned name
void PipboyMapMenu_Destroy(PipboyMapMenu* self)
{
    *(void**)self = DAT_142d221c8;

    nsPipboy_LocalMap_DestroyRenderer(self);
    BSScaleformExternalTexture_ReleaseTexture(&self->m_sink);

    if (nsPipboy_LocalMap_LocalMapTexture)
    {
        BSScaleformExternalTexture_ReleaseTexture(nsPipboy_LocalMap_LocalMapTexture);
        void* pDetached = nsPipboy_LocalMap_LocalMapTexture;
        if (pDetached)
        {
            BSScaleformExternalTexture_dtor(pDetached);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, pDetached, false);
        }
        nsPipboy_LocalMap_LocalMapTexture = 0;
    }

    bool bFreeOverflow = (self->m_uiFlags >> 6) & 1;
    if (bFreeOverflow)
    {
        Value_ObjectInterface_ObjectRelease(self->m_pOverflowList, &self->m_pOverflowList, self->m_pOverflowExtra);
        self->m_pOverflowList = 0;
    }

    self->m_uiFlags = 0;
    BSScaleformExternalTexture_dtor(&self->m_sink);
    *(void**)self = DAT_142d22028;
}
}   // namespace f4m_140b85c80

// @f4 0x140b85df0
// PipboyMapMenu::ClearMapPageObj   pipboymapmenu.cpp:392
namespace f4m_140b85e00 {
// Releases the held object.  src: reasoned name
extern "C" void Value_ObjectInterface_ObjectRelease(void* aObject, void* aSub, void* aExtra);

// The flag word.  src: reasoned name
struct Flags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;  // bit 6
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 1;
    unsigned int b10 : 1;
    unsigned int b11 : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

// The flag word, also addressable as a whole.  src: reasoned name
union SubFlags
{
    unsigned int m_uValue;
    struct
    {
        unsigned int b0 : 1;
        unsigned int b1 : 1;
        unsigned int b2 : 1;
        unsigned int b3 : 1;
        unsigned int b4 : 1;
        unsigned int b5 : 1;
        unsigned int b6 : 1;  // bit 6
        unsigned int b7 : 1;
        unsigned int b8 : 1;
        unsigned int b9 : 1;
        unsigned int b10 : 1;
        unsigned int b11 : 1;
        unsigned int b12 : 1;
        unsigned int b13 : 1;
        unsigned int b14 : 1;
        unsigned int b15 : 1;
        unsigned int b16 : 1;
        unsigned int b17 : 1;
        unsigned int b18 : 1;
        unsigned int b19 : 1;
        unsigned int b20 : 1;
        unsigned int b21 : 1;
        unsigned int b22 : 1;
        unsigned int b23 : 1;
        unsigned int b24 : 1;
        unsigned int b25 : 1;
        unsigned int b26 : 1;
        unsigned int b27 : 1;
        unsigned int b28 : 1;
        unsigned int b29 : 1;
        unsigned int b30 : 1;
        unsigned int b31 : 1;
    };
};

// The sub-record.  src: reasoned name
struct Sub
{
    void* m_p0;           // 0x00
    SubFlags m_flags;     // 0x08
    char pad00c[0x04];
    void* m_p10;          // 0x10
};

// The object being reset.  src: reasoned name
struct Self
{
    char pad000[0x30];
    Sub m_sub;            // 0x30
};

// Releases the sub-record's object and marks the sub-record ready.
// src: reasoned name
void PipboyMapMenu_ClearMapPageObj(Self* self)
{
    Sub* sub = &self->m_sub;
    bool release = sub->m_flags.b6;
    if (release)
    {
        Value_ObjectInterface_ObjectRelease(sub->m_p0, sub, sub->m_p10);
        sub->m_p0 = NULL;
    }

    sub->m_flags.m_uValue = 1;
}
}   // namespace f4m_140b85e00

// @f4 0x140b85e30
// PipboyMapMenu::CheckFastTravel   pipboymapmenu.cpp:1003
namespace f4m_140b85e40 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned __int64 DAT_1458d0af0;
extern unsigned __int64 pPlayer_f;
extern const char DAT_142c4bb83[];

// src: PDB 1.10.155
struct TravelMarkerFunctor
{
	TravelMarkerFunctor(const unsigned int *puiId, bool *pbMarker)
		: puiMarkerId(puiId), pbIsTravelMarker(pbMarker) {}

	const unsigned int *puiMarkerId;
	bool *pbIsTravelMarker;
};

extern "C" void BSTScatterTableBase_ForEachImpl(void *pMarkers, const TravelMarkerFunctor &rFunctor);
extern "C" bool PlayerCharacter_CanFastTravel(void *pPlayer, unsigned int auiMarkerId, void *pMessage);
extern "C" void SendHUDMessage_ShowHUDMessage(const char *pMessage, const void *pUnused, bool bShow, bool bInstant);
extern "C" void MemoryManager_UpdateInitState(void *pCbuffer, unsigned int *puiInitFence);
extern "C" void MemoryManager_Deallocate(void *pCbuffer, void *pBlock, bool bAligned);

// src: PDB 1.10.155
struct BSStringT
{
	BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

	~BSStringT() { Release(); }

	// Hands the buffer back to the game's memory manager.
	void Release()
	{
		char *pText = pString;
		if (pText)
		{
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(DAT_1438cc980, pText, false);
		}
	}

	char *pString;
	unsigned __int16 sLen;
	unsigned __int16 sMaxLen;
};

// src: PDB 1.10.155
struct PipboyMapDataLayout
{
	char pad_0000[8];
	char TravelLocationsMarkers[0x40];
};

// src: PDB 1.10.155
struct PipboyDataManagerLayout
{
	char pad_0000[0x8E0];
	PipboyMapDataLayout MapData;
};

// src: PDB 1.10.155
class PipboyMapMenu
{
public:
	bool CheckFastTravel(unsigned int auiMarkerId);
};

// src: PC_PDB_2019 0x140b85e40
bool PipboyMapMenu::CheckFastTravel(unsigned int auiMarkerId)
{
	bool isTravelMarker = false;
	BSTScatterTableBase_ForEachImpl(((PipboyDataManagerLayout *)DAT_1458d0af0)->MapData.TravelLocationsMarkers,
		TravelMarkerFunctor(&auiMarkerId, &isTravelMarker));

	if (isTravelMarker)
	{
		BSStringT fastTravelFailureMessage;
		bool canFastTravel = PlayerCharacter_CanFastTravel((void *)pPlayer_f, auiMarkerId, &fastTravelFailureMessage);
		if (!canFastTravel)
			SendHUDMessage_ShowHUDMessage(fastTravelFailureMessage.pString ? fastTravelFailureMessage.pString : DAT_142c4bb83, nullptr, true, true);
		else
			return canFastTravel;
		return canFastTravel;
	}

	return false;
}
}   // namespace f4m_140b85e40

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

// @f4 0x140b86ed0
// PipboyMapMenu::UpdateDoorMarkers   pipboymapmenu.cpp:659
namespace f4m_140b86ee0 {
struct Entry {
    uint8_t x;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Entry** begin() const { return empty() ? 0 : static_cast<Entry**>(data); }
    Entry** end() const { return empty() ? 0 : static_cast<Entry**>(data) + size; }
};

struct GlobalMgr {
    uint8_t pad[0x940];
    EntryArray entries;
};

extern GlobalMgr* DAT_1458d0af0;

struct Result {
    void* target;
    uint32_t flags;
    uint8_t padc[0x4];
    void* extra;
    uint8_t pad18[0x10];
};

struct Ctx {
    void** pArg3;
    Result* pRes;
    void* arg2;
};

int lambda_8c8900bb_op_call(Ctx* ctx, Entry* entry);
void Value_ObjectInterface_ObjectRelease(void* target, Result* res, void* extra);

void PipboyMapMenu_UpdateDoorMarkers(void* arg1, void* arg2, void* arg3)
{
    Result res;
    Ctx ctx;
    res.target = 0;
    res.flags = 0;

    ctx.pArg3 = &arg3;
    ctx.pRes = &res;
    ctx.arg2 = arg2;

    for (Entry* entry : DAT_1458d0af0->entries) {
        if (lambda_8c8900bb_op_call(&ctx, entry) != 1)
            break;
    }

    if ((uint8_t)(res.flags >> 6) & 1) {
        Value_ObjectInterface_ObjectRelease(res.target, &res, res.extra);
    }
}
}   // namespace f4m_140b86ee0

// @f4 0x140b86f90
// PipboyMapMenu::UpdateQuestMarkers   pipboymapmenu.cpp:688
namespace f4m_140b86fa0 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* apVal, void* apData) throw();
    };

    enum ValueType { VT_Undefined = 0 };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (((uint8_t)(Type >> 6)) & 1)
            pObjectInterface->ObjectRelease(this, mValue);
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    unsigned int pad0;
    void* mValue;
    uint64_t DataAux;
};

class Movie;

}
}

struct MapMarker {
    enum MARKER_SCOPE { SCOPE_WORLD = 0, SCOPE_LOCAL = 1 };
};

struct MarkerEntry {
    void* key;
    void* value;
    void* next;
};

struct MarkerMap {
    MarkerEntry* entries;
    uint32_t count;
};

__forceinline bool IsEmptySlot(const MarkerEntry* cur, const MarkerEntry* end) throw() { return cur < end && cur->next == 0; }

struct MarkerData {
    char pad0[0x97c];
    uint32_t localCount;
    char pad1[0x998 - 0x980];
    MarkerEntry* localEntries;
    char pad2[0x9ac - 0x9a0];
    uint32_t worldCount;
    char pad3[0x9c8 - 0x9b0];
    MarkerEntry* worldEntries;
};

extern MarkerData* DAT_1458d0af0;

struct QuestMarkerLambda {
    Scaleform::GFx::Movie** ppMovie;
    Scaleform::GFx::Value* pQuestMarker;
    Scaleform::GFx::Value* pArray;
};

int lambda_de7ec03b_op_call(QuestMarkerLambda* self, MapMarker::MARKER_SCOPE* apScope, void* apValue) throw();

class PipboyMapMenu {
public:
    void UpdateQuestMarkers(Scaleform::GFx::Value& arMarkerArray, Scaleform::GFx::Movie* apMovie, MapMarker::MARKER_SCOPE aeScope) throw();
};

// src: PC_PDB_2019 0x140b86fa0
void PipboyMapMenu::UpdateQuestMarkers(Scaleform::GFx::Value& arMarkerArray, Scaleform::GFx::Movie* apMovie, MapMarker::MARKER_SCOPE aeScope) throw()
{
    MapMarker::MARKER_SCOPE scopeUnused;
    Scaleform::GFx::Value sfQuestMarker;
    QuestMarkerLambda fn = { &apMovie, &sfQuestMarker, &arMarkerArray };
    MarkerData* data = DAT_1458d0af0;
    switch (aeScope) {
    case MapMarker::SCOPE_LOCAL: {
        MarkerEntry* it = 0;
        MarkerEntry* limit = 0;
        if (data->localEntries) {
            it = data->localEntries;
            limit = data->localEntries + data->localCount;
            while (IsEmptySlot(it, limit))
                ++it;
        }
        MarkerEntry* end = 0;
        if (data->localEntries)
            end = data->localEntries + data->localCount;
        int result = 1;
        while (it != end && result == 1) {
            result = lambda_de7ec03b_op_call(&fn, &scopeUnused, it->value);
            do {
                ++it;
            } while (it < limit && !it->next);
        }
        break;
    }
    case MapMarker::SCOPE_WORLD: {
        MarkerEntry* it = 0;
        MarkerEntry* limit = 0;
        if (data->worldEntries) {
            it = data->worldEntries;
            limit = data->worldEntries + data->worldCount;
            while (IsEmptySlot(it, limit))
                ++it;
        }
        MarkerEntry* end = 0;
        if (data->worldEntries)
            end = data->worldEntries + data->worldCount;
        int result = 1;
        while (it != end && result == 1) {
            result = lambda_de7ec03b_op_call(&fn, &scopeUnused, it->value);
            do {
                ++it;
            } while (it < limit && !it->next);
        }
        break;
    }
    }
}
}   // namespace f4m_140b86fa0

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

// @f4 0x140b880f0
// PipboyMapMenu::ClearPlayerMarker   pipboymapmenu.cpp:972
namespace f4m_140b88100 {
extern void* pPlayer_f;
void PlayerCharacter_RemovePlayerMapMarker(void*);

void PipboyMapMenu_ClearPlayerMarker()
{
    PlayerCharacter_RemovePlayerMapMarker(pPlayer_f);
}
}   // namespace f4m_140b88100

// @f4 0x140b884d0
// <lambda_e8367ac48c602d063de60eda4ca0b521>::operator()   bgsbasealias.h:166
namespace f4m_140b884e0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_e8367ac4_op_call: notify the optional object, then report success.
int lambda_e8367ac4_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140b884e0

// @f4 0x140b88500
// <lambda_e8367ac48c602d063de60eda4ca0b521>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140b88510 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e8367ac4(char* arg0)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[6](arg0);
    }
    return 1;
}
}   // namespace f4m_140b88510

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

// @f4 0x140b88be0
// nsPipboy_LocalMap::GetLoadedAreaExtents   pipboymapmenu.cpp:219
namespace f4m_140b88bf0 {
void nsPipboy_LocalMap_GetLoadedAreaExtents(void*, void*, int);

void nsPipboy_LocalMap_GetLoadedAreaExtents_2(void* apArg1, void* apArg2)
{
    nsPipboy_LocalMap_GetLoadedAreaExtents(apArg1, apArg2, 0);
}
}   // namespace f4m_140b88bf0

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

// @f4 0x140b89cc0
// <lambda_de7ec03b0628ab2acf0fdf3dd79ca3f0>::operator()   pipboymapmenu.cpp:691
namespace f4m_140b89cd0 {
// src: reasoned names for the captured movie and its values
namespace Scaleform {
namespace GFx {

class MovieRoot;

class Value {
public:
    class ObjectInterface {
    public:
        bool PushBack(void* object, const Value& value);
    };

    bool PushBack(const Value& value)
    {
        return objectInterface->PushBack(object, value);
    }

private:
    ObjectInterface* objectInterface;
    unsigned type;
    void* object;
};

} // namespace GFx
} // namespace Scaleform

// src: reasoned names for interned strings and the quest marker properties
struct BSFixedString {
    const char* data;
};

extern const BSFixedString PipboyMapData_QuestMarkerSharedFlagSC;
extern const BSFixedString PipboyMapData_QuestMarkerOnDoorFlagSC;
extern const BSFixedString PipboyMapData_MarkerNameKeySC;

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, uint64_t value, unsigned seed);
}

// src: reasoned names for the Pip-Boy object member table
class PipboyValue {
    void* vtable;
    unsigned id;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

class PipboyObject : public PipboyValue {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };

public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) const
    {
        PipboyValue* member = nullptr;
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);
        GetAt(entries, hash, key, member);
        return static_cast<const PipboyPrimitiveValue<T>*>(member);
    }

private:
    bool GetAt(const Entry* buckets, unsigned hash, const BSFixedString& key, PipboyValue*& value) const
    {
        const Entry* entry = GetAt(buckets, hash, key);
        if (!entry) {
            return false;
        }
        value = entry->value;
        return true;
    }

    const Entry* HashToEntry(const Entry* buckets, unsigned hash) const
    {
        if (!buckets) {
            return nullptr;
        }
        const unsigned bucket = hash & (capacity - 1);
        return &buckets[bucket];
    }

    const Entry* GetAt(const Entry* buckets, unsigned hash, const BSFixedString& key) const
    {
        const Entry* entry = HashToEntry(buckets, hash);
        if (!entry || !entry->next) {
            return nullptr;
        }
        do {
            if (entry->key.data == key.data) {
                goto found;
            }
            entry = entry->next;
            if (!entry) {
                goto found;
            }
        } while (entry != end);

        return nullptr;

    found:
        return entry;
    }

    uint64_t tableGeneration;
    unsigned tableFlags;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* end;
    void* allocator;
    Entry* entries;
};

// src: PC_PDB_2019 0x141b0f450
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

extern const char DAT_142c4bb83[];

class DynamicMemoryManagementPol {};

template <class Char, int MaxLength, class MemoryPolicy>
class BSStringT {
public:
    BSStringT(const Char* text) : data(nullptr), length(0), capacity(0)
    {
        Set(text, 0);
    }

    Char* GetData() const
    {
        return data;
    }

    bool Set(const Char* text, size_t length);

private:
    Char* data;
    uint16_t length;
    uint16_t capacity;
};

// src: reasoned names for quest marker variants
enum MARKER_TYPE {
    QuestMarker = 82,
    SelectedQuestMarker = 83,
    AlternateQuestMarker = 84,
};

class PipboyMapMenu {
public:
    static void UpdateMarker(Scaleform::GFx::Value& marker, const PipboyObject& questMarker,
                             const char* label, MARKER_TYPE type);
};

void GFx_Movie_CreateObject(Scaleform::GFx::MovieRoot* movie, Scaleform::GFx::Value* object,
                   const char* className, const Scaleform::GFx::Value* arguments, unsigned argumentCount);

// src: reasoned names for the map menu callback captures
struct QuestMarkerCallback {
    Scaleform::GFx::MovieRoot** movie;
    Scaleform::GFx::Value* marker;
    Scaleform::GFx::Value* markers;

    unsigned lambda_de7ec03b_op_call(unsigned index, const PipboyObject& questMarker) const;
};

// src: PC_PDB_2019 0x140b89cd0
unsigned QuestMarkerCallback::lambda_de7ec03b_op_call(unsigned, const PipboyObject& questMarker) const
{
    GFx_Movie_CreateObject(*movie, marker, nullptr, nullptr, 0);

    const bool alternate = questMarker.GetPrimitiveMember<bool>(PipboyMapData_QuestMarkerSharedFlagSC)->value;
    const bool selected = questMarker.GetPrimitiveMember<bool>(PipboyMapData_QuestMarkerOnDoorFlagSC)->value;
    const MARKER_TYPE type = selected ? SelectedQuestMarker : (alternate ? AlternateQuestMarker : QuestMarker);

    const char* label = questMarker.GetPrimitiveMember<BSFixedString>(PipboyMapData_MarkerNameKeySC)->value.data;
    BSStringT<char, -1, DynamicMemoryManagementPol> markerLabel(label ? label : DAT_142c4bb83);
    char* const labelBuffer = markerLabel.GetData();
    PipboyMapMenu::UpdateMarker(*marker, questMarker, labelBuffer ? labelBuffer : DAT_142c4bb83, type);
    if (labelBuffer) {
        MemoryManager::GetSingleton()->Deallocate(labelBuffer, false);
    }

    markers->PushBack(*marker);
    return 1;
}
}   // namespace f4m_140b89cd0

// @f4 0x140b89f30
// <lambda_8f66fd660d0b2136dfd4995da8258ce3>::operator()   pipboymapmenu.cpp:881
namespace f4m_140b89f40 {
// lambda_8f66fd66_op_call: a Pip-Boy object visitor that searches the object's array member for an element matching a value and
// records the object's ID.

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
    T* GetMemberAs(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<T*>(pValue);
    }

    template <class T>
    PipboyPrimitiveValue<T>* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
};

class PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    PipboyValue** pElements;    // 18
};

// the array member searched
extern BSFixedString PipboyMapData_QuestMarkerQuestIdSC;

struct SearchTarget
{
    char cPad00[0x50];
    unsigned int uiValue;   // 50
};

// Finds the object whose array holds an element matching the target.
class FindArrayElementFunctor
{
public:
    BSContainer::ForEachResult lambda_8f66fd66_op_call(unsigned int auiIndex, PipboyObject* apObject);

    bool KeepSearching(const PipboyArray* apArray, unsigned int auiIndex) const
    {
        return *puiID == 0xFFFFFFFF && auiIndex < apArray->GetSize();
    }

    unsigned int* puiID;    // 00
    SearchTarget* pTarget;  // 08
};

BSContainer::ForEachResult FindArrayElementFunctor::lambda_8f66fd66_op_call(unsigned int auiIndex, PipboyObject* apObject)
{
    PipboyArray* pArray = apObject->GetMemberAs<PipboyArray>(PipboyMapData_QuestMarkerQuestIdSC);
    unsigned int i = 0;
    if (pArray)
    {
        for (; KeepSearching(pArray, i); ++i)
        {
            if (static_cast<PipboyPrimitiveValue<unsigned int>*>(pArray->pElements[i])->Value == pTarget->uiValue)
                *puiID = apObject->GetId();
        }
    }
    return (BSContainer::ForEachResult)(*puiID == 0xFFFFFFFF);
}
}   // namespace f4m_140b89f40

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

// @f4 0x140b8a130
// <lambda_e1e330edd353cdaa6b073f5fcf6bc5cb>::operator()   pipboymapmenu.cpp:1006
namespace f4m_140b8a140 {
uint32_t PipboyValue_GetId(void* object);

class Closure_140b8a140
{
public:
    int lambda_e1e330ed_op_call(void* unused, void* object);

    uint32_t* id;       // 0x00
    bool* found;        // 0x08
};

int Closure_140b8a140::lambda_e1e330ed_op_call(void* unused, void* object)
{
    uint32_t wanted = *id;
    if (PipboyValue_GetId(object) == wanted || wanted == 0xffffffff)
    {
        *found = true;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140b8a140

// @f4 0x140b8a190
// <lambda_0b66e37fb09fe3d25a8aadf0b842491c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b8a1a0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0b66e37f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b8a1a0

// @f4 0x140b8a210
// <lambda_7c18f615ce9459ff607db65d1307eaf3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b8a220 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7c18f615_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b8a220

// @f4 0x140b8a2a0
// <lambda_277abc5e627bba75277ac985a0a0e210>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b8a2b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_277abc5e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b8a2b0

// @f4 0x140b8a2f0
// <lambda_277abc5e627bba75277ac985a0a0e210>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b8a300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_277abc5e(ManagedObject* const& object)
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
}   // namespace f4m_140b8a300

// @f4 0x140b8a370
// <lambda_d2d236ceac807e32a3313582313d5748>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b8a380 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d2d236ce_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b8a380

// @f4 0x140b8a390
// <lambda_d2d236ceac807e32a3313582313d5748>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b8a3a0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_d2d236ce(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b8a3a0

// @f4 0x140b8a4f0
// Find<BSTEventSink<LocalMapCameraUpdate::Event> *,ArrayEqualFunctor<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTEventSink<LocalMapCameraUpdate::Event> *>,BSTArrayHeapAllocator,BSTEventSink<LocalMapC   bstarrayalg.h:197
namespace f4m_140b8a500 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a500

// @f4 0x140b8a540
// Find<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator,BSTEventSink<LocalMapCameraUpdate::Event> *>   bstarrayalg.h:220
namespace f4m_140b8a550 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a550

// @f4 0x140b8a590
// Find<BSTEventSink<LocalMapPostRendered::Event> *,ArrayEqualFunctor<BSTEventSink<LocalMapPostRendered::Event> *,BSTEventSink<LocalMapPostRendered::Event> *>,BSTArrayHeapAllocator,BSTEventSink<LocalMapP   bstarrayalg.h:197
namespace f4m_140b8a5a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a5a0

// @f4 0x140b8a5e0
// Find<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator,BSTEventSink<LocalMapPostRendered::Event> *>   bstarrayalg.h:220
namespace f4m_140b8a5f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a5f0

// @f4 0x140b8a630
// Find<BSTEventSink<LocalMapRendered::Event> *,ArrayEqualFunctor<BSTEventSink<LocalMapRendered::Event> *,BSTEventSink<LocalMapRendered::Event> *>,BSTArrayHeapAllocator,BSTEventSink<LocalMapRendered::Eve   bstarrayalg.h:197
namespace f4m_140b8a640 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a640

// @f4 0x140b8a680
// Find<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator,BSTEventSink<LocalMapRendered::Event> *>   bstarrayalg.h:220
namespace f4m_140b8a690 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b8a690

// @f4 0x140b8a6d0
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::ForEach<<lambda_8c8900bb04d73e36cb6ff8939cf87afe> >   bstarray.h:712
namespace f4m_140b8a6e0 {
struct Item;
struct Context;

uint32_t lambda_8c8900bb_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_8c8900bb_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140b8a6e0

// @f4 0x140b8a7b0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:1505
namespace f4m_140b8a7c0 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int lambda_8f66fd66_op_call(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int BSTScatterTableBase_ForEachImpl_2(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = lambda_8f66fd66_op_call(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace f4m_140b8a7c0

// @f4 0x140b8a850
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1505
namespace f4m_140b8a860 {
extern "C" uint32_t lambda_90dd128d_op_call(void* visitor, uint64_t key, uint64_t val);

struct _140b8a860_Entry {
    uint64_t key;
    uint64_t val;
    _140b8a860_Entry* next;
};

struct _140b8a860_Iter {
    _140b8a860_Entry* cur;
    _140b8a860_Entry* end;

    _140b8a860_Iter(_140b8a860_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _140b8a860_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140b8a860_Entry* entries;

    _140b8a860_Iter Begin() const {
        return _140b8a860_Iter(entries, cap);
    }

    _140b8a860_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140b8a860_TraverseEntries(_140b8a860_Table* table, void* visitor) {
    _140b8a860_Iter it = table->Begin();
    _140b8a860_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_90dd128d_op_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140b8a860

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

// @f4 0x140b8a990
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:1505
namespace f4m_140b8a9a0 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int lambda_de7ec03b_op_call(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int BSTScatterTableBase_ForEachImpl_3(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = lambda_de7ec03b_op_call(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace f4m_140b8a9a0

// @f4 0x140b8aa30
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1505
namespace f4m_140b8aa40 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The data of a map marker.  src: RTTI
struct MapMarkerData;

// A value shown on the Pipboy.  src: RTTI
class PipboyValue {
public:
    // PipboyValue::GetId  // src: modding community (Buffout 4 PDB)
    uint32_t PipboyValue_GetId();
};

// An object shown on the Pipboy.  src: RTTI
class PipboyObject : public PipboyValue {
};

// A hash table: map markers to their Pipboy objects.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class MarkerTable {
public:
    struct Entry {
        MapMarkerData* key;
        PipboyObject* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_e1e330edd353cdaa6b073f5fcf6bc5cb_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e1e330edd353cdaa6b073f5fcf6bc5cb_: looks for the marker with the wanted id, or for any marker when the id is -1 (its type has no name in C++).
struct FindMarker {
    BSContainer::ForEachResult operator()(MapMarkerData*& marker, PipboyObject*& object)
    {
        uint32_t wanted = id;
        if (object->PipboyValue_GetId() == wanted || wanted == 0xFFFFFFFF) {
            found = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    uint32_t& id;
    bool& found;
};

// Calls the functor on each used entry until it says to stop.
template <>
void MarkerTable::BSTScatterTableBase_ForEachImpl<FindMarker>(FindMarker& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b8aa40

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

// @f4 0x140b8ac50
// PipboyObject::GetPrimitiveMember<unsigned char>   pipboyobject.h:138
namespace f4m_140b8ac60 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b8ac60 { uint64_t key; void* value; ScatterEntry_140b8ac60* next; };

struct ScatterTable_140b8ac60 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b8ac60* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b8ac60* entries;

    __forceinline ScatterEntry_140b8ac60* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b8ac60* result = 0;
        if (entries) {
            ScatterEntry_140b8ac60* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b8ac60 {
    uint8_t pad0[0x20];
    ScatterTable_140b8ac60 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b8ac60(Owner_140b8ac60* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b8ac60* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b8ac60

// @f4 0x140b8ace0
// PipboyObject::GetPrimitiveMember<unsigned int>   pipboyobject.h:126
namespace f4m_140b8acf0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b8acf0 { uint64_t key; void* value; ScatterEntry_140b8acf0* next; };

struct ScatterTable_140b8acf0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b8acf0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b8acf0* entries;

    __forceinline ScatterEntry_140b8acf0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b8acf0* result = 0;
        if (entries) {
            ScatterEntry_140b8acf0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b8acf0 {
    uint8_t pad0[0x20];
    ScatterTable_140b8acf0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b8acf0(Owner_140b8acf0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b8acf0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b8acf0

// @f4 0x140b8ad70
// PipboyObject::GetPrimitiveMember<unsigned int>   pipboyobject.h:138
namespace f4m_140b8ad80 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b8ad80 { uint64_t key; void* value; ScatterEntry_140b8ad80* next; };

struct ScatterTable_140b8ad80 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b8ad80* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b8ad80* entries;

    __forceinline ScatterEntry_140b8ad80* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b8ad80* result = 0;
        if (entries) {
            ScatterEntry_140b8ad80* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b8ad80 {
    uint8_t pad0[0x20];
    ScatterTable_140b8ad80 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b8ad80(Owner_140b8ad80* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b8ad80* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b8ad80

// @f4 0x140b8ae00
// PipboyObject::GetPrimitiveMember<BSStringT<char,-1,DynamicMemoryManagementPol> >   pipboyobject.h:138
namespace f4m_140b8ae10 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b8ae10 { uint64_t key; void* value; ScatterEntry_140b8ae10* next; };

struct ScatterTable_140b8ae10 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b8ae10* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b8ae10* entries;

    __forceinline ScatterEntry_140b8ae10* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b8ae10* result = 0;
        if (entries) {
            ScatterEntry_140b8ae10* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b8ae10 {
    uint8_t pad0[0x20];
    ScatterTable_140b8ae10 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b8ae10(Owner_140b8ae10* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b8ae10* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b8ae10

// @f4 0x140b8ae90
// PipboyObject::GetPrimitiveMember<BGSLocalizedString>   pipboyobject.h:138
namespace f4m_140b8aea0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b8aea0 { uint64_t key; void* value; ScatterEntry_140b8aea0* next; };

struct ScatterTable_140b8aea0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b8aea0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b8aea0* entries;

    __forceinline ScatterEntry_140b8aea0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b8aea0* result = 0;
        if (entries) {
            ScatterEntry_140b8aea0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b8aea0 {
    uint8_t pad0[0x20];
    ScatterTable_140b8aea0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b8aea0(Owner_140b8aea0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b8aea0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b8aea0

// @f4 0x140b8af20
// IsInArray<BSTEventSink<LocalMapCameraUpdate::Event> *,ArrayEqualFunctor<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTEventSink<LocalMapCameraUpdate::Event> *>,BSTArrayHeapAllocator,BSTEventSink<Loca   bstarrayalg.h:305
namespace f4m_140b8af30 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTEventSink<LocalMapCameraUpdate::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocalMapCameraUpdate_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocalMapCameraUpdate_Event* a, const BSTEventSinkLocalMapCameraUpdate_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLocalMapCameraUpdate_EventPtrArray& array, BSTEventSinkLocalMapCameraUpdate_Event*& key, BSTEventSinkLocalMapCameraUpdate_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocalMapCameraUpdate_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b8af30

// @f4 0x140b8af80
// IsInArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator,BSTEventSink<LocalMapCameraUpdate::Event> *>   bstarrayalg.h:310
namespace f4m_140b8af90 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocalMapCameraUpdate_EventPtrArray& array, BSTEventSinkLocalMapCameraUpdate_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocalMapCameraUpdate_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b8af90

// @f4 0x140b8afe0
// IsInArray<BSTEventSink<LocalMapPostRendered::Event> *,ArrayEqualFunctor<BSTEventSink<LocalMapPostRendered::Event> *,BSTEventSink<LocalMapPostRendered::Event> *>,BSTArrayHeapAllocator,BSTEventSink<Loca   bstarrayalg.h:305
namespace f4m_140b8aff0 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocalMapPostRendered::Event>*, BSTEventSink<LocalMapPostRendered::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocalMapPostRendered_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocalMapPostRendered_Event* a, const BSTEventSinkLocalMapPostRendered_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLocalMapPostRendered_EventPtrArray& array, BSTEventSinkLocalMapPostRendered_Event*& key, BSTEventSinkLocalMapPostRendered_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLocalMapPostRendered_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b8aff0

// @f4 0x140b8b040
// IsInArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator,BSTEventSink<LocalMapPostRendered::Event> *>   bstarrayalg.h:310
namespace f4m_140b8b050 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocalMapPostRendered_EventPtrArray& array, BSTEventSinkLocalMapPostRendered_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocalMapPostRendered_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b8b050

// @f4 0x140b8b0a0
// IsInArray<BSTEventSink<LocalMapRendered::Event> *,ArrayEqualFunctor<BSTEventSink<LocalMapRendered::Event> *,BSTEventSink<LocalMapRendered::Event> *>,BSTArrayHeapAllocator,BSTEventSink<LocalMapRendered   bstarrayalg.h:305
namespace f4m_140b8b0b0 {
// Private type for IsInArray_f (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_f(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140b8b0b0

// @f4 0x140b8b100
// IsInArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator,BSTEventSink<LocalMapRendered::Event> *>   bstarrayalg.h:310
namespace f4m_140b8b110 {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocalMapRendered_EventPtrArray& array, BSTEventSinkLocalMapRendered_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocalMapRendered_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b8b110

// @f4 0x140b8b160
// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b8b170 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b8b170

// @f4 0x140b8b180
// BSTArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b8b190 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b8b190

// @f4 0x140b8b1a0
// BSTArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b8b1b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b8b1b0

// @f4 0x140b8b230
// BSTEventSource<LocalMapCameraUpdate::Event>::BSTEventSource<LocalMapCameraUpdate::Event>   bstevent.h:126
namespace f4m_140b8b240 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B8B240 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B8B240();
};

// Starts unlocked with empty lists.
LockedLists140B8B240::LockedLists140B8B240() : flag(false)
{
}
}   // namespace f4m_140b8b240

// @f4 0x140b8b2a0
// BSTEventSource<LocalMapPostRendered::Event>::BSTEventSource<LocalMapPostRendered::Event>   bstevent.h:126
namespace f4m_140b8b2b0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B8B2B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B8B2B0();
};

// Starts unlocked with empty lists.
LockedLists140B8B2B0::LockedLists140B8B2B0() : flag(false)
{
}
}   // namespace f4m_140b8b2b0

// @f4 0x140b8b310
// BSTEventSource<LocalMapRendered::Event>::BSTEventSource<LocalMapRendered::Event>   bstevent.h:126
namespace f4m_140b8b320 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B8B320 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B8B320();
};

// Starts unlocked with empty lists.
LockedLists140B8B320::LockedLists140B8B320() : flag(false)
{
}
}   // namespace f4m_140b8b320

// @f4 0x140b8b3e0
// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b8b3f0 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocalMapCameraUpdate_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b8b3f0

// @f4 0x140b8b420
// BSTArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b8b430 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocalMapPostRendered_EventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b8b430

// @f4 0x140b8b460
// BSTArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b8b470 {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocalMapRendered_EventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b8b470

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

// @f4 0x140b8b7c0
// PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> >::operator BSStringT<char,-1,DynamicMemoryManagementPol>   pipboyprimitivevalue.h:111
namespace f4m_140b8b7d0 {
void BSStringT_Set(char*, char*, uint32_t);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_op_convert(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(arg1) = 0;
    *reinterpret_cast<uint32_t*>((arg1 + 0x8)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value2 = value1 != 0 ? value1 : DAT_142c4bb83;
    BSStringT_Set(arg1, value2, 0);
    return arg1;
}
}   // namespace f4m_140b8b7d0

// @f4 0x140b8b800
// PipboyPrimitiveValue<BGSLocalizedString>::operator BGSLocalizedString   pipboyprimitivevalue.h:111
namespace f4m_140b8b810 {
extern "C" {
    void BSFixedStringCS_ctor(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

TargetObject* PipboyPrimitiveValue_op_convert_2(TargetObject* self, TargetObject* param_rdx) {
    void* arg_rcx_offset = (void*)((uintptr_t)self + 0x18);
    
    BSFixedStringCS_ctor(param_rdx, arg_rcx_offset);
    
    return param_rdx;
}
}   // namespace f4m_140b8b810

// @f4 0x140b8b910
// BSScaleformExternalTexture::`scalar deleting destructor'
namespace f4m_140b8b920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScaleformExternalTexture_dtor(void*, int);

void* BSScaleformExternalTexture_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScaleformExternalTexture_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b8b920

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

// @f4 0x140b8b9d0
// PipboyMapMenu::`scalar deleting destructor'
namespace f4m_140b8b9e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyMapMenu;

void PipboyMapMenu_dtor(PipboyMapMenu* object);  // PipboyMapMenu's destructor

// src: RTTI (slot 0 of PipboyMapMenu's vtable, .?AVPipboyMapMenu@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyMapMenu* object, unsigned int flags)
{
    PipboyMapMenu_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b8b9e0

// @f4 0x140b8ba30
// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b8ba40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b8ba40

// @f4 0x140b8ba90
// BSTArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b8baa0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b8baa0

// @f4 0x140b8baf0
// BSTArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b8bb00 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b8bb00

// @f4 0x140b8bb50
// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b8bb60 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocalMapCameraUpdate_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocalMapCameraUpdate_Event*));
}
}   // namespace f4m_140b8bb60

// @f4 0x140b8bb90
// BSTArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b8bba0 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocalMapPostRendered_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocalMapPostRendered_Event*));
}
}   // namespace f4m_140b8bba0

// @f4 0x140b8bbd0
// BSTArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b8bbe0 {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocalMapRendered_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocalMapRendered_Event*));
}
}   // namespace f4m_140b8bbe0

// @f4 0x140b8bc90
// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b8bca0 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocalMapCameraUpdate_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b8bca0

// @f4 0x140b8bcc0
// BSTArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b8bcd0 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocalMapPostRendered_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b8bcd0

// @f4 0x140b8bcf0
// BSTArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b8bd00 {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocalMapRendered_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b8bd00

// @f4 0x140b8bd20
// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b8bd30 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140b8bd30

// @f4 0x140b8bd30
// BSTArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b8bd40 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140b8bd40

// @f4 0x140b8bd40
// BSTArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b8bd50 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140b8bd50

// @f4 0x140b8bd50
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1340
namespace f4m_140b8bd60 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_140b8bd60

// @f4 0x140b8bd80
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:1340
namespace f4m_140b8bd90 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_2(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_140b8bd90

// @f4 0x140b8bdb0
// PipboyMapData::GetLocalMapExtents   pipboymapdata.h:133
namespace f4m_140b8bdc0 {
struct Obj {
    char m_pad_0x0[0x230];
    void* m_value;
};

void* PipboyMapData_GetLocalMapExtents(Obj* self) { return self->m_value; }
}   // namespace f4m_140b8bdc0

// @f4 0x140b8bdc0
// BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:171
namespace f4m_140b8bdd0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140b8bdd0

// @f4 0x140b8bde0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle   bstscattertable.h:171
namespace f4m_140b8bdf0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_2(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140b8bdf0

// @f4 0x140b8be00
// PipboyMapData::GetWorldMapExtents   pipboymapdata.h:132
namespace f4m_140b8be10 {
struct Obj {
    char m_pad_0x0[0x228];
    void* m_value;
};

void* PipboyMapData_GetWorldMapExtents(Obj* self) { return self->m_value; }
}   // namespace f4m_140b8be10

// @f4 0x140b8be10
// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b8be20 {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocalMapCameraUpdate_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLocalMapCameraUpdate_Event*));
}
}   // namespace f4m_140b8be20

// @f4 0x140b8be40
// BSTArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b8be50 {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocalMapPostRendered_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLocalMapPostRendered_Event*));
}
}   // namespace f4m_140b8be50

// @f4 0x140b8be70
// BSTArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b8be80 {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocalMapRendered_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLocalMapRendered_Event*));
}
}   // namespace f4m_140b8be80

// @f4 0x140b8bea0
// BSTEventSource<LocalMapCameraUpdate::Event>::Notify   bstevent.h:207
namespace f4m_140b8beb0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b8beb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140b8beb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140b8beb0;
class Unknown140b8beb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b8beb0 {
public:
    virtual ~UnknownSink140b8beb0();
    virtual int ProcessEvent(const UnknownEvent140b8beb0* event, Unknown140b8beb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b8beb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b8beb0*> sinks;
    BSTArray<UnknownSink140b8beb0*> pendingRegisters;
    BSTArray<UnknownSink140b8beb0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140b8beb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b8beb0::BSTEventSource_Notify(const UnknownEvent140b8beb0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140b8beb0

// @f4 0x140b8c1a0
// BSTEventSource<LocalMapPostRendered::Event>::Notify   bstevent.h:207
namespace f4m_140b8c1b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b8c1b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140b8c1b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140b8c1b0;
class Unknown140b8c1b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b8c1b0 {
public:
    virtual ~UnknownSink140b8c1b0();
    virtual int ProcessEvent(const UnknownEvent140b8c1b0* event, Unknown140b8c1b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b8c1b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b8c1b0*> sinks;
    BSTArray<UnknownSink140b8c1b0*> pendingRegisters;
    BSTArray<UnknownSink140b8c1b0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140b8c1b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b8c1b0::BSTEventSource_Notify_3(const UnknownEvent140b8c1b0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140b8c1b0

// @f4 0x140b8c4a0
// BSTEventSource<LocalMapRendered::Event>::Notify   bstevent.h:207
namespace f4m_140b8c4b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b8c4b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140b8c4b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140b8c4b0;
class Unknown140b8c4b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b8c4b0 {
public:
    virtual ~UnknownSink140b8c4b0();
    virtual int ProcessEvent(const UnknownEvent140b8c4b0* event, Unknown140b8c4b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b8c4b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b8c4b0*> sinks;
    BSTArray<UnknownSink140b8c4b0*> pendingRegisters;
    BSTArray<UnknownSink140b8c4b0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140b8c4b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b8c4b0::BSTEventSource_Notify_2(const UnknownEvent140b8c4b0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140b8c4b0

// @f4 0x140b8c820
// BSTEventSource<LocalMapCameraUpdate::Event>::RegisterSink   bstevent.h:131
namespace f4m_140b8c830 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b8c830

// @f4 0x140b8c9d0
// BSTEventSource<LocalMapPostRendered::Event>::RegisterSink   bstevent.h:131
namespace f4m_140b8c9e0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b8c9e0

// @f4 0x140b8cb80
// BSTEventSource<LocalMapRendered::Event>::RegisterSink   bstevent.h:131
namespace f4m_140b8cb90 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b8cb90

// @f4 0x140b8cd30
// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140b8cd40 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140b8cd40

// @f4 0x140b8cd90
// BSTArray<BSTEventSink<LocalMapPostRendered::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140b8cda0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140b8cda0

// @f4 0x140b8cdf0
// BSTArray<BSTEventSink<LocalMapRendered::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140b8ce00 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140b8ce00

// @f4 0x140b8ce50
// BSTEventSource<LocalMapCameraUpdate::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140b8ce60 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b8ce60

// @f4 0x140b8cff0
// BSTEventSource<LocalMapPostRendered::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140b8d000 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b8d000

// @f4 0x140b8d190
// BSTEventSource<LocalMapRendered::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140b8d1a0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b8d1a0

// @f4 0x142a870e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a870f0 {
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
}   // namespace f4m_142a870f0

// @f4 0x142a87110
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a87120 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a87120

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

// @f4 0x142a87170
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a87180 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a87180

// @f4 0x142a87180
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a87190 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a87190

// @f4 0x142a87190
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a871a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a871a0

// @f4 0x142a871a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a871b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a871b0

// @f4 0x142a871b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a871c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a871c0

// @f4 0x142a871c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a871d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a871d0

// @f4 0x142a871d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a871e0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a871e0

// @f4 0x142a871f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a87200 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a87200

// @f4 0x142a87210
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a87220 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a87220

// @f4 0x142a87220
// nsPipboy_LocalMap::`dynamic initializer for 'RendererLock''   pipboymapmenu.cpp:160
namespace f4m_142a87230 {
extern uint32_t DAT_145a67eec;

void nsPipboy_LocalMap_init_RendererLock() { DAT_145a67eec = 0; }
}   // namespace f4m_142a87230

// @f4 0x142a87230
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a87240 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a87240

// @f4 0x142a876b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a876c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a876c0

// @f4 0x142a876d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a876e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a876e0

// @f4 0x142a876f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a87700 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a87700

// @f4 0x142a87770
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a87780 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a67f34;
extern float DAT_145a67f38;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a67f34 = fBS2HkScaleSC_f;
    DAT_145a67f38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a87780

// @f4 0x142a877a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a877b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a67f24;
extern float DAT_145a67f28;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a67f24 = fHk2BSScaleSC;
    DAT_145a67f28 = fHk2BSScaleSC;
}
}   // namespace f4m_142a877b0

// @f4 0x142bce690
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bce6a0 {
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
}   // namespace f4m_142bce6a0

// @f4 0x142bce6f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bce700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bce700

// @f4 0x142bce700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bce710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bce710

// @f4 0x142bce710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bce720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bce720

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
