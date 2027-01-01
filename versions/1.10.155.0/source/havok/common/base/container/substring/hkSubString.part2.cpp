#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1419416b0
// hkSubString::operator=   hksubstring.cpp:90
namespace f4m_1419416c0 {
extern uint64_t hkString_strLen(uint64_t);

void hkSubString_op_assign(int64_t *argument1,int64_t argument2)
{
  int value1;

  *argument1 = argument2;
  value1 = (int)hkString_strLen((uint64_t)(argument2));
  argument1[1] = (int64_t)value1 + *argument1;
  return;
}
}   // namespace f4m_1419416c0

// @f4 0x1419416e0
// hkSubString::getInt   hksubstring.cpp:55
namespace f4m_1419416f0 {
struct CharRange_1419416f0 {
    char* begin;   
    char* end;     
};

void hkString_strNcpy(char* dest, const char* src, int length);
int hkString_atoi(char* buffer, int base);

int hkSubString_getInt(CharRange_1419416f0* range)
{
    int length = (int)range->end - (int)range->begin;
    if (length > 0x14)
        return 0;

    char buffer[0x20];
    hkString_strNcpy(buffer, range->begin, length);
    buffer[range->end - range->begin] = 0;
    return hkString_atoi(buffer, 10);
}
}   // namespace f4m_1419416f0

// @f4 0x1419417c0
// hkSubString::operator==   hksubstring.cpp:41
namespace f4m_1419417d0 {
struct StringRange_1419417d0
{
    const uint8_t* begin;                    
    const uint8_t* end;                      
};

bool* hkSubString_op_equals(StringRange_1419417d0* range, bool* result, const uint8_t* text)
{
    const uint8_t* current = range->begin;
    const uint8_t* last = range->end;
    while (current < last)
    {
        uint8_t c = *text;
        if (c == 0)
            break;
        if (*current != c)
        {
            *result = false;
            return result;
        }
        ++current;
        ++text;
    }
    bool equal = (current == last && *text == 0);
    *result = equal;
    return result;
}
}   // namespace f4m_1419417d0

// @f4 0x141941810
// hkSubString::operator==   hksubstring.cpp:15
namespace f4m_141941820 {
struct hkSubString
{
    hkBool operator==(const hkSubString& rhs) const;
    int length() const { return int(m_end - m_start); }
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 0x141941820
hkBool hkSubString::operator==(const hkSubString& rhs) const
{
    if (m_start == rhs.m_start)
        return hkBool(m_end == rhs.m_end);
    const int len = length();
    if (len != rhs.length())
        return hkBool(false);
    const char* a = m_start;
    const char* b = rhs.m_start;
    for (int i = 0; i < len; ++i)
    {
        if (a[i] != b[i])
            return hkBool(false);
    }
    return hkBool(true);
}
}   // namespace f4m_141941820

// @f4 0x141941880
// operator<<   hksubstring.cpp:71
namespace f4m_141941890 {
extern void hkOstream_write(uint64_t, uint64_t, uint32_t);

uint64_t op_shift_left(uint64_t argument1,int *argument2)
{
  hkOstream_write((uint64_t)(argument1), (uint64_t)(*(uint64_t *)argument2), (uint32_t)(argument2[2] - *argument2));
  return argument1;
}
}   // namespace f4m_141941890
