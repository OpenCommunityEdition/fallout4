#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

namespace hkString { int strLen(const char *); }
namespace hkString { void strCpy(char *, const char *); }

namespace hkString {

char toUpper(char c) {
    if (c >= 'a' && c <= 'z')
        c -= ' ';
    return c;
}

char toLower(char c) {
    if (c >= 'A' && c <= 'Z')
        c += ' ';
    return c;
}

int strCmp(const char *a, const char *b) {
    return strcmp(a, b);
}

int strNcmp(const char *a, const char *b, int count) {
    return strncmp(a, b, static_cast<unsigned int>(count));
}

int strCasecmp(const char *a, const char *b) {
    __int64 diff = a - b;
    for (;;) {
        char ca = b[diff];
        if (!ca && !*b)
            return 0;
        char ra = toLower(ca);
        char rb = toLower(*b);
        if (ra < rb)
            return -1;
        if (ra > rb)
            return 1;
        ++b;
    }
}

int strNcasecmp(const char *a, const char *b, int n) {
    for (int i = 0; a[i] || b[i]; ++i) {
        if (i >= n)
            break;
        char ca = toLower(a[i]);
        char cb = toLower(b[i]);
        if (ca < cb)
            return -1;
        if (ca > cb)
            return 1;
    }
    return 0;
}

void strNcpy(char *dst, const char *src, int n) {
    if (n)
        strncpy(dst, src, static_cast<unsigned int>(n));
}

int strLen(const char *apString) {
    return strlen(apString);
}

void strNcat(char *dst, const char *src, int count) {
    if (count)
        strncat(dst, src, static_cast<unsigned int>(count));
}

int atoi(const char *apString, int aiValue) {
    return strtoul(apString, 0, aiValue);
}

const char *strStr(const char *apString, const char *apString2) {
    return strstr(const_cast<char *>(apString), apString2);
}

const char *strChr(const char *apString, int aiValue) {
    return strchr(const_cast<char *>(apString), aiValue);
}

const char *strRchr(const char *apString, int aiValue) {
    return strrchr(const_cast<char *>(apString), aiValue);
}

char *strDup(const char *apString, hkMemoryAllocator &arMemoryAllocator) {
    void *pEasyAlloc = hkMemoryRouter::easyAlloc(arMemoryAllocator, strLen(apString) + 1);
    strCpy(static_cast<char *>(pEasyAlloc), apString);
    return static_cast<char *>(pEasyAlloc);
}

void strFree(char *apString, hkMemoryAllocator &arMemoryAllocator) {
    hkMemoryRouter::easyFree(arMemoryAllocator, apString);
}

char *strLwr(char *text) {
    if (*text) {
        char *current = text;
        while (*current)
            *current++ = toLower(*current);
    }
    return text;
}

char *strUpr(char *text) {
    if (*text) {
        char *current = text;
        while (*current)
            *current++ = toUpper(*current);
    }
    return text;
}

void memCpy(void *apArg1, const void *apArg2, int apArg3) {
    memcpy(apArg1, apArg2, static_cast<unsigned int>(apArg3));
}

void memMove(void *dst, const void *src, int n) {
    memmove(dst, src, static_cast<unsigned int>(n));
}

void memSet(void *apArg1, int apArg2, int apArg3) {
    memset(apArg1, apArg2, static_cast<unsigned int>(apArg3));
}

int memCmp(const void *buf1, const void *buf2, int n) {
    return memcmp(buf1, buf2, static_cast<unsigned int>(n));
}

int lastIndexOf(const char *str, char c) {
    const char *found = strRchr(str, c);
    if (found)
        return found - str;
    return -1;
}

}  // namespace hkString
