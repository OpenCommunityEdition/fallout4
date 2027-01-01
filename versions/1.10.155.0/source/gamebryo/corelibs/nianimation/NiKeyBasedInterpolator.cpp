#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiKeyBasedInterpolator::NiKeyBasedInterpolator() {}

NiKeyBasedInterpolator::~NiKeyBasedInterpolator() {}

NiAnimationKey *NiKeyBasedInterpolator::GetAnim(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize,
                                                unsigned short usChannel) const {
    uiNumKeys = GetKeyCount(usChannel);
    eType = GetKeyType(usChannel);
    ucSize = GetKeyStride(usChannel);
    return GetKeyArray(usChannel);
}

void NiKeyBasedInterpolator::CopyMembers(NiKeyBasedInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiInterpolator::CopyMembers(pkDest, kCloning);
}

void NiKeyBasedInterpolator::LoadBinary(NiStream &kStream) {
    NiInterpolator::LoadBinary(kStream);
}

void NiKeyBasedInterpolator::LinkObject(NiStream &kStream) {
    NiInterpolator::LinkObject(kStream);
}

bool NiKeyBasedInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiInterpolator::RegisterStreamables(kStream);
}

void NiKeyBasedInterpolator::SaveBinary(NiStream &kStream) {
    NiInterpolator::SaveBinary(kStream);
}

bool NiKeyBasedInterpolator::IsEqual(NiObject *pkOther) {
    return NiInterpolator::IsEqual(pkOther);
}
