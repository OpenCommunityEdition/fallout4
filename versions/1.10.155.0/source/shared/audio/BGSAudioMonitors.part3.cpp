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
