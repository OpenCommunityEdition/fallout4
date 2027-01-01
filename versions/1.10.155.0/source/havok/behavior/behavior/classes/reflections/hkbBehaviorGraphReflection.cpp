#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"

extern hkClass hkbBehaviorGraphClass;

const hkClass &hkbBehaviorGraph::staticClass() {
    return hkbBehaviorGraphClass;
}
