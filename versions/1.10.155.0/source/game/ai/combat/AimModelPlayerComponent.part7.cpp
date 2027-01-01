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
