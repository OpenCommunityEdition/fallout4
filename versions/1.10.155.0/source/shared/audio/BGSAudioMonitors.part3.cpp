#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdlib.h>
#include <math.h>
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140832250
// BGSAudioMonitors::InitSDM   bgsaudiomonitors.cpp:53
namespace f4m_140832260 {
extern "C" void* BSAudioManager_QInstance();
extern "C" void* BSAudioManager_QPlatformInstance();
extern "C" int Rumble_AddContinuousRumble(int a, float b);

extern "C" uint8_t DAT_14374c9f0;
extern "C" float DAT_14374ca20;
extern "C" float DAT_14374ca38;
extern "C" float DAT_14374ca08;
extern "C" int DAT_14374c9a8;
extern "C" int DAT_14374c9ac;
extern "C" int DAT_14374c9a4;
extern "C" int DAT_14374c9a0;
extern "C" int DAT_14374c9b0;
extern "C" uint8_t DAT_145a58fa0;
extern "C" char DAT_145a58fa8;
extern "C" char DAT_145a58fb0;
extern "C" char DAT_145a58fb8;

extern "C" void BGSAudioMonitors_InitSDM()
{
    BSAudioManager_QInstance();
    void* obj = BSAudioManager_QPlatformInstance();
    if (DAT_14374c9f0 != 0) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        int v1 = reinterpret_cast<int(*)(void*, float)>(vtbl[9])(obj, DAT_14374ca20);
        DAT_14374c9a8 = v1;
        void** vtbl2 = *reinterpret_cast<void***>(obj);
        int v2 = reinterpret_cast<int(*)(void*, float)>(vtbl2[9])(obj, DAT_14374ca38);
        DAT_14374c9ac = v2;
        DAT_14374c9a4 = Rumble_AddContinuousRumble(0, 0.0f);
        DAT_14374c9a0 = Rumble_AddContinuousRumble(1, 0.0f);
        void** vtbl3 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, char*, int)>(vtbl3[11])(obj, &DAT_145a58fa8, DAT_14374c9a8);
        void** vtbl4 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, char*, int)>(vtbl4[11])(obj, &DAT_145a58fb0, DAT_14374c9ac);
    }
    void** vtbl5 = *reinterpret_cast<void***>(obj);
    int v3 = reinterpret_cast<int(*)(void*, float)>(vtbl5[9])(obj, DAT_14374ca08);
    DAT_14374c9b0 = v3;
    void** vtbl6 = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, char*, int)>(vtbl6[11])(obj, &DAT_145a58fb8, v3);
    DAT_145a58fa0 = 1;
}
}   // namespace f4m_140832260

// @f4 0x140832330
// BGSAudioMonitors::KillSDM   bgsaudiomonitors.cpp:76
namespace f4m_140832340 {
struct RegistrationContext;
struct ResourceRegistry;

struct RegistryDispatch
{
    void (*otherOperations[10])();
    void (*update)(ResourceRegistry* registry, uint32_t id);
};

struct ResourceRegistry
{
    const RegistryDispatch* dispatch;

    void Update(uint32_t id)
    {
        dispatch->update(this, id);
    }
};

extern bool DAT_145a58fa0;
extern bool DAT_14374c9f0;
extern uint32_t DAT_14374c9a8;
extern uint32_t DAT_14374c9ac;
extern uint32_t DAT_14374c9b0;

RegistrationContext* BSAudioManager_QInstance();
ResourceRegistry* BSAudioManager_QPlatformInstance();

void BGSAudioMonitors_KillSDM()
{
    if (DAT_145a58fa0)
    {
        BSAudioManager_QInstance();
        ResourceRegistry* registry = BSAudioManager_QPlatformInstance();
        if (DAT_14374c9f0)
        {
            registry->Update(DAT_14374c9a8);
            registry->Update(DAT_14374c9ac);
        }
        registry->Update(DAT_14374c9b0);
        DAT_145a58fa0 = false;
    }
}
}   // namespace f4m_140832340

// @f4 0x1408323a0
// BGSAudioMonitors::Update   bgsaudiomonitors.cpp:93
namespace f4m_1408323b0 {
extern bool DAT_145a58fa0;
extern bool DAT_14374c9f0;
extern float DAT_14374c9c0;
extern float DAT_14374c9d8;
extern const float DAT_142c4b198;
extern float* DAT_145a58fa8;
extern float* DAT_145a58fb0;
extern float* DAT_145a58fb8;
extern uint32_t DAT_14374c9a0;
extern uint32_t DAT_14374c9a4;

void Rumble_ModifyContinuous(uint32_t category, float volume);
void BGSAudio_UpdateSidechainCompression(float volume);

// Applies the faded volumes for the two categories and the master volume.
void BGSAudioMonitors_Update(float fade) {
    if (DAT_145a58fa0) {
        if (DAT_14374c9f0) {
            float first = DAT_14374c9c0 + fade;
            if (!(first > DAT_142c4b198)) {
                first = DAT_142c4b198;
            }
            float second = DAT_14374c9d8 + fade;
            if (!(second > DAT_142c4b198)) {
                second = DAT_142c4b198;
            }
            Rumble_ModifyContinuous(DAT_14374c9a0, powf(*DAT_145a58fa8, first));
            Rumble_ModifyContinuous(DAT_14374c9a4, powf(*DAT_145a58fb0, second));
        }
        BGSAudio_UpdateSidechainCompression(*DAT_145a58fb8);
    }
}
}   // namespace f4m_1408323b0

// @f4 0x140832460
// BGSAudioMonitors::QAudioRumbleEnabled   bgsaudiomonitors.cpp:111
namespace f4m_140832470 {
extern uint8_t DAT_14374c9f0;

uint32_t BGSAudioMonitors_QAudioRumbleEnabled()
{
    return DAT_14374c9f0;
}
}   // namespace f4m_140832470

// @f4 0x140832470
// BGSAudioMonitors::QSmallRumbleMonitor   bgsaudiomonitors.cpp:115
namespace f4m_140832480 {
extern uint32_t DAT_14374c9a8;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t BGSAudioMonitors_QSmallRumbleMonitor()
{
    return DAT_14374c9a8;
}
}   // namespace f4m_140832480

// @f4 0x140832480
// BGSAudioMonitors::QBigRumbleMonitor   bgsaudiomonitors.cpp:119
namespace f4m_140832490 {
extern uint32_t DAT_14374c9ac;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t BGSAudioMonitors_QBigRumbleMonitor()
{
    return DAT_14374c9ac;
}
}   // namespace f4m_140832490

// @f4 0x140832490
// BGSAudioMonitors::QSidechainMonitor   bgsaudiomonitors.cpp:123
namespace f4m_1408324a0 {
extern uint32_t DAT_14374c9b0;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t BGSAudioMonitors_QSidechainMonitor()
{
    return DAT_14374c9b0;
}
}   // namespace f4m_1408324a0

// @f4 0x1408324a0
// BGSAudioMonitors::QSmallRumbleLevel   bgsaudiomonitors.cpp:131
namespace f4m_1408324b0 {
struct Settings_1408324b0
{
    float value; // 0x00
};

extern Settings_1408324b0* DAT_145a58fa8;

// Returns the setting.
float BGSAudioMonitors_QSmallRumbleLevel()
{
    return DAT_145a58fa8->value;
}
}   // namespace f4m_1408324b0

// @f4 0x1408324c0
// BGSAudioMonitors::QBigRumbleLevel   bgsaudiomonitors.cpp:135
namespace f4m_1408324d0 {
struct Settings_1408324d0
{
    float value; // 0x00
};

extern Settings_1408324d0* DAT_145a58fb0;

// Returns the setting.
float BGSAudioMonitors_QBigRumbleLevel()
{
    return DAT_145a58fb0->value;
}
}   // namespace f4m_1408324d0

// @f4 0x1408324e0
// BGSAudioMonitors::QSidechainLevel   bgsaudiomonitors.cpp:127
namespace f4m_1408324f0 {
struct Settings_1408324f0
{
    float value; // 0x00
};

extern Settings_1408324f0* DAT_145a58fb8;

// Returns the setting.
float BGSAudioMonitors_QSidechainLevel()
{
    return DAT_145a58fb8->value;
}
}   // namespace f4m_1408324f0

// @f4 0x142a6dc10
// `anonymous namespace'::`dynamic initializer for 'SidechainMR''   bgsaudiomonitors.cpp:36
namespace f4m_142a6dc20 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint64_t BSAudioMonitor_Receiver_NoMonitor;
extern uint64_t DAT_145a58fb8;

void init_SidechainMR()
{
    DAT_145a58fb8 = BSAudioMonitor_Receiver_NoMonitor;
}
}   // namespace f4m_142a6dc20

// @f4 0x142a6dc80
// `anonymous namespace'::`dynamic initializer for 'bigAmp''   bgsaudiomonitors.cpp:35
namespace f4m_142a6dc90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern void* BSAudioMonitor_Receiver_NoMonitor;
extern void* DAT_145a58fb0;

void init_bigAmp()
{
    DAT_145a58fb0 = BSAudioMonitor_Receiver_NoMonitor;
}
}   // namespace f4m_142a6dc90

// @f4 0x142a6dec0
// `anonymous namespace'::`dynamic initializer for 'smallAmp''   bgsaudiomonitors.cpp:34
namespace f4m_142a6ded0 {
extern uint64_t BSAudioMonitor_Receiver_NoMonitor;
extern uint64_t DAT_145a58fa8;

void init_smallAmp()
{
    DAT_145a58fa8 = BSAudioMonitor_Receiver_NoMonitor;
}
}   // namespace f4m_142a6ded0
