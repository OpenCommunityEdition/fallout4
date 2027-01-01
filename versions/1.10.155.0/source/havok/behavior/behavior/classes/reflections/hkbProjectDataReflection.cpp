#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"

extern hkClass hkbProjectDataClass;

const hkClass &hkbProjectData::staticClass() {
    return hkbProjectDataClass;
}
