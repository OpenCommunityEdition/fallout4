#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, bool &bValue) {
    return false;
}

bool NiInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, float &fValue) {
    return false;
}

bool NiInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) {
    return false;
}

bool NiInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) {
    return false;
}

bool NiInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) {
    return false;
}

bool NiInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
    return false;
}

bool NiInterpolator::IsBoolValueSupported() const {
    return false;
}

bool NiInterpolator::IsFloatValueSupported() const {
    return false;
}

bool NiInterpolator::IsQuaternionValueSupported() const {
    return false;
}

bool NiInterpolator::IsPoint3ValueSupported() const {
    return false;
}

bool NiInterpolator::IsColorAValueSupported() const {
    return false;
}

bool NiInterpolator::IsTransformValueSupported() const {
    return false;
}

void NiInterpolator::Collapse() {
}

void NiInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
}

bool NiInterpolator::ResolveDependencies(NiAVObjectPalette *pkPalette) {
    return true;
}

bool NiInterpolator::SetUpDependencies() {
    return true;
}

bool NiInterpolator::AlwaysUpdate() const {
    return false;
}

void NiInterpolator::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
}

void NiInterpolator::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

void NiInterpolator::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
}

bool NiInterpolator::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject);
}
