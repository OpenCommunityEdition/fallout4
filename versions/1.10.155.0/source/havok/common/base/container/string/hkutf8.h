#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

struct hkContainerTempAllocator;

namespace hkUtf8 {

class Utf8FromWide {
public:
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    Utf8FromWide(const wchar_t *);
    const char *cString() const { return m_utf8.begin(); }
    operator const char *() const;
private:
    hkArray<char, hkContainerTempAllocator> m_utf8;
};

class WideFromUtf8 {
public:
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    WideFromUtf8(const char *);
    const wchar_t *cString() const { return m_wide.begin(); }
    operator const wchar_t *() const;
    hkArray<wchar_t, hkContainerTempAllocator> &getArray();
private:
    hkArray<wchar_t, hkContainerTempAllocator> m_wide;
};

class Iterator {
public:
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    Iterator(const char *apString) : m_utf8(reinterpret_cast<const unsigned char *>(apString)), m_current(0xFFFFFFFF) {}
    unsigned int current() { return m_current; }
    bool advance(int *);
private:
    const unsigned char *m_utf8;
    unsigned int m_current;
};

}  // namespace hkUtf8
