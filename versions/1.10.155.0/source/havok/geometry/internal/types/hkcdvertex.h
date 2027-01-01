#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkcdVertex;
namespace hkTrait { template <bool B> struct TraitBool; }

class hkcdVertex : public hkVector4f {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdVertex);
    char operator==(const hkTrait::TraitBool<1> &) const;
    const hkcdVertex &operator=(const hkcdVertex &p) {
        m_quad = p.m_quad;
        return *this;
    }
    void assign(const hkVector4f &p) { m_quad = p.m_quad; }
    int getId() const { return getInt16W(); }
};
