#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/hkbasesystem.local.h"
#include "havok/common/base/types/hkbasetypes.h"

extern hkBool hkBaseSystemIsInitialized;

hkDummySingleton::hkDummySingleton() {}

void hkDummySingleton::forceLinkage() {}

namespace hkBaseSystem {

hkBool isInitialized() {
    return hkBaseSystemIsInitialized;
}

}  // namespace hkBaseSystem
