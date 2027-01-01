#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkClass;
class hkUFloat8;
struct hkInternalClassMember;

class hkUFloat8 {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkUFloat8);
    static const hkClass &staticClass();
    hkBool operator==(const hkUFloat8 &) const;
    HK_DECLARE_POD_TYPE();
    hkUFloat8(const double);
    hkUFloat8(const float);
    hkUFloat8() {}
    bool isZero() const { return m_value == 0; }
    void setZero();
    bool isMax() const;
    void setMax();
    void setArithmeticMean(const hkUFloat8 &, const hkUFloat8 &);
    operator float() const;
    static float decodeFloat(const unsigned short);
protected:
    static unsigned short getEncodedFloat(unsigned char);
public:
    static const hkInternalClassMember Members[];
    unsigned char m_value;
};
