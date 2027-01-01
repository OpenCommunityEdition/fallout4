#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hksignalslots.h"

namespace hkBaseSystem { hkBool isInitialized(); }

void hkSignal::destroy() {
    if (hkBaseSystem::isInitialized())
        reset();
}
