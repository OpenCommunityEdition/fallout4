#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <stddef.h>
#include <atomic>
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSTEventSink.h"
#include <type_traits>

// @f4 0x140c426d0
// BSCRC32::CRC<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount> >   bscrc32.h:107
namespace f4m_140c426e0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c426e0

// @f4 0x140c426f0
// BSCRC32::CRC<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount> >   bscrc32.h:96
namespace f4m_140c42700 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_4(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c42700

// @f4 0x140c437a0
// BSTScatterTableDefaultHashPolicy<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount> >::Hash   bstscattertable.h:1634
namespace f4m_140c437b0 {
struct Result_140c437b0
{
    Result_140c437b0(const Result_140c437b0& o) : value(o.value) {}
    uint32_t value;
};

Result_140c437b0 BSCRC32_GenerateCRC(void* object, uint32_t flag);

uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(void* unused, void** object)
{
    Result_140c437b0 r = BSCRC32_GenerateCRC(*object, 0);
    return r.value;
}
}   // namespace f4m_140c437b0
