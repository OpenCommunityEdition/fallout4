#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"

// @f4 0x140e27eb0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e27ec0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e27ec0

// @f4 0x140e27f00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e27f10 {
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
}   // namespace f4m_140e27f10

// @f4 0x140e27f50
// AIProcessUtils::UnLockDoorsatLocation   aiprocess.cpp:119
namespace f4m_140e27f60 {
// Unlocks a door reference for an AI actor and, when the door has a teleport
// partner, makes the connected cells public as well.
// Real name: AIProcessUtils::UnLockDoorsatLocation  // src: PDB 1.10.155

struct BSExtraData;
struct TESObjectREFR;
struct Actor;

// src: PDB 1.10.155
struct ActorVTable
{
    unsigned char pad0[0x600];
    bool (*IsDead)(Actor* apActor, bool abKill);
};

struct Actor
{
    ActorVTable* vtable;
};

struct IKeywordFormBase;

// src: PDB 1.10.155
struct IKeywordFormBaseVTable
{
    unsigned char pad0[8];
    bool (*HasKeyword)(IKeywordFormBase* apBase, unsigned __int64 aKeyword, void* apUnk);
};

struct IKeywordFormBase
{
    IKeywordFormBaseVTable* vtable;
};

// src: PDB 1.10.155
struct ObjectReferenceData
{
    unsigned char pad0[0x1a];
    unsigned char cFormType;
};

// src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char pad0[0x50];
    IKeywordFormBase keywordFormBase;
    unsigned char pad1[0x88];
    ObjectReferenceData* data;
};

extern "C"
{
    extern unsigned __int64 DAT_1458e3bb8;

    BSExtraData* TESObjectREFR_GetTeleport(TESObjectREFR* apSelf);
    bool TESObjectREFR_IsAnOwner(TESObjectREFR* apRef, Actor* apActor, bool aIsTeleport, bool aBool);
    void* TESObjectREFR_GetLock(TESObjectREFR* apRef);
    void TESObjectREFR_UnLock(TESObjectREFR* apRef);
    void DoorTeleportData_SetConnectedCellsPublic(BSExtraData* apTeleport, TESObjectREFR* apRef, bool aBool);
}

bool AIProcessUtils_UnLockDoorsatLocation(TESObjectREFR* apRef, Actor* aiFilterData)
{
    if (aiFilterData != nullptr
        && !aiFilterData->vtable->IsDead(aiFilterData, false)
        && apRef != nullptr
        && apRef->data->cFormType == 32)
    {
        BSExtraData* teleport = TESObjectREFR_GetTeleport(apRef);
        if (TESObjectREFR_IsAnOwner(apRef, aiFilterData, teleport != nullptr, true))
        {
            void* lock = TESObjectREFR_GetLock(apRef);
            unsigned __int64 noPackageKeyword = DAT_1458e3bb8;
            if (lock != nullptr
                && (noPackageKeyword == 0
                    || !apRef->keywordFormBase.vtable->HasKeyword(
                           &apRef->keywordFormBase, noPackageKeyword, nullptr)))
            {
                TESObjectREFR_UnLock(apRef);
                if (teleport != nullptr)
                    DoorTeleportData_SetConnectedCellsPublic(teleport, apRef, true);
            }
        }
    }
    return false;
}
}   // namespace f4m_140e27f60

// @f4 0x140e28020
// AIProcessUtils::LockDoorsatLocation   aiprocess.cpp:151
namespace f4m_140e28030 {
extern "C" {
void* TESObjectREFR_GetTeleport(void* a);
bool TESObjectREFR_IsAnOwner(void* a, void* b, bool c, bool d);
void* TESObjectREFR_GetLock(void* a);
void TESObjectREFR_Lock(void* a);
void DoorTeleportData_SetConnectedCellsPublic(void* a, void* b, int c);
extern void* DAT_1458e3bb8;
}

struct A2 { void** vtbl; };

struct SubE0 { char pad[0x1a]; uint8_t flags; };

struct Sub50 { void** vtbl; };

struct A1 {
    char pad0[0x50];
    Sub50 sub50;
    char pad1[0xe0 - 0x50 - sizeof(Sub50)];
    SubE0* subE0;
};

typedef bool (*VFn0)(A2*, int);
typedef bool (*VFn1)(Sub50*, void*, int);

// Validates the object's current state before registering a deferred callback.  src: reasoned name
bool AIProcessUtils_LockDoorsatLocation(A1* a1, A2* a2)
{
    if (!a2)
        return false;
    if (((VFn0)a2->vtbl[0x600 / sizeof(void*)])(a2, 0))
        return false;
    if (!a1)
        return false;
    if (a1->subE0->flags != 0x20)
        return false;

    bool flag = false;
    void* p = TESObjectREFR_GetTeleport(a1);
    if (p)
        flag = true;
    if (!TESObjectREFR_IsAnOwner(a1, a2, flag, true))
        return false;

    void* q = TESObjectREFR_GetLock(a1);
    void* d = DAT_1458e3bb8;
    if (!q)
        return false;

    if (d) {
        if (((VFn1)a1->sub50.vtbl[1])(&a1->sub50, d, 0))
            return false;
    }

    TESObjectREFR_Lock(a1);
    void* r = TESObjectREFR_GetTeleport(a1);
    if (r)
        DoorTeleportData_SetConnectedCellsPublic(r, a1, 0);
    return false;
}
}   // namespace f4m_140e28030

// @f4 0x140e28110
// AIProcess::AIProcess   aiprocess.cpp:215
namespace f4m_140e28120 {
// src: PC_PDB_2019 0x140e28120 (declaration types; members are read and written at byte offsets)

void ActorPackage_ctor(uint8_t*);
void ActorPackage_NullOut(uint8_t*);

uint64_t AIProcess_ctor(uint64_t a0)
{
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x18) - 0x18) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x18) - 0x10) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x18) - 0x8) = (uint64_t)0;
    ActorPackage_ctor((uint8_t*)(a0 + (uint64_t)0x18));
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x48) = 0xbf800000u;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x4c) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x58) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x60) = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x68) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x70) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x78) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x80) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x88) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x90) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x98) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0xa0) = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xa8) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0xb0) = 0xff7fffffu;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0xb4) = 0xff7fffffu;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xb8) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xc0) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xc8) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xd0) = (uint64_t)0;
    ((uint32_t*)((uint8_t*)(uint8_t*)a0 + 0xd8))[0] = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xde) = (uint64_t)0x300;
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0xe6) = (uint8_t)0x0;
    ActorPackage_NullOut((uint8_t*)(a0 + (uint64_t)0x18));
    return a0;
}
}   // namespace f4m_140e28120

// @f4 0x140e281f0
// AIProcess::Update   aiprocess.cpp:3341
namespace f4m_140e28200 {
extern "C" {
    extern void AIProcess_UpdateHigh(void* rcx, void* rdx);
    extern void AIProcess_UpdateMiddleHigh(void* rcx, void* rdx);
    extern void AIProcess_UpdateMiddleLow(void* rcx, void* rdx);
    extern void AIProcess_UpdateLow(void* rcx, void* rdx);
}

extern "C" void AIProcess_Update(void* self, void* other)
{
    if (other != nullptr)
    {
        struct RCX_Struct {
            uint64_t field0;
            uint64_t field8;
            uint64_t field10;
        };

        RCX_Struct* rcx_ptr = (RCX_Struct*)self;

        if (rcx_ptr->field10 != 0)
        {
            AIProcess_UpdateHigh(self, other);
        }
        else if (rcx_ptr->field8 != 0)
        {
            AIProcess_UpdateMiddleHigh(self, other);
        }
        else if (rcx_ptr->field0 != 0)
        {
            AIProcess_UpdateMiddleLow(self, other);
        }
        else
        {
            AIProcess_UpdateLow(self, other);
        }
    }
}
}   // namespace f4m_140e28200

// @f4 0x140e28230
// AIProcess::Update   aiprocess.cpp:3710
namespace f4m_140e28240 {
extern "C" void AIProcess_UpdateHigh_2(void* self, void* arg);
extern "C" void AIProcess_UpdateMiddleHigh_2(void* self, void* arg);
extern "C" void AIProcess_UpdateMissedPackages(void* self, void* arg, bool flag);
extern "C" void Actor_Process(void* self, float xmm1);
extern "C" int DAT_14371c398;

struct Cls_140e28240 {
    uint8_t unk00[8];
    void* field08;
    void* field10;
};

extern "C" void AIProcess_Update_2(Cls_140e28240* self, void* arg, float xmm2)
{
    if (arg == nullptr) {
        return;
    }
    if (self->field10 != nullptr) {
        AIProcess_UpdateHigh_2(self, arg);
        return;
    }
    if (self->field08 != nullptr) {
        AIProcess_UpdateMiddleHigh_2(self, arg);
        return;
    }
    float limit = static_cast<float>(DAT_14371c398);
    if (xmm2 > limit) {
        AIProcess_UpdateMissedPackages(self, arg, true);
    }
    Actor_Process(arg, 0.0f);
}
}   // namespace f4m_140e28240

// @f4 0x140e28f00
// AIProcess::GetCurrentPackageLocation   aiprocess.cpp:578
namespace f4m_140e28f10 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vector3_140e28f10
{
    float x;
    float y;
    float z;
};

struct Owner_140e28f10
{
    uint8_t unk00[0x20];
    void* target;
};

Vector3_140e28f10* TESPackage_GetLocationCoord(void* target, Vector3_140e28f10* out);

Vector3_140e28f10* AIProcess_GetCurrentPackageLocation(Owner_140e28f10* owner, Vector3_140e28f10* out)
{
    Vector3_140e28f10* source;
    Vector3_140e28f10 fallback;

    if (owner->target != 0)
    {
        source = TESPackage_GetLocationCoord(owner->target, &fallback);
    }
    else
    {
        fallback.x = NiPoint3_ZERO;
        fallback.y = DAT_145c08da4;
        fallback.z = DAT_145c08da8;
        source = &fallback;
    }

    out->x = source->x;
    out->y = source->y;
    out->z = source->z;
    return out;
}
}   // namespace f4m_140e28f10

// @f4 0x140e28f70
// AIProcess::CheckforNewPackage   aiprocess.cpp:2712
namespace f4m_140e28f80 {
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class ActorValue {
public:
    const ActorValueInfo& GetWaitingForPlayer() const { return *waitingForPlayer; }

private:
    char beforeWaitingForPlayer[0x278];
    ActorValueInfo* waitingForPlayer;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Actor {
public:
    bool CannotEvaluatePackages() const { return (actorFlags >> 4) & 1; }
    float GetWaitingForPlayerValue() const
    {
        return actorValueOwner.GetActorValue(BSTSingletonImplicit<ActorValue>::QInstance().GetWaitingForPlayer());
    }

private:
    char beforeActorValueOwner[0x58];
    ActorValueOwner actorValueOwner;
    char beforeActorFlags[0x440 - 0x60];
    unsigned int actorFlags;
};

class Calendar;
extern "C" Calendar* DAT_1458d0ac0;
extern "C" float Calendar_GetHour(const Calendar* calendar); // src: reasoned Calendar game hour getter
extern "C" Actor* TESObjectREFR_pPlayerRefr;

struct MiddleLowProcessData {
    int lastPackageEvaluationHour;
};
class MiddleHighProcessData;
class HighProcessData;
class TESPackage;

class AIProcess {
public:
    bool CheckforNewPackage(Actor* actor, bool force);

private:
    bool CheckforNewPackage_High(Actor* actor, bool force);
    bool CheckforNewPackage_MiddleHigh(Actor* actor, bool force);
    bool CheckforNewPackage_Priv(Actor* actor, bool force);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    char beforeCurrentPackage[sizeof(void*)];
    TESPackage* currentPackage;
};

// src: PC_PDB_2019 0x140e28f80
bool AIProcess::CheckforNewPackage(Actor* actor, bool force)
{
    bool changed = false;
    if (actor && !actor->CannotEvaluatePackages() && actor != TESObjectREFR_pPlayerRefr) {
        if (pHigh) {
            if (!(actor->GetWaitingForPlayerValue() >= 1.0f))
                changed = CheckforNewPackage_High(actor, force);
        } else if (!(actor->GetWaitingForPlayerValue() >= 1.0f)) {
            if (pMiddleHigh) {
                changed = CheckforNewPackage_MiddleHigh(actor, force);
            } else {
                bool needsEvaluation = true;
                if (pMiddleLow) {
                    const float hour = Calendar_GetHour(DAT_1458d0ac0);
                    needsEvaluation = force || !currentPackage || pMiddleLow->lastPackageEvaluationHour != static_cast<int>(hour);
                }
                changed = needsEvaluation && CheckforNewPackage_Priv(actor, force);
            }
        }
    }
    return changed;
}
}   // namespace f4m_140e28f80

// @f4 0x140e29110
// AIProcess::ComputeLastTimeProcessed   aiprocess.cpp:584
namespace f4m_140e29120 {
struct Object;

struct Object
{
	char pad00[0x48];
	float f48;
	unsigned int u4c;
	unsigned int u50;
};

extern float AIProcess_fCurrentGameHour;
extern unsigned int AIProcess_iCurrentGameYear;
extern signed char AIProcess_cCurrentGameDay;
extern unsigned int AIProcess_eCurrentGameMonth;

void AIProcess_ComputeLastTimeProcessed(Object* apThis)
{
	float v0 = AIProcess_fCurrentGameHour;
	apThis->u4c = 0;
	apThis->f48 = v0;
	unsigned int v1 = AIProcess_cCurrentGameDay;
	apThis->u50 = (((AIProcess_iCurrentGameYear << 4) | AIProcess_eCurrentGameMonth) << 9) | v1;
}
}   // namespace f4m_140e29120

// @f4 0x140e29150
// AIProcess::IsWandering   aiprocess.cpp:592
namespace f4m_140e29160 {
struct Object;
struct Type1_20;
struct Glob_143797790;
struct Elem3_0;

struct Object
{
	char pad00[0x20];
	Type1_20* p20;
	char pad28[0xc];
	unsigned int u34;
};

struct Type1_20
{
	char pad00[0xc0];
	int uc0;
};

struct Glob_143797790
{
	Elem3_0* a0[1];
};

struct Elem3_0
{
	unsigned int a0[1];
};

extern Glob_143797790 Procedure_Action;
unsigned __int64 AIProcess_GetRunOncePackage();
unsigned int AIProcess_GetRunOnceProcedureIndex(Object*);

unsigned char AIProcess_IsWandering(Object* apThis)
{
	Type1_20* v0 = (Type1_20*)apThis->p20;
	Elem3_0* v4;
	v4 = (Elem3_0*)v0;
	if (v0)
	{
	int v1 = v0->uc0;
	unsigned __int64 r0 = AIProcess_GetRunOncePackage();
	unsigned int v2;
	if (r0)
	{
	unsigned int r1 = AIProcess_GetRunOnceProcedureIndex(apThis);
	v2 = (unsigned int)r1;
	}
	else
	{
	v2 = apThis->u34;
	}
	Elem3_0* v3 = (Elem3_0*)Procedure_Action.a0[v1];
	if (v3->a0[(int)v2] == 1)
	{
	return 1;
	}
	v4 = (Elem3_0*)v3;
	}
	return 0;
}
}   // namespace f4m_140e29160

// @f4 0x140e291c0
// AIProcess::SetLastTimeProcessed   aiprocess.cpp:601
namespace f4m_140e291d0 {
struct FloatState
{
    uint8_t unknown000[0x48];
    float unknown048;
    float unknown04c;
};

void AIProcess_SetLastTimeProcessed(FloatState* object, float value, uint8_t flag)
{
    if (flag)
    {
        object->unknown04c = 0.0f;
        object->unknown048 = value;
    }
    else
    {
        float delta = value - object->unknown048;
        object->unknown048 = value;
        object->unknown04c = delta + object->unknown04c;
    }
}
}   // namespace f4m_140e291d0

// @f4 0x140e291f0
// AIProcess::GetProcessedDay   aiprocess.cpp:616
namespace f4m_140e29200 {
struct Self140e29200 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    unsigned int value;
};

// src: reasoned — 9-bit field read at offset 0x50
unsigned int AIProcess_GetProcessedDay(Self140e29200* self)
{
    return self->value & 0x1ff;
}
}   // namespace f4m_140e29200

// @f4 0x140e29200
// AIProcess::GetProcessedMonth   aiprocess.cpp:622
namespace f4m_140e29210 {
// An object with packed flags at +0x50.  src: reasoned name
struct Flags {
    char unknown000[0x50];
    uint32_t bits;

    uint32_t AIProcess_GetProcessedMonth() const;
};

// The 4-bit field at bit 9.
uint32_t Flags::AIProcess_GetProcessedMonth() const
{
    return (bits >> 9) & 15;
}
}   // namespace f4m_140e29210

// @f4 0x140e29210
// AIProcess::GetProcessedYear   aiprocess.cpp:628
namespace f4m_140e29220 {
// An object with packed flags at +0x50.  src: reasoned name
struct Flags {
    char unknown000[0x50];
    uint32_t bits;

    uint32_t AIProcess_GetProcessedYear() const;
};

// The 14-bit field at bit 13.
uint32_t Flags::AIProcess_GetProcessedYear() const
{
    return (bits >> 13) & 16383;
}
}   // namespace f4m_140e29220

// @f4 0x140e29230
// AIProcess::SetPackageEvaluateHour   aiprocess.cpp:1269
namespace f4m_140e29240 {
// Reasoned: writes a value through an optional pointer.
struct FUN_140e29240_Slot
{
    uint32_t* target;
    void AIProcess_SetPackageEvaluateHour(uint32_t value);
};

void FUN_140e29240_Slot::AIProcess_SetPackageEvaluateHour(uint32_t value)
{
    if (target)
        *target = value;
}
}   // namespace f4m_140e29240

// @f4 0x140e29250
// AIProcess::GetPackageEvaluateHour   aiprocess.cpp:1276
namespace f4m_140e29260 {
// Reasoned: the value behind an optional pointer, or 0.
struct FUN_140e29260_Slot
{
    uint32_t* source;
    uint32_t AIProcess_GetPackageEvaluateHour() const;
};

uint32_t FUN_140e29260_Slot::AIProcess_GetPackageEvaluateHour() const
{
    return source ? *source : 0;
}
}   // namespace f4m_140e29260

// @f4 0x140e29270
// AIProcess::SetLocationForPackage   aiprocess.cpp:634
namespace f4m_140e29280 {
struct Reference_140e29280
{
    uint8_t unk00[0x28];   
    uint32_t handleBits;   
};

struct Object_140e29280
{
    uint8_t unk00[0x20];   
    void* unk20;           
    uint8_t unk28[0x98];   
    uint32_t firstHandle;  
    uint32_t secondHandle; 
};

extern uint32_t BSUntypedPointerHandle_hNull;

void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, Reference_140e29280* reference);
Reference_140e29280* AIProcess_GetLocationForPackage(Object_140e29280* object, void* arg, void* ptr, uint8_t flag);

Reference_140e29280* AIProcess_SetLocationForPackage(Object_140e29280* object, void* arg, uint8_t flag)
{
    void* ptr = object->unk20;
    if (ptr)
    {
        Reference_140e29280* reference = AIProcess_GetLocationForPackage(object, arg, ptr, flag);
        if (!flag)
        {
            uint32_t handle;
            if (reference && (reference->handleBits & 0x3ff) == 0)
                handle = BSUntypedPointerHandle_hNull;
            else
            {
                uint32_t resolved;
                BSPointerHandleManagerInterface_CreateHandle(&resolved, reference);
                handle = resolved;
            }
            object->firstHandle = handle;
            return reference;
        }
        else
        {
            uint32_t handle;
            if (reference && (reference->handleBits & 0x3ff) == 0)
                handle = BSUntypedPointerHandle_hNull;
            else
            {
                uint32_t resolved;
                BSPointerHandleManagerInterface_CreateHandle(&resolved, reference);
                handle = resolved;
            }
            object->secondHandle = handle;
            return reference;
        }
    }
    return 0;
}
}   // namespace f4m_140e29280

// @f4 0x140e296e0
// AIProcess::GetCurrentDestinationCoordinate   aiprocess.cpp:924
namespace f4m_140e296f0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) throw() {
        m_pObject = pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& ptr) throw() {
        m_pObject = ptr.m_pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int N, int M>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

class HandleManager;

template <class T, class H>
class BSPointerHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    // The lookup only fills the smart pointer it is handed; it does not keep that pointer's address.
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw();
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw();
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { handle.uiHandle = other.handle.uiHandle; }

    H handle;
};

template <class T, class M>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle) throw() {
        BSPointerHandleManagerInterface<T, M>::GetSmartPointer(handle, *this);
    }
};

class TESObjectREFR;
class TESPackage;
class Actor;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ExtraDataList {
public:
    TESPackage* GetPackageExtra() const throw();
    int GetPackageExtraIndex() throw();
    ObjectRefHandle GetPackageExtraTarget() throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void* unk30[20];
    NiPoint3 kLocation;
    uint32_t unkDC;
    void* unkE0[4];
    ExtraDataList* pExtraList;

    const NiPoint3& GetPackageStartLocationCoord() throw();
    Actor* AsActor() { return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0; }
};

class Actor : public TESObjectREFR {
public:
    TESPackage* GetCurrentPackage() const throw();
};

class AIProcess;

class PackageTarget {
    friend class AIProcess;
    ObjectRefHandle GetTargReference() const throw();
};

class TESPackage {
public:
    void* unk00[4];
    uint32_t unk20;
    uint8_t cPackType;
    uint8_t unk25[5];
    uint8_t cFlags2A;
    void* unk30;
    void* pLocation;
    PackageTarget* pTarget;
    void* unk48[15];
    int eProcedureType;

    bool IsInterruptPackage() throw();
    const NiPoint3 GetLocationCoord(Actor* apActor) throw();
};

extern const NiPoint3 NiPoint3_ZERO;
extern int* Procedure_Action[];

class AIProcess {
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
    void* unk18;
    TESPackage* pPackage;
    uint32_t unk28[3];
    int iProcedureIndex;
    void* unk38[16];
    uint32_t hFollowTarget;
    ObjectRefHandle hTarget;
    ObjectRefHandle hGenericLocation;

    ObjectRefHandle GetGenericLocation() const { return hGenericLocation; }
    int GetRunOnceProcedureIndex() const throw();
    NiPoint3 GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt);
};

TESPackage* AIProcess_GetRunOncePackage(AIProcess* apProcess) throw();

static_assert(offsetof(TESObjectREFR, kLocation) == 0xd0, "");
static_assert(offsetof(TESObjectREFR, pExtraList) == 0x100, "");
static_assert(offsetof(TESPackage, cPackType) == 0x24, "");
static_assert(offsetof(TESPackage, cFlags2A) == 0x2a, "");
static_assert(offsetof(TESPackage, pLocation) == 0x38, "");
static_assert(offsetof(TESPackage, eProcedureType) == 0xc0, "");
static_assert(offsetof(AIProcess, iProcedureIndex) == 0x34, "");
static_assert(offsetof(AIProcess, hTarget) == 0xbc, "");

// src: PC_PDB_2019 0x140e296f0
NiPoint3 AIProcess::GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt)
{
    NiPoint3 result = NiPoint3_ZERO;
    TESPackage* pPkg = pPackage;

    NiPointer<TESObjectREFR> sptargref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptargref);
    NiPointer<TESObjectREFR> sptarget(sptargref);

    BSPointerHandleSmartPointer<TESObjectREFR, HandleManager> spgenicloc(GetGenericLocation());

    int procIdx;
    if (AIProcess_GetRunOncePackage(this)) {
        procIdx = GetRunOnceProcedureIndex();
    } else {
        procIdx = iProcedureIndex;
    }

    if (!abInterrupt && pPkg && pPkg->IsInterruptPackage()) {
        pPkg = apActor->pExtraList->GetPackageExtra();
        procIdx = apActor->pExtraList->GetPackageExtraIndex();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            apActor->pExtraList->GetPackageExtraTarget(), sptarget);
    }

    if (!pPkg) {
        return NiPoint3(result.x, result.y, result.z);
    }
    if (pPkg->eProcedureType == -1) {
        return NiPoint3(result.x, result.y, result.z);
    }
    switch (Procedure_Action[pPkg->eProcedureType][procIdx]) {
    case 26:
        result = apActor->kLocation;
        if (sptarget && sptarget->AsActor()) {
            NiPointer<Actor> spActor(static_cast<Actor*>(sptarget.m_pObject));
            TESPackage* pTargPkg = spActor->GetCurrentPackage();
            if (pTargPkg) {
                result = pTargPkg->GetLocationCoord(spActor);
            }
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 12:
    case 13:
    case 14:
    case 27:
    case 29:
    case 41:
    case 43:
    case 49:
        if (pPkg->pLocation) {
            result = pPkg->GetLocationCoord(apActor);
        } else {
            result = apActor->kLocation;
        }
        break;
    case 46:
        if ((((uint8_t)~(uint8_t)(pPkg->cFlags2A >> 2)) & 1) && pPkg->pLocation) {
            result = pPkg->GetLocationCoord(apActor);
        } else if (pPkg->pTarget) {
            BSPointerHandleSmartPointer<TESObjectREFR, HandleManager> ptarg(pPkg->pTarget->GetTargReference());
            if (ptarg) {
                result = ptarg->kLocation;
            } else {
                result = apActor->kLocation;
            }
        }
        break;
    case 55:
        if (!abInterrupt && pPkg->cPackType == 6) {
            if (pPkg->pLocation) {
                result = pPkg->GetLocationCoord(apActor);
            } else {
                result = apActor->GetPackageStartLocationCoord();
            }
        } else if (sptarget) {
            result.z = sptarget->kLocation.z;
            result.y = sptarget->kLocation.y;
            result.x = sptarget->kLocation.x;
        } else {
            result.z = apActor->kLocation.z;
            result.y = apActor->kLocation.y;
            result.x = apActor->kLocation.x;
        }
        break;
    default:
        break;
    }

    return NiPoint3(result.x, result.y, result.z);
}
}   // namespace f4m_140e296f0

// @f4 0x140e29e50
// AIProcess::GetCurrentDestinationRadius   aiprocess.cpp:1182
namespace f4m_140e29e60 {
// addr: 0x140e29e60
// src: public symbol name, PC_PDB_2019 0x140e29e60 (AIProcess::GetCurrentDestinationRadius)

class Actor;

class TESPackage_140e29e60
{
public:
    float TESPackage_GetPackageRadiusActorToLocation(Actor* apActor, bool abFlag);
    float TESPackage_GetPackageRadiusActorToRefTarget(Actor* apActor, bool abFlag);

    char pad00[0x38];
    void* pLocation;
    void* pTarget;
    char pad48[0x78];
    int iType;
};

extern const float DAT_142c4cfe4;

class AIProcess_140e29e60
{
public:
    float AIProcess_GetCurrentDestinationRadius(Actor* apActor);
    void* AIProcess_GetRunOncePackage();
    int AIProcess_GetRunOnceProcedureIndex() const;

    char pad00[0x20];
    TESPackage_140e29e60* pCurrentPackage;
    char pad28[0xc];
    int iProcedureIndex;
};

extern int* Procedure_Action[];

float AIProcess_140e29e60::AIProcess_GetCurrentDestinationRadius(Actor* apActor)
{
    float fRadius = DAT_142c4cfe4;
    TESPackage_140e29e60* pPackage = pCurrentPackage;
    if (pPackage)
    {
        int iType = pPackage->iType;
        int iIndex;
        if (AIProcess_GetRunOncePackage())
            iIndex = AIProcess_GetRunOnceProcedureIndex();
        else
            iIndex = iProcedureIndex;
        switch (Procedure_Action[iType][iIndex])
        {
        case 0:
        case 49:
            if (pCurrentPackage->pLocation)
                fRadius = pCurrentPackage->TESPackage_GetPackageRadiusActorToLocation(apActor, false);
            break;
        case 1:
        case 2:
        case 3:
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 14:
        case 29:
            if (pCurrentPackage->pTarget)
                fRadius = pCurrentPackage->TESPackage_GetPackageRadiusActorToRefTarget(apActor, false);
            break;
        default:
            break;
        }
    }
    return fRadius;
}
}   // namespace f4m_140e29e60

// @f4 0x140e29f60
// AIProcess::GetIgnoringCombat   aiprocess.cpp:1282
namespace f4m_140e29f70 {
struct Object_140e29f70
{
    uint8_t AIProcess_GetIgnoringCombat() const;

    uint8_t unk00[0xE1];
    uint8_t value; // 0xE1
};

// Returns the field at 0xE1.
uint8_t Object_140e29f70::AIProcess_GetIgnoringCombat() const
{
    return value;
}
}   // namespace f4m_140e29f70

// @f4 0x140e29f70
// AIProcess::SetIgnoringCombat   aiprocess.cpp:1288
namespace f4m_140e29f80 {
struct Obj {
    char m_pad[0xe1];
    unsigned char m_value;
};

void AIProcess_SetIgnoringCombat(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140e29f80

// @f4 0x140e2a1a0
// AIProcess::ModEssentialDownTimer   aiprocess.cpp:1294
namespace f4m_140e2a1b0 {
struct TimedState
{
    std::aligned_storage<0x98, 8>::type state;
    float timeRemaining;
};

extern float DAT_145b5b6d0;

void AIProcess_ModEssentialDownTimer(TimedState* timer)
{
    timer->timeRemaining -= DAT_145b5b6d0;
}
}   // namespace f4m_140e2a1b0

// @f4 0x140e2a1c0
// AIProcess::GetEssentialDownTimer   aiprocess.cpp:1300
namespace f4m_140e2a1d0 {
struct Self140e2a1d0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090;
    float value;
};

// src: reasoned - field accessor at offset 0x98
float AIProcess_GetEssentialDownTimer(Self140e2a1d0* self)
{
    return self->value;
}
}   // namespace f4m_140e2a1d0

// @f4 0x140e2a1d0
// AIProcess::SetEssentialDownTimer   aiprocess.cpp:1306
namespace f4m_140e2a1e0 {
struct Self140e2a1e0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090;
    float value;
};

// src: reasoned - field accessor at offset 0x98
void AIProcess_SetEssentialDownTimer(Self140e2a1e0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140e2a1e0

// @f4 0x140e2a1e0
// AIProcess::SetCurrentActionComplete   aiprocess.cpp:1312
namespace f4m_140e2a1f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140e2a1f0 {
public:
    char pad1[0xDE];        // Q4 debt (0x00-0xdd)
    uint8_t fde;            // +0xde flag byte

    void AIProcess_SetCurrentActionComplete(bool set);
};

void Cls140e2a1f0::AIProcess_SetCurrentActionComplete(bool set)
{
    if (set) {
        fde |= 2;
    } else {
        fde &= ~2;
    }
}
}   // namespace f4m_140e2a1f0

// @f4 0x140e2a200
// AIProcess::GetCurrentActionComplete   aiprocess.cpp:1319
namespace f4m_140e2a210 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t AIProcess_GetCurrentActionComplete() const;
};

// The 1-bit field at bit 1.
uint32_t Flags::AIProcess_GetCurrentActionComplete() const
{
    return (bits >> 1) & 1;
}
}   // namespace f4m_140e2a210

// @f4 0x140e2a220
// AIProcess::GetTarget   aiprocess.cpp:1325
namespace f4m_140e2a230 {
// AIProcess_GetTarget: returns the 32-bit handle at +0xBC by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2a230 {
    Handle_140e2a230(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2a230 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t unkB8;  // B8
    uint32_t handle;  // BC

    Handle_140e2a230 AIProcess_GetTarget();
};

Handle_140e2a230 Object_140e2a230::AIProcess_GetTarget()
{
    return Handle_140e2a230(handle);
}
}   // namespace f4m_140e2a230

// @f4 0x140e2a240
// AIProcess::GetIdleTarget   aiprocess.cpp:1330
namespace f4m_140e2a250 {
uint32_t *AIProcess_GetIdleTarget(const void *object, uint32_t *destination) {
  const char *bytes = static_cast<const char *>(object);
  *destination = *reinterpret_cast<const uint32_t *>(bytes + 0xd8);
  return destination;
}
}   // namespace f4m_140e2a250

// @f4 0x140e2a260
// AIProcess::GetFollowTarget   aiprocess.cpp:1335
namespace f4m_140e2a270 {
// AIProcess_GetFollowTarget: returns the 32-bit handle at +0xB8 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2a270 {
    Handle_140e2a270(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2a270 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t handle;  // B8

    Handle_140e2a270 AIProcess_GetFollowTarget();
};

Handle_140e2a270 Object_140e2a270::AIProcess_GetFollowTarget()
{
    return Handle_140e2a270(handle);
}
}   // namespace f4m_140e2a270

// @f4 0x140e2a280
// AIProcess::IsEscortingPlayer   aiprocess.cpp:1347
namespace f4m_140e2a290 {
// movzx eax, byte ptr [rcx + 0xe3]. // src: reasoned name

unsigned char AIProcess_IsEscortingPlayer(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xe3);
}
}   // namespace f4m_140e2a290

// @f4 0x140e2a290
// AIProcess::SetTarget   aiprocess.cpp:1389
namespace f4m_140e2a2a0 {
// Packed reference to a world object.  // src: PDB 1.10.155
struct TargetHandle
{
    unsigned int iBits;  // src: PDB 1.10.155
};

// AIProcess layout, only the fields this unit touches.  // src: PDB 1.10.155
struct AIProcess
{
    void* pMiddleLow;      // 0x00  // src: PDB 1.10.155
    void* pMiddleHigh;     // 0x08  // src: PDB 1.10.155
    void* pHigh;           // 0x10  // src: PDB 1.10.155
    char padding[0xA4];    // 0x18
    TargetHandle hTarget;  // 0xbc  // src: PDB 1.10.155
};

// AIProcess::SetTarget_MiddleHigh  // src: PDB 1.10.155
extern "C" void AIProcess_SetTarget_MiddleHigh(AIProcess* self, void* apActor, TargetHandle* handle);

// AIProcess::SetTarget  // src: PDB 1.10.155
void AIProcess_SetTarget(AIProcess* self, void* apActor, unsigned int* ahRef)
{
    if (self->pMiddleHigh != nullptr)
    {
        TargetHandle handle;
        handle.iBits = *ahRef;
        AIProcess_SetTarget_MiddleHigh(self, apActor, &handle);
    }
    else
    {
        self->hTarget.iBits = *ahRef;
    }
}
}   // namespace f4m_140e2a2a0

// @f4 0x140e2a2d0
// AIProcess::SetIdleTarget   aiprocess.cpp:1399
namespace f4m_140e2a2e0 {
struct Self140e2a2e0 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    void* f50; void* f58; void* f60; void* f68; void* f70;
    void* f78; void* f80; void* f88; void* f90; void* f98;
    void* fa0; void* fa8; void* fb0; void* fb8; void* fc0;
    void* fc8; void* fd0;
    int value;
};

// src: reasoned — copies a 32-bit value into the field at 0xd8
void AIProcess_SetIdleTarget(Self140e2a2e0* self, const int* src)
{
    self->value = *src;
}
}   // namespace f4m_140e2a2e0

// @f4 0x140e2a2e0
// AIProcess::SetFollowTarget   aiprocess.cpp:1341
namespace f4m_140e2a2f0 {
// src: reasoned - copy int from arg2 into 0xb8
void AIProcess_SetFollowTarget(void* self, void* other)
{
    *(int*)((char*)self + 0xb8) = *(int*)other;
}
}   // namespace f4m_140e2a2f0

// @f4 0x140e2a2f0
// AIProcess::SetEscortingPlayer   aiprocess.cpp:1353
namespace f4m_140e2a300 {
struct Obj {
    char m_pad[0xe3];
    unsigned char m_value;
};

void AIProcess_SetEscortingPlayer(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140e2a300

// @f4 0x140e2a300
// AIProcess::ClearTarget   aiprocess.cpp:1430
namespace f4m_140e2a310 {
// The object whose 64-bit link selects the slow path and whose 0xbc field is assigned.
struct TargetState {
    void* unused0;
    void* link;
    uint8_t reserved[0xac];
    uint32_t value;
};

extern "C" {
extern uint32_t BSUntypedPointerHandle_hNull;
void AIProcess_ClearTarget_MiddleHigh(TargetState* state);
}

// AIProcess_ClearTarget: 24 bytes.
void AIProcess_ClearTarget(TargetState* state) {
    if (state->link != nullptr) {
        AIProcess_ClearTarget_MiddleHigh(state);
    } else {
        state->value = BSUntypedPointerHandle_hNull;
    }
}
}   // namespace f4m_140e2a310

// @f4 0x140e2a320
// AIProcess::SetUpdateEditorDeadActorModel   aiprocess.cpp:1365
namespace f4m_140e2a330 {
struct Obj {
    char m_pad[0xe4];
    unsigned char m_value;
};

void AIProcess_SetUpdateEditorDeadActorModel(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140e2a330

// @f4 0x140e2a330
// AIProcess::QUpdateEditorDeadActorModel   aiprocess.cpp:1359
namespace f4m_140e2a340 {
// movzx eax, byte ptr [rcx + 0xe4]. // src: reasoned name

unsigned char AIProcess_QUpdateEditorDeadActorModel(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xe4);
}
}   // namespace f4m_140e2a340

// @f4 0x140e2a340
// AIProcess::SetEditorDeadActorActive   aiprocess.cpp:1383
namespace f4m_140e2a350 {
struct Obj {
    char m_pad[0xe5];
    unsigned char m_value;
};

void AIProcess_SetEditorDeadActorActive(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140e2a350

// @f4 0x140e2a350
// AIProcess::QEditorDeadActorActive   aiprocess.cpp:1374
namespace f4m_140e2a360 {
// movzx eax, byte ptr [rcx + 0xe5]. // src: reasoned name

unsigned char AIProcess_QEditorDeadActorActive(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xe5);
}
}   // namespace f4m_140e2a360

// @f4 0x140e2a360
// AIProcess::GetNumberOfItemsActivated   aiprocess.cpp:1439
namespace f4m_140e2a370 {
struct Holder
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
    int32_t value60;
};

// Reads the value kept at 0x60.
int32_t AIProcess_GetNumberOfItemsActivated(const Holder* holder)
{
    return holder->value60;
}
}   // namespace f4m_140e2a370

// @f4 0x140e2a370
// AIProcess::SetNumberOfItemsActivated   aiprocess.cpp:1445
namespace f4m_140e2a380 {
// Stand-in view of the object whose dword at 0x60 this stores.
struct HolderState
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
    uint32_t value60;
};

// Stores the value at 0x60.
void AIProcess_SetNumberOfItemsActivated(HolderState* holder, uint32_t value)
{
    holder->value60 = value;
}
}   // namespace f4m_140e2a380

// @f4 0x140e2a380
// AIProcess::GetBoneScaleMap   aiprocess.cpp:4645
namespace f4m_140e2a390 {
// src: PC_PDB_2019 0x140e2a390

class BSFixedString;
class NiAVObject;
struct BSTDefaultScatterTable;

class NiPoint3 {
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;

template <class K, class V, class T>
class BSTHashMap {
public:
    uint8_t unk00[0x0c];
    uint32_t uiSize;
    uint32_t uiFree;

    uint32_t size() const { return uiSize - uiFree; }
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap140e2a390;

class ExtraDataList {
public:
    BoneScaleMap140e2a390* GetBoneScaleMap() const;
    void SetBoneScaleMap(BoneScaleMap140e2a390* apMap);
};

class TESNPC {
public:
    void FillBoneScaleMap(NiAVObject* apRoot, BoneScaleMap140e2a390*& arpMap, const NiPoint3* apWeight) const;
};

class TESObjectREFR {
public:
    virtual NiAVObject* Get3D() const;

    uint8_t unk008[0x100 - 0x008];
    ExtraDataList* pExtraList;
};

class Actor : public TESObjectREFR {
public:
    TESNPC* GetNPC() const;
    void GetWeight(NiPoint3& arWeight) const;
};

class AIProcess {
public:
    BoneScaleMap140e2a390* GetBoneScaleMap(Actor& arActor, bool abRecreate, NiAVObject* apAlternate3D) const;
};

// The actor's bone scale map; when asked, rebuilds it from the NPC's weight and stores the new map (or none).
BoneScaleMap140e2a390* AIProcess::GetBoneScaleMap(Actor& arActor, bool abRecreate, NiAVObject* apAlternate3D) const
{
    BoneScaleMap140e2a390* pMap = 0;
    BoneScaleMap140e2a390* pOld = arActor.pExtraList->GetBoneScaleMap();
    pMap = pOld;
    if (!abRecreate)
        return pOld;
    {
        TESNPC* pNPC = arActor.GetNPC();
        if (pNPC) {
            NiPoint3 kWeight(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
            arActor.GetWeight(kWeight);
            if (!apAlternate3D)
                apAlternate3D = arActor.TESObjectREFR::Get3D();
            pNPC->FillBoneScaleMap(apAlternate3D, pMap, &kWeight);
            BoneScaleMap140e2a390* pNew = pMap;
            if (pOld != pNew) {
                if (!pNew || pNew->size() == 0)
                    pNew = 0;
                arActor.pExtraList->SetBoneScaleMap(pNew);
            } else {
                return pNew;
            }
        }
    }
    return pMap;
}
}   // namespace f4m_140e2a390

// @f4 0x140e2a4c0
// AIProcess::GetIsAggressor   aiprocess.cpp:1464
namespace f4m_140e2a4d0 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t AIProcess_GetIsAggressor() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::AIProcess_GetIsAggressor() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_140e2a4d0

// @f4 0x140e2a4e0
// AIProcess::SetIsAggressor   aiprocess.cpp:1470
namespace f4m_140e2a4f0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x4;
    } else {
        fields[222] &= ~0x4;
    }
}
}   // namespace f4m_140e2a4f0

// @f4 0x140e2a500
// AIProcess::SetItemBeingUsed   aiprocess.cpp:1477
namespace f4m_140e2a510 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void AIProcess_SetItemBeingUsed(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140e2a510

// @f4 0x140e2a510
// AIProcess::SetCombatDelayTimer   aiprocess.cpp:1483
namespace f4m_140e2a520 {
struct Object;

struct Object
{
	char pad00[0xb0];
	float fb0;
	float fb4;
};

extern float AITimer_fTimer;

void AIProcess_SetCombatDelayTimer(Object* apThis, float afArg1)
{
	float v0 = AITimer_fTimer;
	apThis->fb4 = afArg1;
	apThis->fb0 = v0;
}
}   // namespace f4m_140e2a520

// @f4 0x140e2a530
// AIProcess::CheckCombatDelayTimer   aiprocess.cpp:1489
namespace f4m_140e2a540 {
extern "C" {
    extern float AITimer_fTimer;
}

struct Target_140e2a540 {
    uint8_t unk00[0xb0];
    float value;
    float threshold;
};

extern "C" bool AIProcess_CheckCombatDelayTimer(Target_140e2a540* self)
{
    float base = AITimer_fTimer;
    float diff = base - self->value;
    return diff >= self->threshold;
}
}   // namespace f4m_140e2a540

// @f4 0x140e2a560
// AIProcess::IsPackageDone   aiprocess.cpp:1495
namespace f4m_140e2a570 {
struct Info_140e2a570 {
    char pad00[0xc0];
    int row;                    // 0xc0
};

extern int* Procedure_Action[];

struct Owner_140e2a570 {
    char pad00[0x20];
    Info_140e2a570* info;       // 0x20
    char pad28[0xc];
    int column;                 // 0x34

    bool AIProcess_IsPackageDone();
};

Info_140e2a570* AIProcess_GetRunOncePackage(Owner_140e2a570* self) throw();
int AIProcess_GetRunOnceProcedureIndex(Owner_140e2a570* self) throw();

bool Owner_140e2a570::AIProcess_IsPackageDone()
{
    Info_140e2a570* current = AIProcess_GetRunOncePackage(this);
    if (!current)
        current = info;
    bool result = false;
    if (current) {
        int row = current->row;
        int col;
        if (AIProcess_GetRunOncePackage(this))
            col = AIProcess_GetRunOnceProcedureIndex(this);
        else
            col = column;
        if (Procedure_Action[row][col] == 0x37)
            result = true;
    }
    else
        result = true;
    return result;
}
}   // namespace f4m_140e2a570

// @f4 0x140e2a5e0
// AIProcess::SetCurrentPackage   aiprocess.cpp:1502
namespace f4m_140e2a5f0 {
uint64_t TESPackage_ComputeInitialTarget(uint64_t, uint64_t);
void ActorPackage_InitFromPackage(uint64_t, uint64_t, uint64_t, uint64_t);
void ExtraDataList_RemovePackageStartLocation(uint64_t);
void AIProcess_SetSandboxLocation(uint64_t, uint64_t);
void CombatController_UpdatePackageData(uint64_t, uint64_t);

void AIProcess_SetCurrentPackage(int64_t argument1,int64_t argument2,int64_t argument3)

{
  uint64_t value1;
  
  value1 = 0;
  if (argument2 != 0) {
    value1 = TESPackage_ComputeInitialTarget((uint64_t)(argument2),(uint64_t)(argument3));
  }
  ActorPackage_InitFromPackage((uint64_t)(argument1 + 0x18),(uint64_t)(argument2),(uint64_t)(value1),(uint64_t)(argument3));
  ExtraDataList_RemovePackageStartLocation((uint64_t)(*(uint64_t *)(argument3 + 0x100)));
  AIProcess_SetSandboxLocation((uint64_t)(argument1),(uint64_t)(0));
  if (*(int64_t *)(argument3 + 0x328) != 0) {
    CombatController_UpdatePackageData((uint64_t)(*(int64_t *)(argument3 + 0x328)),(uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_140e2a5f0

// @f4 0x140e2a660
// AIProcess::ClearCurrentPackage   aiprocess.cpp:1518
namespace f4m_140e2a670 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void ActorPackage_Clear(void*);

void AIProcess_ClearCurrentPackage(Object* apArg1)
{
    ActorPackage_Clear(&apArg1->m18);
}
}   // namespace f4m_140e2a670

// @f4 0x140e2a670
// AIProcess::SetCurrentProcedureIndex   aiprocess.cpp:1524
namespace f4m_140e2a680 {
// Stand-in view of the object whose dword at 0x34 this stores.
struct HolderFields34
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t value34;
};

// Stores the value at 0x34.
void AIProcess_SetCurrentProcedureIndex(HolderFields34* holder, uint32_t value)
{
    holder->value34 = value;
}
}   // namespace f4m_140e2a680

// @f4 0x140e2a680
// AIProcess::GetCurrentProcedureIndex   aiprocess.cpp:1530
namespace f4m_140e2a690 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
int AIProcess_GetCurrentProcedureIndex(const UnknownRecord* record)
{
    return record->unk34;
}
}   // namespace f4m_140e2a690

// @f4 0x140e2a690
// AIProcess::AddToCurrentProcedureIndex   aiprocess.cpp:1536
namespace f4m_140e2a6a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
void AIProcess_AddToCurrentProcedureIndex(UnknownRecord* record, int value)
{
    record->unk34 += value;
}
}   // namespace f4m_140e2a6a0

// @f4 0x140e2a6a0
// AIProcess::GetInstanceDataThatIsRunning   aiprocess.cpp:1548
namespace f4m_140e2a6b0 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
};

unsigned __int64 AIProcess_GetRunOncePackage_2();
unsigned __int64 AIProcess_GetRunOncePackageInstanceData(Object*);

unsigned __int64 AIProcess_GetInstanceDataThatIsRunning(Object* apThis)
{
	unsigned __int64 r0 = AIProcess_GetRunOncePackage_2();
	if (r0)
	{
	return AIProcess_GetRunOncePackageInstanceData(apThis);

	}
	return apThis->u28;
}
}   // namespace f4m_140e2a6b0

// @f4 0x140e2a6d0
// AIProcess::GetPackageThatIsRunning   aiprocess.cpp:1554
namespace f4m_140e2a6e0 {
extern "C" {
    void* AIProcess_GetRunOncePackage(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    void* unk_field_3;
};

void* AIProcess_GetPackageThatIsRunning(TargetObject* self) {
    void* result = AIProcess_GetRunOncePackage(self);
    if (result == nullptr) {
        result = *(void**)((uint8_t*)self + 0x20);
    }
    return result;
}
}   // namespace f4m_140e2a6e0

// @f4 0x140e2a700
// AIProcess::GetPackageThatIsRunning   aiprocess.cpp:1561
namespace f4m_140e2a710 {
extern "C" {
    void* AIProcess_GetRunOncePackage_2(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    void* unk_field_3;
};

void* AIProcess_GetPackageThatIsRunning_2(TargetObject* self) {
    void* result = AIProcess_GetRunOncePackage_2(self);
    if (result == nullptr) {
        result = *(void**)((uint8_t*)self + 0x20);
    }
    return result;
}
}   // namespace f4m_140e2a710

// @f4 0x140e2a730
// AIProcess::GetProcedureIndexRunning   aiprocess.cpp:1588
namespace f4m_140e2a740 {
struct Object;

struct Object
{
	char pad00[0x34];
	unsigned int u34;
};

unsigned __int64 AIProcess_GetRunOncePackage();
unsigned int AIProcess_GetRunOnceProcedureIndex(Object*);

unsigned int AIProcess_GetProcedureIndexRunning(Object* apThis)
{
	unsigned __int64 r0 = AIProcess_GetRunOncePackage();
	if (r0)
	{
	return AIProcess_GetRunOnceProcedureIndex(apThis);

	}
	return apThis->u34;
}
}   // namespace f4m_140e2a740

// @f4 0x140e2a7f0
// AIProcess::AddToProcedureIndexRunning   aiprocess.cpp:1615
namespace f4m_140e2a800 {
class AIProcess;
class Actor;
enum PACKAGE_PROCEDURE_TYPE {};
class Procedure;
enum SCENE_ACTION_TYPE {};
class TESObjectREFR;
class TESPackage;
class AIProcess {
public:
    void SetProcedureIndexRunning(int);
    void AddToProcedureIndexRunning(Actor * apActor, int ainumb);
    TESPackage * GetCommandPackage() const;
    void PackageDone(Actor *, TESPackage *);
private:
    void SetAnimationActiveFlag(bool);
public:
    int GetRunOnceProcedureIndex() const;
};
class Procedure {
public:
    static int GetProcedureCount(PACKAGE_PROCEDURE_TYPE);
};
class TESObjectREFR {
public:
    void SetCurrentSceneActionComplete(SCENE_ACTION_TYPE);
};
class TESPackage {
public:
    bool IsScriptPackage();
    bool IsInterruptPackage();
};

extern uint8_t* Procedure_Action;

int64_t AIProcess_GetRunOncePackage(uint8_t *);
uint64_t AIProcess_GetRunOncePackage_2(uint8_t *);

uint8_t AIProcess_AddToRunOnceProcedureIndex(uint8_t *, int);

// src: PC_PDB_2019 0x140e2a800
void AIProcess::AddToProcedureIndexRunning(Actor * apActor, int ainumb)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apActor;
    bool v1;
    int v2;
    int v3;
    uint8_t *this_00;
    int64_t v4;
    uint8_t *v5;

    this_00 = (uint8_t *)AIProcess_GetRunOncePackage_2(self);
    if (this_00 == (uint8_t *)0x0) {
        this_00 = *(uint8_t **)(self + 0x20);
    }
    if (*(int64_t *)(self + 8) != 0) {
        ((AIProcess *)(self))->SetAnimationActiveFlag(false);
    }
    v4 = AIProcess_GetRunOncePackage_2(self);
    if (v4 != 0) {
        AIProcess_AddToRunOnceProcedureIndex(self,ainumb);
    }
    else {
        *(int *)(self + 0x34) = *(int *)(self + 0x34) + ainumb;
    }
    v4 = AIProcess_GetRunOncePackage(self);
    if (v4 != 0) {
        v2 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
    }
    else {
        v2 = *(int *)(self + 0x34);
    }
    if (v2 < 0) {
        ((AIProcess *)(self))->SetProcedureIndexRunning(0);
    }
    if (this_00 != (uint8_t *)0x0) {
        v2 = Procedure::GetProcedureCount((PACKAGE_PROCEDURE_TYPE)(*(uint32_t *)(this_00 + 0xc0)));
        v4 = AIProcess_GetRunOncePackage(self);
        if (v4 != 0) {
            v3 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
        }
        else {
            v3 = *(int *)(self + 0x34);
        }
        if (v3 >= v2) {
            ((AIProcess *)(self))->SetProcedureIndexRunning(v2 + -1);
        }
        v2 = *(int *)(this_00 + 0xc0);
        v4 = AIProcess_GetRunOncePackage(self);
        if (v4 != 0) {
            v3 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
        }
        else {
            v3 = *(int *)(self + 0x34);
        }
        if (*(int *)((&Procedure_Action)[v2] + (int64_t)v3 * 4) == 0x37) {
            v1 = ((TESPackage *)(this_00))->IsScriptPackage();
            if (v1) {
                ((TESObjectREFR *)((uint8_t *)a1))->SetCurrentSceneActionComplete((SCENE_ACTION_TYPE)(1));
            }
            v5 = ((uint8_t *)(((AIProcess *)(self))->GetCommandPackage()));
            if (this_00 != v5) {
                if (((uint8_t)self[0xde] & 0x20) != 0) {
                    return;
                }
                v1 = ((TESPackage *)(this_00))->IsInterruptPackage();
                if (v1) {
                    return;
                }
            }
            ((AIProcess *)(self))->PackageDone((Actor *)(a1), (TESPackage *)(this_00));
            self[0xde] = (uint8_t)((uint8_t)self[0xde] | 0x20);
        }
    }
    return;
}
}   // namespace f4m_140e2a800

// @f4 0x140e2a960
// AIProcess::GetProcedureThatIsRunning   aiprocess.cpp:1569
namespace f4m_140e2a970 {
struct Info_140e2a970 {
    char pad[0xc0];
    int row;
};

struct Obj_140e2a970 {
    char pad0[0x20];
    Info_140e2a970* info;
    char pad1[0x34 - 0x28];
    int col;
};

extern int* Procedure_Action[];

Info_140e2a970* AIProcess_GetRunOncePackage(Obj_140e2a970* self);
int AIProcess_GetRunOnceProcedureIndex(Obj_140e2a970* self);

int AIProcess_GetProcedureThatIsRunning(Obj_140e2a970* self)
{
    Info_140e2a970* info = AIProcess_GetRunOncePackage(self);
    if (!info) info = self->info;
    int result = -1;
    if (info) {
        int row = info->row;
        int col = AIProcess_GetRunOncePackage(self) ? AIProcess_GetRunOnceProcedureIndex(self) : self->col;
        result = Procedure_Action[row][col];
    }
    return result;
}
}   // namespace f4m_140e2a970

// @f4 0x140e2a9d0
// AIProcess::ProcessFollow   aiprocess.cpp:1651
namespace f4m_140e2a9e0 {
struct LinkNode {
    uint64_t unk00;
    uint64_t next;
    uint64_t owner;
};

extern "C" void AIProcess_ProcessFollow_High(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d, bool flag);
extern "C" void AIProcess_ProcessFollow_MiddleHigh(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d);
extern "C" void AIProcess_ProcessFollow_Low(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d);

void AIProcess_ProcessFollow(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d, bool flag) {
    if (a->owner != 0) {
        AIProcess_ProcessFollow_High(a, b, c, d, flag);
        return;
    }
    if (a->next != 0) {
        AIProcess_ProcessFollow_MiddleHigh(a, b, c, d);
        return;
    }
    AIProcess_ProcessFollow_Low(a, b, c, d);
}
}   // namespace f4m_140e2a9e0

// @f4 0x140e2aa00
// AIProcess::ProcessPursue   aiprocess.cpp:1662
namespace f4m_140e2aa10 {
// Reasoned: two paths depending on whether the object at 0x08 is set.
struct FUN_140e2aa10_Owner
{
    void AIProcess_ProcessPursue_MiddleHigh();
    void AIProcess_ProcessPursue_Low();
    void AIProcess_ProcessPursue();

    uint64_t unk00;
    void*    object; // 0x08
};

void FUN_140e2aa10_Owner::AIProcess_ProcessPursue()
{
    if (object)
        AIProcess_ProcessPursue_MiddleHigh();
    else
        AIProcess_ProcessPursue_Low();
}
}   // namespace f4m_140e2aa10

// @f4 0x140e2aa20
// AIProcess::ProcessFlee   aiprocess.cpp:1671
namespace f4m_140e2aa30 {
struct Object;
class Type1_20;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x8];
	Type1_20* p20;
};

class Type1_20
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
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual unsigned char V74(unsigned __int64, unsigned int, float, unsigned char);
};

void AIProcess_ProcessFlee_High();
void AIProcess_ProcessFlee_MiddleHigh();
void Actor_EndInterruptPackage(unsigned __int64, unsigned int);

void AIProcess_ProcessFlee(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis->u10)
	{
	AIProcess_ProcessFlee_High();
	return;
	}
	if (apThis->u8)
	{
	AIProcess_ProcessFlee_MiddleHigh();
	return;
	}
	unsigned char r2 = apThis->p20->V74(auiArg1, 0, -1.0f, 0);
	if ((unsigned char)r2)
	{
	Actor_EndInterruptPackage(auiArg1, 0);
	return;
	}
}
}   // namespace f4m_140e2aa30

// @f4 0x140e2aa90
// AIProcess::ProcessGreet   aiprocess.cpp:1697
namespace f4m_140e2aaa0 {
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 1023))
      DeleteThis();
  }
};
class BGSLocation;
class NiPoint3;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  virtual void UpdateSoundCallBack(bool);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class TESTopicInfo;
class DialogueResponse;
class BGSSoundOutput;
class BGSSoundCategory;
class TESQuest;
class TESTopic;
enum TOPIC_INFO_RESULT_SCRIPT { BeginScript, EndScript };
class DialogueItem {
public:
  struct Responses : BSTArrayHeapAllocator, BSTArrayBase {
  } lResponses;
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
  TESQuest *pQuest;
  TESObjectREFR *pSpeaker;
  unsigned CurrentResponse;
  bool bEndResponse, bCanSkip, bSubtitle;
  DialogueItem();
  DialogueItem(DialogueItem &&);
  ~DialogueItem();
  bool FirstResponse();
  DialogueResponse *GetCurrentResponse() const;
  void RunResult(TOPIC_INFO_RESULT_SCRIPT, bool);
  void RunStartSceneOnEndResult();
};
class TESTopic : public TESForm {
public:
  bool InitDialogueItem(DialogueItem &, TESObjectREFR *, TESObjectREFR *,
                        TESTopicInfo *, TESTopic *,
                        BSSimpleList<DialogueItem *> *);
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x37c - sizeof(TESObjectREFR)];
  ObjectRefHandle hDialogueItemTarget;
  char dialogueState[0x440 - 0x380];
  unsigned uiMoreFlags;
  static void SayToCallBack(void *, bool);
  static void DialogueConversationCallBack(void *, bool);
};
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
public:
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  char processState[0xd0 - 0x18];
  unsigned CurrentSpeakingTopicID;
  bool IsPCapLineFired() const;
  bool ProcessGreet(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                    bool) throw();

private:
  bool ProcessGreet_High(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                         bool);
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
extern unsigned BSUntypedPointerHandle_hNull;
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *, TESTopic *);
extern void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR *, DialogueItem *, BGSSoundOutput *,
                          BGSSoundCategory *);
// src: PC_PDB_2019 0x140e2aaa0
bool AIProcess::ProcessGreet(Actor *apActor, TESTopic *apGreetTopic,
                             TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                             bool abStop, bool abQue,
                             bool abSayCallBack) throw() {
  bool result = true;
  if (apGreetTopic || apGreetTopicInfo)
    apActor->uiMoreFlags &= ~0x40u;
  if (pHigh) {
    if (IsPCapLineFired())
      result = ProcessGreet_High(apActor, apGreetTopic, apGreetTopicInfo,
                                 abForceSub, abStop, abQue, abSayCallBack);
  } else {
    MemoryContextScope context(0x72);
    ObjectRefHandle targetHandle(apActor->hDialogueItemTarget);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(targetHandle, spref);
    NiPointer<Actor> spdiatarget;
    if (spref)
      spdiatarget.Set(spref->cFormType == 0x41 ? static_cast<Actor *>(spref.ptr)
                                               : 0);
    if (apGreetTopic) {
      DialogueItem voice;
      CurrentSpeakingTopicID = apGreetTopic->iFormID;
      if (apGreetTopic->InitDialogueItem(voice, apActor, spdiatarget.ptr,
                                         apGreetTopicInfo, 0, 0)) {
        voice.FirstResponse();
        if (voice.GetCurrentResponse()) {
          voice.RunResult(BeginScript, false);
          if (abSayCallBack) {
            TESObjectREFR_SetSayToTopic(apActor, apGreetTopic);
            TESObjectREFR_SetSayToTopicInfo(apActor,
                          new DialogueItem(static_cast<DialogueItem &&>(voice)),
                          0, 0);
            Actor::SayToCallBack(
                reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)),
                true);
          } else {
            voice.RunResult(EndScript, false);
            voice.RunStartSceneOnEndResult();
            apActor->hDialogueItemTarget.value = BSUntypedPointerHandle_hNull;
          }
        }
      } else
        result = false;
    }
    Actor::DialogueConversationCallBack(
        reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)), true);
    apActor->UpdateSoundCallBack(true);
  }
  return result;
}
}   // namespace f4m_140e2aaa0

// @f4 0x140e2ad70
// AIProcess::ProcessTravel   aiprocess.cpp:1683
namespace f4m_140e2ad80 {
struct FUN_140e2ad80_Object;
void AIProcess_ProcessTravel_High(FUN_140e2ad80_Object* object, void* a, void* b, void* c, void* e, bool d);
void AIProcess_ProcessTravel_MiddleHigh(FUN_140e2ad80_Object* object, void* a, void* b, void* c, void* e);

// Reasoned: dispatches to the handler for whichever part (0x10, else 0x08) exists.
struct FUN_140e2ad80_Object
{
    void AIProcess_ProcessTravel(void* a, void* b, void* c, void* e, bool d);

    uint64_t unk00;
    void*    second; // 0x08
    void*    first;  // 0x10
};

void FUN_140e2ad80_Object::AIProcess_ProcessTravel(void* a, void* b, void* c, void* e, bool d)
{
    if (first)
        AIProcess_ProcessTravel_High(this, a, b, c, e, d);
    else if (second)
        AIProcess_ProcessTravel_MiddleHigh(this, a, b, c, e);
}
}   // namespace f4m_140e2ad80

// @f4 0x140e2ada0
// AIProcess::GetAlert   aiprocess.cpp:1867
namespace f4m_140e2adb0 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t AIProcess_GetAlert() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::AIProcess_GetAlert() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_140e2adb0

// @f4 0x140e2adc0
// AIProcess::SetAlert   aiprocess.cpp:1873
namespace f4m_140e2add0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask8(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x8;
    } else {
        fields[222] &= ~0x8;
    }
}
}   // namespace f4m_140e2add0

// @f4 0x140e2ade0
// AIProcess::GetPackageIdleDone   aiprocess.cpp:1861
namespace f4m_140e2adf0 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t AIProcess_GetPackageIdleDone() const;
};

// The 1-bit field at bit 6.
uint32_t Flags::AIProcess_GetPackageIdleDone() const
{
    return (bits >> 6) & 1;
}
}   // namespace f4m_140e2adf0

// @f4 0x140e2ae00
// AIProcess::ClearAcquireList   aiprocess.cpp:2052
namespace f4m_140e2ae10 {
struct MemoryManager {
  void MemoryManager_UpdateInitState(unsigned *);
  void Deallocate(void *, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
inline void FreeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  DAT_1438cc980.Deallocate(object, false);
}
struct Record_140080790 {
  long refs;
};
void ClearEmbeddedList(Record_140080790 *);
struct ObjectstoAcquire {
  unsigned handle;
  char state[20];
  Record_140080790 *records;
  ~ObjectstoAcquire() {
    Record_140080790 *old = records;
    if (old && !_InterlockedDecrement(&old->refs)) {
      ClearEmbeddedList(old);
      FreeStorage(old);
    }
  }
  static void operator delete(void *p) { FreeStorage(p); }
};
void BSSimpleList_RemoveAll(BSSimpleList<ObjectstoAcquire *> *, void *, void *);
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  BSSimpleList_RemoveAll(node, 0, 0);
  FreeStorage(node);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
template <class T> __forceinline void RemoveItem(BSSimpleList<T> *head, const T &item) {
  BSSimpleList<T> *node = 0, *predecessor = 0;
  if (head->m_pkNext || head->m_item) {
    node = head;
    predecessor = head;
  }
  for (; node; node = node->m_pkNext) {
    if (node->m_item == item)
      break;
    predecessor = node;
  }
  if (node) {
    if (node == head) {
      RemoveHead(head);
    } else {
      predecessor->m_pkNext = node->m_pkNext;
      ReleaseNode(node);
    }
  }
}
class AIProcess {
public:
  char processState[0x68];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  void ClearAcquireList();
};
// src: PC_PDB_2019 0x140e2ae10
void AIProcess::ClearAcquireList() {
  typedef BSSimpleList<ObjectstoAcquire *> AcquireList;
  AcquireList *head = &ObjectList;
  while (head->m_pkNext || head->m_item) {
    ObjectstoAcquire *item = head->m_item;
    if (item) {
      delete item;
      RemoveItem(&ObjectList, item);
    }
  }
}
}   // namespace f4m_140e2ae10

// @f4 0x140e2afc0
// AIProcess::IsAFollower   aiprocess.cpp:2075
namespace f4m_140e2afd0 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t AIProcess_IsAFollower() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::AIProcess_IsAFollower() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_140e2afd0

// @f4 0x140e2afe0
// AIProcess::SetFollower   aiprocess.cpp:2081
namespace f4m_140e2aff0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask10(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x10;
    } else {
        fields[222] &= ~0x10;
    }
}
}   // namespace f4m_140e2aff0

// @f4 0x140e2b3f0
// AIProcess::ClearObjectFromAcquireList   aiprocess.cpp:2089
namespace f4m_140e2b400 {
struct MemoryManager {
  void MemoryManager_UpdateInitState(unsigned *);
  void Deallocate(void *, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00, BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(unsigned *, TESObjectREFR *);
inline void FreeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  DAT_1438cc980.Deallocate(object, false);
}
struct Record_140080790 {
  long refs;
};
void ClearEmbeddedList(Record_140080790 *);
struct ObjectstoAcquire {
  unsigned handle;
  char state[20];
  Record_140080790 *records;
  ~ObjectstoAcquire() {
    Record_140080790 *old = records;
    if (old && !_InterlockedDecrement(&old->refs)) {
      ClearEmbeddedList(old);
      FreeStorage(old);
    }
  }
  static void operator delete(void *p) { FreeStorage(p); }
};
void ObjectstoAcquire_scalar_deleting_destructor(ObjectstoAcquire *, unsigned);
void BSSimpleList_RemoveAll(BSSimpleList<ObjectstoAcquire *> *, void *, void *);
void BSSimpleList_dtor(BSSimpleList<TESObjectREFR *> *);
inline void ClearNode(BSSimpleList<ObjectstoAcquire *> *node) {
  BSSimpleList_RemoveAll(node, 0, 0);
}
inline void ClearNode(BSSimpleList<TESObjectREFR *> *node) {
  BSSimpleList_dtor(node);
}
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  ClearNode(node);
  FreeStorage(node);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
class AIProcess {
public:
  char processState[0x68];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  BSSimpleList<TESObjectREFR *> GenericLocationsList;
  ObjectstoAcquire *pAcquireObject, *pSavedAcquireObject;
  void ClearObjectFromAcquireList(TESObjectREFR *apRef);
};
// src: PC_PDB_2019 0x140e2b400
void AIProcess::ClearObjectFromAcquireList(TESObjectREFR *apRef) {
  unsigned ahRef;
  if (apRef && !(apRef->m_uiRefCount & 0x3ff))
    ahRef = BSUntypedPointerHandle_hNull;
  else
    BSPointerHandleManagerInterface_CreateHandle(&ahRef, apRef);
  if (pAcquireObject && pAcquireObject->handle == ahRef) {
    ObjectstoAcquire_scalar_deleting_destructor(pAcquireObject, 1);
    pAcquireObject = 0;
  }
  if (pSavedAcquireObject && pSavedAcquireObject->handle == ahRef) {
    ObjectstoAcquire_scalar_deleting_destructor(pSavedAcquireObject, 1);
    pSavedAcquireObject = 0;
  }
  typedef BSSimpleList<ObjectstoAcquire *> AcquireList;
  typedef BSSimpleList<TESObjectREFR *> LocationList;
  AcquireList *it = &ObjectList;
  while (it && it->m_item) {
    ObjectstoAcquire *item = it->m_item;
    it = it->m_pkNext;
    if (item->handle == ahRef) {
      AcquireList *head = &ObjectList;

      AcquireList *node = 0, *predecessor = 0;
      if (head->m_pkNext || head->m_item) {
        node = &ObjectList;
        predecessor = head;
      }
      for (; node; node = node->m_pkNext) {
        if (node->m_item == item)
          break;
        predecessor = node;
      }
      if (node) {
        if (node == head) {
          RemoveHead(head);
        } else {
          predecessor->m_pkNext = node->m_pkNext;
          ReleaseNode(node);
        }
      }
      delete item;
    }
  }
  LocationList *node = &GenericLocationsList, *previous = 0;
  while (node && node->m_item) {
    if (node->m_item == apRef) {
      if (previous) {
        LocationList *head = previous;
        TESObjectREFR *value = node->m_item;
        if (head->m_pkNext || head->m_item) {
          LocationList *node = head;
          LocationList *predecessor = node;
          for (; node; node = node->m_pkNext) {
            if (node->m_item == value) {
              if (node == head) {
                RemoveHead(head);
              } else {
                predecessor->m_pkNext = node->m_pkNext;
                ReleaseNode(node);
              }
              break;
            }
            predecessor = node;
          }
        }
        node = previous->m_pkNext;
      } else
        RemoveHead(node);
    } else {
      previous = node;
      node = node->m_pkNext;
    }
  }
}
}   // namespace f4m_140e2b400

// @f4 0x140e2b7a0
// AIProcess::SetSpeakingTopic   aiprocess.cpp:1419
namespace f4m_140e2b7b0 {
struct TargetStruct_140e2b7b0
{
    uint8_t unk00[0xd0];
    uint32_t unk0d0;
};

struct SourceStruct_140e2b7b0
{
    uint8_t unk00[0x14];
    uint32_t unk014;
};

extern "C" void AIProcess_SetSpeakingTopic(TargetStruct_140e2b7b0* self, SourceStruct_140e2b7b0* src)
{
    if (src == nullptr)
    {
        self->unk0d0 = 0;
    }
    else
    {
        self->unk0d0 = src->unk014;
    }
}
}   // namespace f4m_140e2b7b0

// @f4 0x140e2b7c0
// AIProcess::GetSpeakingTopic   aiprocess.cpp:1406
namespace f4m_140e2b7d0 {
void* TESForm_GetFormByNumericID(uint32_t id); // looks an object up by id

// Reasoned: the object for the id at 0xd0, or NULL.
struct FUN_140e2b7d0_Owner
{
    void* AIProcess_GetSpeakingTopic() const;

    uint8_t  unk00[0xd0];
    uint32_t id; // 0xd0
};

void* FUN_140e2b7d0_Owner::AIProcess_GetSpeakingTopic() const
{
    return id ? TESForm_GetFormByNumericID(id) : NULL;
}
}   // namespace f4m_140e2b7d0

// @f4 0x140e2b7e0
// AIProcess::MoveRider   aiprocess.cpp:2215
namespace f4m_140e2b7f0 {
// Applies the update to the object.  src: reasoned name
extern "C" void TESObjectREFR_ForEachInteraction(void* aObject, void** aSlot);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
    void* m_p8;  // 0x08
};

// The target's flags.  src: reasoned name
struct TargetFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;  // bit 1
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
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

// The target object.  src: reasoned name
struct Target
{
    char pad000[0x43c];
    TargetFlags m_flags;  // 0x43c
};

// Applies the update when the owner is free and the target is eligible.
// src: reasoned name
void AIProcess_MoveRider(Self* self, Target* a2)
{
    if (self->m_p8 != NULL)
        return;

    if (a2 == NULL)
        return;

    bool flag = a2->m_flags.b1;
    if (!flag)
        return;

    TESObjectREFR_ForEachInteraction(a2, (void**)&a2);
}
}   // namespace f4m_140e2b7f0

// @f4 0x140e2b820
// AIProcess::IsTargetActivated   aiprocess.cpp:2238
namespace f4m_140e2b830 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAtDEBy1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[222]) & 0x1;
}
}   // namespace f4m_140e2b830

// @f4 0x140e2b840
// AIProcess::SetTargetActivated   aiprocess.cpp:2244
namespace f4m_140e2b850 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x1;
    } else {
        fields[222] &= ~0x1;
    }
}
}   // namespace f4m_140e2b850

// @f4 0x140e2b860
// AIProcess::GetGenericLocation   aiprocess.cpp:2251
namespace f4m_140e2b870 {
// AIProcess_GetGenericLocation: returns the 32-bit handle at +0xC0 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2b870 {
    Handle_140e2b870(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2b870 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t handle;  // C0

    Handle_140e2b870 AIProcess_GetGenericLocation();
};

Handle_140e2b870 Object_140e2b870::AIProcess_GetGenericLocation()
{
    return Handle_140e2b870(handle);
}
}   // namespace f4m_140e2b870

// @f4 0x140e2b880
// AIProcess::SetGenericLocation   aiprocess.cpp:2258
namespace f4m_140e2b890 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(Handle* handle, Target* target);

// An object holding a handle at +0xc0.  src: reasoned name
struct HandleHolder {
    char unknown000[0xc0];
    Handle handle;

    void AIProcess_SetGenericLocation(Target* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void HandleHolder::AIProcess_SetGenericLocation(Target* target)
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
}   // namespace f4m_140e2b890

// @f4 0x140e2b8d0
// AIProcess::GetSecondGenericLocation   aiprocess.cpp:2264
namespace f4m_140e2b8e0 {
// AIProcess_GetSecondGenericLocation: returns the 32-bit handle at +0xC4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2b8e0 {
    Handle_140e2b8e0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2b8e0 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t unkC0;  // C0
    uint32_t handle;  // C4

    Handle_140e2b8e0 AIProcess_GetSecondGenericLocation();
};

Handle_140e2b8e0 Object_140e2b8e0::AIProcess_GetSecondGenericLocation()
{
    return Handle_140e2b8e0(handle);
}
}   // namespace f4m_140e2b8e0

// @f4 0x140e2b8f0
// AIProcess::SetSecondGenericLocation   aiprocess.cpp:2271
namespace f4m_140e2b900 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(Handle* handle, Target* target);

// An object holding a handle at +0xc4.  src: reasoned name
struct HandleHolder {
    char unknown000[0xc4];
    Handle handle;

    void AIProcess_SetSecondGenericLocation(Target* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void HandleHolder::AIProcess_SetSecondGenericLocation(Target* target)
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
}   // namespace f4m_140e2b900

// @f4 0x140e2b940
// AIProcess::CalculateIgnoreCombatState   aiprocess.cpp:2279
namespace f4m_140e2b950 {
// src: PC_PDB_2019 0x140e2b950

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct ActorPackageData;
struct ActorValueInfo;
struct CachedValues;
struct ObjectstoAcquire;
struct TESBoundObject;
struct BGSListForm;
struct TESObjectREFR;
struct TESForm;
struct CombatController;
class TESPackage;
struct Actor;

// src: PDB 1.10.155
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned __int8 ucMaxSpeed;
    unsigned __int16 iFOBehaviorFlags;
    unsigned __int16 iPackageSpecificFlags;
};

// src: PDB 1.10.155
struct ActorPackage
{
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    int hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned __int16 iModifiedInterruptFlag;
    unsigned __int8 ucActorPackageFlags;
    unsigned __int8 ucPreferredSpeed;
};

// src: PDB 1.10.155 (only the members this function touches)
struct ActorValue
{
    ActorValueInfo* pValues[79];
    ActorValueInfo* pWAITING_FOR_PLAYER;
};

// src: PDB 1.10.155 (only the members this function touches)
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    unsigned char pad_48[0x99];
    bool bIgnoringCombat;

    void CalculateIgnoreCombatState(Actor* apActor, TESPackage* apPack);
};

// The value owner reached through the actor at offset 0x58.
struct ActorValueOwner
{
    virtual void Unk_00();
    virtual float GetActorValue(ActorValueInfo* apActorValue);
};

// src: PDB 1.10.155 (only the members this function touches)
struct Actor
{
    unsigned char pad_00[0x58];
    ActorValueOwner ValueOwner;
    unsigned char pad_60[0x328 - 0x60];
    CombatController* pCombatController;
};

// src: PDB 1.10.155
struct TESForm
{
    unsigned char pad_00[0x20];
};

class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;
};

extern ActorValue* BSTSingletonImplicit_QInstance();
extern void CombatController_PauseCombat(CombatController* apController);
extern void CombatController_UnPauseCombat(CombatController* apController);
extern bool Actor_PerformAction(Actor* apActor, unsigned int uiAction, TESObjectREFR* apTarget);
extern TESPackage* AIProcess_GetCommandPackage(AIProcess* apProcess);

void AIProcess::CalculateIgnoreCombatState(Actor* apActor, TESPackage* apPack)
{
    if (apActor == nullptr)
        return;

    bool bIgnoringCombat = this->bIgnoringCombat;
    bool bIgnoreCombat;
    ActorPackage* pCurrentPackage;
    if (this->CurrentPackage.pPackage != nullptr && (pCurrentPackage = &this->CurrentPackage) != nullptr)
    {
        bIgnoreCombat = (pCurrentPackage->iModifiedPackageFlag >> 20) & 1;
    }
    else if (apPack != nullptr)
    {
        bIgnoreCombat = (apPack->PackData.iPackFlags >> 20) & 1;
    }
    else
    {
        bIgnoreCombat = false;
    }

    if (!bIgnoreCombat && AIProcess_GetCommandPackage(this) != nullptr)
    {
        TESPackage* pPackage = this->CurrentPackage.pPackage;
        if (AIProcess_GetCommandPackage(this) == pPackage)
            bIgnoreCombat = (AIProcess_GetCommandPackage(this)->PackData.iPackFlags >> 20) & 1;
    }

    ActorValue* pActorValue = BSTSingletonImplicit_QInstance();
    if (apActor->ValueOwner.GetActorValue(pActorValue->pWAITING_FOR_PLAYER) > 0.0f || bIgnoreCombat)
    {
        if (!bIgnoringCombat)
        {
            this->bIgnoringCombat = true;
            if (apActor->pCombatController != nullptr)
            {
                CombatController_PauseCombat(apActor->pCombatController);
                Actor_PerformAction(apActor, 0x95, nullptr);
            }
        }
    }
    else if (bIgnoringCombat)
    {
        this->bIgnoringCombat = false;
        if (apActor->pCombatController != nullptr)
        {
            CombatController_UnPauseCombat(apActor->pCombatController);
            Actor_PerformAction(apActor, 0x96, nullptr);
        }
    }
}
}   // namespace f4m_140e2b950

// @f4 0x140e2ba70
// AIProcess::IsPackageDoneOnce   aiprocess.cpp:2322
namespace f4m_140e2ba80 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t AIProcess_IsPackageDoneOnce() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::AIProcess_IsPackageDoneOnce() const
{
    return (bits >> 5) & 1;
}
}   // namespace f4m_140e2ba80

// @f4 0x140e2ba90
// AIProcess::SetPackageDoneOnce   aiprocess.cpp:2328
namespace f4m_140e2baa0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask20(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x20;
    } else {
        fields[222] &= ~0x20;
    }
}
}   // namespace f4m_140e2baa0

// @f4 0x140e2bab0
// AIProcess::GetDeathTime   aiprocess.cpp:2335
namespace f4m_140e2bac0 {
float AIProcess_GetDeathTime(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace f4m_140e2bac0

// @f4 0x140e2bac0
// AIProcess::SetDeathTime   aiprocess.cpp:2341
namespace f4m_140e2bad0 {
struct Self140e2bad0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; int f098;
    float value;
};

// src: reasoned - field accessor at offset 0x9c
void AIProcess_SetDeathTime(Self140e2bad0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140e2bad0

// @f4 0x140e2bad0
// AIProcess::GetDeathTimeStamp   aiprocess.cpp:2348
namespace f4m_140e2bae0 {
class Calendar {
public:
    float GetHoursPassedExact() const;
    float GetTimeScale() const;
};
extern Calendar* DAT_1458d0ac0;
extern float AITimer_fTimer;

class AITimeStamp {
public:
    explicit AITimeStamp(float time = -FLT_MAX) : fTimeStamp(time) {}
private:
    float fTimeStamp;
};

class AIProcess {
public:
    AITimeStamp GetDeathTimeStamp() const;
private:
    char pad00[156];
    float fDeathTime;

    AITimeStamp DeathTimeToStamp() const {
        Calendar* calendar = DAT_1458d0ac0;
        float now = AITimer_fTimer;
        float seconds = (calendar->GetHoursPassedExact() - fDeathTime) * 3600.0f;
        return AITimeStamp(now - seconds / calendar->GetTimeScale());
    }
};

// src: PC_PDB_2019 0x140e2bae0
AITimeStamp AIProcess::GetDeathTimeStamp() const {
    // Q14: Construct the computed timestamp in the first arm.
    return !(fDeathTime <= 0.0f) ? DeathTimeToStamp() : AITimeStamp();
}
}   // namespace f4m_140e2bae0

// @f4 0x140e2bf10
// AIProcess::ModTrackedDamage   aiprocess.cpp:2442
namespace f4m_140e2bf20 {
extern uint64_t TESObjectREFR_pPlayerRefr;

void AIProcess_ModTrackedDamage(uint64_t arg1, uint64_t arg2, float arg3)
{
    if (arg2 == 0) {
        return;
    }
    const uint64_t value1 = TESObjectREFR_pPlayerRefr;
    if (arg2 != value1) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(arg1 + 0xa0);
    *reinterpret_cast<float*>(arg1 + 0xa0) = (arg3 + value2);
    return;
}
}   // namespace f4m_140e2bf20

// @f4 0x140e2bf40
// AIProcess::ClearCachedActorValues   aiprocess.cpp:2449
namespace f4m_140e2bf50 {
struct Part;
void CachedValues_ClearCachedActorValues(Part* part);

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    void AIProcess_ClearCachedActorValues();
};

// Hands the part on when there is one.
void Owner::AIProcess_ClearCachedActorValues()
{
    if (part)
        CachedValues_ClearCachedActorValues(part);
}
}   // namespace f4m_140e2bf50

// @f4 0x140e2c3d0
// AIProcess::SetEquippedItem   aiprocess.cpp:2529
namespace f4m_140e2c3e0 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};
class BGSEquipSlot;
class BGSEquipIndex {
public:
    unsigned uiIndex;
};
class TESObjectREFR {
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot*) const;
};
class Actor : public TESObjectREFR {};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance() {
        TBO_InstanceData* instance = spInstanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0) delete instance;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class TESObjectWEAP;
class EquippedItemData : public NiRefObject {};
class EquippedWeaponData : public EquippedItemData {
public:
    char weaponState[0x98];
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    EquippedWeaponData(Actor*, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex);
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object = 0) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* object) {
        if (object != m_pObject) {
            if (object) object->IncRefCount();
            if (m_pObject) m_pObject->DecRefCount();
            m_pObject = object;
        }
        return *this;
    }
};
class EquippedItem {
public:
    EquippedItem(const BGSObjectInstance& item, const BGSEquipSlot* slot, BGSEquipIndex index, EquippedItemData* data)
        : Item(item), pEquipSlot(slot), EquipIndex(index), spData(data) {}
    bool operator>(const EquippedItem& rhs) const { return EquipIndex.uiIndex > rhs.EquipIndex.uiIndex; }
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
    bool Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;

    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

class MiddleHighProcessData {
public:
    char processData[0x288];
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
};
class AIProcess;
extern BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*);
class AIProcess {
public:
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    void NotifyItemEquipped(Actor*, const EquippedItem&);
    void SetEquippedItem(Actor*, const BGSObjectInstance&, const BGSEquipSlot*) throw();
};

// src: PC_PDB_2019 0x140e2c3e0
void AIProcess::SetEquippedItem(Actor* apActor, const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot) throw() {
    MemoryContextScope context(0x70);
    if (pMiddleHigh) {
        BGSEquipIndex equipIndex = apActor->GetEquipIndex(apSlot);
        NiPointer<EquippedItemData> data;
        if (arItem.pObject->cFormType == 0x2b)
            data = new EquippedWeaponData(apActor, static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(arItem), equipIndex);
        EquippedItem insertedItem(arItem, apSlot, equipIndex, data.m_pObject);
        {
            BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(this));
            SortedInsert(pMiddleHigh->EquippedItems, insertedItem);
        }
        NotifyItemEquipped(apActor, insertedItem);
    }
}
}   // namespace f4m_140e2c3e0

// @f4 0x140e2c9f0
// AIProcess::NotifyItemEquipped   aiprocess.cpp:2593
namespace f4m_140e2ca00 {
class NiAVObject { public: char pad[0xa0]; NiPoint3 worldTranslate; };
class BSISoundDescriptor { public: struct ExtraResolutionData; virtual ~BSISoundDescriptor(); };
class TESForm { public: virtual ~TESForm(); char pad08[0x12]; unsigned char formType; };
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class TESAmmo;
class TESBoundObject : public TESForm {};
class TBO_InstanceData { public: virtual ~TBO_InstanceData(); };

class BGSEquipIndex { public: unsigned int uiIndex; };

class TESObjectWEAP : public TESBoundObject {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char pad08[8];
        BGSSoundDescriptorForm* pAttackSound;      // 10
        BGSSoundDescriptorForm* pAttackSound2D;    // 18
        char pad20[8];
        BGSSoundDescriptorForm* pEquipSound;       // 28
        char pad30[0x38];
        TESAmmo* pAmmo;                             // 68
    };
    char padWeap[0x198 - 0x20];
    InstanceData weaponData;                        // 198

    TESAmmo* GetAmmo(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAmmo : weaponData.pAmmo; }
    BGSSoundDescriptorForm* GetAttackSound(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAttackSound : weaponData.pAttackSound; }
    BGSSoundDescriptorForm* GetAttackSound2D(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAttackSound2D : weaponData.pAttackSound2D; }
    BGSSoundDescriptorForm* GetEquipSound(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pEquipSound : weaponData.pEquipSound; }
};

struct BGSObjectInstance {
    TESBoundObject* pObject;
    TBO_InstanceData* pInstanceData;
};

class EquippedItem {
public:
    BGSObjectInstance Item;
    const void* pEquipSlot;
    BGSEquipIndex EquipIndex;
    void* spData;
};

class Actor {
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual NiAVObject* Get3D() const;
};

class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3& arEmitterPosition) const;
    void PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};
class BSAudio : public BSAudioManager {};
extern BSAudio& BSAudioManager_QInstance();
static inline float GetListenerDistance(const NiPoint3& arPosition) { return BSAudioManager_QInstance().GetListenerDistance(arPosition); }

struct ActorInventoryEvent {
    unsigned int eType;
    BGSEquipIndex EquipIndex;
};

class AIProcess;
extern void AIProcess_NotifyInventoryEvent(AIProcess* self, const ActorInventoryEvent& arEvent);
class AIProcess {
public:
    void SetCurrentAmmo(BGSEquipIndex aEquipIndex, TESAmmo* apAmmo);
    void NotifyItemEquipped(Actor* apActor, const EquippedItem& arEquippedItem);
};

// src: PC_PDB_2019 0x140e2ca00
void AIProcess::NotifyItemEquipped(Actor* apActor, const EquippedItem& arEquippedItem)
{
    if (arEquippedItem.Item.pObject->formType == 0x2b) {
        SetCurrentAmmo(arEquippedItem.EquipIndex, static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAmmo(arEquippedItem.Item.pInstanceData));
        float fDistance = apActor->Get3D() ? GetListenerDistance(apActor->Get3D()->worldTranslate) : 0.0f;
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound(arEquippedItem.Item.pInstanceData)) {
            BSAudioManager_QInstance().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound(arEquippedItem.Item.pInstanceData), fDistance, 0x11, 0);
        }
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound2D(arEquippedItem.Item.pInstanceData)) {
            BSAudioManager_QInstance().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound2D(arEquippedItem.Item.pInstanceData), fDistance, 0x12, 0);
        }
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetEquipSound(arEquippedItem.Item.pInstanceData)) {
            BSAudioManager_QInstance().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetEquipSound(arEquippedItem.Item.pInstanceData), fDistance, 0x11, 0);
        }
        ActorInventoryEvent Event;
        Event.eType = 0;
        Event.EquipIndex = arEquippedItem.EquipIndex;
        AIProcess_NotifyInventoryEvent(this, Event);
    }
}
}   // namespace f4m_140e2ca00

// @f4 0x140e2cbd0
// AIProcess::NotifyItemUnequipped   aiprocess.cpp:2618
namespace f4m_140e2cbe0 {
extern "C" void EquippedWeaponData_ReleaseSounds(void* self, int value);
extern "C" void AIProcess_NotifyInventoryEvent(void* self, void* data);

struct Cls_140e2cbe0 {
    uint8_t unk00[0x18];
    uint32_t f18;
    uint8_t unk1c[0x04];
    void* f20;
};

extern "C" void AIProcess_NotifyItemUnequipped(void* self, void* unused, Cls_140e2cbe0* obj)
{
    uint8_t* p = *reinterpret_cast<uint8_t**>(obj);
    if (p[0x1a] == 0x2b) {
        EquippedWeaponData_ReleaseSounds(obj->f20, 0);
        struct {
            uint32_t a;
            uint32_t b;
        } local;
        local.a = 0;
        local.b = obj->f18;
        AIProcess_NotifyInventoryEvent(self, &local);
    }
}
}   // namespace f4m_140e2cbe0

// @f4 0x140e2cc50
// AIProcess::GetEndAlarm   aiprocess.cpp:2665
namespace f4m_140e2cc60 {
// movzx eax, byte ptr [rcx + 0xe2]. // src: reasoned name

unsigned char AIProcess_GetEndAlarm(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xe2);
}
}   // namespace f4m_140e2cc60

// @f4 0x140e2cc60
// AIProcess::SetEndAlarm   aiprocess.cpp:2660
namespace f4m_140e2cc70 {
struct Obj {
    char m_pad[0xe2];
    unsigned char m_value;
};

void AIProcess_SetEndAlarm(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140e2cc70

// @f4 0x140e2cc70
// AIProcess::CanProcessPackage   aiprocess.cpp:2674
namespace f4m_140e2cc80 {
class Actor;
class TESPackage;
class BSFixedString;
class UI;

extern void* DAT_1458d0898;
extern Actor* TESObjectREFR_pPlayerRefr;
extern float DAT_142c48d60;

bool Actor_GetCommandState(Actor* actor);
int TESPackage_QInterruptOverrideType(TESPackage* package);
const BSFixedString& InterfaceStrings_QMultiActivateMenu();
bool UI_GetMenuOpen(UI* ui, const BSFixedString& menu);
void Actor_StopMoving(Actor* actor, float value);
bool Actor_IsInActiveCombat(const Actor* actor);

struct TESPackage140e2cc80
{
    uint8_t pad00[0x24];
    int8_t kind;
};

class AIProcess
{
public:
    bool CanProcessPackage(Actor* apActor, TESPackage* apPackage) const;
};

// src: PC_PDB_2019 0x140e2cc80
bool AIProcess::CanProcessPackage(Actor* apActor, TESPackage* apPackage) const
{
    bool result = true;

    if (apActor != nullptr)
    {
        if (Actor_GetCommandState(apActor))
        {
            UI* ui = (UI*)DAT_1458d0898;
            if (UI_GetMenuOpen(ui, InterfaceStrings_QMultiActivateMenu()))
            {
                Actor_StopMoving(apActor, DAT_142c48d60);
                result = false;
            }
        }

        if (result)
        {
            if (apActor != TESObjectREFR_pPlayerRefr)
            {
                if (Actor_IsInActiveCombat(apActor))
                {
                    if (TESPackage_QInterruptOverrideType(apPackage) != 4)
                    {
                        int kind = (int)((TESPackage140e2cc80*)apPackage)->kind;
                        result = ((kind - 0x1a) == 0) || ((kind - 0x1a) == 0x10);
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_140e2cc80

// @f4 0x140e2cd30
// AIProcess::GetPackedDate   aiprocess.cpp:4635
namespace f4m_140e2cd40 {
extern int8_t AIProcess_cCurrentGameDay;
extern uint32_t AIProcess_eCurrentGameMonth;
extern uint32_t AIProcess_iCurrentGameYear;

uint32_t AIProcess_GetPackedDate()
{
    return (AIProcess_iCurrentGameYear << 4 | AIProcess_eCurrentGameMonth) << 9 | AIProcess_cCurrentGameDay;
}
}   // namespace f4m_140e2cd40

// @f4 0x140e2cd60
// AIProcess::ResetTarget   aiprocess.cpp:3327
namespace f4m_140e2cd70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x10];
    void* m20;
    uint8_t pad28[0x94];
    int mbc;
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned int m10;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
Object3* PackageTarget_GetTargReference(void*, void*);
int AIProcess_SetTarget_MiddleHigh(void*, void*, void*);
void* AIProcess_GetRunOncePackage_2(void*);

void AIProcess_ResetTarget(Object* apArg1, void* apArg2)
{
    unsigned char tmp[4];
    int tmp2;
    Object4* tmp3;
    int tmp4;
    void* result = AIProcess_GetRunOncePackage_2(apArg1);
    Object2* value2;
    if (result != 0)
    {
        value2 = (Object2*)result;
    }
    else
    {
        value2 = (Object2*)apArg1->m20;
    }
    void* value16 = value2;
    if (value2 != 0 && value2->m40 != 0)
    {
        Object3* result2 = (Object3*)(PackageTarget_GetTargReference(value2->m40, tmp));
        void* value15 = value2;
        if (result2->m0 != 0)
        {
            (Object3*)(PackageTarget_GetTargReference(value2->m40, &tmp2));
            tmp3 = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp3);
            void* value14 = tmp3;
            if (tmp3 != 0)
            {
                Object5* value10 = (Object5*)tmp3;
                if ((((uint8_t)(tmp3->m10 >> 5) & 1)) == 0 && tmp2 != apArg1->mbc)
                {
                    void* value9;
                    if (apArg1->m8 != 0)
                    {
                        tmp4 = tmp2;
                        void* value6 = tmp3;
                        AIProcess_SetTarget_MiddleHigh(apArg1, apArg2, &tmp4);
                        value9 = value6;
                    }
                    else
                    {
                        apArg1->mbc = tmp2;
                        value9 = tmp3;
                    }
                    value10 = (Object5*)value9;
                }
                Object6* sub = (Object6*)&value10->m20;
                long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result6 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
                value14 = value10;
            }
            value15 = value14;
        }
        value16 = value15;
    }
}
}   // namespace f4m_140e2cd70

// @f4 0x140e2d160
// AIProcess::SetPackageIdleDone   aiprocess.cpp:1541
namespace f4m_140e2d170 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask40(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x40;
    } else {
        fields[222] &= ~0x40;
    }
}
}   // namespace f4m_140e2d170

// @f4 0x140e2d180
// AIProcess::SetupPathFinding   aiprocess.cpp:3192
namespace f4m_140e2d190 {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void StopPathing();     // slot 249
    char pad08[0x110 - 8];
};

class MagicTarget
{
public:
    virtual void m0();
    char pad08[16];
};

class ActorState
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual int GetSitSleepState();     // slot 36
    char pad08[16];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool SetPathfindingGoal(const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid);
};

class AIProcess
{
public:
    bool SetupPathFinding(Actor* apActor, const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld);
};

// src: PC_PDB_2019 0x140e2d190
bool AIProcess::SetupPathFinding(Actor* apActor, const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld)
{
    bool result = false;
    int state = apActor->GetSitSleepState();
    if (state == 3 || state == 7)
        apActor->StopPathing();
    else
        result = apActor->SetPathfindingGoal(aDestPoint, apDestIntCell, apDestWorld, -1.0f, 0);
    return result;
}
}   // namespace f4m_140e2d190

// @f4 0x140e2d210
// AIProcess::SortObjectListByType   aiprocess.cpp:3122
namespace f4m_140e2d220 {
struct SortItem
{
    uint8_t unknown000[0x20];
    int32_t key;
};

struct ListNode
{
    SortItem* value;
    ListNode* next;
};

struct SortOwner
{
    uint8_t unknown000[0x68];
    ListNode head;
};

void AIProcess_SortObjectListByType(SortOwner* owner)
{
    ListNode* list = &owner->head;
    if (list == NULL)
        return;

    int count = 0;
    for (ListNode* node = list; node != NULL; node = node->next)
    {
        if (node->value != NULL)
            ++count;
    }

    bool swapped = true;
    if (count == 0)
        return;

    ListNode* current = list;
    do
    {
        if (!swapped)
            break;
        swapped = false;
        ListNode* scan = current;
        if (current != NULL)
        {
            do
            {
                SortItem* currentItem = current->value;
                SortItem* scanItem = scan->value;
                if (currentItem->key > scanItem->key)
                {
                    current->value = scanItem;
                    swapped = true;
                    scan->value = currentItem;
                }
                scan = scan->next;
            } while (scan != NULL);
            current = current->next;
        }
        --count;
    } while (count != 0);
}
}   // namespace f4m_140e2d220

// @f4 0x140e2d290
// AIProcess::SortObjectListByDistance   aiprocess.cpp:3157
namespace f4m_140e2d2a0 {
// src: PC_PDB_2019 0x140e2d2a0 (ObjectstoAcquire, field read only)
struct Acquire_140e2d2a0 {
    uint8_t pad[0x14];  // src: reasoned
    int32_t iDistance;  // src: reasoned
};

// src: PC_PDB_2019 0x140e2d2a0 (BSSimpleList<ObjectstoAcquire*>)
struct List_140e2d2a0 {
    Acquire_140e2d2a0* item;
    List_140e2d2a0* next;
};

// src: PC_PDB_2019 0x140e2d2a0 (AIProcess, ObjectList only)
struct AIProcess_140e2d2a0 {
    uint8_t pad[0x68];        // src: reasoned
    List_140e2d2a0 ObjectList;  // src: PC_PDB_2019 0x140e2d2a0
    void AIProcess_SortObjectListByDistance();
};

// src: PC_PDB_2019 0x140e2d2a0 (AIProcess::SortObjectListByDistance)
void AIProcess_140e2d2a0::AIProcess_SortObjectListByDistance() {
    List_140e2d2a0* outer = &ObjectList;
    if (outer) {
        bool swapped = true;
        while (outer && swapped) {
            swapped = false;
            List_140e2d2a0* inner = outer;
            while (inner) {
                Acquire_140e2d2a0* b = outer->item;
                Acquire_140e2d2a0* a = inner->item;
                if (b->iDistance > a->iDistance) {
                    outer->item = a;
                    swapped = true;
                    inner->item = b;
                }
                inner = inner->next;
            }
            outer = outer->next;
        }
    }
}
}   // namespace f4m_140e2d2a0

// @f4 0x140e2d650
// AIProcess::SetCurrentPackageFromSchedule   aiprocess.cpp:2966
namespace f4m_140e2d660 {
class Actor;
class BGSListForm;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;
class TESPackage;
class TESNPC;
extern "C" TESPackage* TESNPC_ComputePlayerOnElevatorOverridePackage(TESNPC* npc, Actor* actor);

class TESObjectREFR {
public:
    float GetDistanceFromReference(const TESObjectREFR*, bool, bool) const;
};

class Actor : public TESObjectREFR {
public:
    TESPackage* GetPackage();
    TESNPC* GetNPC() const;
    bool IsInSittingSleepingState(bool);
    bool IsFollowing(Actor*);
    TESPackage* GetCurrentEditorPackage();
    TESPackage* InitiateEscortFollowerPackage(Actor&, const IPackageDataAIWorldLocationHandle*, TESPackage*, float,
                                             float, bool, bool);
    bool IsInActiveCombat() const;
    void ClearLookAtTarget();
    void UpdatePackageStartLocation();

    uint8_t precedingActorFlags[0x2d0];
    unsigned int precedingFollowerFlag : 26;
    unsigned int followerFlags : 6;
};

class PlayerCharacter : public Actor {
public:
    uint8_t precedingScheduleFlags[0xe02 - sizeof(Actor)];
    uint8_t scheduleFlags;
};

class AIProcess;
class PlayerCamera {
    friend class AIProcess;
    bool QCameraEquals(unsigned int) const;
};

extern "C" PlayerCharacter* pPlayer;
extern "C" PlayerCamera* DAT_1458ceb28;
extern "C" const float DAT_14371b570;
extern "C" const float DAT_142c49180;
extern "C" const float DAT_14371c248;
extern "C" const float DAT_14371c260;

class AIProcess {
public:
    void SetCurrentPackage(TESPackage*, Actor*);
    void SetupNewPackage();
    void SetSandboxLocation(const IAIWorldLocation*);

private:
    bool SetCurrentPackageFromSchedule(Actor*);

    uint8_t precedingCurrentPackage[0x20];
    TESPackage* currentPackage;
    uint8_t precedingProcessLevel[0xdf - 0x28];
    uint8_t processLevel;
};

// src: PC_PDB_2019 0x140e2d660
bool AIProcess::SetCurrentPackageFromSchedule(Actor* actor)
{
    TESPackage* package = actor->GetPackage();
    if (pPlayer->scheduleFlags & 4) {
        if (TESPackage* scheduled = TESNPC_ComputePlayerOnElevatorOverridePackage(actor->GetNPC(), actor))
            package = scheduled;
    } else if (processLevel <= 1 && !actor->IsInSittingSleepingState(false)) {
        if (!actor->IsFollowing(pPlayer)) {
            if (!(static_cast<uint8_t>(actor->followerFlags) & 1))
                goto applyPackage;
            float followDistance = DAT_14371b570;
            const float distance = actor->GetDistanceFromReference(pPlayer, false, false);
            followDistance *= 2.0f;
            if (distance > followDistance)
                goto applyPackage;
        }
        if (DAT_1458ceb28->QCameraEquals(12)) {
            PlayerCharacter* player = pPlayer;
            TESPackage* editorPackage = actor->GetCurrentEditorPackage();
            package = actor->InitiateEscortFollowerPackage(*player, nullptr, editorPackage, DAT_14371c248,
                                                          DAT_14371c260, false, false);
        }
    }
applyPackage:
    if (package != currentPackage) {
        SetCurrentPackage(package, actor);
        SetupNewPackage();
        if (!actor->IsInActiveCombat())
            actor->ClearLookAtTarget();
        if (currentPackage)
            actor->UpdatePackageStartLocation();
        SetSandboxLocation(nullptr);
        return true;
    }
    return false;
}
}   // namespace f4m_140e2d660

// @f4 0x140e2f010
// AIProcess::ProcessPursue_Low   aiprocess.cpp:1821
namespace f4m_140e2f020 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0xa4];
    unsigned char mbc; // +0xbc
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    uint8_t pad0[0x300];
    Object4* m300; // +0x300
};

struct Object4
{
    uint8_t pad0[0xe2];
    unsigned char me2; // +0xe2
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
float TESObjectREFR_GetDistanceSqFromReference(void*, void*, int, int, unsigned char);
int Actor_GetCurrentProcessType(Object3*);
void* Actor_StopAlarmOnActor(void*);
unsigned char Actor_IsAlarmed(void*);
void* Actor_RemoveFleeTarget(Object3*, void*);
void* AIProcess_AddToProcedureIndexRunning(void*, void*, int);
void* AIProcess_ProcessFollow_Low(void*, void*);
void* AIProcess_ProcessFollow_High(void*, void*, int, int, unsigned char);
void* AIProcess_SetTargetForPackage(void*, void*);
void* AIProcess_ProcessFollow_MiddleHigh(void*, void*, int, int);

void AIProcess_ProcessPursue_Low(Object* apArg1, void* apArg2, int apArg3)
{
    Object2* tmp;
    Object5* value22;
    void* result;
    void* value2;
    void* result2;
    void* result3;
    void* result4;
    Object3* sub;
    void* value7;
    void* result5;
    void* value9;
    int result6;
    unsigned char result7;
    void* result8;
    void* result9;
    float result10;
    void* result11;
    void* result12;
    void* result13;
    void* result14;
    Object6* sub2;
    long result15;
    void* result16;
    tmp = 0;
    result = BSPointerHandleManagerInterface_GetSmartPointer(&apArg1->mbc, &tmp);
    if (tmp == 0)
    {
        value2 = tmp;
        result2 = AIProcess_SetTargetForPackage(apArg1, apArg2);
        result3 = BSPointerHandleManagerInterface_GetSmartPointer(&apArg1->mbc, &tmp);
        if (tmp != 0)
        {
            goto L_7d;
        }
        result4 = AIProcess_AddToProcedureIndexRunning(apArg1, apArg2, 0 + 1);
    }
    else
    {
        L_7d: ;
        sub = (Object3*)(tmp->m1a == 0x41 ? tmp : 0);
        void* value21;
        if (sub->m300 != 0 && sub->m300->me2 != 0)
        {
            value7 = tmp;
            result5 = Actor_StopAlarmOnActor(apArg2);
            value21 = value7;
        }
        else
        {
            value9 = tmp;
            result6 = Actor_GetCurrentProcessType(sub);
            if ((int)result6 < 1)
            {
                result7 = Actor_IsAlarmed(apArg2);
                if (result7 == 0)
                {
                    result8 = AIProcess_AddToProcedureIndexRunning(apArg1, apArg2, 2);
                    result9 = Actor_RemoveFleeTarget(sub, apArg2);
                }
            }
            result10 = TESObjectREFR_GetDistanceSqFromReference(apArg2, value9, 0, 0, 1);
            void* value19;
            if (result10 > 4e+04f)
            {
                if (apArg1->m10 != 0)
                {
                    result11 = AIProcess_ProcessFollow_High(apArg1, apArg2, 0, apArg3, 1);
                    value22 = (Object5*)value9;
                    goto L_140;
                }
                if (apArg1->m8 != 0)
                {
                    result12 = AIProcess_ProcessFollow_MiddleHigh(apArg1, apArg2, 0, apArg3);
                    value22 = (Object5*)value9;
                    goto L_140;
                }
                result13 = AIProcess_ProcessFollow_Low(apArg1, apArg2);
                value19 = result13;
            }
            else
            {
                result14 = AIProcess_AddToProcedureIndexRunning(apArg1, apArg2, 1);
                value19 = result14;
            }
            value21 = value9;
        }
        value22 = (Object5*)value21;
        L_140: ;
        sub2 = (Object6*)&value22->m20;
        result15 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result15 - 1) & 0x3ff) == 0)
        {
            result16 = sub2->vf1();
        }
    }
}
}   // namespace f4m_140e2f020

// @f4 0x140e2f190
// AIProcess::EnterCombat_Low   aiprocess.cpp:2069
namespace f4m_140e2f1a0 {
void Actor_StartCombat(void*, void*, void*);

void AIProcess_EnterCombat_Low(void*, void* object, void* object2, void* object3)
{
    Actor_StartCombat(object, object2, object3);
}
}   // namespace f4m_140e2f1a0

// @f4 0x140e2fb10
// AIProcess::ProcessLand_Low   aiprocess.cpp:4050
namespace f4m_140e2fb20 {
void AIProcess_AddToProcedureIndexRunning(void*, void*, int);

void AIProcess_ProcessLand_Low(void* apArg1, void* apArg2)
{
    AIProcess_AddToProcedureIndexRunning(apArg1, apArg2, 1);
}
}   // namespace f4m_140e2fb20

// @f4 0x140e30000
// AIProcess::ProcessUseItem_Low_Generic   aiprocess.cpp:4039
namespace f4m_140e30010 {
extern float DAT_142c4b1f0;

void AIProcess_AddToProcedureIndexRunning(void* self, void* arg, int mode);

struct Sub_140e30010
{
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
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual bool unk250(void* arg, int r8, float xmm3, uint8_t stackArg);
};

struct Inner_140e30010
{
    char pad00[0x20];
    uint32_t flags;
};

struct Owner_140e30010
{
    char pad00[0x20];
    Sub_140e30010* sub;
};

bool AIProcess_ProcessUseItem_Low_Generic(Owner_140e30010* self, void* arg)
{
    Sub_140e30010* sub = self->sub;
    if (sub != 0)
    {
        if (!sub->unk250(arg, 0, DAT_142c4b1f0, 0))
        {
            AIProcess_AddToProcedureIndexRunning(self, arg, -1);
            return false;
        }
    }

    if ((uint8_t)(((Inner_140e30010*)self->sub)->flags >> 2) & 1)
        AIProcess_AddToProcedureIndexRunning(self, arg, 1);

    return false;
}
}   // namespace f4m_140e30010

// @f4 0x140e30070
// AIProcess::ProcessAcquire_Low   aiprocess.cpp:4197
namespace f4m_140e30080 {
extern const unsigned BSUntypedPointerHandle_hNull;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESBoundObject {
public:
    bool TestFlag(unsigned bit) const { return ((data.flags >> bit) & 1) != 0; }
    char components[0x128];
    struct { int time; unsigned radius, color, flags; } data;
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR { NiPoint3A Angle, Location; TESBoundObject* pObjectReference; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceComponents[0x90];
    OBJ_REFR data;
};
enum PROCESS_TYPE {};
class Actor : public TESObjectREFR { public: PROCESS_TYPE GetCurrentProcessType() const; };
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject) apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld) pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;

class PackageTarget {
    friend class AIProcess;
    ObjectHandle GetTargReference() const;
};
class TESPackage : public TESForm {
public:
    bool TestFlag(unsigned bit) const { return ((PackData.iPackFlags >> bit) & 1) != 0; }
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    struct { unsigned iPackFlags; char cPackType; } PackData;
    int GetInitialTargetCount();
    char packageData[24];
    PackageTarget* pPackTarg;
    void* pIdleCollection;
    struct { struct { char dateAndTime[8]; int iDuration; } PSData; } packSched;
    char packageActions[100];
    int ePROCEDURE_TYPE;
};
class AIProcess {
private:
    bool CheckIfHasObject_LowOrMiddleHigh(Actor*, int);
    bool ProcessActivate_Low(Actor*, bool);
    void ProcessEscort_Low(Actor*);
public:
    bool SetTargetForPackage(Actor*);
    void SetProcedureIndexRunning(int);
    void AddToProcedureIndexRunning(Actor*, int);
private:
    void ProcessAcquire_Low(Actor* apActor) throw();
    void* processLevels[3];
    struct { unsigned lock[2]; TESPackage* pPackage; } CurrentPackage;
    char processState[0x94];
    ObjectHandle hTarget;
};
// src: PC_PDB_2019 0x140e30080
void AIProcess::ProcessAcquire_Low(Actor* apActor) throw() {
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.m_pObject) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    }
    if (sptarget.m_pObject) {
        TESPackage* package = CurrentPackage.pPackage;
        PackageTarget* target = package->pPackTarg;
        if (sptarget.m_pObject && (package->PackData.cPackType == 8 || package->PackData.cPackType == 16)) {
            TESBoundObject* base = sptarget.m_pObject->data.pObjectReference;
            switch (base->cFormType) {
            case 27: case 31: case 32: case 36: case 37: case 39: case 40:
            case 41: case 42: case 45: case 46: case 55: case 65:
                AddToProcedureIndexRunning(apActor, 1);
                return;
            case 34: {
                TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(base);
                if (light && !light->TestFlag(1))
                    AddToProcedureIndexRunning(apActor, 1);
                return;
            }
            }
        }
        if (target && target->GetTargReference().iBits)
            goto checkInventory;
    }
    if (CurrentPackage.pPackage->TestFlag(2)) {
checkInventory:
        int count = 1;
        if (CurrentPackage.pPackage->pPackTarg)
            count = CurrentPackage.pPackage->GetInitialTargetCount();
        if (CheckIfHasObject_LowOrMiddleHigh(apActor, count)) {
            if (!CurrentPackage.pPackage->IsActorAtLocation(apActor, false, -1.0f, false)
                && CurrentPackage.pPackage->PackData.cPackType == 3)
                SetProcedureIndexRunning(0);
            else if (CurrentPackage.pPackage->ePROCEDURE_TYPE == 24 && !CurrentPackage.pPackage->packSched.PSData.iDuration)
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
            if (CurrentPackage.pPackage->PackData.cPackType == 2)
                ProcessEscort_Low(apActor);
        } else if (apActor->GetCurrentProcessType() >= 2)
            ProcessActivate_Low(apActor, true);
    } else {
        if (CurrentPackage.pPackage->ePROCEDURE_TYPE == 24)
            AddToProcedureIndexRunning(apActor, 2);
        else
            AddToProcedureIndexRunning(apActor, 1);
    }
}
}   // namespace f4m_140e30080

// @f4 0x140e307a0
// AIProcess::ProcessCustom   aiprocess.cpp:4544
namespace f4m_140e307b0 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class Actor : public TESForm, public BSHandleRefObject {};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfc - 0x30];
  unsigned char : 3;
  unsigned char bTransporting : 1;
  unsigned char otherFlags[2];
  unsigned char : 4;
  unsigned char bPositioning : 1;
};
extern PlayerCharacter *pPlayer;
extern float DAT_14371c380;
class Calendar;
extern Calendar *DAT_1458d0ac0;
extern char Calendar_GetDay(const Calendar *);
struct BSPathingGoal {
  char targetAndLocation[72];
  float fNormalizedSpeedAtGoal;
};
class PathingRequest {
public:
  virtual ~PathingRequest();
  virtual unsigned GetType() const;
  long uiRefCount;
  char start[0x48 - 0xc];
  BSPathingGoal Goal;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
      delete old;
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
class TESCustomPackageData {
public:
  char parameters[58];
  bool bAlwaysRecheckConditions;
};
struct PackageSchedule {
  char start[8];
  int iDuration;
};
class TESPackage : public TESForm {
public:
  char packageData[0x30];
  PackageSchedule packSched;
  TESCustomPackageData *GetCustomPackageData() const;
  bool GetOncePerDay();
  PackageSchedule *GetSchedule() { return &packSched; }
};
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  char runtimeData[0x20];
};
class IProcedure;
class BGSProcessContext;
class IVisitProcedures {
public:
  virtual ~IVisitProcedures() {}
  virtual void Visit(IProcedure *, BGSProcessContext &) const = 0;
};
class BGSVisitProceduresProcess : public IVisitProcedures {
public:
  BGSVisitProceduresProcess() : bMaintainSpeedThroughGoal(false) {}
  virtual void Visit(IProcedure *, BGSProcessContext &) const;
  mutable bool bMaintainSpeedThroughGoal;
};
extern unsigned PathingRequestStopMoving_GetClassType();
extern unsigned PathingRequestRotate_GetClassType();
extern bool Actor_GetCurrentPathingRequest(const Actor *, BSTSmartPointer<PathingRequest> &);
extern bool Actor_GetControllingActor(Actor *, NiPointer<Actor> &);
extern float Actor_GetNormalizedSpeedFromMoveMode(const Actor *, bool, bool);
extern void Actor_SetRunOnceExtraPackage(Actor *, TESPackage *, char);
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh, *pHigh;
  ActorPackage CurrentPackage;
  char processState[0xe6 - 0x48];
  bool InitializingPosition;
  void SetProcedureEvalTimer(float);
  ActorPackage *GetActorPackageThatIsRunning();
  bool VisitProcedureTree(Actor &, ActorPackage &, IVisitProcedures &, float,
                          bool, bool, bool);
  void AddToProcedureIndexRunning(Actor *, int);

private:
  void ProcessCustom(Actor *apActor, bool abNewPackage, bool abPackageDone,
                     float afSeconds) throw();
};
extern float AIProcess_GetProcedureEvalTimer(const AIProcess *);
extern TESPackage *AIProcess_GetRunOncePackage_2(AIProcess *);

// src: PC_PDB_2019 0x140e307b0
void AIProcess::ProcessCustom(Actor *apActor, bool abNewPackage,
                              bool abPackageDone, float afSeconds) throw() {
  MemoryContextScope context(0x70);
  bool evaluate;
  if (abNewPackage || !(AIProcess_GetProcedureEvalTimer(this) > 0.0f) ||
      pPlayer->bPositioning || pPlayer->bTransporting) {
    evaluate = true;
    SetProcedureEvalTimer(DAT_14371c380);
  } else {
    evaluate = false;
  }
  BGSVisitProceduresProcess processVisitor;
  ActorPackage *active = GetActorPackageThatIsRunning();
  bool done = false;
  if (pHigh && active->pPackage) {
    TESCustomPackageData *custom = active->pPackage->GetCustomPackageData();
    if (custom && custom->bAlwaysRecheckConditions)
      evaluate = true;
  }
  if (active && !InitializingPosition)
    done = VisitProcedureTree(*apActor, *active, processVisitor, afSeconds,
                              evaluate, abPackageDone, true);

  BSTSmartPointer<PathingRequest> sppathRequest;
  Actor_GetCurrentPathingRequest(apActor, sppathRequest);
  if (sppathRequest.pPtr) {
    unsigned type = sppathRequest.pPtr->GetType();
    if (processVisitor.bMaintainSpeedThroughGoal && type != PathingRequestStopMoving_GetClassType() &&
        type != PathingRequestRotate_GetClassType()) {
      NiPointer<Actor> spactor;
      Actor_GetControllingActor(apActor, spactor);
      sppathRequest.pPtr->Goal.fNormalizedSpeedAtGoal =
          Actor_GetNormalizedSpeedFromMoveMode(spactor.ptr, false, false);
    }
  }
  if (!abPackageDone && done && GetActorPackageThatIsRunning() == active) {
    TESPackage *runOnce = AIProcess_GetRunOncePackage_2(this);
    TESPackage *package = runOnce ? runOnce : CurrentPackage.pPackage;
    if (package && package->GetOncePerDay() &&
        (!package->GetSchedule() || !package->GetSchedule()->iDuration))
      Actor_SetRunOnceExtraPackage(apActor, package,
                    static_cast<char>(Calendar_GetDay(DAT_1458d0ac0)));
    AddToProcedureIndexRunning(apActor, 1);
  }
}
}   // namespace f4m_140e307b0

// @f4 0x140e310a0
// AIProcess::ProcessAvoidArea_Low   aiprocess.cpp:4628
namespace f4m_140e310b0 {
void AIProcess_AddToProcedureIndexRunning(void*, void*, int);

void AIProcess_ProcessAvoidArea_Low(void* apArg1, void* apArg2)
{
    AIProcess_AddToProcedureIndexRunning(apArg1, apArg2, 1);
}
}   // namespace f4m_140e310b0

// @f4 0x140e315f0
// <lambda_1afc758d2f948968382fec71b4166e1b>::operator()   aiprocess.h:1380
namespace f4m_140e31600 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_1afc758d_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140e31600

// @f4 0x140e31620
// <lambda_dfdc824daa736ad9202f4b074e4d5960>::operator()   aiprocess.h:1395
namespace f4m_140e31630 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_dfdc824d_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140e31630

// @f4 0x140e31a10
// <lambda_2620f1c66edab88264e65a8cb4dff3c8>::operator()   bgsbasealias.h:166
namespace f4m_140e31a20 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_2620f1c6_op_call: notify the optional object, then report success.
int lambda_2620f1c6_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140e31a20

// @f4 0x140e31a40
// <lambda_2620f1c66edab88264e65a8cb4dff3c8>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140e31a50 {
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
int lambda_2620f1c6(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140e31a50

// @f4 0x140e31cc0
// <lambda_643ddb6fe58234b93605e161defd9e4b>::operator()   aiprocess.cpp:2219
namespace f4m_140e31cd0 {
// src: PC_PDB_2019 0x140e31cd0

class TESObjectCELL;
class TESWorldSpace;

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRefObject.DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI and reference layout
class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();

    TESWorldSpace* GetWorldspace() throw();
    const NiPoint3& GetPosition() const { return location; }
    TESObjectCELL* GetParentCell() const { return parentCell; }

    // The rest of the form data is opaque here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    BSHandleRefObject handleRefObject;

private:
    // Opaque reference subobjects and state preceding the parent cell.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    uint32_t : 32;
    NiPoint3 location;
};

// src: PC_PDB_2019 (INTERACTION_EXIT)
enum INTERACTION_EXIT
{
    INTERACTION_EXIT_NORMAL,
    INTERACTION_EXIT_FAST,
    INTERACTION_EXIT_INSTANT
};

class Actor : public TESObjectREFR
{
public:
    virtual void Unk198();
    virtual float GetHeading() const throw();

    bool Dismount(INTERACTION_EXIT eExit) throw();
    void WarpTo(const NiPoint3& rkPos, float fAngleZ, float fAngleX, TESObjectCELL* pCell, TESWorldSpace* pWorld,
                bool bResetWeapon, bool bUpdate3D, bool bResetAI) throw();
};

class PlayerCharacter;
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;   // the player

// src: PC_PDB_2019 (RefrInteraction, intrusive count after the vtable)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    bool GetActor(NiPointer<Actor>& rspActor) const throw();

    volatile long refCount;
};

// src: PC_PDB_2019 (BSTSmartPointer with BSTSmartPointerIntrusiveRefCount)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs);
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// The lambda's closure: it captures the reference by reference.
struct WarpRiderClosure
{
    Actor*& mount;
    BSContainer::ForEachResult lambda_643ddb6f_op_call(BSTSmartPointer<RefrInteraction> aspInteraction) const throw();
};

BSContainer::ForEachResult WarpRiderClosure::lambda_643ddb6f_op_call(BSTSmartPointer<RefrInteraction> aspInteraction) const throw()
{
    NiPointer<Actor> sprider;
    if (aspInteraction != 0 && aspInteraction->GetActor(sprider))
    {
        Actor* pRider = sprider;
        if (pRider == (Actor*)TESObjectREFR_pPlayerRefr)
        {
            pRider->Dismount(INTERACTION_EXIT_INSTANT);
        }
        else
        {
            pRider->WarpTo(mount->GetPosition(), mount->GetHeading(), 0.0f, mount->GetParentCell(),
                           mount->GetWorldspace(), false, true, false);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140e31cd0

// @f4 0x140e31e60
// <lambda_0eda5ac67da2e42e8ae098c9020b6972>::operator()   aiprocess.cpp:2584
namespace f4m_140e31e70 {
extern "C" void EquippedWeaponData_ReleaseSounds(void* self, int value);
extern "C" void AIProcess_NotifyInventoryEvent(void* self, void* data);

struct Cls_140e31e70 {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint8_t unk1c[0x04];
    void* unk20;
};

extern "C" int lambda_0eda5ac6_op_call(void* self, Cls_140e31e70* arg)
{
    void* p = *reinterpret_cast<void**>(arg);
    void* rdi = *reinterpret_cast<void**>(self);
    if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(p) + 0x1a) == 0x2b) {
        EquippedWeaponData_ReleaseSounds(arg->unk20, 0);
        uint32_t v = arg->unk18;
        struct {
            uint32_t a;
            uint32_t b;
        } local;
        local.a = 0;
        local.b = v;
        AIProcess_NotifyInventoryEvent(rdi, &local);
    }
    return 1;
}
}   // namespace f4m_140e31e70

// @f4 0x140e31ed0
// <lambda_e5990f63fdb53e7d7de0c64f92056c88>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e31ee0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_e5990f63_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e31ee0

// @f4 0x140e31f50
// <lambda_50ecf55356c2e6426d1a4fc555408bfe>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e31f60 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_50ecf553_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e31f60

// @f4 0x140e32000
// <lambda_7b11403af6fcb7ab1fefb41d14b922bf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e32010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7b11403a_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e32010

// @f4 0x140e32050
// <lambda_7b11403af6fcb7ab1fefb41d14b922bf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e32060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7b11403a(ManagedObject* const& object)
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
}   // namespace f4m_140e32060

// @f4 0x140e320d0
// <lambda_633057867549006d7d75ec5fbbb22ca7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e320e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_63305786_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e320e0

// @f4 0x140e320f0
// <lambda_633057867549006d7d75ec5fbbb22ca7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e32100 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_63305786(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e32100

// @f4 0x140e32180
// <lambda_406ffd1930ca6ea87510a612d879b275>::operator()   aiprocess.h:1441
namespace f4m_140e32190 {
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
int lambda_406ffd19_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e32190

// @f4 0x140e321c0
// <lambda_bbf1542ead2a3e2e893b51081c896c64>::operator()   aiprocess.h:1453
namespace f4m_140e321d0 {
void BSTArray_Add_2(void* apArg1);

int lambda_bbf1542e_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140e321d0

// @f4 0x140e32250
// <lambda_207bcdb486faa7dbf76e5393ec3bcc08>::operator()   tesobjectrefr.h:1015
namespace f4m_140e32260 {
class TESForm;

struct ContainerEntry {
    uint32_t count;
    TESForm* form;
};

struct InventoryStack {
    void* dispatch;
    uint64_t referenceState;
    InventoryStack* next;
    void* extraData;
    uint32_t count;
};

struct InventoryItem {
    TESForm* object;
    InventoryStack* stack;
};

struct PackageObjectQuery {
    void* location;
    uint32_t type;
};

struct PackageObjectSearch {
    const PackageObjectQuery* query;
    bool found;
};

struct SearchContainerEntry {
    InventoryItem& item;
    PackageObjectSearch& search;
};

bool BGSInventoryItem_IsEquipped(const InventoryItem* item, uint32_t stackIndex);
bool TESPackage_FormMatchesPackageObjectType(TESForm* form, uint32_t type);

uint32_t lambda_207bcdb4_op_call(SearchContainerEntry* visitor, const ContainerEntry* entry)
{
    uint32_t result = 1;
    if (entry) {
        InventoryItem& item = visitor->item;
        TESForm* form = entry->form;
        uint32_t count = entry->count;
        item.object = form;
        if (item.stack) {
            if (count < result)
                count = result;
            item.stack->count = count;
        }

        InventoryItem& current = visitor->item;
        PackageObjectSearch& search = visitor->search;
        if (!BGSInventoryItem_IsEquipped(&current, 0)) {
            uint32_t type = search.query->type;
            if (type)
                TESPackage_FormMatchesPackageObjectType(current.object, type);
        }
        result = !search.found;
    }
    return result;
}
}   // namespace f4m_140e32260

// @f4 0x140e323e0
// <lambda_1ba3314cd8e48c01273a14d9f016b57d>::operator()   aiprocess.h:1441
namespace f4m_140e323f0 {
struct Form_140e323f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e323f0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140e323f0** form);

struct Functor_140e323f0
{
    const uint8_t* formType;
    Collector_140e323f0** collector;

    uint32_t operator()(Form_140e323f0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_1ba3314c_op_call(Functor_140e323f0* self, Form_140e323f0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e323f0

// @f4 0x140e32460
// ArrayPartitionRecursive<TESPackage *,int __cdecl(TESPackage *,TESPackage *),BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_140e32470 {
class ScrapHeap;

class TESPackage;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESPackage* ItemPtr;
typedef int ItemOrder(TESPackage*, TESPackage*);

// src: PC_PDB_2019 0x140e32470
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSScrapArrayAllocator>(
    BSTArray<ItemPtr,BSScrapArrayAllocator>& arArray, ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_140e32470

// @f4 0x140e32550
// ArrayQuickSortRecursive<TESPackage *,int __cdecl(TESPackage *,TESPackage *),BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_140e32560 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140e32560

// @f4 0x140e32650
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ConstructItems<EquippedItem const &>   bstarray.inl:1352
namespace f4m_140e32660 {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void BGSObjectInstance_ctor(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { BGSObjectInstance_ctor(this, other); }
};
class EquippedItemData {
public:
    virtual ~EquippedItemData();
    long refCount;
};
template<class T>
class NiPointer {
    T* pointer;
public:
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
    }
};
class EquippedItem {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    NiPointer<EquippedItemData> data;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
template<> template<>
// src: PC_PDB_2019 0x140e32660
void BSTArray<EquippedItem,BSTArrayHeapAllocator>::ConstructItems<const EquippedItem&>(
    unsigned aiStartIndex, unsigned aiCount, const EquippedItem& aP0)
{
    EquippedItem* next = static_cast<EquippedItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) EquippedItem(aP0);
}
}   // namespace f4m_140e32660

// @f4 0x140e326d0
// Find<EquippedItem,`anonymous namespace'::SearchEquippedItemsFunctor,BSTArrayHeapAllocator,BGSEquipSlot const *>   bstarrayalg.h:197
namespace f4m_140e326e0 {
extern "C" bool BGSEquipSlot_CheckForSlotConflict(void* a, void* b);

struct Cls_140e326e0 {
    void* unk00;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" uint32_t Find_f(Cls_140e326e0* self, void** key, uint32_t start)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    if (i < count) {
        uint64_t offset = static_cast<uint64_t>(i) * 0x28;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* table = self->unk00;
            void* k = *key;
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(table) + offset + 0x10);
            if (BGSEquipSlot_CheckForSlotConflict(item, k)) {
                idx = i;
            }
            ++i;
            offset += 0x28;
        } while (i < count);
    }
    return idx;
}
}   // namespace f4m_140e326e0

// @f4 0x140e32750
// Find<EquippedItem,`anonymous namespace'::SearchEquippedItemsFunctor,BSTArrayHeapAllocator,EquippedItem>   bstarrayalg.h:197
namespace f4m_140e32760 {
class TESBoundObject;
class TBO_InstanceData;
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance {
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    EquippedItemData* spData;
};
extern bool BGSEquipSlot_CheckForSlotConflict(const BGSEquipSlot*, const BGSEquipSlot*);
namespace {
struct SearchEquippedItemsFunctor {
    bool operator()(const EquippedItem& item, const EquippedItem& value) const {
        return item.Item.object == value.Item.object &&
            (!value.pEquipSlot || BGSEquipSlot_CheckForSlotConflict(item.pEquipSlot, value.pEquipSlot));
    }
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

template<class T, class F, class Allocator, class V>
// src: PC_PDB_2019 0x140e32760
unsigned Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

template unsigned Find<EquippedItem, SearchEquippedItemsFunctor, BSTArrayHeapAllocator, EquippedItem>(
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>&, const EquippedItem&, unsigned, const SearchEquippedItemsFunctor&);
}   // namespace f4m_140e32760

// @f4 0x140e327e0
// Find<EquippedItem,<lambda_a76ce8731bdd3bd38df990a36086b098>,BSTArrayHeapAllocator,BGSEquipIndex>   bstarrayalg.h:197
namespace f4m_140e327f0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt18Stride28FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 10 + 6] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140e327f0

// @f4 0x140e32830
// FindFirstGreaterEqualSorted<EquippedItem,ArrayQuickSortFunctor<EquippedItem>,BSTArrayHeapAllocator,EquippedItem>   bstarrayalg.inl:262
namespace f4m_140e32840 {
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance { void* pObject; void* spInstanceData; };
struct BGSEquipIndex { unsigned int iIndex; };
class EquippedItem
{
public:
    bool operator>(const EquippedItem& arOther) const { return EquipIndex.iIndex > arOther.EquipIndex.iIndex; }
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    EquippedItemData* spData;
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor);

// src: PC_PDB_2019 0x140e32840
template <>
unsigned int FindFirstGreaterEqualSorted<EquippedItem, ArrayQuickSortFunctor<EquippedItem>, BSTArrayHeapAllocator, EquippedItem>(const BSTArray<EquippedItem, BSTArrayHeapAllocator>& arArray, const EquippedItem& arKey, const ArrayQuickSortFunctor<EquippedItem>& arFunctor)
{

    int iFound = -1;
    int iLow = 0;
    if (arArray.size)
    {
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh)
        {
            if (iFound != -1)
                return iFound;
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arKey, arArray[iMid]);
            if (iResult < 0)
                iHigh = iMid - 1;
            else if (iResult > 0)
                iLow = iMid + 1;
            else
            {
                iFound = iMid;
            }
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace f4m_140e32840

// @f4 0x140e328c0
// FindFirstGreaterEqualSorted<EquippedItem,ArrayQuickSortFunctor<EquippedItem>,BSTArrayHeapAllocator,EquippedItem>   bstarrayalg.inl:210
namespace f4m_140e328d0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140e328d0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class TESBoundObject;
class BGSInstanceData;
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance { TESBoundObject* object; BGSInstanceData* instanceData; };
class BGSEquipIndex { public: unsigned index; };
template<class T> class NiPointer { public: T* pointer; };
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
    bool operator>(const EquippedItem& other) const { return EquipIndex.index > other.EquipIndex.index; }
};
typedef EquippedItem SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace f4m_140e328d0

// @f4 0x140e32960
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_0eda5ac67da2e42e8ae098c9020b6972> >   bstarray.h:700
namespace f4m_140e32970 {
struct Node_140e32970 {
    char pad[0x1a];
    uint8_t type;
};

struct Entry_140e32970 {
    Node_140e32970* node;   // 0x00
    char pad[0x10];
    uint32_t id;            // 0x18
    uint32_t pad2;
    void* target;           // 0x20
};

struct EntryArray_140e32970 {
    Entry_140e32970* data;
    uint64_t cap;
    uint32_t size;

    Entry_140e32970* begin() { return size == 0 ? 0 : data; }
    Entry_140e32970* end() { return size == 0 ? 0 : data + size; }
};

struct Request_140e32970 {
    uint32_t kind;
    uint32_t id;
};

void EquippedWeaponData_ReleaseSounds(void* target, uint32_t flags);
void AIProcess_NotifyInventoryEvent(void* context, Request_140e32970* req);

int BSTArray_ForEach(EntryArray_140e32970* self, void** context)
{
    Entry_140e32970* it = self->begin();
    Entry_140e32970* last = self->end();
    for (; it != last; ++it) {
        void* ctx = *context;
        if (it->node->type == 0x2b) {
            EquippedWeaponData_ReleaseSounds(it->target, 0);
            Request_140e32970 req;
            req.kind = 0;
            req.id = it->id;
            AIProcess_NotifyInventoryEvent(ctx, &req);
        }
    }
    return 1;
}
}   // namespace f4m_140e32970

// @f4 0x140e32a00
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_3296a5ad4ba228bc72a986a86bc87596> >   bstarray.h:712
namespace f4m_140e32a10 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_2(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32a10

// @f4 0x140e32a80
// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_643ddb6fe58234b93605e161defd9e4b> >   bstarray.h:700
namespace f4m_140e32a90 {
// BSTArray_ForEach_3: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t lambda_643ddb6f_op_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_3(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return lambda_643ddb6f_op_call(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140e32a90

// @f4 0x140e32b20
// ExtraInteraction::ForEach<<lambda_643ddb6fe58234b93605e161defd9e4b> >   extradataobjects.h:3379
namespace f4m_140e32b30 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach_3(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_3(owner->part, argument);
}
}   // namespace f4m_140e32b30

// @f4 0x140e32b90
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<AIProcessPriv::AddIfHelper>   bstarray.h:688
namespace f4m_140e32ba0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t AIProcessPriv_AddIfHelper_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_4(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = AIProcessPriv_AddIfHelper_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32ba0

// @f4 0x140e32c00
// BGSInventoryList::ForEach<AIProcessPriv::AddIfHelper>   bgsinventorylist.h:147
namespace f4m_140e32c10 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e32c10 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140e32c10* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140e32c10* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e32c10 {
    explicit ReadLockGuard140e32c10(ReadWriteLock140e32c10* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140e32c10() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140e32c10* lock;
};

struct Collection140e32c10 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e32c10 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_4(void* items, void* argument) throw();

// Run BSTArray_ForEach_4 on the items under the read lock.
void Collection140e32c10::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140e32c10 guard(&lock);
    BSTArray_ForEach_4(items, argument);
}
}   // namespace f4m_140e32c10

// @f4 0x140e32c50
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<BuildMultiTargetObjectListFunctor>   bstarray.h:688
namespace f4m_140e32c60 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t BuildMultiTargetObjectListFunctor_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_5(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BuildMultiTargetObjectListFunctor_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32c60

// @f4 0x140e32cc0
// BGSInventoryList::ForEach<BuildMultiTargetObjectListFunctor>   bgsinventorylist.h:147
namespace f4m_140e32cd0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e32cd0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140e32cd0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140e32cd0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e32cd0 {
    explicit ReadLockGuard140e32cd0(ReadWriteLock140e32cd0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140e32cd0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140e32cd0* lock;
};

struct Collection140e32cd0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e32cd0 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_5(void* items, void* argument) throw();

// Run BSTArray_ForEach_5 on the items under the read lock.
void Collection140e32cd0::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard140e32cd0 guard(&lock);
    BSTArray_ForEach_5(items, argument);
}
}   // namespace f4m_140e32cd0

// @f4 0x140e32d10
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::EvaluateInventoryFunctor>   bstarray.h:688
namespace f4m_140e32d20 {
struct Form_140e32d20;

struct ItemStack_140e32d20
{
    Form_140e32d20* form;
    uint64_t state;
};

struct StackArray_140e32d20 : BSTArrayHeapAllocator, BSTArrayBase
{
    ItemStack_140e32d20* begin() { if (size == 0) return 0; return static_cast<ItemStack_140e32d20*>(data); }
    ItemStack_140e32d20* end() { if (size == 0) return 0; return static_cast<ItemStack_140e32d20*>(data) + size; }
    int BSTArray_ForEach_6(struct VisitState_140e32d20* visitor);
};

struct ItemRequirements_140e32d20
{
    char pad00[8];
    uint32_t expected;                // 0x08
};

struct VisitState_140e32d20
{
    ItemRequirements_140e32d20* required;
    bool found;                     // 0x08
};

bool BGSInventoryItem_IsEquipped(const ItemStack_140e32d20* stack, unsigned index);
bool TESPackage_FormMatchesPackageObjectType(Form_140e32d20* a, uint32_t b);

int StackArray_140e32d20::BSTArray_ForEach_6(VisitState_140e32d20* visitor)
{
    ItemStack_140e32d20* it = begin();
    ItemStack_140e32d20* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (!BGSInventoryItem_IsEquipped(it, 0) && visitor->required->expected)
            TESPackage_FormMatchesPackageObjectType(it->form, visitor->required->expected);
        result = visitor->found == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32d20

// @f4 0x140e32db0
// BGSInventoryList::ForEach<`anonymous namespace'::EvaluateInventoryFunctor>   bgsinventorylist.h:147
namespace f4m_140e32dc0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e32dc0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140e32dc0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140e32dc0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e32dc0 {
    explicit ReadLockGuard140e32dc0(ReadWriteLock140e32dc0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140e32dc0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140e32dc0* lock;
};

struct Collection140e32dc0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e32dc0 lock;  // 78

    void BGSInventoryList_ForEach_3(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_6(void* items, void* argument) throw();

// Run BSTArray_ForEach_6 on the items under the read lock.
void Collection140e32dc0::BGSInventoryList_ForEach_3(void* argument)
{
    ReadLockGuard140e32dc0 guard(&lock);
    BSTArray_ForEach_6(items, argument);
}
}   // namespace f4m_140e32dc0

// @f4 0x140e32e00
// BGSEquipSlot::ForEachBaseSlot<<lambda_53d7a0a1fd8b49870dc0766381895211>,<lambda_0abed2774635d7eefb6804d0d777bef2> >   bgsequipslot.h:126
namespace f4m_140e32e10 {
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
}   // namespace f4m_140e32e10

// @f4 0x140e32ed0
// TESContainer::ForEachContainerObject<<lambda_207bcdb486faa7dbf76e5393ec3bcc08> >   tescontainer.h:183
namespace f4m_140e32ee0 {
extern bool BGSInventoryItem_IsEquipped(const void* item, uint32_t stackIndex);
extern bool TESPackage_FormMatchesPackageObjectType(void* form, uint32_t packageObjectType);

struct ContainerObject
{
    uint32_t uiCount;
    void* pObject;
};

struct InventoryStack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t uiCount;
};

struct InventoryItem
{
    void* pObject;
    InventoryStack* pStack;
};

struct PackageTarget
{
    uint64_t unk00;
    uint32_t uiObjectType;
};

struct VisitorState
{
    PackageTarget* pTarget;
    bool bFound;
};

struct ContainerVisitor
{
    InventoryItem* pItem;
    VisitorState* pState;

    uint32_t operator()(ContainerObject* pObject) const
    {
        uint32_t result = 1;
        if (pObject)
        {
            InventoryItem* item = pItem;
            uint32_t count = pObject->uiCount;
            item->pObject = pObject->pObject;
            InventoryStack* stack = item->pStack;
            if (stack)
            {
                if (count < 1)
                    count = 1;
                stack->uiCount = count;
            }

            InventoryItem* checkItem = pItem;
            VisitorState* state = pState;
            if (!BGSInventoryItem_IsEquipped(checkItem, 0))
            {
                uint32_t objectType = state->pTarget->uiObjectType;
                if (objectType != 0)
                {
                    TESPackage_FormMatchesPackageObjectType(checkItem->pObject, objectType);
                }
            }
            result = state->bFound == false ? 1 : 0;
        }
        return result;
    }
};

struct TESContainer
{
    void* pVtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    uint32_t TESContainer_ForEachContainerObject(const ContainerVisitor& arFunc);
};

// src: PC_PDB_2019 0x140e32ee0
uint32_t TESContainer::TESContainer_ForEachContainerObject(const ContainerVisitor& arFunc)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        result = arFunc(pContainerObjectsA[i]);
        if (result != 1)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_140e32ee0

// @f4 0x140e32fa0
// TESContainer::ForEachContainerObject<<lambda_d139ecb72b1447dc518c60580302c69a> >   tescontainer.h:183
namespace f4m_140e32fb0 {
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

uint32_t BuildMultiTargetObjectListFunctor_op_call(void* owner, Target* target);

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
        result = BuildMultiTargetObjectListFunctor_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_2(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140e32fb0

// @f4 0x140e33030
// TESContainer::ForEachContainerObject<<lambda_f96015946e0dd7991d09fa2a37e264de> >   tescontainer.h:183
namespace f4m_140e33040 {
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

uint32_t AIProcessPriv_AddIfHelper_op_call(void* owner, Target* target);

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
        result = AIProcessPriv_AddIfHelper_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_3(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140e33040

// @f4 0x140e332e0
// QuickSort<TESPackage *,int __cdecl(TESPackage *,TESPackage *),BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_140e332f0 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_140e332f0

// @f4 0x140e33360
// SortedInsert<EquippedItem,ArrayQuickSortFunctor<EquippedItem>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140e33370 {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140e33370

// @f4 0x140e333a0
// SortedInsert<EquippedItem,BSTArrayHeapAllocator>   bstarrayalg.inl:346
namespace f4m_140e333b0 {
class TESBoundObject;
class TBO_InstanceData;
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance {
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};
class EquippedItem {
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    EquippedItemData* spData;
public:
    bool operator>(const EquippedItem& rhs) const { return EquipIndex > rhs.EquipIndex; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140e333b0
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<EquippedItem, BSTArrayHeapAllocator>&, const EquippedItem&);
}   // namespace f4m_140e333b0

// @f4 0x140e33440
// BSScrapArray<ObjectstoAcquire>::BSScrapArray<ObjectstoAcquire>   bsscraparray.inl:23
namespace f4m_140e33450 {
struct InitializedOwner140e33450 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner140e33450* BSScrapArray_ctor(InitializedOwner140e33450* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_140e33450

// @f4 0x140e334a0
// BSTArray<ObjectstoAcquire,BSScrapArrayAllocator>::BSTArray<ObjectstoAcquire,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140e334b0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140e334b0

// @f4 0x140e33590
// EquippedItem::EquippedItem   aiprocess.h:289
namespace f4m_140e335a0 {
// The base copy.  src: traced callee
extern "C" void BGSObjectInstance_ctor(void* self, const void* src);

// The reference-counted object.  src: reasoned name
struct RefCounted {
    void* m_pVTable;          // +0x00
    volatile long m_lCount;   // +0x08
};

// The holder.  src: reasoned name
struct Holder {
    void* m_pField0;         // +0x00
    void* m_pField8;         // +0x08
    void* m_pField10;        // +0x10
    uint32_t m_uField18;     // +0x18
    uint8_t m_pad1c[4];
    RefCounted* m_pField20;  // +0x20
};

// Copies the base and stores the arguments.  src: reasoned name
Holder* EquippedItem_ctor(Holder* self, const void* src, void* a3, volatile uint32_t a4, RefCounted* a5)
{
    BGSObjectInstance_ctor(self, src);
    self->m_pField10 = a3;
    self->m_uField18 = a4;
    self->m_pField20 = a5;

    if (a5)
        _InterlockedIncrement(&a5->m_lCount);

    return self;
}
}   // namespace f4m_140e335a0

// @f4 0x140e335e0
// EvaluateForAcquire_Results::EvaluateForAcquire_Results   aiprocesspriv.h:95
namespace f4m_140e335f0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
	char pad3c[0x4];
	Member40_Object k40;
};

void BSTArrayBase_ctor(void*);

Object* EvaluateForAcquire_Results_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	BSTArrayBase_ctor(&apThis->k40);
	return apThis;
}
}   // namespace f4m_140e335f0

// @f4 0x140e33620
// `anonymous namespace'::EvaluateGenericLocation_Results::EvaluateGenericLocation_Results   aiprocess.cpp:751
namespace f4m_140e33630 {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	Member28_Object k28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

void BSTArrayBase_ctor(void*);

Object* EvaluateGenericLocation_Results_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	BSTArrayBase_ctor(&apThis->k28);
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_140e33630

// @f4 0x140e336f0
// BSScrapArray<ObjectstoAcquire>::~BSScrapArray<ObjectstoAcquire>
namespace f4m_140e33700 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_140e33700

// @f4 0x140e33710
// BSSimpleList<ObjectstoAcquire *>::~BSSimpleList<ObjectstoAcquire *>   bssimplelist.inl:40
namespace f4m_140e33720 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor_2(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor_2(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140e33720

// @f4 0x140e337b0
// BSTArray<ObjectstoAcquire,BSScrapArrayAllocator>::~BSTArray<ObjectstoAcquire,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140e337c0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_140e337c0

// @f4 0x140e337f0
// EvaluateForAcquire_Results::~EvaluateForAcquire_Results
namespace f4m_140e33800 {
extern "C" {
    void BSTArray_Clear(void* self, uint8_t param);
    void BSTArrayBase_dtor(void* self);
}

void EvaluateForAcquire_Results_dtor(void* self) {
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = p + 0x28;
    BSTArray_Clear(rbx, 1);
    BSTArrayBase_dtor(rbx + 0x18);
}
}   // namespace f4m_140e33800

// @f4 0x140e33820
// `anonymous namespace'::EvaluateGenericLocation_Results::~EvaluateGenericLocation_Results
namespace f4m_140e33830 {
// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>): the allocator of scrap-heap arrays.
class BSScrapArrayAllocator {
public:
    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name. An object with a scrap-heap array at +0x10.
struct ScrapArrayOwner10 {
    char unk00[0x10];
    ScrapArrayParts array;  // 10
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);  // frees the scrap block
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor

// src: reasoned name (the array member's destructor, written out). Frees the block, empties the array and destroys
// the base part.
void EvaluateGenericLocation_Results_dtor(ScrapArrayOwner10* owner)
{
    ScrapArrayParts* array = &owner->array;
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_140e33830

// @f4 0x140e33850
// ObjectstoAcquire::~ObjectstoAcquire   aiprocesspriv.h:88
namespace f4m_140e33860 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void ExtraDataList_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ObjectstoAcquire_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            ExtraDataList_dtor(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140e33860

// @f4 0x140e338b0
// NiPointer<EquippedItemData>::operator=   nismartpointer.h:155
namespace f4m_140e338c0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140e338c0

// @f4 0x140e33950
// AIProcessPriv::AddIfHelper::operator()   aiprocess.cpp:1888
#pragma push_macro("MemoryManager_140e33960")
namespace f4m_140e33960 {
// addr: 0x140e33960
// src: AIProcessPriv_AddIfHelper_op_call PC_PDB_2019 0x140e33960, add matching inventory item to acquire results

struct Rec_140e33960
{
    volatile long refCount;
};

struct Stack_140e33960
{
    char pad[0x18];
    Rec_140e33960* pRecord;
};

struct Item_140e33960
{
    void* pObject;
    Stack_140e33960* spStack;
};

struct Entry_140e33960
{
    uint32_t handle;       // +0x00
    char pad0[4];
    void* pObject;         // +0x08
    uint32_t count;        // +0x10
    uint32_t maxCount;     // +0x14
    Rec_140e33960* pRecord;// +0x18
    uint32_t field20;      // +0x20
    uint8_t fa;
    uint8_t fb;
};

struct Results_140e33960
{
    char pad0[0x10];
    uint32_t objectType;   // +0x10
    char pad1[4];
    void* pForm;           // +0x18
    char pad2[8];
    char objectsToAcquire[8]; // +0x28
};

struct Helper_140e33960
{
    Results_140e33960* pResults;
    uint32_t hRef;
};

#define MemoryManager_140e33960 MemoryManager
class MemoryManager_140e33960
{
    friend uint32_t AIProcessPriv_AddIfHelper_op_call(Helper_140e33960*, Item_140e33960*);
public:
    void Deallocate(void* p, bool b);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern "C" bool TESPackage_FormMatchesPackageObjectType(void* pForm, uint32_t type);
extern "C" uint32_t BGSInventoryItem_SumStackCounts(Item_140e33960* item);
extern "C" uint32_t BSTArray_Add_3(void* arr, Entry_140e33960* e);
extern "C" void ExtraDataList_dtor(Rec_140e33960* r);

uint32_t AIProcessPriv_AddIfHelper_op_call(Helper_140e33960* self, Item_140e33960* item)
{
    Results_140e33960* r = self->pResults;
    if (!(r->objectType && TESPackage_FormMatchesPackageObjectType(item->pObject, r->objectType)) &&
        !(self->pResults->pForm && self->pResults->pForm == item->pObject) &&
        (self->pResults->objectType || self->pResults->pForm))
        return 1;

    Entry_140e33960 e;
    e.pRecord = 0;
    e.pObject = item->pObject;
    e.fa = 0;
    e.fb = 0;
    e.maxCount = 0x7fffffff;
    e.field20 = 2;
    e.handle = self->hRef;
    e.count = BGSInventoryItem_SumStackCounts(item);
    if (Rec_140e33960* p = item->spStack->pRecord)
    {
        _InterlockedIncrement(&p->refCount);
        e.pRecord = p;
    }
    BSTArray_Add_3(self->pResults->objectsToAcquire, &e);
    if (Rec_140e33960* q = e.pRecord)
    {
        if (_InterlockedDecrement(&q->refCount) == 0)
        {
            Rec_140e33960* q2 = e.pRecord;
            ExtraDataList_dtor(q2);
            if (DAT_1438cce00 != 2)
                MemoryManager_140e33960::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager_140e33960*)DAT_1438cc980)->Deallocate(q2, false);
        }
    }
    return 1;
}
}   // namespace f4m_140e33960
#pragma pop_macro("MemoryManager_140e33960")

// @f4 0x140e33cc0
// `anonymous namespace'::EvaluateInventoryFunctor::operator()   aiprocess.cpp:767
namespace f4m_140e33cd0 {
extern "C" bool BGSInventoryItem_IsEquipped(void* self, uint32_t value);
extern "C" void TESPackage_FormMatchesPackageObjectType(void* self, uint32_t value);

struct FUN_140e33cd0_Struct {
    uint64_t* unk00;
    uint8_t unk08;
};

extern "C" bool EvaluateInventoryFunctor_op_call(FUN_140e33cd0_Struct* self, void* param)
{
    if (!BGSInventoryItem_IsEquipped(param, 0)) {
        uint64_t* p = self->unk00;
        uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (value != 0) {
            TESPackage_FormMatchesPackageObjectType(*reinterpret_cast<void**>(param), value);
        }
    }
    return self->unk08 == 0;
}
}   // namespace f4m_140e33cd0

// @f4 0x140e33d10
// `anonymous namespace'::SearchEquippedItemsFunctor::operator()   aiprocess.cpp:2471
namespace f4m_140e33d20 {
// An entry with an id and an optional text.  src: reasoned name
struct Entry {
    void* id;     // +0x00
    char pad08[8];
    void* text;   // +0x10
};

// Compares two texts.  src: reasoned name
extern "C" bool BGSEquipSlot_CheckForSlotConflict(void* left, void* right);

// Reports whether two entries identify the same thing.  src: reasoned name
bool SearchEquippedItemsFunctor_op_call(void* unused, Entry* left, Entry* right)
{
    return left->id == right->id &&
           (right->text == NULL || BGSEquipSlot_CheckForSlotConflict(left->text, right->text) != 0);
}
}   // namespace f4m_140e33d20

// @f4 0x140e33d60
// BSSimpleList<ObjectstoAcquire *>::`scalar deleting destructor'
namespace f4m_140e33d70 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct ReleasedObject;

void BSSimpleList_RemoveAll(ReleasedObject* object, uint64_t first, uint64_t second);

// Object whose teardown is one release call.
struct ReleasedObject
{
    ReleasedObject* BSSimpleList_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: releases the object's contents, then frees it when asked to.
ReleasedObject* ReleasedObject::BSSimpleList_scalar_deleting_destructor(uint32_t flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140e33d70

// @f4 0x140e33dc0
// BGSVisitProceduresInitActorAnimPose::`scalar deleting destructor'
namespace f4m_140e33dd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIVisitProcedures@@)
class IVisitProcedures {
public:
    virtual ~IVisitProcedures() {}
};

// src: RTTI (.?AVBGSVisitProceduresInitActorAnimPose@@)
class BGSVisitProceduresInitActorAnimPose : public IVisitProcedures {
public:
    virtual ~BGSVisitProceduresInitActorAnimPose() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of BGSVisitProceduresInitActorAnimPose's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BGSVisitProceduresInitActorAnimPose::ScalarDeletingDestructor(unsigned int flags)
{
    this->BGSVisitProceduresInitActorAnimPose::~BGSVisitProceduresInitActorAnimPose();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e33dd0

// @f4 0x140e33e10
// BGSVisitProceduresProcess::`scalar deleting destructor'
namespace f4m_140e33e20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIVisitProcedures@@)
class IVisitProcedures {
public:
    virtual ~IVisitProcedures() {}
};

// src: RTTI (.?AVBGSVisitProceduresProcess@@)
class BGSVisitProceduresProcess : public IVisitProcedures {
public:
    virtual ~BGSVisitProceduresProcess() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of BGSVisitProceduresProcess's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BGSVisitProceduresProcess::ScalarDeletingDestructor(unsigned int flags)
{
    this->BGSVisitProceduresProcess::~BGSVisitProceduresProcess();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e33e20

// @f4 0x140e33e60
// ObjectstoAcquire::`scalar deleting destructor'
namespace f4m_140e33e70 {
// src: reasoned name (a ref-counted handle releaser: drops the owned block,
// optionally reports this object to the heap tracker as well).

extern "C" long _InterlockedDecrement(volatile long *Addend);

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

void ExtraDataList_dtor(void *block);
void MemoryManager_UpdateInitState(void *heap, int32_t *state);
void MemoryManager_Deallocate(void *heap, void *block, bool aligned);

// The heap-tracked block held by the owner; its first word is a ref count.
struct Block_140e33e70
{
    long refCount;  // 0x00
};

// Owner of one ref-counted block.  src: reasoned name (only +0x18 is used).
struct Owner_140e33e70
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    Block_140e33e70* block;  // 0x18
};

Owner_140e33e70* ReleaseOwner(Owner_140e33e70* self, uint32_t flags)
{
    Block_140e33e70* block = self->block;
    if (block) {
        if (_InterlockedDecrement(&block->refCount) == 0) {
            ExtraDataList_dtor(block);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140e33e70

// @f4 0x140e33f00
// BSTArray<ObjectstoAcquire,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140e33f10 {
struct RefCountedData {
    long refCount;
};

struct SharedPointer {
    SharedPointer(const SharedPointer& other) : object(other.object) {
        if (other.object)
            _InterlockedIncrement(&other.object->refCount);
    }

    RefCountedData* object;
};

struct ScrapEntry {
    uint32_t id;
    void* ptr;
    uint32_t valueA;
    uint32_t valueB;
    SharedPointer shared;
    uint32_t valueC;
    uint8_t flagA;
    uint8_t flagB;
};

struct ScrapEntryArray : BSScrapArrayAllocator {
    BSTArrayBase base;
};

// Appends a copy of the entry and returns its index, or -1 when the array cannot grow.
uint32_t BSTArray_Add_3(ScrapEntryArray* self, const ScrapEntry* entry) {
    uint32_t currentCapacity = self->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, currentCapacity, sizeof(ScrapEntry));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapEntry*>(self->data)[index]) ScrapEntry(*entry);
    return index;
}
}   // namespace f4m_140e33f10

// @f4 0x140e33fb0
// BSSimpleList<ObjectstoAcquire *>::AddHead   bssimplelist.inl:93
namespace f4m_140e33fc0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140e33fc0

// @f4 0x140e34060
// BSTArray<ObjectstoAcquire,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140e34070 {
struct ObjectstoAcquire;  // ObjectstoAcquire
class ScrapHeap;

// BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>
struct ObjectstoAcquireArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ObjectstoAcquireArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(ObjectstoAcquire) */);
}
}   // namespace f4m_140e34070

// @f4 0x140e340a0
// BSTArray<ObjectstoAcquire,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140e340b0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, uint32_t* apFence) throw();

struct Record_140080790
{
    volatile long refCount;

    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
    }
};
void ClearEmbeddedList(Record_140080790* p) throw();

struct ObjectstoAcquire
{
    char pad00[0x18];
    Record_140080790* pList;
    char pad20[8];
};

template <class T, class A> class BSTArray;

template <>
class BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140e340b0
void BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::Clear(bool abFreeMemory)
{
    ObjectstoAcquire* items = (ObjectstoAcquire*)data;
    if (items)
    {
        uint32_t n = size;
        if (n)
        {
            uint64_t remaining = n;
            ObjectstoAcquire* it = items;
            do
            {
                Record_140080790* p = it->pList;
                if (p && _InterlockedDecrement(&p->refCount) == 0)
                {
                    ClearEmbeddedList(p);
                    delete p;
                }
                ++it;
            } while (--remaining != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140e340b0

// @f4 0x140e34160
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140e34170 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x10];
    Object4* m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear_2(Object* apArg1, unsigned char apArg2)
{
    Object3* value8 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m18 != 0)
                {
                    Object4* value5 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace f4m_140e34170

// @f4 0x140e341f0
// BSTArray<ObjectstoAcquire,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140e34200 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct Record_140080790 {
    long refs;
};
extern void ExtraDataList_dtor(Record_140080790*);

struct ObjectstoAcquire {
    unsigned handle;
    unsigned char state[20];
    Record_140080790* records;
    unsigned char acquisitionState[8];

    ~ObjectstoAcquire() {
        Record_140080790* old = records;
        if (old && !_InterlockedDecrement(&old->refs)) {
            ExtraDataList_dtor(old);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, old, false);
        }
    }
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140e34200
void BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObjectstoAcquire* items = static_cast<ObjectstoAcquire*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        items[i].~ObjectstoAcquire();
}
}   // namespace f4m_140e34200

// @f4 0x140e34280
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140e34290 {
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class EquippedItemData : public NiRefObject {};
class TESForm;
class BGSEquipSlot;

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() throw() {
        TBO_InstanceData* old = instanceData;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};

class EquippedItem {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    EquippedItemData* data;

    ~EquippedItem() throw() {
        EquippedItemData* old = data;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140e34290
void BSTArray<EquippedItem, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    EquippedItem* item = static_cast<EquippedItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~EquippedItem();
}
}   // namespace f4m_140e34290

// @f4 0x140e343f0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140e34400 {
struct RefTarget_140e34400 {
    void* unk00;                         
    long refCount;                       
};

struct Element_140e34400 {
    void* unk00;                         
    void* unk08;                         
    uint64_t unk10;                      
    uint32_t unk18;                      
    uint32_t unk1c;                      
    RefTarget_140e34400* ref;            
};

struct Object_140e34400 {
    BSTArrayHeapAllocator allocator;     
    BSTArrayBase base;                   
};

extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase* arrayBase, BSTArrayBase::IAllocatorFunctor& functor,
                              void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

extern "C" void BGSObjectInstance_ctor(Element_140e34400* destination, Element_140e34400* source);

bool BSTArray_Insert(Object_140e34400* array, uint32_t index, Element_140e34400* source)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool result = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data,
                                array->allocator.capacity, index, sizeof(Element_140e34400));
    if (result) {
        Element_140e34400* element = (Element_140e34400*)array->allocator.data + index;
        if (element != 0) {
            BGSObjectInstance_ctor(element, source);
            element->unk10 = source->unk10;
            element->unk18 = source->unk18;
            element->ref = source->ref;
            RefTarget_140e34400* retained = source->ref;
            if (retained)
                _InterlockedIncrement(&retained->refCount);
            element->ref = retained;
        }
    }
    return result;
}
}   // namespace f4m_140e34400

// @f4 0x140e344b0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140e344c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 40);
}
}   // namespace f4m_140e344c0

// @f4 0x140e34530
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140e34540 {
struct EquippedItem;  // EquippedItem

// BSTArray<EquippedItem, BSTArrayHeapAllocator>
struct EquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EquippedItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(EquippedItem) */);
}
}   // namespace f4m_140e34540

// @f4 0x140e34600
// BSSimpleList<ObjectstoAcquire *>::Remove   bssimplelist.inl:125
namespace f4m_140e34610 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140e34610

// @f4 0x140e34730
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140e34740 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Released_140e34740
{
    virtual void* DeleteThis(uint32_t flags);
    volatile long refCount;
};

struct Counted_140e34740
{
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct Entry_140e34740
{
    void* pad00;
    Released_140e34740* object;     // 0x08
    char pad10[0x10];
    Counted_140e34740* counted;     // 0x20
};

struct Slot_140e34740
{
    Released_140e34740* object;
    char pad08[0x10];
    Counted_140e34740* counted;
    char pad20[8];
};

class EntryArray_140e34740
{
public:
    Entry_140e34740* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    BSTArrayBase base;          // 0x10

    void BSTArray_DestructItems(uint32_t index, uint32_t count);
    void BSTArray_Remove(uint32_t index, uint32_t count);
};

void EntryArray_140e34740::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
        {
            if (base.size)
            {
                Slot_140e34740* it = reinterpret_cast<Slot_140e34740*>(reinterpret_cast<char*>(data) + 8);
                uint64_t i = base.size;
                do
                {
                    Counted_140e34740* counted = it->counted;
                    if (counted && AtomicDecrement(&counted->refCount) == 0)
                        counted->Destroy();
                    Released_140e34740* object = it->object;
                    if (object && AtomicDecrement(&object->refCount) == 0)
                        object->DeleteThis(1);
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    BSTArray_DestructItems(index, count);
    base.MoveItems(data, index, index + count, base.size - index - count, sizeof(Entry_140e34740));
    base.size -= count;
}
}   // namespace f4m_140e34740

// @f4 0x140e34800
// BSSimpleList<ObjectstoAcquire *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140e34810 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSSimpleList_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140e34810

// @f4 0x142aa7cc0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa7cd0 {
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
}   // namespace f4m_142aa7cd0

// @f4 0x142aa7cf0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa7d00 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa7d00

// @f4 0x142aa7d00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142aa7d10 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa7d10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aa7d10

// @f4 0x142aa7d50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa7d60 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa7d60

// @f4 0x142aa7d60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aa7d70 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa7d70

// @f4 0x142aa7d70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa7d80 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa7d80

// @f4 0x142aa7d80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa7d90 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa7d90

// @f4 0x142aa7d90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa7da0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa7da0

// @f4 0x142aa7da0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa7db0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aa7db0

// @f4 0x142aa7db0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa7dc0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa7dc0

// @f4 0x142aa7dd0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa7de0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa7de0

// @f4 0x142aa7df0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa7e00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa7e00

// @f4 0x142aa7e00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa7e10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa7e10

// @f4 0x142aa7e20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa7e30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa7e30

// @f4 0x142aa7e40
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aa7e50 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aa7e50

// @f4 0x142aa7e60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa7e70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa7e70

// @f4 0x142aa7e80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa7e90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa7e90

// @f4 0x142aa7ea0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa7eb0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac7434;
extern float DAT_145ac7438;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac7434 = fBS2HkScaleSC_f;
	DAT_145ac7438 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa7eb0

// @f4 0x142aa7ed0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa7ee0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac7424;
extern float DAT_145ac7428;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac7424 = fHk2BSScaleSC;
	DAT_145ac7428 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa7ee0

// @f4 0x142bdf3a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdf3b0 {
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
void DestroyNiPtrArray_142bdf3b0() {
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
}   // namespace f4m_142bdf3b0

// @f4 0x142bdf400
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdf410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdf410

// @f4 0x142bdf410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bdf420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdf420

// @f4 0x142bdf420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdf430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdf430

// @f4 0x142bdf430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bdf440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdf440

// @f4 0x142bdf440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdf450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdf450

// @f4 0x142bdf450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdf460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bdf460
