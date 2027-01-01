#include "gamebryo/corelibs/nicollision/niintersector.h"
#include "gamebryo/corelibs/nicollision/nispheretriintersector.h"
#include "gamebryo/corelibs/nicollision/nitrigon.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

void NiSphereTriIntersector::ComputeContactInformation(const NiPoint3 &kV0, const NiPoint3 &kV1) {
    m_kContactPoint = m_kTri.m_kOrigin + m_fParameter0 * m_kTri.m_kEdge0 + m_fParameter1 * m_kTri.m_kEdge1;
    m_kContactNormal = -m_kTri.GetNormal();
    if (m_eIntersectionType == IT_CONTACT)
        m_kContactPoint += m_fContactTime * kV1;
}
