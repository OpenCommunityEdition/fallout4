#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/physicssystem/hknpphysicsscenedata.h"

extern hkClass hknpRefWorldCinfoClass;
extern hkClass hknpPhysicsSceneDataClass;

const hkClass &hknpPhysicsSceneData::staticClass() {
    return hknpPhysicsSceneDataClass;
}

const hkClass &hknpRefWorldCinfo::staticClass() {
    return hknpRefWorldCinfoClass;
}
