#include "f4_common.h"
#include "BSTArray.h"
#include "NiAVObject.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <cstdint>
#include "NiPoint3.h"
#include <BSTArray.h>
#include <cstdlib>
#include <cstring>

// @f4 0x140fa4170
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa4180 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa4180

// @f4 0x140fa41c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa41d0 {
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
}   // namespace f4m_140fa41d0

// @f4 0x140fa4e50
// BeamProjectile::GetCastResultValid   beamprojectile.cpp:573
namespace f4m_140fa4e60 {
bool BeamProjectile_GetCastResultValid(const void* self)
{
    return *reinterpret_cast<const uint64_t*>(static_cast<const unsigned char*>(self) + 0x370) != 0xffffffffffffffffULL;
}
}   // namespace f4m_140fa4e60

// @f4 0x140fa4e70
// BeamProjectile::ProcessEvent   beamprojectile.cpp:478
namespace f4m_140fa4e80 {
extern "C" float BeamProjectile_FindBeamLength(void* self, void* arg);
extern "C" void ScaleBeamUtil_ScaleYRotation(void* self, float value);

struct Cls_140fa4e80 {
    uint8_t unk00[0x220];
    float f220;
};

extern "C" int BeamProjectile_ProcessEvent(Cls_140fa4e80* self)
{
    Cls_140fa4e80* obj = reinterpret_cast<Cls_140fa4e80*>(reinterpret_cast<uint8_t*>(self) - 0x270);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn460)(void*);
    void* result = reinterpret_cast<Fn460>(vtable[0x460 / 8])(obj);
    float f = BeamProjectile_FindBeamLength(obj, result);
    if (f > 0.0f && result != nullptr) {
        float value = obj->f220 / f;
        ScaleBeamUtil_ScaleYRotation(result, value);
    }
    return 0;
}
}   // namespace f4m_140fa4e80

// @f4 0x140fa4ed0
// BeamProjectile::IsBeamProjectile   beamprojectile.cpp:88
namespace f4m_140fa4ee0 {
class BeamProjectile;

bool BeamProjectile_IsBeamProjectile(const BeamProjectile*)
{
    return true;
}
}   // namespace f4m_140fa4ee0

// @f4 0x140fa4ee0
// BeamProjectile::InitializeImpl   beamprojectile.cpp:77
namespace f4m_140fa4ef0 {
// Stand-in for the projectile base returned by GetProjectileBase.
struct ProjectileBase
{
    char unk00[0xc0];
    unsigned int iFlags; // Data.iFlags // src: PDB 1.10.155
};

// Stand-in for BeamProjectile; only the flag field this function touches.
struct BeamProjectile
{
    char unk00[0x260];
    unsigned __int64 uiFlags; // src: PDB 1.10.155

    char InitializeImpl(); // src: PDB 1.10.155
};

ProjectileBase* Projectile_GetProjectileBase(BeamProjectile* projectile);

char BeamProjectile::InitializeImpl()
{
    this->uiFlags |= 0x2009u;

    ProjectileBase* base = Projectile_GetProjectileBase(this);
    unsigned char invertedFlag = (unsigned char)~(base->iFlags >> 12);
    if ((invertedFlag & 1) != 0)
        this->uiFlags |= 0x20u;
    else
        this->uiFlags &= ~0x20uLL;

    unsigned __int64 uiFlags = this->uiFlags;
    char result = (char)((unsigned char)uiFlags >> 4);
    if ((result & 1) == 0)
        this->uiFlags = uiFlags | 2;
    return result;
}
}   // namespace f4m_140fa4ef0

// @f4 0x140fa4f50
// BeamProjectile::Relaunch   beamprojectile.cpp:579
namespace f4m_140fa4f60 {
// An object with a byte flag at +0x37e.  src: reasoned name
struct Object {
    char unknown000[0x37e];
    uint8_t flag;

    void BeamProjectile_Relaunch();
};

void Projectile_Relaunch(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BeamProjectile_Relaunch()
{
    Projectile_Relaunch(this);
    flag = 0;
}
}   // namespace f4m_140fa4f60

// @f4 0x140fa4f80
// BeamProjectile::PostLoad3D   beamprojectile.cpp:121
namespace f4m_140fa4f90 {
// src: RTTI (BeamProjectile vtable, slot 206)
class BeamProjectile
{
public:
    void CullModel(NiAVObject* model);
};

// src: reasoned name. Hides the given 3D model by app-culling it.
void BeamProjectile::CullModel(NiAVObject* model)
{
    if (model)
        model->SetAppCulled(true);
}
}   // namespace f4m_140fa4f90

// @f4 0x140fa4fa0
// BeamProjectile::Handle3DLoaded   beamprojectile.cpp:129
namespace f4m_140fa4fb0 {
class Object;
struct Local8;

class Object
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
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};

struct Local8
{
	Object* p0;
};

void BSVisit_TraverseScenegraphNodes(unsigned __int64, void*);

void BeamProjectile_Handle3DLoaded(Object* apThis)
{
	Local8 kLocal8;
	unsigned __int64 r0 = apThis->V140();
	kLocal8.p0 = apThis;
	BSVisit_TraverseScenegraphNodes(r0, &kLocal8);
}
}   // namespace f4m_140fa4fb0

// @f4 0x140fa5200
// BeamProjectile::Set3D   beamprojectile.cpp:141
namespace f4m_140fa5210 {
extern "C" void BSVisit_TraverseScenegraphNodes_2(void* self, void* arg);
extern "C" void Projectile_Set3D(void* self, void* arg, uint8_t flag);

extern "C" void BeamProjectile_Set3D(void* self, void* arg, uint8_t flag)
{
    void* result = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(self))[0x460 / 8])(self);
    if (result != nullptr && result != arg) {
        void* local = self;
        BSVisit_TraverseScenegraphNodes_2(result, &local);
    }
    Projectile_Set3D(self, arg, flag);
}
}   // namespace f4m_140fa5210

// @f4 0x140fa5590
// BeamProjectile::GetKillOnCollision   beamprojectile.cpp:93
namespace f4m_140fa55a0 {
class BeamProjectile;

bool BeamProjectile_GetKillOnCollision(const BeamProjectile*)
{
    return false;
}
}   // namespace f4m_140fa55a0

// @f4 0x140fa55a0
// BeamProjectile::AddImpact   beamprojectile.cpp:415
namespace f4m_140fa55b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    float m0;
    float m4;
    float m8;
    uint8_t padc[0x14];
    void* m20;
    int m28;
    int m2c;
    uint8_t pad30[0x5];
    unsigned char m35;
};

struct Object2
{
    uint8_t pad0[0xc0];
    unsigned int mc0;
};

struct Object3
{
    uint8_t pad0[0x110];
    void* m110;
    uint8_t pad118[0x8];
    int m120;
    uint8_t pad124[0x154];
    unsigned char m278;
    uint8_t pad279[0x105];
    unsigned char m37e;
};

struct StackObj20
{
    void* m0;
    float m8;
    float mc;
    float m10;
};

extern "C" int BSUntypedPointerHandle_hNull;
extern "C" void BSTEventSource_Notify(void*, void*);
extern "C" void Projectile_ImpactData_dtor(void*);
extern "C" Object2* Projectile_GetProjectileBase(void*);
extern "C" unsigned char Projectile_IsValidImpact(void*, int, void*, int);
extern "C" int Projectile_AddImpact(void*, Object*);
extern "C" void Projectile_CheckExplosion(void*, float);

unsigned int BeamProjectile_AddImpact(Object3* apArg1, Object* apArg2)
{
    StackObj20 tmp;
    auto t1 = apArg2->m28;
    unsigned char result = Projectile_IsValidImpact(apArg2->m20, t1, apArg1, apArg2->m2c);
    if (result != 0)
    {
        Object2* result2 = (Object2*)Projectile_GetProjectileBase(apArg1);
        unsigned char flag = (unsigned char)(result2->mc0 >> 0xc);
        void* value10 = apArg1->m110;
        if ((1 & flag) != 0 && apArg1->m110 != 0)
        {
            void* value9 = apArg1->m110;
            if (apArg1->m120 != 0)
            {
                int value3 = apArg1->m120;
                void* value5 = apArg1->m110;
                void* cur = value5;
                unsigned __int64 cur2 = (unsigned int)value3;
                do
                {
                    Projectile_ImpactData_dtor(cur);
                    cur = (uint8_t*)cur + 0x60;
                    cur2 = cur2 - 1;
                } while ((cur2) != 0);
                value9 = cur;
            }
            apArg1->m120 = 0;
            value10 = value9;
        }
        float value11 = apArg2->m0;
        float value12 = apArg2->m4;
        tmp.m0 = apArg1;
        tmp.m8 = value11;
        float value13 = apArg2->m8;
        tmp.mc = value12;
        tmp.m10 = value13;
        BSTEventSource_Notify(&apArg1->m278, &tmp);
        int rv = Projectile_AddImpact(apArg1, apArg2);
        unsigned int result5 = (unsigned int)rv;
        if (rv != -1 && apArg2->m35 == 0)
        {
            Projectile_CheckExplosion(apArg1, 0.0f);
        }
        Object2* result7 = (Object2*)Projectile_GetProjectileBase(apArg1);
        unsigned char flag2 = (unsigned char)(result7->mc0 >> 0xc);
        if ((flag2 & 1) != 0 && result5 != (unsigned int)-1)
        {
            if (apArg1->m37e != 0)
            {
                (*(int*)((uint8_t*)apArg1->m110 + ((uint64_t)result5 * 3) * 32 + 0x20)) = BSUntypedPointerHandle_hNull;
            }
            (&apArg1->m37e)[0] = 1;
        }
        return result5;
    }
    return (unsigned int)-1;
}
}   // namespace f4m_140fa55b0

// @f4 0x140fa56f0
// BeamProjectile::ShouldUseDesiredTarget   beamprojectile.cpp:521
namespace f4m_140fa5700 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class BeamHandleRefObject {
public:
    virtual ~BeamHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct BeamShooterReference {
    uint8_t unk00[0x20];
    BeamHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct BeamShooterPointer {
    BeamShooterReference* object;

    BeamShooterPointer() : object(0) {}
    ~BeamShooterPointer()
    {
        if (object) {
            BeamHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct BeamRefHandle {
    uint32_t value;

    BeamRefHandle(const BeamRefHandle& other) : value(other.value) {}
};

extern BeamShooterReference* TESObjectREFR_pPlayerRefr;  // the player's reference

bool BSPointerHandleManagerInterface_GetSmartPointer(const BeamRefHandle& handle, BeamShooterPointer& reference) throw();  // LookupREFRByHandle

// src: reasoned layout from this function: a global holding two projectiles while its mode (+0x40) is 1
struct BeamProjectileTracker {
    uint8_t unk00[0x40];
    int mode;           // 40
    uint8_t unk44[0x14];
    void* projectileA;  // 58
    void* projectileB;  // 60
};

extern BeamProjectileTracker* DAT_1458e2a30;

extern uint32_t BSUntypedPointerHandle_hNull;  // the null reference handle

// src: RTTI (.?AVBeamProjectile@@, a Projectile); fields from this function
struct BeamProjectileView {
    uint8_t unk000[0x1a8];
    BeamRefHandle shooter;    // 1A8
    uint32_t unk1AC;          // 1AC (a second handle)
    uint8_t unk1B0[0x260 - 0x1b0];
    uint64_t flags260;        // 260

    bool IsFlag29() const
    {
        return (flags260 >> 29) & 1;
    }
};

// src: RTTI (slot 233 of BeamProjectile's vtable); the function's name is not known. True when the projectile is
// flagged (bit 29 of +0x260); otherwise when it has a second handle, the tracker holds it (in mode 1) and its shooter
// is the player.
bool BeamProjectile_ShouldUseDesiredTarget(BeamProjectileView* projectile)
{
    bool result = projectile->IsFlag29();
    if (!result && projectile->unk1AC != BSUntypedPointerHandle_hNull) {
        BeamProjectileTracker* tracker = DAT_1458e2a30;
        if (tracker->mode == 1 && (projectile == tracker->projectileA || projectile == tracker->projectileB)) {
            BeamShooterPointer shooter;
            BSPointerHandleManagerInterface_GetSmartPointer(BeamRefHandle(projectile->shooter), shooter);
            result = shooter.object && shooter.object == TESObjectREFR_pPlayerRefr;
        }
    }
    return result;
}
}   // namespace f4m_140fa5700

// @f4 0x140fa57b0
// BeamProjectile::SaveGame   beamprojectile.cpp:486
namespace f4m_140fa57c0 {
void Projectile_SaveGame();

void BeamProjectile_SaveGame(void)
{
    Projectile_SaveGame();
    return;
}
}   // namespace f4m_140fa57c0

// @f4 0x140fa57c0
// BeamProjectile::LoadGame   beamprojectile.cpp:493
namespace f4m_140fa57d0 {
void Projectile_LoadGame();

void BeamProjectile_LoadGame(void)
{
    Projectile_LoadGame();
    return;
}
}   // namespace f4m_140fa57d0

// @f4 0x140fa57d0
// BeamProjectile::InitLoadGame   beamprojectile.cpp:500
namespace f4m_140fa57e0 {
void Projectile_InitLoadGame();

void BeamProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}
}   // namespace f4m_140fa57e0

// @f4 0x140fa57e0
// BeamProjectile::FinishLoadGame   beamprojectile.cpp:507
namespace f4m_140fa57f0 {
void Projectile_FinishLoadGame();

void BeamProjectile_FinishLoadGame(void)
{
    Projectile_FinishLoadGame();
    return;
}
}   // namespace f4m_140fa57f0

// @f4 0x140fa57f0
// BeamProjectile::Revert   beamprojectile.cpp:514
namespace f4m_140fa5800 {
void Projectile_Revert();

void BeamProjectile_Revert(void)
{
    Projectile_Revert();
    return;
}
}   // namespace f4m_140fa5800

// @f4 0x140fa5800
// BeamProjectile::ScaleBeam3D   beamprojectile.cpp:446
namespace f4m_140fa5810 {
extern "C" float BeamProjectile_FindBeamLength(void* self);
extern "C" void ScaleBeamUtil_ScaleYRotation(void* self, float value);

extern "C" void BeamProjectile_ScaleBeam3D(void* self, void* param)
{
    float result = BeamProjectile_FindBeamLength(self);
    if (result > 0.0f && param != nullptr) {
        float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x220);
        value /= result;
        ScaleBeamUtil_ScaleYRotation(param, value);
    }
}
}   // namespace f4m_140fa5810

// @f4 0x140fa5850
// BeamProjectile::FindBeamLength   beamprojectile.cpp:458
namespace f4m_140fa5860 {
extern uint32_t DAT_145ad6c48;
extern void FindBeamLength_5_destroy_stbeamEnd();

void BSFixedString_ctor(void*, const char*);
int atexit_f(void (*func)());

class NiAVObject;
extern BSFixedString stbeamEnd_f;

class BeamProjectileBase
{
public:
    virtual NiAVObject* GetModel();
};

class BeamProjectile : public BeamProjectileBase
{
protected:
    float FindBeamLength(NiAVObject* obj);
private:
    uint8_t pad08[0x370];
public:
    float fBaseModelLength;
};

struct GetModelVTable {
    char pad[0x460];
    NiAVObject* (*pfnGetModel)(BeamProjectile*);
};

struct BSUtilities {
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool arg3, bool arg4);
};

// src: PC_PDB_2019 0x140fa5860
float BeamProjectile::FindBeamLength(NiAVObject* __formal)
{
    float length = fBaseModelLength;
    if (!(length > 0.0f)) {
        if (!(DAT_145ad6c48 & 1)) {
            DAT_145ad6c48 |= 1;
            BSFixedString_ctor(&stbeamEnd_f, "BeamEnd");
            atexit_f(FindBeamLength_5_destroy_stbeamEnd);
        }
        GetModelVTable* vt = *(GetModelVTable**)this;
        NiAVObject* model = vt->pfnGetModel(this);
        NiAVObject* beamEnd = BSUtilities::GetObjectByName(model, stbeamEnd_f, true, true);
        if (beamEnd) {
            length = *(float*)((uint8_t*)beamEnd + 0x64);
            fBaseModelLength = length;
        }
    }
    return length;
}
}   // namespace f4m_140fa5860

// @f4 0x140fa5910
// <lambda_bd5d6023ff084703540c4faf4a29a6ca>::operator()   beamprojectile.cpp:147
namespace f4m_140fa5920 {
struct NiRTTI {
    const char* name;
    const NiRTTI* baseRTTI;
};

class NiTimeController;

class NiObjectNET : public NiRefObject {
public:
    const char* name;
    NiTimeController* controllers;
};

class NiAVObject : public NiObjectNET {
};

class NiTimeController : public NiRefObject {
public:
    uint16_t flags;
    float frequency;
    float phase;
    float loKeyTime;
    float hiKeyTime;
    float startTime;
    float lastTime;
    float weightedTime;
    float scaledTime;
    NiObjectNET* target;
    NiTimeController* next;
};

struct BSProceduralGeomEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArrayHeapAllocator sinksAlloc;
    BSTArrayBase sinksBase;
    BSTArrayHeapAllocator pendingRegAlloc;
    BSTArrayBase pendingRegBase;
    BSTArrayHeapAllocator pendingUnregAlloc;
    BSTArrayBase pendingUnregBase;
    bool notifying;
};

class BSProceduralLightningController : public NiTimeController {
public:
    BSTEventSource<BSProceduralGeomEvent> eventSource;
};

struct Pad64 {
    uint64_t u0;
    uint64_t u1;
    uint64_t u2;
    uint64_t u3;
    uint64_t u4;
    uint64_t u5;
    uint64_t u6;
    uint64_t u7;
};

class Projectile {
public:
    virtual ~Projectile();

    Pad64 unk08;
    Pad64 unk48;
    Pad64 unk88;
    Pad64 unkc8;
    Pad64 unk108;
    Pad64 unk148;
    Pad64 unk188;
    Pad64 unk1c8;
    Pad64 unk208;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
};

class BeamProjectile : public Projectile, public BSTEventSink<BSProceduralGeomEvent> {
};

extern const NiRTTI BSProceduralLightningController_ms_RTTI;  // BSProceduralLightningController::Ni_RTTI
BSProceduralLightningController* NiObjectNET_GetController(NiObjectNET* obj, const NiRTTI* rtti);
void BSTEventSource_UnregisterSink(BSTEventSource<BSProceduralGeomEvent>* source, BSTEventSink<BSProceduralGeomEvent>* sink);

enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};

// Scenegraph visitor that detaches a BeamProjectile event sink from procedural lightning controllers.
struct UnregisterLightningSinkFunctor {
    BeamProjectile* beam;

    BSVisitControl operator()(NiAVObject* obj);
};

// src: reasoned
BSVisitControl UnregisterLightningSinkFunctor::operator()(NiAVObject* obj) {
    BSProceduralLightningController* controller = NiObjectNET_GetController(obj, &BSProceduralLightningController_ms_RTTI);
    if (controller) {
        BSTEventSource_UnregisterSink(&controller->eventSource, beam);
    }
    return kContinue;
}
}   // namespace f4m_140fa5920

// @f4 0x140fa5970
// ScaleBeamUtil::ScaleParticleSystem   beamprojectile.cpp:162
namespace f4m_140fa5980 {
// Gamebryo's run-time type information: a class name and the base class's RTTI.  src: modding community
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return pBaseRTTI; }

    const char* pcName;           // 0x00
    const NiRTTI* pBaseRTTI;      // 0x08
};

// src: RTTI; only what this function needs
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;                                                // slot 2

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        const NiRTTI* pRTTI = GetRTTI();
        while (pRTTI) {
            if (pRTTI == apRTTI)
                return true;
            pRTTI = pRTTI->GetBaseRTTI();
        }
        return false;
    }

    static NiObject* DynamicCast(const NiRTTI* apRTTI, NiObject* apObject)
    {
        return apObject && apObject->IsKindOf(apRTTI) ? apObject : 0;
    }
};

extern NiRTTI NiParticleSystem_ms_RTTI;      // NiParticleSystem::ms_RTTI (reasoned)
extern NiRTTI NiPSysCylinderEmitter_ms_RTTI;      // the RTTI of the modifiers whose size is scaled (reasoned)

// A particle modifier with a size factor at 0x7c (reasoned).
class NiPSysModifier : public NiObject {
public:
    char acUnknown10[0x7c - 0x10];
    float fScale;                 // 0x7c
};

// A Gamebryo pointer list node and list.  src: modding community
struct NiTListItem {
    NiTListItem* pNext;           // 0x00
    NiTListItem* pPrev;           // 0x08
    NiPSysModifier* pElement;     // 0x10
};

class BSGeometry : public NiObject {
public:
    char acUnknown10[0x160 - 0x10];
};

class NiParticleSystem : public BSGeometry {
public:
    unsigned int GetModifierCount() const { return uiModifierCount; }

    // Gamebryo's list walk: the element at the position, and the position moves on.
    typedef void* NiTListIterator;

    NiTListIterator GetHeadPos() const { return pModifierHead; }

    static NiPSysModifier* const& GetNext(NiTListIterator& arPos)
    {
        NiPSysModifier* const& rElement = static_cast<NiTListItem*>(arPos)->pElement;
        arPos = static_cast<NiTListItem*>(arPos)->pNext;
        return rElement;
    }

    NiPSysModifier* GetModifierAt(unsigned int auiIndex) const
    {
        if (auiIndex >= uiModifierCount)
            return 0;
        unsigned int i = 0;
        NiTListIterator kPos = GetHeadPos();
        while (kPos) {
            NiPSysModifier* pModifier = GetNext(kPos);
            if (i++ == auiIndex)
                return pModifier;
        }
        return 0;
    }

    char acUnknown160[0x170 - 0x160];
    NiTListItem* pModifierHead;   // 0x170
    NiTListItem* pModifierTail;   // 0x178
    unsigned int uiModifierCount; // 0x180
};

namespace ScaleBeamUtil {
    void ScaleParticleSystem(BSGeometry& arGeometry, float afScale);
}

// Scales the size of a beam's particles.  src: PC_PDB_2019 0x140fa5980
void ScaleBeamUtil::ScaleParticleSystem(BSGeometry& arGeometry, float afScale)
{
    NiParticleSystem* pSystem = static_cast<NiParticleSystem*>(NiObject::DynamicCast(&NiParticleSystem_ms_RTTI, &arGeometry));
    if (pSystem) {
        for (unsigned int i = 0; i < pSystem->GetModifierCount(); ++i) {
            NiPSysModifier* pModifier = static_cast<NiPSysModifier*>(NiObject::DynamicCast(&NiPSysCylinderEmitter_ms_RTTI, pSystem->GetModifierAt(i)));
            if (pModifier)
                pModifier->fScale *= afScale;
        }
    }
}
}   // namespace f4m_140fa5980

// @f4 0x140fa5d00
// <lambda_f53c9304c9d4d38b4b83bc24bd47d73e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa5d10 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f53c9304_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa5d10

// @f4 0x140fa5d80
// <lambda_7c6265b1953e0e0a00f388ab88da512d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa5d90 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7c6265b1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa5d90

// @f4 0x140fa5e10
// <lambda_6882efeac053298eada8499c8622b9a3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa5e20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6882efea_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fa5e20

// @f4 0x140fa5e30
// <lambda_6882efeac053298eada8499c8622b9a3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa5e40 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_6882efea(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fa5e40

// @f4 0x140fa5e80
// <lambda_63f82da83b95e924ccb716a9edc20ec8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa5e90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_63f82da8_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa5e90

// @f4 0x140fa5ed0
// <lambda_63f82da83b95e924ccb716a9edc20ec8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa5ee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_63f82da8(ManagedObject* const& object)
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
}   // namespace f4m_140fa5ee0

// @f4 0x140fa5fa0
// Find<BSTEventSink<BSProceduralGeomEvent> *,ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *,BSTEventSink<BSProceduralGeomEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSProceduralGeomEvent> *>   bstarrayalg.h:197
namespace f4m_140fa5fb0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_f(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fa5fb0

// @f4 0x140fa5ff0
// Find<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSProceduralGeomEvent> *>   bstarrayalg.h:220
namespace f4m_140fa6000 {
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
}   // namespace f4m_140fa6000

// @f4 0x140fa6040
// IsInArray<BSTEventSink<BSProceduralGeomEvent> *,ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *,BSTEventSink<BSProceduralGeomEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSProceduralGeomEvent>   bstarrayalg.h:305
namespace f4m_140fa6050 {
struct Entry;

struct EntryArray {
    Entry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    uint32_t Find(Entry* const& entry) const
    {
        uint32_t found = uint32_t(-1);
        for (uint32_t index = 0; index < count && found == uint32_t(-1); ++index) {
            if (entries[index] == entry)
                found = index;
        }
        return found;
    }

    uint32_t IsInArray_f(Entry* const& entry) const;
};

uint32_t EntryArray::IsInArray_f(Entry* const& entry) const
{
    return Find(entry) != uint32_t(-1) ? 1 : 0;
}
}   // namespace f4m_140fa6050

// @f4 0x140fa60a0
// IsInArray<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSProceduralGeomEvent> *>   bstarrayalg.h:310
namespace f4m_140fa60b0 {
struct BSTEventSinkBSProceduralGeomEvent;  // BSTEventSink<BSProceduralGeomEvent>

// BSTArray<BSTEventSink<BSProceduralGeomEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSProceduralGeomEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSProceduralGeomEventPtrArray& array, BSTEventSinkBSProceduralGeomEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSProceduralGeomEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fa60b0

// @f4 0x140fa6100
// BSVisit::TraverseScenegraphGeometries<ScaleBeamUtil::UpdateGeometryBoundFunc>   bsnodevisitation.h:130
namespace f4m_140fa6110 {
class NiNode;
class BSGeometry;

class NiAVObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* GetAsNiNode();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual BSGeometry* GetAsBSGeometry();
};

class NiNode : public NiAVObject
{
public:
    char pad[0x128 - sizeof(void*)];
    NiAVObject** m_kChildren_data;      // 0x128
    unsigned short m_kChildren_size;    // 0x130
    unsigned short m_kChildren_count;   // 0x132
};

class BSGeometry : public NiAVObject
{
public:
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void* v17();
};

namespace BSVisit {
enum BSVisitControl
{
    kContinue = 0,
    kSkip = 1,
    kStop = 2
};
}

namespace ScaleBeamUtil {
void UpdateBound(BSGeometry& geom, float scale);
struct UpdateGeometryBoundFunc
{
    float fScale;

    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry)
    {
        if (!apGeometry->v17())
            UpdateBound(*apGeometry, fScale);
        return BSVisit::kContinue;
    }
};
}

namespace BSVisit {

template <class F>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor);

// src: PC_PDB_2019 0x140fa6110
template <>
BSVisitControl TraverseScenegraphGeometries<ScaleBeamUtil::UpdateGeometryBoundFunc>(NiAVObject* apAVObject, ScaleBeamUtil::UpdateGeometryBoundFunc& visitor)
{
    BSVisitControl control = kContinue;
    if (apAVObject)
    {
        BSGeometry* geom = apAVObject->GetAsBSGeometry();
        if (geom)
        {
            control = visitor(geom);
        }
        else
        {
            NiNode* node = apAVObject->GetAsNiNode();
            if (node)
            {
                unsigned int count = node->m_kChildren_count;
                for (unsigned int i = 0; i < count; ++i)
                {
                    if (control == kSkip)
                        break;
                    NiAVObject* child = node->m_kChildren_data[i];
                    control = TraverseScenegraphGeometries<ScaleBeamUtil::UpdateGeometryBoundFunc>(child, visitor);
                }
            }
        }
    }
    return control;
}

}
}   // namespace f4m_140fa6110

// @f4 0x140fa61d0
// BSVisit::TraverseScenegraphNodes<<lambda_bd5d6023ff084703540c4faf4a29a6ca> >   bsnodevisitation.h:92
namespace f4m_140fa61e0 {
// src: PC_PDB_2019 0x140fa61e0

class NiRTTI;
class NiTimeController;
class NiNode;

class NiAVObject {
public:
    virtual ~NiAVObject() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual NiNode* IsNode() = 0;
};

class NiNode : public NiAVObject {
public:
    uint8_t pad08[0x120];
    NiAVObject** m_pBase;
    uint16_t m_usSize;
    uint16_t m_usFirstFree;
};

struct BSProceduralGeomEventSink {
    virtual ~BSProceduralGeomEventSink() = 0;
};

struct BeamProjectileBase {
    virtual ~BeamProjectileBase() = 0;
    uint8_t pad08[0x268];
};

struct BeamProjectile : public BeamProjectileBase, public BSProceduralGeomEventSink {
};

extern "C" {
extern NiRTTI BSProceduralLightningController_ms_RTTI;
NiTimeController* NiObjectNET_GetController(const NiAVObject* apObj, const NiRTTI* apRTTI);
void BSTEventSource_UnregisterSink(void* apSource, BSProceduralGeomEventSink* apSink);
}

namespace BSVisit {

enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};

struct UnregisterBeamSinkVisitor {
    BeamProjectile* pBeam;
};

// src: PC_PDB_2019 0x140fa61e0
BSVisitControl TraverseScenegraphNodes(NiAVObject* ap3D, UnregisterBeamSinkVisitor const& visitor) {
    BSVisitControl eResult = kContinue;
    if (ap3D) {
        NiNode* pNode = ap3D->IsNode();
        if (pNode) {
            NiTimeController* pCtrl = NiObjectNET_GetController(pNode, &BSProceduralLightningController_ms_RTTI);
            if (pCtrl) {
                BSTEventSource_UnregisterSink(reinterpret_cast<uint8_t*>(pCtrl) + 0x48, static_cast<BSProceduralGeomEventSink*>(visitor.pBeam));
            }
            uint16_t usCount = pNode->m_usFirstFree;
            for (uint32_t i = 0; i < usCount && eResult != kStop; ++i) {
                NiAVObject* pChild = pNode->m_pBase[i];
                if (pChild) {
                    eResult = TraverseScenegraphNodes(pChild, visitor);
                }
            }
        }
    }
    return eResult;
}

} // namespace BSVisit
}   // namespace f4m_140fa61e0

// @f4 0x140fa62a0
// BSVisit::TraverseScenegraphNodes<`anonymous namespace'::RegisterProceduralGeomFunctor>   bsnodevisitation.h:55
namespace f4m_140fa62b0 {
extern "C" const char BSProceduralLightningController_ms_RTTI[];
void* NiObjectNET_GetController(void* object, const void* typeInfo);

struct Context {
    uint8_t pad[0x270];
    uint8_t state[1];       // +0x270
};

struct Child;

struct NodeTarget {
    uint8_t pad[0x48];
    uint8_t slot[1];        // +0x48
};

struct Node {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual Node* GetRoot();            // vtable +0x20
    uint8_t pad[0x120];
    Child** children;                   // +0x128
    uint8_t pad2[2];
    uint16_t childCount;                // +0x132
};

struct Child;

void BSTEventSource_RegisterSink(void* slot, void* state);
int BSVisit_TraverseScenegraphNodes(Node* start, Context** ctx);

struct Child {
};

int BSVisit_TraverseScenegraphNodes(Node* start, Context** ctx)
{
    int result = 0;
    if (start) {
        Node* root = start->GetRoot();
        if (root) {
            NodeTarget* target = (NodeTarget*)NiObjectNET_GetController(root, BSProceduralLightningController_ms_RTTI);
            if (target) {
                Context* c = *ctx;
                BSTEventSource_RegisterSink(target->slot, c ? c->state : 0);
            }
            uint16_t count = root->childCount;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                if (root->children[i])
                    result = BSVisit_TraverseScenegraphNodes((Node*)root->children[i], ctx);
            }
        }
    }
    return result;
}
}   // namespace f4m_140fa62b0

// @f4 0x140fa6370
// BSTArray<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140fa6380 {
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
}   // namespace f4m_140fa6380

// @f4 0x140fa63c0
// BSTEventSource<BeamProjectileImpactEvent>::BSTEventSource<BeamProjectileImpactEvent>   bstevent.h:126
namespace f4m_140fa63d0 {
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
struct LockedLists140FA63D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140FA63D0();
};

// Starts unlocked with empty lists.
LockedLists140FA63D0::LockedLists140FA63D0() : flag(false)
{
}
}   // namespace f4m_140fa63d0

// @f4 0x140fa6430
// SettingT<INISettingCollection>::SettingT<INISettingCollection>   setting.h:1022
namespace f4m_140fa6440 {
void SettingT_InitCollection();
extern __declspec(thread) uint32_t etMemContextS;
extern char DAT_142c4a930[];
extern char* SettingT_pCollection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* SettingT_ctor(char* arg0, char* arg1, uint8_t arg2)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x8)) = arg2;
    *reinterpret_cast<char**>(arg0) = DAT_142c4a930;
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    char* value3 = SettingT_pCollection;
    char* value4 = *reinterpret_cast<char**>(value3);
    (*reinterpret_cast<void (***)(char*, char*)>(value3))[1](value3, arg0);
    etMemContextS = value1;
    return arg0;
}
}   // namespace f4m_140fa6440

// @f4 0x140fa64d0
// ProjectileLaunchData::ProjectileLaunchData
namespace f4m_140fa64e0 {
uint64_t BGSObjectInstance_ctor(uint64_t, uint64_t);

uint64_t ProjectileLaunchData_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>((arg1 + 0x30) - 0x2c) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>((arg1 + 0x30) - 0x28) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>((arg2 + 0x30) - 0x24);
    *reinterpret_cast<uint32_t*>((arg1 + 0x30) - 0x24) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>((arg2 + 0x30) - 0x20);
    *reinterpret_cast<uint32_t*>((arg1 + 0x30) - 0x20) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>((arg2 + 0x30) - 0x1c);
    *reinterpret_cast<uint32_t*>((arg1 + 0x30) - 0x1c) = value11;
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>((arg2 + 0x30) - 0x18);
    *reinterpret_cast<uint64_t*>((arg1 + 0x30) - 0x18) = value13;
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>((arg2 + 0x30) - 0x10);
    *reinterpret_cast<uint64_t*>((arg1 + 0x30) - 0x10) = value15;
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>((arg2 + 0x30) - 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x30) - 0x8) = value17;
    BGSObjectInstance_ctor((arg1 + 0x30), (arg2 + 0x30));
    const uint64_t value20 = *reinterpret_cast<const uint64_t*>(arg2 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg2 + 0x48);
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = value24;
    const uint32_t value26 = *reinterpret_cast<const uint32_t*>(arg2 + 0x50);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = value26;
    const uint32_t value28 = *reinterpret_cast<const uint32_t*>(arg2 + 0x54);
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = value28;
    const uint64_t value30 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = value30;
    const uint64_t value32 = *reinterpret_cast<const uint64_t*>(arg2 + 0x60);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = value32;
    const uint64_t value34 = *reinterpret_cast<const uint64_t*>(arg2 + 0x68);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = value34;
    const uint32_t value36 = *reinterpret_cast<const uint32_t*>(arg2 + 0x70);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = value36;
    const uint64_t value38 = *reinterpret_cast<const uint64_t*>(arg2 + 0x78);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = value38;
    const uint32_t value40 = *reinterpret_cast<const uint32_t*>(arg2 + 0x80);
    *reinterpret_cast<uint32_t*>(arg1 + 0x80) = value40;
    const uint32_t value42 = *reinterpret_cast<const uint32_t*>(arg2 + 0x84);
    *reinterpret_cast<uint32_t*>(arg1 + 0x84) = value42;
    const uint32_t value44 = *reinterpret_cast<const uint32_t*>(arg2 + 0x88);
    *reinterpret_cast<uint32_t*>(arg1 + 0x88) = value44;
    const uint32_t value46 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8c) = value46;
    const uint32_t value48 = *reinterpret_cast<const uint32_t*>(arg2 + 0x90);
    *reinterpret_cast<uint32_t*>(arg1 + 0x90) = value48;
    const uint8_t value50 = *reinterpret_cast<const uint8_t*>(arg2 + 0x94);
    *reinterpret_cast<uint8_t*>(arg1 + 0x94) = static_cast<uint8_t>(static_cast<uint32_t>(value50));
    const uint8_t value52 = *reinterpret_cast<const uint8_t*>(arg2 + 0x95);
    *reinterpret_cast<uint8_t*>(arg1 + 0x95) = static_cast<uint8_t>(static_cast<uint32_t>(value52));
    const uint8_t value54 = *reinterpret_cast<const uint8_t*>(arg2 + 0x96);
    *reinterpret_cast<uint8_t*>(arg1 + 0x96) = static_cast<uint8_t>(static_cast<uint32_t>(value54));
    const uint8_t value56 = *reinterpret_cast<const uint8_t*>(arg2 + 0x97);
    *reinterpret_cast<uint8_t*>(arg1 + 0x97) = static_cast<uint8_t>(static_cast<uint32_t>(value56));
    const uint8_t value58 = *reinterpret_cast<const uint8_t*>(arg2 + 0x98);
    *reinterpret_cast<uint8_t*>(arg1 + 0x98) = static_cast<uint8_t>(static_cast<uint32_t>(value58));
    const uint8_t value60 = *reinterpret_cast<const uint8_t*>(arg2 + 0x99);
    *reinterpret_cast<uint8_t*>(arg1 + 0x99) = static_cast<uint8_t>(static_cast<uint32_t>(value60));
    const uint8_t value62 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9a);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9a) = static_cast<uint8_t>(static_cast<uint32_t>(value62));
    const uint8_t value64 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9b);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9b) = static_cast<uint8_t>(static_cast<uint32_t>(value64));
    const uint8_t value66 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9c);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9c) = static_cast<uint8_t>(static_cast<uint32_t>(value66));
    const uint8_t value68 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9d);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9d) = static_cast<uint8_t>(static_cast<uint32_t>(value68));
    const uint8_t value70 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9e);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9e) = static_cast<uint8_t>(static_cast<uint32_t>(value70));
    return arg1;
}
}   // namespace f4m_140fa64e0

// @f4 0x140fa6870
// BSTArray<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140fa6880 {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBeamProjectileImpactEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140fa6880

// @f4 0x140fa68e0
// BSTEventSource<BeamProjectileImpactEvent>::~BSTEventSource<BeamProjectileImpactEvent>
namespace f4m_140fa68f0 {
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
}   // namespace f4m_140fa68f0

// @f4 0x140fa6980
// BeamProjectile::~BeamProjectile
namespace f4m_140fa6990 {
extern "C" void* DAT_142d53438;
extern "C" void BSTEventSource_dtor(void* self);
extern "C" void Projectile_dtor(void* self);

struct Ref_140fa6990 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140fa6990 {
    uint8_t unk00[0x270];
    void* vtable270;
    uint8_t unk278[0x90];
    Ref_140fa6990* ptr308;
};

extern "C" void BeamProjectile_dtor(Cls_140fa6990* self)
{
    Ref_140fa6990* p = self->ptr308;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    self->vtable270 = &DAT_142d53438;
    BSTEventSource_dtor(reinterpret_cast<uint8_t*>(self) + 0x278);
    Projectile_dtor(self);
}
}   // namespace f4m_140fa6990

// @f4 0x140fa69d0
// hkRefPtr<hknpBSWorld const >::operator=   hkrefptr.inl:109
namespace f4m_140fa69e0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_140fa69e0

// @f4 0x140fa6ab0
// `anonymous namespace'::RegisterProceduralGeomFunctor::operator()   beamprojectile.cpp:49
namespace f4m_140fa6ac0 {
struct NiRTTI {
    const char* name;
    const NiRTTI* baseRTTI;
};

class NiTimeController;

class NiObjectNET : public NiRefObject {
public:
    const char* name;
    NiTimeController* controllers;
};

class NiAVObject : public NiObjectNET {
};

class NiTimeController : public NiRefObject {
public:
    uint16_t flags;
    float frequency;
    float phase;
    float loKeyTime;
    float hiKeyTime;
    float startTime;
    float lastTime;
    float weightedTime;
    float scaledTime;
    NiObjectNET* target;
    NiTimeController* next;
};

struct BSProceduralGeomEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArrayHeapAllocator sinksAlloc;
    BSTArrayBase sinksBase;
    BSTArrayHeapAllocator pendingRegAlloc;
    BSTArrayBase pendingRegBase;
    BSTArrayHeapAllocator pendingUnregAlloc;
    BSTArrayBase pendingUnregBase;
    bool notifying;
};

class BSProceduralLightningController : public NiTimeController {
public:
    BSTEventSource<BSProceduralGeomEvent> eventSource;
};

struct Pad64 {
    uint64_t u0;
    uint64_t u1;
    uint64_t u2;
    uint64_t u3;
    uint64_t u4;
    uint64_t u5;
    uint64_t u6;
    uint64_t u7;
};

class Projectile {
public:
    virtual ~Projectile();

    Pad64 unk08;
    Pad64 unk48;
    Pad64 unk88;
    Pad64 unkc8;
    Pad64 unk108;
    Pad64 unk148;
    Pad64 unk188;
    Pad64 unk1c8;
    Pad64 unk208;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
};

class BeamProjectile : public Projectile, public BSTEventSink<BSProceduralGeomEvent> {
};

extern const NiRTTI BSProceduralLightningController_ms_RTTI;  // BSProceduralLightningController::Ni_RTTI
BSProceduralLightningController* NiObjectNET_GetController(NiObjectNET* obj, const NiRTTI* rtti);
void BSTEventSource_RegisterSink(BSTEventSource<BSProceduralGeomEvent>* source, BSTEventSink<BSProceduralGeomEvent>* sink);

class NiNode : public NiAVObject {
};

namespace BSVisit {
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};
}

namespace {
struct RegisterProceduralGeomFunctor {
    BeamProjectile* beam;

    BSVisit::BSVisitControl operator()(NiNode* apNode);
};

// src: PC_PDB_2019 0x140fa6ac0
BSVisit::BSVisitControl RegisterProceduralGeomFunctor::operator()(NiNode* apNode) {
    BSProceduralLightningController* controller = NiObjectNET_GetController(apNode, &BSProceduralLightningController_ms_RTTI);
    if (controller) {
        BSTEventSource_RegisterSink(&controller->eventSource, beam);
    }
    return BSVisit::kContinue;
}
}
}   // namespace f4m_140fa6ac0

// @f4 0x140fa6b10
// ScaleBeamUtil::UpdateGeometryBoundFunc::operator()   beamprojectile.cpp:244
namespace f4m_140fa6b20 {
extern "C" void ScaleBeamUtil_UpdateBound(void* self, float value);

struct Vtbl_140fa6b20 {
    uint8_t unk00[0x88];
    void* (__fastcall* fn88)(void* self);
};

struct Obj_140fa6b20 {
    Vtbl_140fa6b20* vtable;
};

extern "C" uint32_t ScaleBeamUtil_UpdateGeometryBoundFunc_op_call(float* self, Obj_140fa6b20* obj)
{
    void* result = obj->vtable->fn88(obj);
    if (result == nullptr) {
        ScaleBeamUtil_UpdateBound(obj, *self);
    }
    return 0;
}
}   // namespace f4m_140fa6b20

// @f4 0x140fa6bb0
// BSTEventSink<BSProceduralGeomEvent>::`scalar deleting destructor'
namespace f4m_140fa6bc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSProceduralGeomEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VBSProceduralGeomEvent@@@@)
template <>
class BSTEventSink<BSProceduralGeomEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSProceduralGeomEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSProceduralGeomEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSProceduralGeomEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140fa6bc0

// @f4 0x140fa6c00
// BeamProjectile::`scalar deleting destructor'
namespace f4m_140fa6c10 {
// Reference: saved FNV nialphacontroller.cpp retained-entry/base/delete workflow; target also tears down an embedded event sink and uses aligned MemoryManager release.
struct Child {virtual ~Child();long count;};inline void Release(Child* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct Member {void* field0;void BSTEventSource_dtor();};struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern const unsigned char DAT_142d53438[];
// src: original RTTI BSTEventSink<BSProceduralGeomEvent> at offset270; concrete outer type remains unknown.
struct Object {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
const void* sinkVtable;Member member278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
void* field300;
Child* child;void Projectile_dtor();Object* BeamProjectile_scalar_deleting_destructor(unsigned);};
Object* Object::BeamProjectile_scalar_deleting_destructor(unsigned flags){Release(child);sinkVtable=DAT_142d53438;member278.BSTEventSource_dtor();Projectile_dtor();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,true);}return this;}
}   // namespace f4m_140fa6c10

// @f4 0x140fa6c90
// BSTArray<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140fa6ca0 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_140fa6ca0

// @f4 0x140fa6cf0
// BSTArray<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140fa6d00 {
struct BSTEventSinkBSProceduralGeomEvent;  // BSTEventSink<BSProceduralGeomEvent>

// BSTArray<BSTEventSink<BSProceduralGeomEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSProceduralGeomEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSProceduralGeomEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSProceduralGeomEvent*));
}
}   // namespace f4m_140fa6d00

// @f4 0x140fa6d40
// BSTArray<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140fa6d50 {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBeamProjectileImpactEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140fa6d50

// @f4 0x140fa6df0
// BSTArray<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fa6e00 {
struct BSTEventSinkBSProceduralGeomEvent;  // BSTEventSink<BSProceduralGeomEvent>

// BSTArray<BSTEventSink<BSProceduralGeomEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSProceduralGeomEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSProceduralGeomEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSProceduralGeomEvent*));
}
}   // namespace f4m_140fa6e00

// @f4 0x140fa6e20
// BSTEventSource<BeamProjectileImpactEvent>::Notify   bstevent.h:207
namespace f4m_140fa6e30 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140fa6e30Functor {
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
        Unknown140fa6e30Functor functor;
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

class UnknownEvent140fa6e30;
class Unknown140fa6e30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140fa6e30 {
public:
    virtual ~UnknownSink140fa6e30();
    virtual int ProcessEvent(const UnknownEvent140fa6e30* event, Unknown140fa6e30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140fa6e30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140fa6e30*> sinks;
    BSTArray<UnknownSink140fa6e30*> pendingRegisters;
    BSTArray<UnknownSink140fa6e30*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140fa6e30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140fa6e30::BSTEventSource_Notify(const UnknownEvent140fa6e30* event)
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
}   // namespace f4m_140fa6e30

// @f4 0x140fa7160
// BSTEventSource<BSProceduralGeomEvent>::RegisterSink   bstevent.h:131
namespace f4m_140fa7170 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
}   // namespace f4m_140fa7170

// @f4 0x140fa7310
// BSTArray<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fa7320 {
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
}   // namespace f4m_140fa7320

// @f4 0x140fa73d0
// BSTEventSource<BSProceduralGeomEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140fa73e0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140fa73e0

// @f4 0x142ab4860
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab4870 {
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
}   // namespace f4m_142ab4870

// @f4 0x142ab4890
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab48a0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab48a0

// @f4 0x142ab48a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab48b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab48b0

// @f4 0x142ab48b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab48c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab48c0

// @f4 0x142ab48c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab48d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab48d0

// @f4 0x142ab48d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab48e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab48e0

// @f4 0x142ab48e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab48f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab48f0

// @f4 0x142ab48f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab4900 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab4900

// @f4 0x142ab4910
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab4920 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab4920

// @f4 0x142ab4930
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab4940 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab4940

// @f4 0x142ab4940
// `anonymous namespace'::`dynamic initializer for 'cBeamMaxRaycastResults''   beamprojectile.cpp:60
namespace f4m_142ab4950 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1437b2a10;   // INISetting "cBeamProjectileMaxRaycastResults:Combat"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_cBeamMaxRaycastResults();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "cBeamProjectileMaxRaycastResults:Combat": registers it with the INISettingCollection.
// src: STRING "cBeamProjectileMaxRaycastResults:Combat" (the key of the setting at DAT_1437b2a10)
void InitINISetting_cBeamProjectileMaxRaycastResults_Combat()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1437b2a10);
    etMemContextS = uiSaved;
    atexit_f(destroy_cBeamMaxRaycastResults);
}
}   // namespace f4m_142ab4950

// @f4 0x142ab49a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab49b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab49b0

// @f4 0x142ab49c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab49d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab49d0

// @f4 0x142ab49e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab49f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab49f0

// @f4 0x142ab4a00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab4a10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab4a10

// @f4 0x142ab4a20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab4a30 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6c34;
extern float DAT_145ad6c38;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6c34 = fBS2HkScaleSC_f;
    DAT_145ad6c38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab4a30

// @f4 0x142ab4a50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab4a60 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6c24;
extern float DAT_145ad6c28;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6c24 = fHk2BSScaleSC;
    DAT_145ad6c28 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab4a60

// @f4 0x142be83a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be83b0 {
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
void DestroyNiPtrArray_142be83b0() {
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
}   // namespace f4m_142be83b0

// @f4 0x142be8400
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be8410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be8410

// @f4 0x142be8410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be8420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be8420

// @f4 0x142be8420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be8430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be8430

// @f4 0x142be8430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be8440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be8440

// @f4 0x142be8440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be8450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be8450

// @f4 0x142be8450
// `anonymous namespace'::`dynamic atexit destructor for 'cBeamMaxRaycastResults''
namespace f4m_142be8460 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1437b2a10;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "cBeamProjectileMaxRaycastResults:Combat" (the key of the setting at DAT_1437b2a10)
void DestroyINISetting_cBeamProjectileMaxRaycastResults_Combat()
{
	DAT_1437b2a10 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1437b2a10));
	Setting_dtor(&DAT_1437b2a10);
}
}   // namespace f4m_142be8460

// @f4 0x142be8490
// `BeamProjectile::FindBeamLength'::`5'::`dynamic atexit destructor for 'stbeamEnd''
namespace f4m_142be84a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stbeamEnd_f;
void BSFixedString_dtor(void *object);

void FindBeamLength_5_destroy_stbeamEnd_2() { BSFixedString_dtor(&stbeamEnd_f); }
}   // namespace f4m_142be84a0
