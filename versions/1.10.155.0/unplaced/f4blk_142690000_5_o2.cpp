#include "f4_common.h"
#include <memory>
#include <type_traits>
#include <new>
#include <cstdint>
#include <utility>
#include <stdint.h>


// 1.10.163: 0x142695240
namespace f4m_142695240 {
struct _Vec_142695240 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_142695240 {
    _Vec_142695240 a;
    uint8_t pad18[0x48];
    _Vec_142695240 b;
    uint8_t pad_tail[0x48];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_142695240(_Vec_142695240* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_142695240(_Elem_142695240* e) {
    if (e) {
        ClearVec_142695240(&e->b);
        ClearVec_142695240(&e->a);
    }
}

// Destroys vector pairs across [0x60] stride 0xc0.
// src: reasoned name
void DestroyRange_142695240(_Elem_142695240* first, _Elem_142695240* last) {
    for (; first != last; ++first) {
        DestroyElem_142695240(first);
    }
}
}   // namespace f4m_142695240

// 1.10.163: 0x1426952e0
namespace f4m_1426952e0 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_1426952e0 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_1426952e0 {
    _Vec_1426952e0 a;
    uint8_t pad18[0x48];
    _Vec_1426952e0 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_1426952e0(void* unused1, void* unused2, _Pair_1426952e0* p) {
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
}   // namespace f4m_1426952e0

// 1.10.163: 0x1426954d0
namespace f4m_1426954d0 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_1426954d0 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_1426954d0 {
    _Vec_1426954d0 a;
    uint8_t pad18[0x48];
    _Vec_1426954d0 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_1426954d0(void* unused, _Pair_1426954d0* p) {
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
}   // namespace f4m_1426954d0

// 1.10.163: 0x142695530
namespace f4m_142695530 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_142695530 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_142695530 {
    _Vec_142695530 a;
    uint8_t pad18[0x48];
    _Vec_142695530 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_142695530(void* unused, _Pair_142695530* p) {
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
}   // namespace f4m_142695530
