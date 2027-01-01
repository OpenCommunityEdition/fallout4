#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/statictree/hkcdstaticaabbtree.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkcdStaticAabbTreeClass;

const hkClass &hkcdStaticAabbTree::staticClass() {
    return hkcdStaticAabbTreeClass;
}
