#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

extern hkClass hkbNodeClass;

const hkClass &hkbNode::staticClass() {
    return hkbNodeClass;
}
