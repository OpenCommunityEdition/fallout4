#include "f4_common.h"
#include <stdarg.h>
#include <cstdarg>
#include <new>


// 1.10.163: 0x1426d9aa0
namespace f4m_1426d9aa0 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426d9aa0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x7d0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x7cf);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_1426d9920(DynFixedString_1426d9aa0* self, size_t needed);

int DynFixedString_1426d9aa0::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_1426d9920(this, neededSize + 1);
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
}   // namespace f4m_1426d9aa0

// 1.10.163: 0x1426d9c00
namespace f4m_1426d9c00 {
int FUN_14259bb30(char* buffer, size_t size, const char* format, va_list arguments);

struct FormatBuffer
{
    char* begin;
    char* allocation;
    char* end;
    size_t length;
    char inlineBuffer[2048];

    size_t Capacity() const
    {
        const size_t bytes = end - begin;
        return bytes ? bytes - 1 : sizeof(inlineBuffer) - 1;
    }

    char* Data()
    {
        return (end - begin) != 0 ? begin : inlineBuffer;
    }

    void FUN_1426d99c0(size_t bytes);
    int FUN_1426d9c00(const char* format, va_list arguments);
};

int FormatBuffer::FUN_1426d9c00(const char* format, va_list arguments)
{
    int written = FUN_14259bb30(0, 0, format, arguments);
    if (written >= 0)
    {
        const size_t required = written;
        if (required > Capacity())
            FUN_1426d99c0(required + 1);

        written = FUN_14259bb30(Data(), Capacity() + 1, format, arguments);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity())
            length = written;
        else
        {
            length = Capacity();
            written = -1;
        }
    }
    return written;
}
}   // namespace f4m_1426d9c00
