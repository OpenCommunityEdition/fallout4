#include "gamebryo/corelibs/nicollision/niobbox.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

void NiOBBox::ComputeNormal(const NiPoint3 &p, NiPoint3 &normal) const {
    NiPoint3 diff(m_wExtent[0], m_wExtent[1], m_wExtent[2]);
    diff.Unitize();
    float fRecip = 0.0001f;
    if (diff.x <= fRecip) {
        normal = m_wBasis[0];
        return;
    }
    if (diff.y <= fRecip) {
        normal = m_wBasis[1];
        return;
    }
    if (diff.z <= fRecip) {
        normal = m_wBasis[2];
        return;
    }
    NiPoint3 unitExtent = p - m_wCenter;
    normal.x = unitExtent * m_wBasis[0] / (m_wExtent[0] * m_wExtent[0]);
    normal.y = unitExtent * m_wBasis[1] / (m_wExtent[1] * m_wExtent[1]);
    normal.z = unitExtent * m_wBasis[2] / (m_wExtent[2] * m_wExtent[2]);
    normal.Unitize();
}
