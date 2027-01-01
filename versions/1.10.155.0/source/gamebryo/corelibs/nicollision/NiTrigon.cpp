#include "gamebryo/corelibs/nicollision/nitrigon.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiTrigon::operator==(const NiTrigon &kTri) const {
    return m_kOrigin.x == kTri.m_kOrigin.x && m_kOrigin.y == kTri.m_kOrigin.y && m_kOrigin.z == kTri.m_kOrigin.z &&
        m_kEdge0.x == kTri.m_kEdge0.x && m_kEdge0.y == kTri.m_kEdge0.y && m_kEdge0.z == kTri.m_kEdge0.z && m_kEdge1.x == kTri.m_kEdge1.x &&
        m_kEdge1.y == kTri.m_kEdge1.y && m_kEdge1.z == kTri.m_kEdge1.z;
}

void NiTrigon::LoadBinary(NiStream &kStream) {
    m_kOrigin.LoadBinary(kStream);
    m_kEdge0.LoadBinary(kStream);
    m_kEdge1.LoadBinary(kStream);
}

void NiTrigon::SaveBinary(NiStream &kStream) {
    m_kOrigin.SaveBinary(kStream);
    m_kEdge0.SaveBinary(kStream);
    m_kEdge1.SaveBinary(kStream);
}
