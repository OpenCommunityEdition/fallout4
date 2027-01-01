#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/kernel/heapmh/heapmh_freebin.h"

namespace Scaleform { namespace HeapMH {

ListBinMH::ListBinMH() : Mask(0) {
    memset(Roots, 0, 512);
}

void ListBinMH::Reset() {
    Mask = 0;
    memset(Roots, 0, 512);
}

}}  // namespace Scaleform::HeapMH
