#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/compound/collection/mesh/hkpmeshmaterial.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpNamedMeshMaterial : public hkpMeshMaterial {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpNamedMeshMaterial);
    static const hkClass &staticClass();
    hkpNamedMeshMaterial(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
    hkpNamedMeshMaterial(const hkStringPtr &);
    hkpNamedMeshMaterial() : m_name("Default") { m_filterInfo = 0; }
    unsigned int operator==(const hkpNamedMeshMaterial &) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
};
