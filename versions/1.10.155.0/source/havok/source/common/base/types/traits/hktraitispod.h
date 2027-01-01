#pragma once
#include "havok/common/base/types/hktrait.h"

namespace hkTrait {

template <class T>
struct IsPodType : public hkTrait::TraitBool<DEPENDENT> {
};

}  // namespace hkTrait
