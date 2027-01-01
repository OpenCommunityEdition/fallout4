#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

struct hkContainerTempAllocator;

namespace hkUtf8 {

class Utf8FromWide {
public:
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    Utf8FromWide(const wchar_t *);
    const char * cString() const;
    operator const char *() const;
private:
    hkArray<char, hkContainerTempAllocator> m_utf8;  // 0x0
};

class WideFromUtf8 {
public:
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    WideFromUtf8(const char *);
    const wchar_t * cString() const;
    operator const wchar_t *() const;
    hkArray<wchar_t, hkContainerTempAllocator> & getArray();
private:
    hkArray<wchar_t, hkContainerTempAllocator> m_wide;  // 0x0
};

class Iterator {
public:
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    Iterator(const char *);
    unsigned int current();
    bool advance(int *);
private:
    const unsigned char * m_utf8;  // 0x0
    unsigned int m_current;  // 0x8
};

}  // namespace hkUtf8
