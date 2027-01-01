#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkFinishLoadedObjectFlag;
class hkStringPtr;

class hkStringPtr {
public:
    enum StringFlags {
        OWNED_FLAG = 1,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStringPtr);
    hkStringPtr(hkFinishLoadedObjectFlag);
    hkStringPtr(const hkStringPtr &);
    hkStringPtr(const char *, int);
    hkStringPtr(const char *);
    hkStringPtr();
    ~hkStringPtr();
    hkStringPtr &operator=(const hkStringPtr &);
    hkStringPtr &operator=(const char *);
    const char *cString() const;
    operator const char *() const;
    int getLength() const;
    char operator[](int) const;
    void printf(const char *, ...);
    void set(const char *, int);
    void setPointerAligned(const char *);
    unsigned int operator==(const char *cptr) const;
    unsigned int operator!=(const char *cptr) const;
    unsigned int startsWith(const char *) const;
    unsigned int endsWith(const char *) const;
    int compareTo(const char *s) const;
private:
    const char *m_stringAndFlag;
};

#include "havok/common/base/container/string/hkstringptr.inl"
