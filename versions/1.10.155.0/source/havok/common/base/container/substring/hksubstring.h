#pragma once
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

// A part of a string that belongs to somebody else. It does not end with a 0.
struct hkSubString {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSubString);
    hkSubString(const char *string);
    hkSubString(const char *start, const char *end);
    hkSubString(const char *start, int length);
    hkSubString(const hkSubString &other);
    hkSubString();
    void set(const char *start, const char *end);
    void set(const char *start, int length);
    void operator=(const hkSubString &other);
    void operator=(const char *string);
    int getInt() const;
    hkBool isEmpty() const { return m_start == m_end; }

    void empty() {
        m_start = 0;
        m_end = 0;
    }

    static unsigned int isValid(const hkSubString &string) { return string.m_start != reinterpret_cast<const char *>(1); }
    hkBool isValid() const { return isValid(*this) != 0; }
    void setInvalid() { invalidate(*this); }
    int compareTo(const hkSubString &other) const;
    hkBool operator==(const hkSubString &other) const;
    hkBool operator==(const char *string) const;
    hkBool operator!=(const hkSubString &other) const { return !(*this == other); }
    hkBool operator!=(const char *string) const { return !(*this == string); }
    int length() const { return static_cast<int>(m_end - m_start); }
    unsigned int calcHash() const;
    static unsigned int hash(const hkSubString &string, unsigned int mod) { return string.calcHash() & mod; }

    static void invalidate(hkSubString &string) {
        string.m_start = reinterpret_cast<const char *>(1);
        string.m_end = reinterpret_cast<const char *>(1);
    }

    static unsigned int equal(const hkSubString &a, const hkSubString &b) { return a == b; }
    const char *m_start;
    const char *m_end;
};

#include "havok/common/base/container/substring/hksubstring.inl"
