#include "f4_common.h"
#include <string.h>
#include <new>


// 1.10.163: 0x1428af050
namespace f4m_1428af050 {
void* FUN_1428af050(void* self) {
    return self;
}
}   // namespace f4m_1428af050

// 1.10.163: 0x1428af060
namespace f4m_1428af060 {
void* FUN_1428af060(void* self) {
    return self;
}
}   // namespace f4m_1428af060

// 1.10.163: 0x1428af070
namespace f4m_1428af070 {
struct Obj {
    char m_pad_0x0[0x588];
    int m_value;
};

int FUN_1428af070(Obj* self) { return self->m_value; }
}   // namespace f4m_1428af070
