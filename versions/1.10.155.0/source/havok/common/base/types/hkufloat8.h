#pragma once

class hkBool;
class hkClass;
class hkUFloat8;
struct hkInternalClassMember;
namespace hkTrait { template <int T> struct TraitBool; }

class hkUFloat8 {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkBool operator==(const hkUFloat8 &) const;
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkUFloat8(const double);
    hkUFloat8(const float);
    hkUFloat8();
    bool isZero() const;
    void setZero();
    bool isMax() const;
    void setMax();
    void setArithmeticMean(const hkUFloat8 &, const hkUFloat8 &);
    operator float() const;
    static float decodeFloat(const unsigned short);
protected:
    static unsigned short getEncodedFloat(unsigned char);
public:
    static const hkInternalClassMember Members[0];
    unsigned char m_value;  // 0x0
};
