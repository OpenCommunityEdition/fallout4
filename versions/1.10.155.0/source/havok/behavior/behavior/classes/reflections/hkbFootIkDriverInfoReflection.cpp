#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriverinfo.h"

extern hkClass hkbFootIkDriverInfoClass;
extern hkClass hkbFootIkDriverInfoLegClass;

const hkClass &hkbFootIkDriverInfo::Leg::staticClass() {
    return hkbFootIkDriverInfoLegClass;
}

const hkClass &hkbFootIkDriverInfo::staticClass() {
    return hkbFootIkDriverInfoClass;
}
