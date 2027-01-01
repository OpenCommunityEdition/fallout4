#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1426e2100
// cipher_is_valid
namespace f4m_1426e2110 {
struct Slot_1426e2110 {
    void* handler;
    char pad08[0xb8];
};
extern Slot_1426e2110 cipher_descriptor[32];

// 0 when slot index (0-31) of the table at 0x14671cd50 has a handler, otherwise 10.
uint32_t cipher_is_valid_f(int32_t index)
{
    if (static_cast<uint32_t>(index) <= 31 && cipher_descriptor[index].handler) {
        return 0;
    }
    return 10;
}
}   // namespace f4m_1426e2110
