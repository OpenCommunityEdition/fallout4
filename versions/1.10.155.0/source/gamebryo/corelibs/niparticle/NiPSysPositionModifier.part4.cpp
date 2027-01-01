#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c76e20
// NiPSysPositionModifier::CreateObject   nipsyspositionmodifier.cpp:81
namespace f4m_141c76e30 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e2bee8[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiPSysModifier_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c76e30 {
    uint32_t prev;
    AutoTag_141c76e30(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c76e30() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c76e30 {
    void* vtbl;
};

static inline void* GetMemMgr_141c76e30() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiPSysPositionModifier instance under TLS tag 0x3e.
// src: reasoned name
void* Create_NiPSysPositionModifier_141c76e30()
{
    AutoTag_141c76e30 guard(0x3e);
    CreatedObj_141c76e30* obj = (CreatedObj_141c76e30*)MemoryManager_Allocate(GetMemMgr_141c76e30(), 0x30, 0, false);
    if (obj) {
        NiPSysModifier_ctor(obj);
        obj->vtbl = DAT_142e2bee8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c76e30

// @f4 0x141c76f20
// NiPSysPositionModifier::Update   nipsyspositionmodifier.cpp:39
namespace f4m_141c76f30 {
struct Vector3
{
    float x;
    float y;
    float z;

    Vector3 operator*(float scale) const
    {
        Vector3 result = { x * scale, y * scale, z * scale };
        return result;
    }

    Vector3 operator+(const Vector3& other) const
    {
        Vector3 result = { x + other.x, y + other.y, z + other.z };
        return result;
    }
};

struct MotionSample
{
    Vector3 velocity;
    float weight;
    uint32_t flags;
    float lastUpdate;
    uint64_t motionId;
};

struct MotionSource;
struct MotionSourceDispatch
{
    void (*inheritedMethods[45])();
    void (*refresh)(MotionSource* source);
};

struct MotionSource
{
    MotionSourceDispatch* dispatch;
    uint64_t ownerId;
    uint32_t flags;
    uint16_t count;
    uint8_t motionState[0x78];
    MotionSample* samples;
};

bool NiPSysPositionModifier_Update(void*, float time, MotionSource* source, Vector3* positions)
{
    source->dispatch->refresh(source);
    MotionSample* samples = source->samples;
    for (uint16_t index = 0; index < source->count; ++index)
    {
        MotionSample& sample = samples[index];
        float elapsed = time - sample.lastUpdate;
        Vector3 velocity = sample.velocity;
        if (!(elapsed >= 0.0f))
            elapsed = 0.0f;
        Vector3& position = positions[index];
        velocity.x *= elapsed;
        velocity.y *= elapsed;
        velocity.z *= elapsed;
        position.x = velocity.x + position.x;
        position.y = velocity.y + position.y;
        position.z = velocity.z + position.z;
        sample.lastUpdate = time;
    }
    return true;
}
}   // namespace f4m_141c76f30

// @f4 0x142af3af0
// `dynamic initializer for 'NiPSysPositionModifier::ms_RTTI''   nipsyspositionmodifier.cpp:20
namespace f4m_142af3b00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysPositionModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysPositionModifier type by name.  src: STRING "NiPSysPositionModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysPositionModifier_ms_RTTI, "NiPSysPositionModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af3b00
