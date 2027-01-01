#include "f4_common.h"
#include <string.h>
#include <algorithm>


// 1.10.163: 0x1426072c0
namespace f4m_1426072c0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 4095;
    }

    void FUN_1426072c0(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4096];
};

void FixedString::FUN_1426072c0(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426072c0

// 1.10.163: 0x1426074b0
namespace f4m_1426074b0 {
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern void* DAT_1465a22c8;
void* FUN_142577820(int, const char*, const char*);
void FUN_14259b0e0(void*, uint64_t);

struct FixedString
{
    char* m_first;
    char* m_last;
    char* m_end;
    uint64_t m_size;
    char m_buffer[1800];

    uint64_t MaxLength() const
    {
        uint64_t cap = m_end - m_first;
        return cap != 0 ? cap - 1 : 1799;
    }

    void FUN_1426074b0(const char* str, uint64_t len);
};

void FixedString::FUN_1426074b0(const char* str, uint64_t len)
{
    if (str != 0)
    {
        if (len != 0)
        {
            bool usingDynamic = (m_end - m_first) != 0;
            uint64_t newSize = m_size + len;
            if (usingDynamic || newSize > MaxLength())
            {
                FUN_14259b0e0(this, newSize + 1);
                if (!usingDynamic)
                {
                    memcpy(m_first, m_buffer, m_size + 1);
                    m_buffer[0] = 0;
                }
                memcpy(m_first + m_size, str, len);
                m_first[newSize] = 0;
                m_size = newSize;
            }
            else
            {
                uint64_t toCopy = (std::min)(MaxLength() - m_size, len);
                memcpy(m_buffer + m_size, str, toCopy);
                m_size += toCopy;
                m_buffer[m_size] = 0;
            }
        }
    }
    else if (len != 0)
    {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
        {
            FUN_142577820(4, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_1426074b0

// 1.10.163: 0x142607670
namespace f4m_142607670 {
// Returns the short name of a Bethesda.net environment ("dev", "test", "int", "lt", "lt2", "cert", "stg", "prod");
// an empty string for anything else.

const char* FUN_142607670(uint8_t a_environment)
{
	switch (a_environment) {
	case 0:
		return "dev";
	case 1:
		return "test";
	case 2:
		return "int";
	case 6:
		return "lt";
	case 7:
		return "lt2";
	case 4:
		return "cert";
	case 3:
		return "stg";
	case 5:
		return "prod";
	case 8:
		return "";
	}
	return "";
}
}   // namespace f4m_142607670
