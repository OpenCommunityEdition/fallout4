#include "bsmain/bspsyssubtexmodifier.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

BSPSysSubTexModifier::BSPSysSubTexModifier() {}

void BSPSysSubTexModifier::CopyMembers(BSPSysSubTexModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->fStartFrame = fStartFrame;
    pkDest->fStartFrameFudge = fStartFrameFudge;
    pkDest->fEndFrame = fEndFrame;
    pkDest->fLoopStartFrame = fLoopStartFrame;
    pkDest->fLoopStartFrameFudge = fLoopStartFrameFudge;
    pkDest->fFrameCount = fFrameCount;
    pkDest->fFrameCountFudge = fFrameCountFudge;
}

namespace CreateNS_BSPSysSubTexModifier {

NiObject *Create() {
    return BSPSysSubTexModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysSubTexModifier

void BSPSysSubTexModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool BSPSysSubTexModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}
