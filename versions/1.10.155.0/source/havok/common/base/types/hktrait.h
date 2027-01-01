#pragma once

class hkBool;

namespace hkTrait {

template <bool B>
struct TraitBool {
    typedef TraitBool<B> type;
    typedef TraitBool<B> Type;
};

namespace Detail {

struct IsConstPointerHelper {
    static long result(void *);
    static char result(const void *);
};

}  // namespace Detail

}  // namespace hkTrait

// Says that the constructor and destructor of a class do nothing, so that containers leave them out.
#define HK_DECLARE_POD_TYPE() char operator==(const hkTrait::TraitBool<true> &) const
