#include "havok/physics/physics/extensions/physicssystem/hknpphysicsscenedata.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

hknpPhysicsSystemData *hknpPhysicsSceneData::accessBodySystem(hknpBodyId &arHknpBodyId) {
    return const_cast<hknpPhysicsSystemData *>(getBodySystem(arHknpBodyId));
}
