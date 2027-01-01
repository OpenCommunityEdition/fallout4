#include "gamebryo/corelibs/nicollision/nicapsule.h"
#include "gamebryo/corelibs/nicollision/nicapsulebv.h"
#include "gamebryo/corelibs/nicollision/nicapsulesphereintersector.h"
#include "gamebryo/corelibs/nicollision/niintersector.h"
#include "gamebryo/corelibs/nicollision/nisegment.h"
#include "gamebryo/corelibs/nicollision/nisphere.h"
#include "gamebryo/corelibs/nicollision/nispherebv.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

void NiCapsuleSphereIntersector::ComputeContactInformation(const NiPoint3 &kV0, const NiPoint3 &kV1) {
    NiPoint3 kCen = m_kCapsule.GetSegment().GetPoint(m_fParameter);
    NiPoint3 kSeg = m_kSphere.GetCenter();
    if (m_eIntersectionType == IT_CONTACT) {
        kCen += kV0 * m_fContactTime;
        kSeg += kV1 * m_fContactTime;
        NiPoint3 contactCenter = kCen;
        m_kContactNormal = kSeg;
        m_kContactNormal -= kCen;
        m_kContactNormal.Unitize();
        m_kContactPoint = m_kContactNormal;
        m_kContactPoint *= m_kCapsule.GetRadius();
        m_kContactPoint += contactCenter;
    } else {
        m_kContactPoint = kCen;
        m_kContactPoint += kSeg;
        m_kContactPoint *= 0.5f;
        if (kCen == kSeg) {
            m_kContactNormal = NiPoint3::UNIT_Z;
        } else {
            m_kContactNormal = kSeg;
            m_kContactNormal -= kCen;
            m_kContactNormal.Unitize();
        }
    }
}
