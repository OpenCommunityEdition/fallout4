#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysradialfieldmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysRadialFieldModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysRadialFieldModifier::NiPSysRadialFieldModifier() {
    m_fRadialType = 0.0f;
}

NiObject *NiPSysRadialFieldModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 211);
    NiPSysRadialFieldModifier *pkObject = new NiPSysRadialFieldModifier;
    NiPSysFieldModifier::CopyMembers(pkObject, kCloning);
    return pkObject;
}

void NiPSysRadialFieldModifier::CopyMembers(NiPSysRadialFieldModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysFieldModifier::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysRadialFieldModifier {

NiObject *Create() {
    return NiPSysRadialFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysRadialFieldModifier

NiObject *NiPSysRadialFieldModifier::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysRadialFieldModifier;
}

void NiPSysRadialFieldModifier::LoadBinary(NiStream &kStream) {
    NiPSysFieldModifier::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_fRadialType, 4);
}

void NiPSysRadialFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysRadialFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

void NiPSysRadialFieldModifier::SaveBinary(NiStream &kStream) {
    NiPSysFieldModifier::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&m_fRadialType, 4);
}

bool NiPSysRadialFieldModifier::IsEqual(NiObject *pkObject) {
    if (!NiPSysFieldModifier::IsEqual(pkObject))
        return false;
    return true;
}
