#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>


// 1.10.163: 0x14260a120
namespace f4m_14260a120 {
extern void (*DAT_1465a34c0)(void* allocation);

struct Buffer
{
    void* storage;
    size_t size;
    size_t capacity;

    void Release()
    {
        if (storage)
        {
            DAT_1465a34c0(storage);
            storage = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct Workspace
{
    Buffer primary;
    uint8_t workspaceState[0x68];
    Buffer scratch;
};

struct BufferManager;

void FUN_14260a120(BufferManager* manager, Workspace* workspace)
{
    if (workspace)
    {
        workspace->scratch.Release();
        workspace->primary.Release();
    }
}
}   // namespace f4m_14260a120

// 1.10.163: 0x14260a180
namespace f4m_14260a180 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_14260a180 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_14260a180 {
    _Vec_14260a180 a;
    uint8_t pad18[0x68];
    _Vec_14260a180 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_14260a180(void* unused, _Pair_14260a180* p) {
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
}   // namespace f4m_14260a180
