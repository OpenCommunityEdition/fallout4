#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/query/hkprayhitcollector.h"
#include "havok/physics2012/internal/collide/staticcompound/hkpstaticcompoundshape.h"
#include "havok/physics2012/internal/collide/staticcompound/hkpstaticcompoundshape_internals.h"

class hkpCdBody;
struct hkpShapeRayCastCollectorOutput;

namespace {

struct hkpStaticCompoundShape_RayHitCollectorWrapper : public hkpRayHitCollector {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpStaticCompoundShape_RayHitCollectorWrapper);
    hkpStaticCompoundShape_RayHitCollectorWrapper(const hkpStaticCompoundShape_Internals::RayCastQuery &, const int, const hkpStaticCompoundShape::Instance &, const hkBool, const hkBool, hkpRayHitCollector &, hkpCdBody &);
    virtual void addRayHit(const hkpCdBody &, const hkpShapeRayCastCollectorOutput &);
    const hkpStaticCompoundShape_Internals::RayCastQuery &m_query;
    const int m_instanceId;
    const hkpStaticCompoundShape::Instance &m_instance;
    const hkBool m_checkDisabledKeys;
    const hkBool m_fixNormals;
    hkpRayHitCollector &m_childCollector;
    hkpCdBody &m_instanceCdBody;
};

}  // namespace `anonymous-namespace'
