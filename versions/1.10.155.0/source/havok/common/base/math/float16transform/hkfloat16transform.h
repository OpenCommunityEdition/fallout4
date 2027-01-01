#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkTransformd;
class hkTransformf;
struct hkInternalClassMember;
namespace hkTrait { template <int T> struct TraitBool; }

class hkFloat16Transform {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    void _getTransform(hkTransformd &) const;
    void _getTransform(hkTransformf &) const;
    void getTransform(hkTransformd &) const;
    void getTransform(hkTransformf &) const;
    static const hkInternalClassMember Members[0];
protected:
    hkFloat16 m_elements[12];  // 0x0
};
