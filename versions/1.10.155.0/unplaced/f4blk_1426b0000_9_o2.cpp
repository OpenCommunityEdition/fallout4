#include "f4_common.h"
#include <stdarg.h>
#include <cstdint>
#include <vector>
#include <string.h>
#include <new>
#include <cstdarg>
#include <stdint.h>


// 1.10.163: 0x1426b9600
namespace f4m_1426b9600 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426b9600 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xa0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x9f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_1426b92c0(DynFixedString_1426b9600* self, size_t needed);

int DynFixedString_1426b9600::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_1426b92c0(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1426b9600

// 1.10.163: 0x1426b9e90
namespace f4m_1426b9e90 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426b9e90(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426b9e90

// 1.10.163: 0x1426b9ea0
namespace f4m_1426b9ea0 {
void FUN_1426b9ea0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426b9ea0

// 1.10.163: 0x1426b9eb0
namespace f4m_1426b9eb0 {
struct Object_1426b9eb0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426b9eb0(const Object_1426b9eb0* object)
{
    return object->value;
}
}   // namespace f4m_1426b9eb0
