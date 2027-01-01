#pragma once
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_types.h"

namespace Scaleform {

namespace GFx {

namespace ASUtils {

bool IsWhiteSpace(unsigned long ucs32Char);
unsigned long SkipWhiteSpace(const String &str);
const char *SkipWhiteSpace(const char *pstr, UPInt length);

void EscapeWithMask(const char *psrc, UPInt length, String *pescapedStr, const unsigned *escapeMask);
void Unescape(const char *psrc, UPInt length, String *punescapedStr);
void Escape(const char *psrc, UPInt length, String *pescapedStr);
void EscapePath(const char *psrc, UPInt length, String *pescapedStr);

namespace AS3 {

void Escape(const char *psrc, UPInt length, String &escapedStr, bool nullIsTerminator = true);
void EncodeVar(const char *psrc, UPInt length, String &escapedStr, bool nullIsTerminator = true);
void EncodeURI(const char *psrc, UPInt length, String &escapedStr, bool nullIsTerminator = true);
void EncodeURIComponent(const char *psrc, UPInt length, String &escapedStr, bool nullIsTerminator = true);
void EscapeWithMask(const char *psrc, UPInt length, String &escapedStr, const unsigned *escapeMask, bool nullIsTerminator = true);
bool Unescape(const char *psrc, UPInt length, String &unescapedStr, bool nullIsTerminator = true);

}  // namespace AS3

}  // namespace ASUtils

namespace NumberUtil {

double NaN();
double POSITIVE_INFINITY();
double NEGATIVE_INFINITY();
double POSITIVE_ZERO();
double NEGATIVE_ZERO();
double MIN_VALUE();
double MAX_VALUE();

inline bool IsNaN(double v) {
    union {
        UInt64 i;
        double d;
    } u;
    u.d = v;
    return (u.i & 0x7FF0000000000000) == 0x7FF0000000000000 && (u.i & 0x000FFFFFFFFFFFFF) != 0;
}

inline bool IsPOSITIVE_INFINITY(double v) {
    union {
        UInt64 i;
        double d;
    } u;
    u.d = v;
    return u.i == 0x7FF0000000000000;
}

inline bool IsNEGATIVE_INFINITY(double v) {
    union {
        UInt64 i;
        double d;
    } u;
    u.d = v;
    return u.i == 0xFFF0000000000000;
}

inline bool IsNaNOrInfinity(double v) {
    union {
        UInt64 i;
        double d;
    } u;
    u.d = v;
    return (u.i & 0x7FF0000000000000) == 0x7FF0000000000000;
}

bool IsPOSITIVE_ZERO(double v);
bool IsNEGATIVE_ZERO(double v);

float ConvertDouble2Float(double v);

const char *ToString(double v, char *destStr, UPInt destStrSize, int radixPrecision = 10);
const char *IntToString(long v, char *destStr, UPInt destStrSize);
const char *IntToString(long v, char *destStr, UPInt destStrSize, int radix);
double StringToInt(const char *str, unsigned long length, long radix, unsigned long *endIndex);
double StringToDouble(const char *str, unsigned long length, unsigned long *endIndex);

}  // namespace NumberUtil

}  // namespace GFx

}  // namespace Scaleform
