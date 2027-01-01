#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/extensions/worldsnapshot/hknpworldsnapshot.h"

extern hkClass hknpWorldSnapshotClass;

const hkClass &hknpWorldSnapshot::staticClass() {
    return hknpWorldSnapshotClass;
}
