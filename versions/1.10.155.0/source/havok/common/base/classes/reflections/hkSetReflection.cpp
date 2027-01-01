#include "havok/common/base/container/set/hkset.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkSetUint32Class;
extern hkClass hkSetUint64Class;
extern hkClass hkIntRealPairClass;
extern hkClass hkSetIntFloatPairClass;

const hkClass &hkIntRealPair::staticClass() {
    return hkIntRealPairClass;
}

const hkClass &hkSetIntFloatPair::staticClass() {
    return hkSetIntFloatPairClass;
}

const hkClass &hkSetUint32::staticClass() {
    return hkSetUint32Class;
}

const hkClass &hkSetUint64::staticClass() {
    return hkSetUint64Class;
}
