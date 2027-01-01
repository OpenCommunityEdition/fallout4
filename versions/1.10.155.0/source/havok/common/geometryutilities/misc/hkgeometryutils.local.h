#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"

struct triInfo;
namespace weldVerticesVirtualNs { struct VertexRef; }

namespace weldVerticesVirtualNs {

struct VertexRef {
    bool operator<(const weldVerticesVirtualNs::VertexRef &) const;
    hkSimdFloat32 m_value;  // 0x0
    int m_index;  // 0x10
};

}  // namespace weldVerticesVirtualNs

struct triInfo {
    unsigned __int64 m_key;  // 0x0
    int m_index;  // 0x8
};

struct sortByKey {
    unsigned int operator()(const triInfo &, const triInfo &);
};

struct sortByIndex {
    unsigned int operator()(const triInfo &, const triInfo &);
};
