#include "scaleform/kernel/heappt/heappt_root.h"

namespace Scaleform { namespace HeapPT {

SysAllocGranulator::SysAllocGranulator() : pGranulator(0), SysDirectThreshold(0), MinAlign(0), MaxAlign(0), SysDirectFootprint(0) {}

}}  // namespace Scaleform::HeapPT
