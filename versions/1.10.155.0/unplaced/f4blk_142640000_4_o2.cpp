#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>


// 1.10.163: 0x142644e60
namespace f4m_142644e60 {
// A string whose content stays in an inline buffer until it outgrows it; longer
// text moves into a heap block described by its begin, end and capacity pointers.
// src: STRING "Appending FixedString with nullptr"
class FixedString
{
public:
    void Append(const char* src, size_t len);

    // Characters that fit without touching the heap block.
    size_t MaxLength() const
    {
        size_t capacity = m_pHeapCapacity - m_pHeapBegin;
        return capacity != 0 ? capacity - 1 : kInlineCapacity;
    }

private:
    enum { kInlineCapacity = 0x7FF };

    char* m_pHeapBegin;    // 0x00
    char* m_pHeapEnd;      // 0x08
    char* m_pHeapCapacity; // 0x10
    size_t m_uiLength;     // 0x18
    char m_inline[0x800];  // 0x20
};

// Reports a formatting problem through the engine's warning channel.
void FUN_142577820(int level, const char* category, const char* message);
// Grows the heap block so that it can hold newSize characters and a terminator.
void FUN_14259b0e0(FixedString* string, size_t newSize);

extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];

static __forceinline void Warn(const char* message)
{
    if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
        FUN_142577820(4, DAT_1430383c0, message);
}

void FixedString::Append(const char* src, size_t len)
{
    if (src == NULL || len == 0) {
        if (len != 0)
            Warn("Appending FixedString with nullptr");
        return;
    }

    size_t newLength = m_uiLength + len;
    bool onHeap = m_pHeapCapacity - m_pHeapBegin != 0;

    if (onHeap || newLength > MaxLength()) {
        FUN_14259b0e0(this, newLength + 1);
        if (!onHeap) {
            Warn(DAT_14303b180);
            memcpy(m_pHeapBegin, m_inline, m_uiLength + 1);
            m_inline[0] = 0;
        }
        memcpy(m_pHeapBegin + m_uiLength, src, len);
        m_pHeapBegin[newLength] = 0;
        m_uiLength = newLength;
        return;
    }
    if (MaxLength() < newLength)
        Warn("Source is bigger than available space on buffer");
    size_t count = std::min(MaxLength() - m_uiLength, len);
    memcpy(m_inline + m_uiLength, src, count);
    m_uiLength += count;
    m_inline[m_uiLength] = 0;
}
}   // namespace f4m_142644e60
