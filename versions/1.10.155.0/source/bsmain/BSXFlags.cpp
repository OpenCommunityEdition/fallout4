#include "bsmain/bsxflags.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niintegerextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSXFlags::BSXFlags() {
    m_iValue = 0;
    SetName(TagS);
}

BSXFlags::BSXFlags(int aValue) {
    m_iValue = aValue;
    SetName(TagS);
}

BSXFlags::~BSXFlags() {}

NiObject *BSXFlags::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSXFlags::CopyMembers(BSXFlags *pDest, NiCloningProcess &arCloneData) {
    NiIntegerExtraData::CopyMembers(pDest, arCloneData);
}

void BSXFlags::LoadBinary(NiStream &arStream) {
    NiIntegerExtraData::LoadBinary(arStream);
}

void BSXFlags::LinkObject(NiStream &arStream) {
    NiIntegerExtraData::LinkObject(arStream);
}

bool BSXFlags::RegisterStreamables(NiStream &arStream) {
    return !NiIntegerExtraData::RegisterStreamables(arStream);
}

void BSXFlags::SaveBinary(NiStream &arStream) {
    NiIntegerExtraData::SaveBinary(arStream);
}

bool BSXFlags::IsEqual(NiObject *apObject) {
    return NiIntegerExtraData::IsEqual(apObject);
}

namespace CreateNS_BSXFlags {

NiObject *Create() {
    return BSXFlags::CreateObject();
}

}  // namespace CreateNS_BSXFlags

void BSXFlags::Init() {
    SetName(TagS);
}

BSXFlags *BSXFlags::Find(NiObjectNET *apObject) {
    if (apObject)
        return static_cast<BSXFlags *>(apObject->GetExtraData(TagS));
    return 0;
}
