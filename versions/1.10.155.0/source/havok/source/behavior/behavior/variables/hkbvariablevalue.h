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

    template <>
    float get<float>() const {
        IntReal value;
        value.m_int = m_value;
        return value.m_real;
    }

    template <class T>
    void set(T value) { m_value = value; }

    template <>
    void set<float>(float value) {
        IntReal realValue;
        realValue.m_real = value;
        m_value = realValue.m_int;
    }

    static const hkInternalClassMember Members[0];
private:
    union IntReal {
        int m_int;
        float m_real;
    };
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
