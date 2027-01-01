#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"

struct triInfo;
namespace weldVerticesVirtualNs { struct VertexRef; }

namespace weldVerticesVirtualNs {

struct VertexRef {
    bool operator<(const weldVerticesVirtualNs::VertexRef &) const;
    hkSimdFloat32 m_value;
    int m_index;
};

}  // namespace weldVerticesVirtualNs

struct triInfo {
    unsigned __int64 m_key;
    int m_index;
};

struct sortByKey {
    unsigned int operator()(const triInfo &, const triInfo &);
};

struct sortByIndex {
    unsigned int operator()(const triInfo &, const triInfo &);
};
