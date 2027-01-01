#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"

extern hkClass hkbBehaviorGraphStringDataClass;

const hkClass &hkbBehaviorGraphStringData::staticClass() {
    return hkbBehaviorGraphStringDataClass;
}
