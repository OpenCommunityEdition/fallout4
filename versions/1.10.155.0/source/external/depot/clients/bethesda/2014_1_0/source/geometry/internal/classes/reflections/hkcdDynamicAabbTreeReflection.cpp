#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/dynamictree/hkcddynamicaabbtree.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkcdDynamicAabbTreeClass;

const hkClass &hkcdDynamicAabbTree::staticClass() {
    return hkcdDynamicAabbTreeClass;
}
