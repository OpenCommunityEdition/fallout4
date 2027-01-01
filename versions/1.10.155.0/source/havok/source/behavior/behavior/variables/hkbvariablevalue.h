#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;
namespace hkTrait { template <bool B> struct TraitBool; }

class hkbVariableValue {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbVariableValue);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;

    template <class T>
    T get() const { return *reinterpret_cast<const T *>(&m_value); }

    template <>
    hkBool get<hkBool>() const { return m_value != 0; }

    template <>
    bool get<bool>() const { return m_value != 0; }

    template <class T>
    void set(T value) { m_value = value; }

    template <>
    void set<float>(float value) { *reinterpret_cast<float *>(&m_value) = value; }

    static const hkInternalClassMember Members[0];
private:
    int m_value;  // 0x0
};

struct hkbVariableBounds {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbVariableBounds);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkInternalClassMember Members[0];
    hkbVariableValue m_min;  // 0x0
    hkbVariableValue m_max;  // 0x4
};
