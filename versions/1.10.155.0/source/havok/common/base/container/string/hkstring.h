#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkMemoryAllocator;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

namespace hkString {

enum ReplaceType {
    REPLACE_ONE,
    REPLACE_ALL,
};

char toUpper(char c);
char toLower(char c);
int vsnprintf(char *buf, int len, const char *fmt, void *hkargs);
int snprintf(char *buf, int n, const char *fmt, ...);
int sprintf(char *buf, const char *fmt, ...);
int strCmp(const char *s1, const char *s2);
int strNcmp(const char *s1, const char *s2, int n);
int strCasecmp(const char *s1, const char *s2);
int strNcasecmp(const char *s1, const char *s2, int n);
void strCpy(char *dst, const char *src);
void strNcpy(char *dst, const char *src, int n);
int strLen(const char *src);
void strCat(char *dst, const char *src);
void strNcat(char *dst, const char *src, int n);
int atoi(const char *in, int base = 0);
__int64 atoll(const char *in, int base = 0);
unsigned __int64 atoull(const char *in, int base = 0);
float atof(const char *in);
const char *strStr(const char *haystack, const char *needle);
const char *strChr(const char *haystack, int needle);
const char *strRchr(const char *haystack, int needle);
char *strDup(const char *src, hkMemoryAllocator &alloc);
char *strDup(const char *src);
char *strNdup(const char *src, int maxlen, hkMemoryAllocator &alloc);
char *strNdup(const char *src, int maxlen);
void strFree(char *s, hkMemoryAllocator &alloc);
void strFree(char *s);
char *strLwr(char *s);
char *strUpr(char *s);
void memCpy(void *dst, const void *src, int n);
void memMove(void *dst, const void *src, int n);
void memSet(void *dst, int c, int n);
int memCmp(const void *buf1, const void *buf2, int n);
hkBool findAllOccurrences(const char *buf, const char *searchString, hkArray<int, hkContainerHeapAllocator> &indices, ReplaceType rt);
hkBool beginsWith(const char *str, const char *prefix);
hkBool beginsWithCase(const char *str, const char *prefix);
hkBool endsWith(const char *str, const char *suffix);
hkBool endsWithCase(const char *str, const char *suffix);
int lastIndexOf(const char *str, char c);
int indexOf(const char *str, char c, int startIndex, int endIndex);
void memClear128(void *dst, int numBytes);

// These count in words or in quadwords, and everything is aligned to them.
void memCpy4(void *dst, const void *src, int numWords);
void memCpy16(void *dst, const void *src, int numQuads);
void memCpy16NonEmpty(void *dst, const void *src, int numQuads);
template <int SIZE> void memCpy16(void *dst, const void *src);
void memSet4(void *dst, int value, int numWords);
void memClear16(void *dst, int numQuads);
template <int SIZE> void memSet16(void *dst, const void *__restrict value);
void memSet16(void *dst, const void *value, int numQuads);
int memCmpUint32(const unsigned int *buf1, const unsigned int *buf2, int numWords);

}  // namespace hkString

#include "havok/common/base/container/string/hkstring.inl"
