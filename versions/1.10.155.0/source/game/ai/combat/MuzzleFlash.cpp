#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include <memory>
#include "MemoryManager.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <atomic>
#include <new>

// @f4 0x140fc6d90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fc6da0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc6da0

// @f4 0x140fc6de0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fc6df0 {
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
}   // namespace f4m_140fc6df0

// @f4 0x140fc6e30
// MuzzleFlash::MuzzleFlash   muzzleflash.cpp:50
namespace f4m_140fc6e40 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class NiAVObject : public NiRefObject {};
class NiLight : public NiAVObject {};

template <class T> class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    void Clear() throw()
    {
        T* p = m_pObject;
        if (p)
        {
            m_pObject = 0;
            if (AtomicDecrement(&p->refCount) == 0)
                p->DeleteThis();
        }
    }
    T* m_pObject;
};

class BGSProjectile;
class TESObjectWEAP;

struct ObjectRefHandle
{
    ObjectRefHandle() throw() : id(0) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& other) throw() { id = other.id; return *this; }
    uint32_t id;
};

extern const ObjectRefHandle BSUntypedPointerHandle_hNull;      // the null handle

class MuzzleFlash
{
public:
    MuzzleFlash();

    bool bEnabled;                      // 0x00
    bool bMPSEnabled;                   // 0x01
    bool bUpdateLight;                  // 0x02
    float fEnableTimer;                 // 0x04
    float fDurationTimer;               // 0x08
    NiPointer<NiAVObject> spAVObject;   // 0x10
    NiPointer<NiAVObject> spFireNode;   // 0x18
    NiPointer<NiLight> spLight;         // 0x20
    BGSProjectile* pProjectile;         // 0x28
    TESObjectWEAP* pWeaponSource;       // 0x30
    ObjectRefHandle hParentReference;   // 0x38
};

// src: PC_PDB_2019 0x140fc6e40
MuzzleFlash::MuzzleFlash()
{
    spAVObject.Clear();
    spLight.Clear();
    pProjectile = 0;
    hParentReference = BSUntypedPointerHandle_hNull;
    bEnabled = false;
    bUpdateLight = false;
    fEnableTimer = -3.402823466e+38f;
    fDurationTimer = 0.0f;
    spFireNode.Clear();
    bMPSEnabled = false;
    pWeaponSource = 0;
}
}   // namespace f4m_140fc6e40

// @f4 0x140fc7170
// MuzzleFlash::~MuzzleFlash   muzzleflash.cpp:110
namespace f4m_140fc7180 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Counted_140fc7180
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;        // 0x08
    uint32_t pad0c;
    virtual void slot2();
    virtual void slot3();
    virtual void* GetTarget();  // slot 4
};

class CountedBase_140fc7180
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;        // 0x08
};

class Info_140fc7180
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;        // 0x08
    unsigned char pad0c[0x28 - 0x0c];
    void* extra;                // 0x28
    virtual void slot2();
    virtual void slot3();
    virtual void* GetTarget();
};

extern void* DAT_1458d0aa8;
extern void* TaskQueueInterface_pInstance;
extern void* BSShaderManager_St;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* owner, Info_140fc7180* info);
void TaskQueueInterface_QueueNodeDetach(void* owner, Info_140fc7180* info);
void TESObjectREFR_RemoveMasterParticleAddonNodes(void* target);
void ShadowSceneNode_RemoveLight(void* owner, CountedBase_140fc7180* object);

class Holder_140fc7180
{
public:
    void MuzzleFlash_dtor();

    unsigned char pad00;
    unsigned char flag;                 // 0x01
    unsigned char pad02[0x10 - 2];
    Info_140fc7180* first;              // 0x10
    CountedBase_140fc7180* second;      // 0x18
    CountedBase_140fc7180* third;       // 0x20
};

void Holder_140fc7180::MuzzleFlash_dtor()
{
    if (first) {
        BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(DAT_1458d0aa8, first);
        if (first->extra)
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, first);
        if (flag)
            TESObjectREFR_RemoveMasterParticleAddonNodes(first->GetTarget());
    }
    Info_140fc7180* a = first;
    if (a) {
        first = 0;
        if (AtomicDecrement(&a->count) == 0)
            a->DeleteThis();
    }
    if (third) {
        ShadowSceneNode_RemoveLight(BSShaderManager_St, third);
        CountedBase_140fc7180* c = third;
        if (c) {
            third = 0;
            if (AtomicDecrement(&c->count) == 0)
                c->DeleteThis();
        }
    }
    CountedBase_140fc7180* p3 = third;
    if (p3 && AtomicDecrement(&p3->count) == 0)
        p3->DeleteThis();
    CountedBase_140fc7180* p2 = second;
    if (p2 && AtomicDecrement(&p2->count) == 0)
        p2->DeleteThis();
    Info_140fc7180* p1 = first;
    if (p1 && AtomicDecrement(&p1->count) == 0)
        p1->DeleteThis();
}
}   // namespace f4m_140fc7180

// @f4 0x140fc7260
// MuzzleFlash::Init   muzzleflash.cpp:131
namespace f4m_140fc7270 {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm28
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
};

extern float fCellAppTime;
void bhkUtilFunctions_RemoveHavokFromSceneGraph(unsigned __int64);
void MuzzleFlash_Position3D(Object*, unsigned __int64, unsigned int);
void MuzzleFlash_AttachLight(Object*);
void NiTimeController_StartAnimations(unsigned __int64);
void NiAVObject_Update(unsigned __int64, void*);

void MuzzleFlash_Init(Object* apThis, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	bhkUtilFunctions_RemoveHavokFromSceneGraph(v0);
	MuzzleFlash_Position3D(apThis, auiArg1, 0);
	MuzzleFlash_AttachLight(apThis);
	NiTimeController_StartAnimations(apThis->u10);
	unsigned __int64 v1 = apThis->u10;
	float v2 = fCellAppTime - 0.033f;
	kLocalm28.u8 = 0;
	kLocalm28.u10 = 1;
	kLocalm28.f0 = v2;
	kLocalm28.u18 = 0;
	NiAVObject_Update(v1, &kLocalm28);
	unsigned __int64 v3 = apThis->u10;
	float v4 = fCellAppTime;
	kLocalm28.f0 = v4;
	NiAVObject_Update(v3, &kLocalm28);
	}
}
}   // namespace f4m_140fc7270

// @f4 0x140fc7310
// MuzzleFlash::Update   muzzleflash.cpp:154
namespace f4m_140fc7320 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    uint8_t pad3[0x1];
    float m4;
    float m8;
    uint8_t padc[0x4];
    Object2* m10;
    uint8_t pad18[0x10];
    Object4* m28;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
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
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void* vf45(bool);
};

struct Object3
{
    uint8_t pad0[0x40];
    int m40;
};

struct Object4
{
    uint8_t pad0[0xf8];
    int mf8;
};

extern void* DAT_1458e2a30;
extern float BSTimer_fGlobalTimeMultiplier;
extern void* DAT_1458ceb28;
extern void* TESObjectREFR_pPlayerRefr;
void TESObjectREFR_AddMasterParticleAddonNodes(void*, int);
void TESObjectREFR_RemoveMasterParticleAddonNodes(void*);
void MuzzleFlash_Position3D(Object*, void*, unsigned char);
void MuzzleFlash_UpdateLight(Object*, int);
unsigned char PlayerCamera_QCameraEquals(void*, int);

void MuzzleFlash_Update(Object* apArg1, float apArg2, void* apArg3)
{
    if (apArg1->m10 == 0)
    {
        return;
    }
    MuzzleFlash_Position3D(apArg1, apArg3, 1);
    apArg1->m10->vf45((apArg1->m0 == 0));
    unsigned char value4;
    if (apArg3 != 0 && apArg3 == TESObjectREFR_pPlayerRefr && PlayerCamera_QCameraEquals(DAT_1458ceb28, 0) != 0)
    {
        value4 = 1;
    }
    else
    {
        value4 = 0;
    }
    if (apArg1->m0 != 0)
    {
        if (apArg1->m1 == 0)
        {
            void* result4 = apArg1->m10->vf4();
            TESObjectREFR_AddMasterParticleAddonNodes(result4, value4);
            apArg1->m1 = 1;
        }
    }
    if (apArg1->m0 == 0 && apArg1->m1 != 0)
    {
        void* result6 = apArg1->m10->vf4();
        TESObjectREFR_RemoveMasterParticleAddonNodes(result6);
        apArg1->m1 = 0;
    }
    if (apArg1->m2 != 0)
    {
        MuzzleFlash_UpdateLight(apArg1, value4);
    }
    float value11 = apArg2;
    Object3* settings = (Object3*)DAT_1458e2a30;
    if (settings->m40 == 1 && BSTimer_fGlobalTimeMultiplier > 0.0f)
    {
        value11 = apArg2 / BSTimer_fGlobalTimeMultiplier;
    }
    apArg1->m4 = apArg1->m4 - value11;
    if (apArg1->m0 != 0)
    {
        float value13 = apArg1->m8 - value11;
        apArg1->m8 = value13;
        if (value13 > 0.0f)
        {
            return;
        }
        Object4* value12 = apArg1->m28;
        int value14 = value12->mf8;
        (*(int*)&apArg1->m4) = 0x3dcccccd;
        apArg1->m0 = 0;
        (*(int*)&apArg1->m8) = value14;
        apArg1->m2 = 1;
    }
}
}   // namespace f4m_140fc7320

// @f4 0x140fc7910
// MuzzleFlash::Enable   muzzleflash.cpp:268
namespace f4m_140fc7920 {
__m128 MuzzleFlash_Enable(uint64_t arg1)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x4);
    if (!(!(_mm_cvtss_f32(_mm_setzero_ps()) >= value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        *reinterpret_cast<uint8_t*>(arg1) = 1;
        *reinterpret_cast<uint8_t*>(arg1 + 0x2) = 1;
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value2 + 0xf8);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
        return _mm_setzero_ps();
    }
    return _mm_setzero_ps();
}
}   // namespace f4m_140fc7920

// @f4 0x140fc7940
// MuzzleFlash::AttachLight   muzzleflash.cpp:308
namespace f4m_140fc7950 {
struct SpawnContext;
struct SpawnParent;
struct SpawnTemplate;

struct SpawnedObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceCount;
    unsigned char referenceState[0x172];
    bool pendingActivation;
};

struct SpawnedObjectPtr {
    SpawnedObject* object;

    void Release()
    {
        SpawnedObject* value = object;
        if (value && _InterlockedDecrement(&value->referenceCount) == 0)
            value->DeleteThis();
    }

    void Set(SpawnedObject* value)
    {
        SpawnedObject* old = object;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->referenceCount);
            object = value;
            if (old && _InterlockedDecrement(&old->referenceCount) == 0)
                old->DeleteThis();
        }
    }
};

struct SpawnSource {
    unsigned char sourceState[0xd8];
    SpawnContext* context;
};

struct SpawnRequest {
    unsigned char requestState[0x10];
    SpawnTemplate* objectTemplate;
    SpawnParent* owner;
    SpawnedObjectPtr spawned;
    SpawnSource* source;

    void MuzzleFlash_AttachLight(SpawnParent*);
};

extern float DAT_145b5b6d0;
extern float DAT_1437928f8;

SpawnedObject* TESObjectLIGH_GenDynamic(SpawnContext* context, SpawnParent* owner, SpawnTemplate* objectTemplate,
    bool createEnabled, bool persistent, bool deferred, SpawnedObjectPtr* secondary,
    float placementOffset, bool canDuplicate);

void SpawnRequest::MuzzleFlash_AttachLight(SpawnParent*)
{
    if (DAT_145b5b6d0 >= DAT_1437928f8)
        return;

    SpawnTemplate* form = objectTemplate;
    if (!form)
        return;

    SpawnContext* context = source->context;
    if (!context)
        return;

    SpawnedObjectPtr secondary = { 0 };
    spawned.Set(TESObjectLIGH_GenDynamic(context, 0, form, true, false, false, &secondary, 0.0f, false));

    SpawnedObject* created = secondary.object;
    if (created)
        created->pendingActivation = true;
    secondary.Release();
}
}   // namespace f4m_140fc7950

// @f4 0x140fc7a20
// MuzzleFlash::UpdateLight   muzzleflash.cpp:342
namespace f4m_140fc7a30 {
struct Vec3
{
    float x;
    float y;
    float z;

    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct Object2;

struct Object
{
    bool bEnabled;
    uint8_t pad1[0x1f];
    Object2* spLight;
};

struct Object2
{
    uint8_t pad0[0xa0];
    Vec3 pos;
    uint8_t padac[0x98];
    float m144;
};

extern float NiTransform_PlayerAdjust;
extern float DAT_145c08e34;
extern float DAT_145c08e38;
extern void* BSShaderManager_St;
extern float DAT_142c48d60;

void* ShadowSceneNode_GetLight(void*, void*);
Object2* ShadowSceneNode_AddLight(void*, void*, unsigned char);

void MuzzleFlash_UpdateLight(Object* apThis, bool abPlayerAdjust)
{
    if (apThis->spLight == nullptr)
    {
        return;
    }

    if (abPlayerAdjust)
    {
        apThis->spLight->pos = Vec3(NiTransform_PlayerAdjust + apThis->spLight->pos.x,
                                    DAT_145c08e34 + apThis->spLight->pos.y,
                                    DAT_145c08e38 + apThis->spLight->pos.z);
    }

    if (apThis->bEnabled)
    {
        if (ShadowSceneNode_GetLight(BSShaderManager_St, apThis->spLight) == nullptr)
        {
            ShadowSceneNode_AddLight(BSShaderManager_St, apThis->spLight, (unsigned char)1);
        }
    }

    apThis->spLight->m144 = apThis->bEnabled ? DAT_142c48d60 : 0.0f;
}
}   // namespace f4m_140fc7a30

// @f4 0x140fc7af0
// MuzzleFlash::DetachLight   muzzleflash.cpp:329
namespace f4m_140fc7b00 {
uint64_t ShadowSceneNode_RemoveLight(uint64_t, uint64_t);
class DispatchInterface140fc7b00_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t BSShaderManager_St;

void MuzzleFlash_DetachLight(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = BSShaderManager_St;
    ShadowSceneNode_RemoveLight(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value4 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface140fc7b00_3d*>(value4)->Invoke();
    return;
}
}   // namespace f4m_140fc7b00

// @f4 0x140fc7bf0
// <lambda_e0fdcdc5265fe26e60301a4abb3d51b3>::operator()   aiprocess.h:1380
namespace f4m_140fc7c00 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_e0fdcdc5_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140fc7c00

// @f4 0x140fc7c20
// <lambda_f54da21273249f21300790866057a6ac>::operator()   aiprocess.h:1395
namespace f4m_140fc7c30 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f54da212_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140fc7c30

// @f4 0x140fc7c50
// <lambda_528530428dd325b0ed7735588df7036b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fc7c60 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_52853042_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc7c60

// @f4 0x140fc7cd0
// <lambda_72c0b50a134e623204806fa726d35aed>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fc7ce0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_72c0b50a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc7ce0

// @f4 0x140fc7d60
// <lambda_67f151320a9a6df586e51408b3881078>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fc7d70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fc7d70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fc7d70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fc7d70* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140fc7d70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_67f15132_op_call(void* context, Entry140fc7d70** item)
{
    EntryManager140fc7d70* manager = DAT_1438ccfd0;
    Entry140fc7d70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fc7d70

// @f4 0x140fc7db0
// <lambda_67f151320a9a6df586e51408b3881078>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fc7dc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_67f15132(ManagedObject* const& object)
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
}   // namespace f4m_140fc7dc0

// @f4 0x140fc7e30
// <lambda_2b8df501be7067a420714d66bbb79819>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fc7e40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2b8df501_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fc7e40

// @f4 0x140fc7e50
// <lambda_2b8df501be7067a420714d66bbb79819>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fc7e60 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_2b8df501(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fc7e60

// @f4 0x140fc7f00
// <lambda_db231d6401408c66a82cd9a2ef18eeeb>::operator()   aiprocess.h:1441
namespace f4m_140fc7f10 {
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
int lambda_db231d64_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fc7f10

// @f4 0x140fc7f40
// <lambda_9433961b3a196b2e395fd997ab0730ef>::operator()   aiprocess.h:1453
namespace f4m_140fc7f50 {
void BSTArray_Add_2(void* apArg1);

int lambda_9433961b_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140fc7f50

// @f4 0x140fc7f80
// <lambda_0cbf6b6e846b8862f82b48cd0dc544c4>::operator()   aiprocess.h:1441
namespace f4m_140fc7f90 {
struct Form_140fc7f90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fc7f90
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140fc7f90** form);

struct Functor_140fc7f90
{
    const uint8_t* formType;
    Collector_140fc7f90** collector;

    uint32_t operator()(Form_140fc7f90** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_0cbf6b6e_op_call(Functor_140fc7f90* self, Form_140fc7f90** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fc7f90

// @f4 0x142ab5980
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab5990 {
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
}   // namespace f4m_142ab5990

// @f4 0x142ab59b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab59c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab59c0

// @f4 0x142ab59c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab59d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab59d0

// @f4 0x142ab59d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab59e0 {
extern char destroy_MaxKeyValue_2;
void atexit_f(void *object);

void init_MaxKeyValue_2() { atexit_f(&destroy_MaxKeyValue_2); }
}   // namespace f4m_142ab59e0

// @f4 0x142ab59e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab59f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab59f0

// @f4 0x142ab59f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab5a00 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab5a00

// @f4 0x142ab5a00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab5a10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab5a10

// @f4 0x142ab5a10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab5a20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ab5a20

// @f4 0x142ab5a20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab5a30 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab5a30

// @f4 0x142ab5a40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab5a50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab5a50

// @f4 0x142ab5a60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab5a70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab5a70

// @f4 0x142ab5a70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab5a80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab5a80

// @f4 0x142ab5a90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab5aa0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab5aa0

// @f4 0x142ab5ab0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab5ac0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab5ac0

// @f4 0x142ab5ad0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab5ae0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab5ae0

// @f4 0x142ab5af0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab5b00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab5b00

// @f4 0x142ab5b10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab5b20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6ee4;
extern float DAT_145ad6ee8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6ee4 = fBS2HkScaleSC_f;
    DAT_145ad6ee8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab5b20

// @f4 0x142ab5b40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab5b50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6ed4;
extern float DAT_145ad6ed8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6ed4 = fHk2BSScaleSC;
    DAT_145ad6ed8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab5b50

// @f4 0x142be8ae0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8af0 {
// An object referred to by handle: the low ten bits of the word after the vtable count its references.
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// One entry of the handle table: the object and the handle's current number.
struct HandleEntry {
    ~HandleEntry()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    HandleRefObject* object;
    uint32_t handle;
};

// The handle table.
extern HandleEntry DAT_1438cd038[0x200000];

// Exit-time teardown of the handle table: releases every entry's object, from the last entry to the first.
void destroy_HandleEntries()
{
    int32_t remaining = 0x1FFFFF;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142be8af0

// @f4 0x142be8b40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be8b50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be8b50

// @f4 0x142be8b50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be8b60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142be8b60

// @f4 0x142be8b60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be8b70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be8b70

// @f4 0x142be8b70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be8b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be8b80

// @f4 0x142be8b80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be8b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be8b90

// @f4 0x142be8b90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be8ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be8ba0
