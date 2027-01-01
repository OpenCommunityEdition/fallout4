#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics2012/dynamics/world/memory/hkpworldmemoryavailablewatchdog.h"

extern const hkClass hkWorldMemoryAvailableWatchDogClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hkWorldMemoryAvailableWatchDogClass(
    "hkWorldMemoryAvailableWatchDog",
    &hkReferencedObjectClass,
    sizeof(hkWorldMemoryAvailableWatchDog),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    1);

const hkClass &hkWorldMemoryAvailableWatchDog::staticClass() {
    return hkWorldMemoryAvailableWatchDogClass;
}
