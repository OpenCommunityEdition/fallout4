#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/physicssystem/hknpphysicsscenedata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

hknpPhysicsSceneData::hknpPhysicsSceneData() : m_worldCinfo(0) {}

hknpPhysicsSceneData::hknpPhysicsSceneData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                                           m_systemDatas(aFinishLoadedObjectFlag) {}

const hknpBodyCinfo *hknpPhysicsSceneData::getBodyCinfo(hknpBodyId aHknpBodyId) const {
    const hknpPhysicsSystemData *pBodySystem = getBodySystem(aHknpBodyId);
    if (pBodySystem)
        return &pBodySystem->m_bodyCinfos[static_cast<int>(aHknpBodyId.value())];
    return 0;
}

hknpBodyCinfo *hknpPhysicsSceneData::accessBodyCinfo(hknpBodyId aHknpBodyId) {
    return const_cast<hknpBodyCinfo *>(getBodyCinfo(aHknpBodyId));
}

hknpPhysicsSystemData *hknpPhysicsSceneData::accessBodySystem(hknpBodyId &arHknpBodyId) {
    return const_cast<hknpPhysicsSystemData *>(getBodySystem(arHknpBodyId));
}
