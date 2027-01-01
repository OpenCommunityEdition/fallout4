#include "f4_common.h"
#include <new>
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142555530
// BSNavmeshEdgeLocation::BSNavmeshEdgeLocation   bsnavmeshhandles.cpp:91
namespace f4m_142555540 {
void* BSNavmesh_QNavmeshInfo(void* source); // copies the shared data

// src: reasoned
struct Record_142555540
{
    Record_142555540(const Record_142555540& other);

    void*    shared; // 0x00
    uint16_t flags;  // 0x08
    uint8_t  unk0A[6];
    uint32_t a;      // 0x10
    uint32_t unk14;
    uint32_t b;      // 0x18
    uint32_t c;      // 0x1C
    uint32_t d;      // 0x20
};

// Copy constructor.
Record_142555540::Record_142555540(const Record_142555540& other)
{
    shared = BSNavmesh_QNavmeshInfo(other.shared);
    flags = other.flags;
    a = other.a;
    b = other.b;
    c = other.c;
    d = other.d;
}
}   // namespace f4m_142555540
