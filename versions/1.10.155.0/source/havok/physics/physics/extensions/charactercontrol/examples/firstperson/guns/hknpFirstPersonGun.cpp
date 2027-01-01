#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpfirstpersongun.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

const char *hknpFirstPersonGun::getName() const {
    return m_name.cString();
}

void hknpFirstPersonGun::quitGun(hknpWorld *apHknpWorld) {
    reset(apHknpWorld);
}
