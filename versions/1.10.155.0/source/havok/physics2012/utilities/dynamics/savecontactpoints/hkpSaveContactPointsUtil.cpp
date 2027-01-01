#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisionoutput.h"
#include "havok/physics2012/collide/agent3/hkpagent3.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/utilities/dynamics/savecontactpoints/hkpsavecontactpointsutil.h"
#include "havok/physics2012/utilities/dynamics/savecontactpoints/hkpsavecontactpointsutil.local.h"
#include "havok/physics2012/utilities/dynamics/savecontactpoints/hkpserializedagentnnentry.h"

namespace hkBoxBoxAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }
namespace hkCapsuleTriangleAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }
namespace hkPredGskAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }
namespace hkPredGskCylinderAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }
namespace hkConvexListAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }
namespace hkListAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }
namespace hkBvTreeAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }
namespace hkpCollectionCollectionAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }
namespace hkpCollectionAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }

namespace {

unsigned int hkEntitySelectorAll::isEntityOk(const hkpEntity *apEntity) {
    return 1;
}

}  // namespace

hkpSerializedAgentNnEntry::SerializedAgentType hkpSaveContactPointsUtil::getSerializedAgentType(void *(*apValue)(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &)) {
    if (apValue == hkBoxBoxAgent3::process)
        return hkpSerializedAgentNnEntry::BOX_BOX_AGENT3;
    if (apValue == hkCapsuleTriangleAgent3::process)
        return hkpSerializedAgentNnEntry::CAPSULE_TRIANGLE_AGENT3;
    if (apValue == hkPredGskAgent3::process)
        return hkpSerializedAgentNnEntry::PRED_GSK_AGENT3;
    if (apValue == hkPredGskCylinderAgent3::process)
        return hkpSerializedAgentNnEntry::PRED_GSK_CYLINDER_AGENT3;
    if (apValue == hkConvexListAgent3::process)
        return hkpSerializedAgentNnEntry::CONVEX_LIST_AGENT3;
    if (apValue == hkListAgent3::process)
        return hkpSerializedAgentNnEntry::LIST_AGENT3;
    if (apValue == hkBvTreeAgent3::process)
        return hkpSerializedAgentNnEntry::BV_TREE_AGENT3;
    if (apValue == hkpCollectionCollectionAgent3::process)
        return hkpSerializedAgentNnEntry::COLLECTION_COLLECTION_AGENT3;
    return apValue == hkpCollectionAgent3::process ? hkpSerializedAgentNnEntry::COLLECTION_AGENT3 :
        hkpSerializedAgentNnEntry::INVALID_AGENT_TYPE;
}
