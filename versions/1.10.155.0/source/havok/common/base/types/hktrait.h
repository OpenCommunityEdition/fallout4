#pragma once

namespace hkTrait { template <int T> struct TraitBool; }

namespace hkTrait {

template <int T>
struct TraitBool {
    typedef hkTrait::TraitBool<T> type;
    typedef hkTrait::TraitBool<T> Type;
};

}  // namespace hkTrait
