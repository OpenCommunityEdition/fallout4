#include "havok/source/common/base/container/blockstream/hkblockstreambasestream.h"

namespace hkBlockStreamBase {

void Stream::checkConsistency() const {}

void Stream::checkConsistencyOfRange(const Range &arRange) {}

void Stream::checkConsistencyWithGrid(const Range *apRange, int aiValue, int aiValue2, bool abValue) const {}

void Stream::checkConsistencyWithSortedRanges(const Range *apRange, int aiValue, int aiValue2, bool abValue) const {}

}  // namespace hkBlockStreamBase
