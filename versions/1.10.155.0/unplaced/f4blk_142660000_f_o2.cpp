#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <memory>


// 1.10.163: 0x14266fe50
namespace f4m_14266fe50 {
extern "C" void FUN_142670eb0(void* self);
extern "C" void* DAT_1465a34c0;

struct Container_14266fe50 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void FUN_14266fe50(Container_14266fe50* self)
{
    if (self == nullptr) {
        return;
    }

    uint8_t* begin = self->begin;
    if (begin != nullptr) {
        uint8_t* end = self->end;
        if (begin != end) {
            uint8_t* p = begin;
            do {
                if (p != nullptr) {
                    FUN_142670eb0(p);
                }
                p += 0x518;
            } while (p != end);
        }
        ((void(*)(void*))DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
    ((void(*)(void*))DAT_1465a34c0)(self);
}
}   // namespace f4m_14266fe50

// 1.10.163: 0x14266fed0
namespace f4m_14266fed0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14266fe50();

void FUN_14266fed0(void)
{
    FUN_14266fe50();
    return;
}
}   // namespace f4m_14266fed0
