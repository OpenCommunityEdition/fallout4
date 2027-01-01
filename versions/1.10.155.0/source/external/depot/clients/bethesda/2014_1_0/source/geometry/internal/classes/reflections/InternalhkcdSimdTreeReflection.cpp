#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"

extern hkClass hkcdSimdTreeClass;
extern hkClass hkcdSimdTreeNodeClass;

const hkClass &hkcdSimdTree::Node::staticClass() {
    return hkcdSimdTreeNodeClass;
}

const hkClass &hkcdSimdTree::staticClass() {
    return hkcdSimdTreeClass;
}
