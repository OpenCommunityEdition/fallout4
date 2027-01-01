#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/pvs/hkcdpvs.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkcdStaticPvsBlockHeaderClass;

const hkClass &hkcdStaticPvs::BlockHeader::staticClass() {
    return hkcdStaticPvsBlockHeaderClass;
}
