#include "bshavok/bsconnectpoint.h"
#include "bshavok/bsconnectpoint.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace BSConnectPoint {

ConnectPointName::ConnectPointName(const BSFixedString &arName) {
    Init(arName);
}

const char *ConnectPointName::QSuffix() const {
    return SuffixA;
}

NiObject *Children::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void Children::CopyMembers(Children *apChildren, NiCloningProcess &arCloningProcess) {}

bool Children::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

bool Children::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}

}  // namespace BSConnectPoint

namespace BSConnectPoint { namespace CreateNS_Children {

NiObject *Create() {
    return Children::CreateObject();
}

}}  // namespace BSConnectPoint::CreateNS_Children

namespace BSConnectPoint {

Parent::Parent() : Rot(NiQuaternion::IDENTITY), Pos(NiPoint3::ZERO), fScale(1.0f) {}

Parent::Parent(const Parent &arSource) {
    ParentName = arSource.ParentName;
    Name = arSource.Name;
    Rot = arSource.Rot;
    Pos = arSource.Pos;
    fScale = arSource.fScale;
}

void Parent::LinkObject(NiStream &arStream) {
    if (arStream.m_BSStreamHeader.uiVersion - 106 <= 8)
        arStream.GetObjectFromLinkID();
}

Parents::Parents() : NiExtraData(TagS) {}

NiObject *Parents::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void Parents::CopyMembers(Parents *apParents, NiCloningProcess &arCloningProcess) {}

bool Parents::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

bool Parents::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}

}  // namespace BSConnectPoint

namespace BSConnectPoint { namespace CreateNS_Parents {

NiObject *Create() {
    return Parents::CreateObject();
}

}}  // namespace BSConnectPoint::CreateNS_Parents

namespace BSConnectPoint {

NiObject *ChildOrigin::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void ChildOrigin::CopyMembers(ChildOrigin *apChildOrigin, NiCloningProcess &arCloningProcess) {}

}  // namespace BSConnectPoint
