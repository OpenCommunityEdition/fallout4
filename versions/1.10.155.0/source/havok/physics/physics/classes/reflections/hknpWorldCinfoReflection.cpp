#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldcinfo.h"

extern hkClass hknpWorldCinfoClass;

const hkClass &hknpWorldCinfo::staticClass() {
    return hknpWorldCinfoClass;
}
