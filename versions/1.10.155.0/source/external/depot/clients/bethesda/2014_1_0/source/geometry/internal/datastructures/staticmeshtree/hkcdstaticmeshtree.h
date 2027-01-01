#pragma once
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"

class hkClass;
struct hkInternalClassMember;
namespace hkTrait { template <bool B> struct TraitBool; }

struct hkcdStaticMeshTreeDefaultDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<unsigned short> {
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
};

struct hkcdStaticMeshTreeNormalConfig : public hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21> {
};
