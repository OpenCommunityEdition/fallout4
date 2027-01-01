#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"

extern hkClass hkbBehaviorGraphDataClass;

const hkClass &hkbBehaviorGraphData::staticClass() {
    return hkbBehaviorGraphDataClass;
}
