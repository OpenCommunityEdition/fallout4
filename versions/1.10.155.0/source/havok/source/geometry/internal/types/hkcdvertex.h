#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkcdVertex;
namespace hkTrait { template <int T> struct TraitBool; }

class hkcdVertex : public hkVector4f {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    const hkcdVertex & operator=(const hkcdVertex & p);
    void assign(const hkVector4f & p);
    int getId() const;
};
