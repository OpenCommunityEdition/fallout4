#pragma once
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "scaleform/kernel/sf_types.h"

// The functions of the standard library that Scaleform uses, under names of its own.
namespace Scaleform {

inline char *SFitoa(int value, char *dest, UPInt destSize, int radix) {
    _itoa_s(value, dest, destSize, radix);
    return dest;
}

inline UPInt SFstrlen(const char *str) { return strlen(str); }

inline char *SFstrcpy(char *dest, UPInt destSize, const char *src) {
    strcpy_s(dest, destSize, src);
    return dest;
}

inline char *SFstrncpy(char *dest, UPInt destSize, const char *src, UPInt count) {
    strncpy_s(dest, destSize, src, count);
    return dest;
}

inline char *SFstrcat(char *dest, UPInt destSize, const char *src) {
    strcat_s(dest, destSize, src);
    return dest;
}

inline int SFstrcmp(const char *dest, const char *src) { return strcmp(dest, src); }
inline const char *SFstrchr(const char *str, char c) { return strchr(str, c); }

inline const char *SFstrrchr(const char *str, char c) {
    UPInt len = SFstrlen(str);
    for (UPInt i = len; i > 0; i--) {
        if (str[i] == c)
            return str + i;
    }
    return str[0] == c ? str : 0;
}

double SFstrtod(const char *string, char **tailptr);
inline long SFstrtol(const char *string, char **tailptr, int radix) { return strtol(string, tailptr, radix); }
inline int SFstrncmp(const char *ws1, const char *ws2, UPInt size) { return strncmp(ws1, ws2, size); }
inline UInt64 SFstrtouq(const char *nptr, char **endptr, int base) { return _strtoui64(nptr, endptr, base); }
inline UInt64 SFatouq(const char *nptr) { return SFstrtouq(nptr, 0, 10); }

int SFstricmp(const char *dest, const char *src);
int SFstrnicmp(const char *dest, const char *src, UPInt count);

// Both return the number of characters written; what does not fit is cut off.
inline UPInt SFsprintf(char *dest, UPInt destSize, const char *format, ...) {
    va_list argList;
    va_start(argList, format);
    int ret = _vsnprintf_s(dest, destSize, _TRUNCATE, format, argList);
    va_end(argList);
    if (ret == -1) {
        dest[destSize - 1] = 0;
        return destSize - 1;
    }
    return ret;
}

inline UPInt SFvsprintf(char *dest, UPInt destSize, const char *format, va_list argList) {
    dest[0] = 0;
    int ret = _vsnprintf_s(dest, destSize, _TRUNCATE, format, argList);
    if (ret == -1) {
        dest[destSize - 1] = 0;
        return destSize - 1;
    }
    return ret;
}

wchar_t *SFwcscpy(wchar_t *dest, UPInt destSize, const wchar_t *src);
wchar_t *SFwcsncpy(wchar_t *dest, UPInt destSize, const wchar_t *src, UPInt count);
wchar_t *SFwcscat(wchar_t *dest, UPInt destSize, const wchar_t *src);
UPInt SFwcslen(const wchar_t *str);
int SFwcscmp(const wchar_t *a, const wchar_t *b);
int SFwcsicmp(const wchar_t *a, const wchar_t *b);
inline int SFwcsicoll(const wchar_t *a, const wchar_t *b) { return _wcsicoll(a, b); }
inline int SFwcscoll(const wchar_t *a, const wchar_t *b) { return wcscoll(a, b); }

// One bit for each character. The first 256 values are for the high byte: 0 for none, 1 for all, else the place of the 16 words with the bits.
extern const UInt16 UnicodeAlnumBits[];
extern const UInt16 UnicodeAlphaBits[];
extern const UInt16 UnicodeDigitBits[];
extern const UInt16 UnicodeSpaceBits[];
extern const UInt16 UnicodeXDigitBits[];
extern const UInt16 UnicodeNonSpacingMarksBits[];
extern const UInt16 UnicodeRightToLeftBits[];
extern const UInt16 UnicodeDirectionNeutralBits[];

inline int UnicodeCharIs(const UInt16 *table, wchar_t charCode) {
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswalnum(wchar_t charCode) { return UnicodeCharIs(UnicodeAlnumBits, charCode); }
inline int SFiswalpha(wchar_t charCode) { return UnicodeCharIs(UnicodeAlphaBits, charCode); }
inline int SFiswdigit(wchar_t charCode) { return UnicodeCharIs(UnicodeDigitBits, charCode); }
inline int SFiswspace(wchar_t charCode) { return UnicodeCharIs(UnicodeSpaceBits, charCode); }
inline int SFiswxdigit(wchar_t charCode) { return UnicodeCharIs(UnicodeXDigitBits, charCode); }

int SFtowupper(wchar_t charCode);
int SFtowlower(wchar_t charCode);
inline int SFtolower(int c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; }
inline int SFtoupper(int c) { return (c >= 'a' && c <= 'z') ? c - ('a' - 'A') : c; }

inline int SFisNonSpacingMark(wchar_t charCode) { return UnicodeCharIs(UnicodeNonSpacingMarksBits, charCode); }
inline int SFisRightToLeft(wchar_t charCode) { return UnicodeCharIs(UnicodeRightToLeftBits, charCode); }
inline int SFisDirNeutral(wchar_t charCode) { return UnicodeCharIs(UnicodeDirectionNeutralBits, charCode); }

}  // namespace Scaleform
