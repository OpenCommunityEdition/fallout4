#include "bshavok/bsconnectpoint.h"
#include "bshavok/bsconnectpoint.local.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace BSConnectPoint {

ConnectPointName::ConnectPointName(const BSFixedString &arName) {
    Init(arName);
}

const char *ConnectPointName::QSuffix() const {
    return SuffixA;
}

}  // namespace BSConnectPoint

namespace BSConnectPoint { namespace CreateNS_Children {

NiObject *Create() {
    return Children::CreateObject();
}

}}  // namespace BSConnectPoint::CreateNS_Children

namespace BSConnectPoint {

void Parent::LinkObject(NiStream &arStream) {
    if (arStream.m_BSStreamHeader.uiVersion - 106 <= 8)
        arStream.GetObjectFromLinkID();
}

}  // namespace BSConnectPoint

namespace BSConnectPoint { namespace CreateNS_Parents {

NiObject *Create() {
    return Parents::CreateObject();
}

}}  // namespace BSConnectPoint::CreateNS_Parents
