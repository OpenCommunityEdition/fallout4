#include "f4_common.h"
#include <new>
#include <vector>
#include <memory>
#include <utility>
#include <stdint.h>
#include <algorithm>


// 1.10.163: 0x1426101e0
namespace f4m_1426101e0 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_1426101e0 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_1426101e0 {
    _Vec_1426101e0 a;
    uint8_t pad18[0x68];
    _Vec_1426101e0 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_1426101e0(void* unused, _Pair_1426101e0* p) {
    if (p) {
        if (p->b.ptr) {
            DAT_1465a34c0(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            DAT_1465a34c0(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace f4m_1426101e0
