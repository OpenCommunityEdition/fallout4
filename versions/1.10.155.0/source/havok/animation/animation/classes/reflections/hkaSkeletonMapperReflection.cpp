#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"

extern hkClass hkaSkeletonMapperClass;

const hkClass &hkaSkeletonMapper::staticClass() {
    return hkaSkeletonMapperClass;
}
