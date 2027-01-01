#include <intrin.h>
#include "bsmain/bsninode.h"
#include "bsshader/debrisinstancedata.h"
#include "bsshader/debrisinstancenode.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

void NVFlex::DebrisInstanceNode::CopyMembers(NVFlex::DebrisInstanceNode *dest, NiCloningProcess &cloneData) {
    BSNiNode::CopyMembers(dest, cloneData);
    dest->m_key = m_key;
    dest->m_geom = m_geom;
    dest->m_data = m_data;
}

NVFlex::DebrisInstanceNode::DebrisInstanceNode(NiNode *node) : BSNiNode(node, true) {
    SetName(BSFixedString("FLEX"));
}

namespace NVFlex {

DebrisInstanceNode::~DebrisInstanceNode() {}

}  // namespace NVFlex

void NVFlex::DebrisInstanceNode::UpdateDownwardPass(NiUpdateData &data, unsigned int flags) {
    NiNode::UpdateDownwardPass(data, flags);
    bool bResult = data.GetFlag(1) && m_geom->QHasPropController();
    if (bResult)
        CacheProperties();
}

void NVFlex::DebrisInstanceNode::UpdateSelectedDownwardPass(NiUpdateData &data, unsigned int flags) {
    NiNode::UpdateSelectedDownwardPass(data, flags);
    bool bResult = GetSelectiveUpdateControllers() && m_geom->QHasPropController();
    if (bResult)
        CacheProperties();
}

void NVFlex::DebrisInstanceNode::UpdateRigidDownwardPass(NiUpdateData &data, unsigned int flags) {
    NiNode::UpdateRigidDownwardPass(data, flags);
    if (GetSelectiveUpdateControllers()) {
        if (m_geom->QHasPropController())
            CacheProperties();
    }
}

NVFlex::DebrisInstanceNode::DebrisInstanceNode() {
    SetName(BSFixedString("FLEX"));
}

NVFlex::DebrisInstanceNode::DebrisInstanceNode(unsigned __int64 key, BSGeometry *geom) : m_key(key), m_geom(geom) {
    m_data.specular.r = 0.0f;
    m_data.specular.g = 0.0f;
    m_data.specular.b = 0.0f;
    m_data.specular.a = 0.0f;
    m_data.emissive.r = 0.0f;
    m_data.emissive.g = 0.0f;
    m_data.emissive.b = 0.0f;
    m_data.emissive.a = 0.0f;
    SetName(BSFixedString("FLEX"));
    CacheProperties();
    CachePreviousWorldTransform();
    CacheWorldTransform();
}
