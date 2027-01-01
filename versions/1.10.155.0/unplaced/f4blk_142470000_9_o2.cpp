#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>


// 1.10.163: 0x142479890
namespace f4m_142479890 {
extern const char DAT_14302b740[];

void FUN_14245f8e0(void* context, const char* message);

int32_t FUN_142479890(void* context, const uint8_t* bytes)
{
    uint32_t value = (uint32_t)bytes[0];
    value = (value << 8) + bytes[1];
    value = (value << 8) + bytes[2];
    value = (value << 8) + bytes[3];

    if (value <= 0x7fffffff)
        return (int32_t)value;

    if (context != 0)
        FUN_14245f8e0(context, DAT_14302b740);
    return -1;
}
}   // namespace f4m_142479890

// 1.10.163: 0x142479eb0
namespace f4m_142479eb0 {
__declspec(noreturn) void FUN_14245fcf0(void* context, const char* message);

// Characters between 'Z' and 'a' are punctuation, not letters.
static bool isGap(int c)
{
    if (c > 'Z')
        return c < 'a';
    return false;
}

// A chunk type is four ASCII letters, one per byte of the packed value.
void FUN_142479eb0(void* context, uint32_t chunkType)
{
    for (int i = 1; i <= 4; ++i) {
        int c = (unsigned char)chunkType;
        if ((unsigned)(c - 'A') > 57u || isGap(c))
            FUN_14245fcf0(context, "invalid chunk type");
        chunkType >>= 8;
    }
}
}   // namespace f4m_142479eb0
