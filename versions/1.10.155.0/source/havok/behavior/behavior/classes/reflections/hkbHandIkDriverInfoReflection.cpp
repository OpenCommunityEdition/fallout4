#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriverinfo.h"

extern hkClass hkbHandIkDriverInfoClass;
extern hkClass hkbHandIkDriverInfoHandClass;

const hkClass &hkbHandIkDriverInfo::Hand::staticClass() {
    return hkbHandIkDriverInfoHandClass;
}

const hkClass &hkbHandIkDriverInfo::staticClass() {
    return hkbHandIkDriverInfoClass;
}
