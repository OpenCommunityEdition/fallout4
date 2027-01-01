#pragma once

class hkClass;
struct hkInternalClassMember;
namespace hkTrait { template <int T> struct TraitBool; }

class hkbVariableValue {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkInternalClassMember Members[0];
private:
    int m_value;  // 0x0
};

struct hkbVariableBounds {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkInternalClassMember Members[0];
    hkbVariableValue m_min;  // 0x0
    hkbVariableValue m_max;  // 0x4
};
