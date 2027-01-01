#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1421af250
// Scaleform::GFx::NumberUtil::ToString   gfx_asutils.cpp:522
namespace f4m_1421af260 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned __int64 UInt64;
    typedef long SInt32;
    typedef double Double;

    inline char* SFstrcpy(char* pdest, UPInt destsize, const char* psrc)
    {
        strcpy_s(pdest, destsize, psrc);
        return pdest;
    }

    UPInt SFsprintf(char* dest, UPInt destsize, const char* format, ...);

    namespace GFx
    {
        namespace NumberUtil
        {
            union DoubleBits
            {
                Double d;
                UInt64 i;
            };
            inline bool IsNaNOrInfinity(Double v)
            {
                DoubleBits b;
                b.d = v;
                return (b.i & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL;
            }
            inline bool IsNaN(Double v)
            {
                DoubleBits b;
                b.d = v;
                return (b.i & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (b.i & 0x000FFFFFFFFFFFFFULL) != 0;
            }
            inline bool IsPOSITIVE_INFINITY(Double v)
            {
                DoubleBits b;
                b.d = v;
                return b.i == 0x7FF0000000000000ULL;
            }
            inline bool IsNEGATIVE_INFINITY(Double v)
            {
                DoubleBits b;
                b.d = v;
                return b.i == 0xFFF0000000000000ULL;
            }

            const char* IntToString(SInt32 value, char destStr[], UPInt destStrSize);
            const char* IntToString(SInt32 value, char destStr[], UPInt destStrSize, int radix);
            const char* ToString(Double value, char destStr[], UPInt destStrSize, int radix);
        }
    }
}

// NumberUtil::ToString precision formats ("%.1g" .. "%.14g")
extern const char* const fmt_f[14];

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 0x1421af260
        const char* NumberUtil::ToString(Double value, char destStr[], UPInt destStrSize, int radix)
        {
            const char* fmt = fmt_f[13];
            if (radix <= 0)
            {
                int precision = (radix >= -14) ? -radix : 14;
                fmt = fmt_f[precision - 1];
                radix = 10;
            }
            if (IsNaNOrInfinity(value))
            {
                if (IsNaN(value))
                    SFstrcpy(destStr, destStrSize, "NaN");
                else if (IsPOSITIVE_INFINITY(value))
                    SFstrcpy(destStr, destStrSize, "Infinity");
                else if (IsNEGATIVE_INFINITY(value))
                    SFstrcpy(destStr, destStrSize, "-Infinity");
            }
            else
            {
                if (radix == 10)
                {
                    SInt32 ival = (SInt32)value;
                    if ((Double)ival == value)
                        return IntToString(ival, destStr, destStrSize);
                    SFsprintf(destStr, destStrSize, fmt, value);
                    for (char* p = destStr; *p; ++p)
                    {
                        if (*p == ',' || *p == '.')
                        {
                            *p = '.';
                            break;
                        }
                    }
                }
                else
                    return IntToString((SInt32)value, destStr, destStrSize, radix);
            }
            return destStr;
        }
    }
}
}   // namespace f4m_1421af260
