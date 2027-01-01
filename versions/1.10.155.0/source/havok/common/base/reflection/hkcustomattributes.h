#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

class hkCustomAttributes {
public:
    struct Attribute {
        static const hkClass & staticClass();
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkInternalClassMember Members[0];
        const char * m_name;  // 0x0
        hkVariant m_value;  // 0x8
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    const hkVariant * getAttribute(const char *) const;
    static const hkInternalClassMember Members[0];
private:
    const hkCustomAttributes::Attribute * m_attributes;  // 0x0
    int m_numAttributes;  // 0x8
};
