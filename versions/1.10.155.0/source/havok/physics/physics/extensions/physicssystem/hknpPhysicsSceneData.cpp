#include "havok/physics/physics/extensions/physicssystem/hknpphysicsscenedata.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

hknpBodyCinfo *hknpPhysicsSceneData::accessBodyCinfo(hknpBodyId aHknpBodyId) {
    return const_cast<hknpBodyCinfo *>(getBodyCinfo(aHknpBodyId));
}

hknpPhysicsSystemData *hknpPhysicsSceneData::accessBodySystem(hknpBodyId &arHknpBodyId) {
    return const_cast<hknpPhysicsSystemData *>(getBodySystem(arHknpBodyId));
}
