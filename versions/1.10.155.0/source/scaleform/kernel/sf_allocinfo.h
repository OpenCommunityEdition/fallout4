#pragma once
#include "scaleform/kernel/sf_types.h"

namespace Scaleform {

// Describes an allocation for the statistics. Release builds keep only the statistic's id.
struct AllocInfo {
    AllocInfo() : StatId(0) { }
    AllocInfo(unsigned statId, const char *, unsigned) : StatId(statId) { }
    AllocInfo(const AllocInfo &src) : StatId(src.StatId) { }

    unsigned StatId;
};

}  // namespace Scaleform
