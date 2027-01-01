#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <xutility>


// 1.10.163: 0x142698130
namespace f4m_142698130 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142698130(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142698130

// 1.10.163: 0x142698d90
namespace f4m_142698d90 {
// Initialise a SHA-256 context: the eight IV words, then clear the bit counter.
// src: reasoned name (the constants are the FIPS 180-2 SHA-256 initial hash values)

struct Sha256Ctx142698d90 {
    uint32_t state[8];   // 0x00
    uint64_t bitCount;   // 0x20
};

void FUN_142698d90(Sha256Ctx142698d90* self)
{
    self->state[0] = 0x6a09e667;
    self->state[1] = 0xbb67ae85;
    self->state[2] = 0x3c6ef372;
    self->state[3] = 0xa54ff53a;
    self->state[4] = 0x510e527f;
    self->state[5] = 0x9b05688c;
    self->state[6] = 0x1f83d9ab;
    self->state[7] = 0x5be0cd19;
    self->bitCount = 0;
}
}   // namespace f4m_142698d90
