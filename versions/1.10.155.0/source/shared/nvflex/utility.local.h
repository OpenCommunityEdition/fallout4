#pragma once

class NiPoint3;

namespace NVFlex {

struct ArrayQuickSortFunctorNiPoint3 {
    int operator()(const NiPoint3 & arP0, const NiPoint3 & arP1) const;
};

}  // namespace NVFlex
