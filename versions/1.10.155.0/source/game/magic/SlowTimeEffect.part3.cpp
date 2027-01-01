#include "f4_common.h"


// @f4 0x140c835d0
// `anonymous namespace'::TimeNotAlreadySlowed   slowtimeeffect.cpp:42
namespace f4m_140c835e0 {
extern "C" void* DAT_1458e2a30;
extern "C" int DAT_143787740;
extern "C" char SlowTimeEffect_GetNoRecastString;
extern "C" int MagicSystem_RegisterNoCastReason(const char* name);

extern "C" bool TimeNotAlreadySlowed_f(void* a, void* b, void* c, int* out)
{
    void* p = DAT_1458e2a30;
    if (0.0f == *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x84)) {
        return true;
    }
    int id = DAT_143787740;
    if (id == -1) {
        id = MagicSystem_RegisterNoCastReason(&SlowTimeEffect_GetNoRecastString);
        DAT_143787740 = id;
    }
    *out = id;
    return false;
}
}   // namespace f4m_140c835e0
