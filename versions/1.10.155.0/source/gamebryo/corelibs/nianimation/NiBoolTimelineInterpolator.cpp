#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibooltimelineinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiBoolTimelineInterpolator::NiBoolTimelineInterpolator(NiBoolData *pkBoolData) : NiBoolInterpolator(pkBoolData) {
    m_uiPreviousIdx = 0;
    m_bPreviousValue = false;
}

NiBoolTimelineInterpolator::NiBoolTimelineInterpolator(bool bPoseValue) : NiBoolInterpolator(bPoseValue) {
    m_uiPreviousIdx = 0;
    m_bPreviousValue = false;
}

void NiBoolTimelineInterpolator::CopyMembers(NiBoolTimelineInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBoolInterpolator::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiBoolTimelineInterpolator {

NiObject *Create() {
    return NiBoolTimelineInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBoolTimelineInterpolator

void NiBoolTimelineInterpolator::LoadBinary(NiStream &kStream) {
    NiBoolInterpolator::LoadBinary(kStream);
}

void NiBoolTimelineInterpolator::LinkObject(NiStream &kStream) {
    NiBoolInterpolator::LinkObject(kStream);
}

bool NiBoolTimelineInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiBoolInterpolator::RegisterStreamables(kStream);
}

void NiBoolTimelineInterpolator::SaveBinary(NiStream &kStream) {
    NiBoolInterpolator::SaveBinary(kStream);
}

bool NiBoolTimelineInterpolator::IsEqual(NiObject *pkObject) {
    return NiBoolInterpolator::IsEqual(pkObject);
}
