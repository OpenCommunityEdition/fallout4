#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140843d70
// AimModelPlayerComponent::AimModelPlayerComponent   aimmodelplayercomponent.cpp:176
namespace f4m_140843d80 {
// The pair of aim offsets a player component starts from.  src: reasoned name (the aim update adds this pair to a
// caller's two offsets and restores the pair from it).
struct AimOffset {
    float horizontal;
    float vertical;
};

// The per-actor aim model a player component owns; its own constructor builds it, so this unit only lays the block
// out.  src: reasoned name (the aim state the component's update walks entry by entry).
struct AimModelData {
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
};

// The aim offsets every component starts with.
extern AimOffset NiPoint2_ZERO;

// Builds the aim model that begins at the given address.
void AimModelPlayerComponent_ActorTargetCollector_ctor(AimModelData* aimModel);

// src: RTTI (class key AimModelPlayerComponent; its vtable holds the destroy, update and offset-add entries)
class AimModelPlayerComponent {
public:
    virtual void Destroy(bool freeMemory);
    virtual void Update(float delta);
    virtual void AddAimOffset(float* offset);

    AimModelPlayerComponent(void* owner);

    void* owner;              // 0x008, the actor that owns this component
    AimModelData aimModel;    // 0x010
    uint64_t unk90;           // 0x090
    uint64_t unk98;           // 0x098
    uint64_t unkA0;           // 0x0a0
    uint64_t unkA8;           // 0x0a8
    uint64_t unkB0;           // 0x0b0
    uint64_t unkB8;           // 0x0b8
    uint64_t unkC0;           // 0x0c0
    uint64_t unkC8;           // 0x0c8
    uint64_t unkD0;           // 0x0d0
    uint64_t unkD8;           // 0x0d8
    void* target;             // 0x0e0, the actor aimed at, released when tracking ends
    AimOffset aimOffset;      // 0x0e8, accumulated aim drift
    float aimTime;            // 0x0f0, how long the current target has been tracked
    bool tracking;            // 0x0f4
};

AimModelPlayerComponent::AimModelPlayerComponent(void* owner) : owner(owner)
{
    AimModelPlayerComponent_ActorTargetCollector_ctor(&aimModel);
    target = 0;
    aimOffset = NiPoint2_ZERO;
    aimTime = 0.0f;
    tracking = false;
}
}   // namespace f4m_140843d80

// @f4 0x1408447a0
// AimModelPlayerComponent::ApplyAimAdjust   aimmodelplayercomponent.cpp:350
namespace f4m_1408447b0 {
extern uint64_t NiPoint2_ZERO;

struct Point3_1408447b0
{
    float x;
    float y;
    float z;
};

struct TransformState_1408447b0
{
    char pad00[0xe8];
    float offsetX;
    float offsetY;
};

void AimModelPlayerComponent_ApplyAimAdjust(TransformState_1408447b0* state, Point3_1408447b0* point)
{
    point->x = point->x + state->offsetX;
    point->y = state->offsetY + point->y;
    *(uint64_t*)&state->offsetX = NiPoint2_ZERO;
}
}   // namespace f4m_1408447b0

// @f4 0x1408447e0
// AimModelPlayerComponent::ActorTargetDistComparator   aimmodelplayercomponent.cpp:180
namespace f4m_1408447f0 {
// src: reasoned name. The fields this function touches.
struct Record_1408447f0 {
    char unk0[0x10];
    float value;  // 10
};

// src: reasoned name. Compares the two records by their float at +0x10 (1, -1 or 0).
int32_t AimModelPlayerComponent_ActorTargetDistComparator(const Record_1408447f0* first, const Record_1408447f0* second)
{
    float a = first->value;
    float b = second->value;
    int32_t result = 0;
    if (b > a) {
        result = -1;
    }
    if (a > b) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1408447f0

// @f4 0x140844810
// AimModelPlayerComponent::ActorTargetCollector::ActorTargetCollector   aimmodelplayercomponent.cpp:76
namespace f4m_140844820 {
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142d08be0[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

uint64_t AimModelPlayerComponent_ActorTargetCollector_ctor(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    *reinterpret_cast<uint32_t*>(arg1) = 0x80000000u;
    BSTArrayBase_ctor((arg1 + 0x68));
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142d08be0);
    localState1.value2 = arg1;
    BSTArrayBase_InitialReserve(arg1 + 0x68, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(0x18) - 0x14), 0x18);
    const float value6 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(arg1 + 0x70) = value6;
    const float value8 = DAT_145c08da4;
    *reinterpret_cast<float*>(arg1 + 0x74) = value8;
    const float value10 = DAT_145c08da8;
    *reinterpret_cast<float*>(arg1 + 0x78) = value10;
    const float value12 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(arg1 + 0x80) = value12;
    const float value14 = DAT_145c08da4;
    *reinterpret_cast<float*>(arg1 + 0x84) = value14;
    const float value16 = DAT_145c08da8;
    *reinterpret_cast<float*>(arg1 + 0x88) = value16;
    return arg1;
}
}   // namespace f4m_140844820

// @f4 0x140844f00
// `anonymous namespace'::GetPlayerAimPos   aimmodelplayercomponent.cpp:42
namespace f4m_140844f10 {
struct PlayerCamera;

class CameraNode_140844f10
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    volatile long references;
    char unknown0c[0x94];
    float x;                    // 0xa0
    float y;                    // 0xa4
    float z;                    // 0xa8
};

struct ZeroVector_140844f10
{
    char unknown[0xd0];
    __m128 value;               // 0xd0
};

struct Position_140844f10
{
    __m128 value;
};

extern PlayerCamera* DAT_1458ceb28;
extern ZeroVector_140844f10* pPlayer;

bool TESCamera_GetCameraRoot(PlayerCamera*, CameraNode_140844f10**) throw();

struct NodeRef_140844f10
{
    NodeRef_140844f10() throw() : node(0) {}
    ~NodeRef_140844f10() throw()
    {
        CameraNode_140844f10* n = node;
        if (n && _InterlockedDecrement(&n->references) == 0)
            n->DeleteThis();
    }
    CameraNode_140844f10* node;
};

void GetPlayerAimPos_f(Position_140844f10* out, void* unused1)
{
    NodeRef_140844f10 ref;
    TESCamera_GetCameraRoot(DAT_1458ceb28, &ref.node);
    CameraNode_140844f10* node = ref.node;
    if (node)
    {
        float* p = (float*)out;
        p[0] = node->x;
        p[1] = node->y;
        p[2] = node->z;
    }
    else
        out->value = pPlayer->value;
}
}   // namespace f4m_140844f10

// @f4 0x140845050
// <lambda_e5abba9976ce97a957c9d10eb91ffd8f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140845060 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_e5abba99_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140845060

// @f4 0x140845180
// <lambda_391b65b333b034d3a5183f95009d36eb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140845190 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_391b65b3_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140845190

// @f4 0x1408451a0
// <lambda_391b65b333b034d3a5183f95009d36eb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408451b0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_391b65b3(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1408451b0

// @f4 0x140845890
// AimModelPlayerComponent::~AimModelPlayerComponent
namespace f4m_1408458a0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. An object with a member at +0x10 and a reference at +0xe0.
struct ReferenceKeeperE0 {
    char unk00[0x10];
    char member[8];                    // 10
    char unk18[0xc8];
    HandleTargetReference* reference;  // E0
};

void BSTArray_dtor(void* member);           // the member's destructor
void AimModel_Component_dtor(ReferenceKeeperE0* object);  // the base part's destructor

// src: reasoned name (a destructor, written out). Drops the reference, destroys the member, then the base part.
void AimModelPlayerComponent_dtor(ReferenceKeeperE0* object)
{
    if (object->reference) {
        HandleRefObject* ref = &object->reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
    BSTArray_dtor(object->member);
    AimModel_Component_dtor(object);
}
}   // namespace f4m_1408458a0

// @f4 0x140845a00
// AimModelPlayerComponent::`scalar deleting destructor'
namespace f4m_140845a10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xcf];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* AimModel_Component_dtor(void*);
void* BSTArray_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* AimModelPlayerComponent_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->me0 != 0)
    {
        Object3* sub = (Object3*)&apArg1->me0->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    BSTArray_dtor(&apArg1->m10);
    AimModel_Component_dtor(apArg1);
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
}   // namespace f4m_140845a10

// @f4 0x142a70b30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a70b40 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a70b40

// @f4 0x142a70b40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a70b50 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a70b50

// @f4 0x142a70b50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a70b60 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a70b60

// @f4 0x142a70de0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a70df0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a70df0

// @f4 0x142a70e20
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a70e30 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a70e30

// @f4 0x142a70e80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a70e90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a593e4;
extern float DAT_145a593e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a593e4 = fBS2HkScaleSC_f;
	DAT_145a593e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a70e90

// @f4 0x142a70eb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a70ec0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a593d4;
extern float DAT_145a593d8;
void bhkConvert_init_vHk2BSScaleSC()
{
    const float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f = value;
    DAT_145a593d4 = value;
    DAT_145a593d8 = value;
}
}   // namespace f4m_142a70ec0

// @f4 0x142bc4b90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc4ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc4ba0

// @f4 0x142bc4ba0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc4bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc4bb0

// @f4 0x142bc4bb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc4bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc4bc0
