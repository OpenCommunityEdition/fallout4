#include "gamebryo/corelibs/nicollision/nitrigon.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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
