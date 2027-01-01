#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c2d610
// NiColorKey::RegisterLoader   nicolorkey.cpp:22
namespace f4m_141c2d620 {
extern uint8_t bRegistered;
extern unsigned char NiColorKey_CreateFromStream[];
extern uint64_t DAT_145c0aaf0;
extern unsigned char NiColorKey_SaveToStream[];
extern uint8_t DAT_145c0b7f2;
extern uint64_t DAT_145c0b630;
extern unsigned char NiColorKey_Copy[];
extern uint64_t DAT_145c0ac10;
extern uint64_t DAT_145c0b1b0;
extern unsigned char NiColorKey_CreateArray[];
extern uint64_t DAT_145c0ae50;
extern uint64_t DAT_145c0b2d0;
extern unsigned char NiColorKey_DeleteArray[];
extern uint64_t DAT_145c0af70;
extern uint64_t DAT_145c0b3f0;
extern unsigned char NiColorKey_Interpolate[];
extern uint64_t DAT_145c0b750;
extern uint64_t DAT_145c0ad30;
extern unsigned char NiColorKey_Equal[];
extern uint64_t DAT_145c0b510;
extern uint64_t DAT_145c0b090;

uint32_t NiColorKey_RegisterLoader()
{
    const uint8_t value1 = bRegistered;
    if (!(value1 == 0)) {
        return 0;
    }
    bRegistered = 1;
    DAT_145c0aaf0 = reinterpret_cast<uintptr_t>(NiColorKey_CreateFromStream);
    DAT_145c0b7f2 = 0x14;
    DAT_145c0b630 = reinterpret_cast<uintptr_t>(NiColorKey_SaveToStream);
    DAT_145c0ac10 = static_cast<uint64_t>(0);
    DAT_145c0b1b0 = reinterpret_cast<uintptr_t>(NiColorKey_Copy);
    DAT_145c0ae50 = static_cast<uint64_t>(0);
    DAT_145c0b2d0 = reinterpret_cast<uintptr_t>(NiColorKey_CreateArray);
    DAT_145c0af70 = static_cast<uint64_t>(0);
    DAT_145c0b3f0 = reinterpret_cast<uintptr_t>(NiColorKey_DeleteArray);
    DAT_145c0b750 = static_cast<uint64_t>(0);
    DAT_145c0ad30 = reinterpret_cast<uintptr_t>(NiColorKey_Interpolate);
    DAT_145c0b510 = static_cast<uint64_t>(0);
    DAT_145c0b090 = reinterpret_cast<uintptr_t>(NiColorKey_Equal);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace f4m_141c2d620

// @f4 0x142af1220
// `dynamic initializer for 'NiColorKey::ms_kDefault''   nicolorkey.cpp:24
namespace f4m_142af1230 {
extern int NiColorA_BLACK;
extern int DAT_143848cb4;
extern int DAT_143848cb8;
extern int DAT_143848cbc;
extern int NiColorKey_ms_kDefault;
extern int DAT_145c0b844;
extern int DAT_145c0b848;
extern int DAT_145c0b84c;

int init_ms_kDefault()
{
    NiColorKey_ms_kDefault = NiColorA_BLACK;
    DAT_145c0b844 = DAT_143848cb4;
    DAT_145c0b848 = DAT_143848cb8;
    DAT_145c0b84c = DAT_143848cbc;
    return DAT_143848cbc;
}
}   // namespace f4m_142af1230

// @f4 0x142af1260
// `dynamic initializer for 'theNiColorKeyautoloader''   nicolorkey.cpp:22
namespace f4m_142af1270 {
extern uint32_t NiColorKeyautoloaderresult;
uint32_t NiColorKey_RegisterLoader();

void init_theNiColorKeyautoloader()
{
    NiColorKeyautoloaderresult = NiColorKey_RegisterLoader();
}
}   // namespace f4m_142af1270
