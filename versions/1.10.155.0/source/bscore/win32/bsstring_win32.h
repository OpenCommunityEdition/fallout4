#pragma once
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

// The string functions that are different on every platform. Sizes are those of the destination, in characters.
inline int BSstricmp(const wchar_t *apLeft, const wchar_t *apRight) { return _wcsicmp(apLeft, apRight); }

inline int BSprintf(const char *apFormat, ...) {
    va_list list;
    va_start(list, apFormat);
    int iResult = vprintf(apFormat, list);
    va_end(list);
    return iResult;
}

inline int BSvsprintf(char *apDest, size_t auiSize, const char *apFormat, va_list aList) { return vsprintf_s(apDest, auiSize, apFormat, aList); }

inline int BSsprintf(char *apDest, size_t auiSize, const char *apFormat, ...) {
    va_list list;
    va_start(list, apFormat);
    int iResult = vsprintf_s(apDest, auiSize, apFormat, list);
    va_end(list);
    return iResult;
}

inline int BSstrcpy(char *apDest, size_t auiSize, const char *apSource) { return strcpy_s(apDest, auiSize, apSource); }
inline int BSstrcpy(wchar_t *apDest, size_t auiSize, const wchar_t *apSource) { return wcscpy_s(apDest, auiSize, apSource); }

// The destination needs place for auiCount characters and the null.
inline int BSstrncpy(char *apDest, const char *apSource, size_t auiCount) { return strncpy_s(apDest, auiCount + 1, apSource, auiCount); }

inline int BSstrcat(char *apDest, size_t auiSize, const char *apSource) { return strcat_s(apDest, auiSize, apSource); }
inline int BSstrcat(wchar_t *apDest, size_t auiSize, const wchar_t *apSource) { return wcscat_s(apDest, auiSize, apSource); }
inline int BSstrlwr(char *apString, size_t auiSize) { return _strlwr_s(apString, auiSize); }
inline int BSstrupr(char *apString, size_t auiSize) { return _strupr_s(apString, auiSize); }
inline char *BSstrtok(char *apString, const char *apDelimiters, char **appContext) { return strtok_s(apString, apDelimiters, appContext); }
inline unsigned __int64 BSstrtoul(const char *apString, char **appEnd, int aiBase) { return _strtoui64(apString, appEnd, aiBase); }
inline __int64 BSstrtol(const char *apString, char **appEnd, int aiBase) { return _strtoi64(apString, appEnd, aiBase); }
