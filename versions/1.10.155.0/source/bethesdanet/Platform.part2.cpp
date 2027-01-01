#include "f4_common.h"
#include <cstdint>
#include <utility>
#include "MemoryManager.h"
#include <xmemory>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <memory>
#include <new>
#include <type_traits>
#include <chrono>
#include <vector>

// @f4 0x1425ddfe0
// ?GetCompilePlatform@bnet@@YA?AW4Platform@1@XZ
namespace f4m_1425ddff0 {
// mov eax, 3. // src: reasoned name

int bnet_GetCompilePlatform(void)
{
    return 3;
}
}   // namespace f4m_1425ddff0

// @f4 0x1425ddff0
// ?GetCurrentPlatform@bnet@@YA?AW4Platform@1@XZ
namespace f4m_1425de000 {
extern "C" {
    extern void* bnet_g_bnet;
}

extern "C" int32_t bnet_GetCurrentPlatform()
{
    void* p = bnet_g_bnet;
    if (p != nullptr)
    {
        return *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(p) + 0x1c7d0);
    }

    return 3;
}
}   // namespace f4m_1425de000

// @f4 0x1425de010
// ?GetDefaultPlatform@bnet@@YA?AW4Platform@1@XZ
namespace f4m_1425de020 {
uint32_t bnet_GetDefaultPlatform()
{
    return 3;
}
}   // namespace f4m_1425de020

// @f4 0x1425de020
// ?GetPlatform@InternalBNet@bnet@@QEAA?AW4Platform@2@XZ
namespace f4m_1425de030 {
struct Obj {
    char m_pad_0x0[0x1c7d0];
    int m_value;
};

int bnet_InternalBNet_GetPlatform(Obj* self) { return self->m_value; }
}   // namespace f4m_1425de030
