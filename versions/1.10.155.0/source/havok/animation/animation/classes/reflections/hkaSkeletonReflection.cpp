#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

extern hkClass hkaSkeletonClass;
extern hkClass hkaSkeletonLocalFrameOnBoneClass;
extern hkClass hkaSkeletonPartitionClass;

const hkClass &hkaSkeleton::LocalFrameOnBone::staticClass() {
    return hkaSkeletonLocalFrameOnBoneClass;
}

const hkClass &hkaSkeleton::Partition::staticClass() {
    return hkaSkeletonPartitionClass;
}

const hkClass &hkaSkeleton::staticClass() {
    return hkaSkeletonClass;
}
