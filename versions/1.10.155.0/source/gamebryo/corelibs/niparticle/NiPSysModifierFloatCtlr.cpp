#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

void NiPSysModifierFloatCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierCtlr::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 167837800)
        kStream.ReadLinkID();
}

bool NiPSysModifierFloatCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierCtlr::IsEqual(pkObject);
}
