#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsyspositionmodifier.h"

#undef BS_FILE
#define BS_FILE "NiPSysPositionModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysPositionModifier::NiPSysPositionModifier(const char *pcName) : NiPSysModifier(BSFixedString(pcName), 6000) {
}

NiPSysPositionModifier::NiPSysPositionModifier() {
}

NiObject *NiPSysPositionModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysPositionModifier *pPSysPositionModifier = new NiPSysPositionModifier;
    NiPSysModifier::CopyMembers(pPSysPositionModifier, kCloning);
    return pPSysPositionModifier;
}

void NiPSysPositionModifier::CopyMembers(NiPSysPositionModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysPositionModifier {

NiObject *Create() {
    return NiPSysPositionModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysPositionModifier

NiObject *NiPSysPositionModifier::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 81);
    return new NiPSysPositionModifier;
}

void NiPSysPositionModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
}

void NiPSysPositionModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool NiPSysPositionModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void NiPSysPositionModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
}

bool NiPSysPositionModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject);
}
