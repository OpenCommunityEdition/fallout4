#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxycinfo.h"

extern hkClass hknpCharacterProxyCinfoClass;

const hkClass &hknpCharacterProxyCinfo::staticClass() {
    return hknpCharacterProxyCinfoClass;
}
