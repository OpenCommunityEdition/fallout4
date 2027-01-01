#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419432a0
// hkFloatParseUtil::getFloatType   hkfloatparseutil.cpp:47
namespace f4m_1419432b0 {
int hkFloatParseUtil_getFloatType(float value)
{
    uint32_t bits = *(uint32_t*)&value;

    if ((bits & 0x7f800000) != 0x7f800000)
        return 5;

    if (bits == 0x7f800000)
        return 1;

    if (bits == 0xff800000)
        return 0;

    if (bits == 0xffc00000)
        return 4;

    return ((~(bits >> 31)) & 1) | 2;
}
}   // namespace f4m_1419432b0

// @f4 0x141943300
// hkFloatParseUtil::getFloatType   hkfloatparseutil.cpp:73
namespace f4m_141943310 {
class hkFloatParseUtil
{
public:
    enum Type
    {
        TYPE_INFINITY_NEGATIVE = 0,
        TYPE_INFINITY_POSITIVE = 1,
        TYPE_NAN_NEGATIVE     = 2,
        TYPE_NAN_POSITIVE     = 3,
        TYPE_NAN_CANONICAL    = 4,
        TYPE_NUMBER           = 5
    };

    static Type getFloatType(double f);
};

// src: PC_PDB_2019 0x141943310
hkFloatParseUtil::Type hkFloatParseUtil::getFloatType(double f)
{
    const unsigned long long bits = *reinterpret_cast<const unsigned long long *>(&f);

    if ((bits & 0x7ff0000000000000ULL) != 0x7ff0000000000000ULL)
    {
        return TYPE_NUMBER;
    }
    if (bits == 0x7ff0000000000000ULL)
    {
        return TYPE_INFINITY_POSITIVE;
    }
    if (bits == 0xfff0000000000000ULL)
    {
        return TYPE_INFINITY_NEGATIVE;
    }
    if (bits == 0xfff8000000000000ULL)
    {
        return TYPE_NAN_CANONICAL;
    }
    if ((bits & 0x8000000000000000ULL) != 0)
    {
        return TYPE_NAN_NEGATIVE;
    }
    return TYPE_NAN_POSITIVE;
}
}   // namespace f4m_141943310

// @f4 0x141943670
// hkFloatParseUtil::parseFloat   hkfloatparseutil.cpp:185
namespace f4m_141943680 {
// src: PC_PDB_2019 0x141943680
// Havok/Common/Serialize/Util/Xml/hkFloatParseUtil.cpp

struct hkSubString
{
    const char* m_start;
    const char* m_end;
    hkBool operator==(const char* rhs) const;
};

extern const char* const s_textLut[];
extern const int hkFloatParseUtil_s_valuesLut[];

class hkFloatParseUtil
{
public:
    static hkResult parseFloat(const hkSubString& str, float& valueOut);
};

hkResult hkFloatParseUtil::parseFloat(const hkSubString& str, float& valueOut)
{
    if ((int)(str.m_end - str.m_start) > 0x40)
        return HK_FAILURE;

    const char* start = str.m_start;
    const char* end = str.m_end;
    char buffer[0x50];
    const char* p = start;
    for (; p < end; ++p)
    {
        if (*p == '#')
            goto special;
    }
    hkString::strNcpy(buffer, start, (int)(end - start));
    buffer[end - start] = 0;
    valueOut = hkString::atof(buffer);
    return HK_SUCCESS;

special:
    int i = 0;
    const char* const* text = s_textLut;
    do
    {
        if ((str == *text))
        {
            *(unsigned int*)&valueOut = hkFloatParseUtil_s_valuesLut[i];
            return HK_SUCCESS;
        }
        ++text;
        ++i;
    } while ((intptr_t)text < (intptr_t)"-1.#INF00");
    return HK_FAILURE;
}
}   // namespace f4m_141943680
