#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <thread>
#include <chrono>


// 1.10.163: 0x1425f4ae0
namespace f4m_1425f4ae0 {
struct WaitObj {
    uint8_t pad0[0xd448];
    int32_t sleepMs;
};

extern "C" bool FUN_142642890(WaitObj*);

extern "C" void FUN_1425f4ae0(WaitObj* self) {
    while (!FUN_142642890(self)) {
        std::this_thread::sleep_for(std::chrono::milliseconds(self->sleepMs));
    }
}
}   // namespace f4m_1425f4ae0
