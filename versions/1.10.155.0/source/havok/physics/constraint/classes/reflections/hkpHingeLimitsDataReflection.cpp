#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/hingelimits/hkphingelimitsdata.h"

extern hkClass hkpHingeLimitsDataAtomsClass;
extern hkClass hkpHingeLimitsDataClass;

const hkClass &hkpHingeLimitsData::Atoms::staticClass() {
    return hkpHingeLimitsDataAtomsClass;
}

const hkClass &hkpHingeLimitsData::staticClass() {
    return hkpHingeLimitsDataClass;
}
