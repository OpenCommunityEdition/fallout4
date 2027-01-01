#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspsysstripupdatemodifier.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bsstrippsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSPSysStripUpdateModifier::BSPSysStripUpdateModifier() {}

BSPSysStripUpdateModifier::~BSPSysStripUpdateModifier() {}

void BSPSysStripUpdateModifier::Initialize(NiPSysData *apPSysData, unsigned short ausValue, NiPoint3 *apPoint3) {
    static_cast<BSStripPSysData *>(apPSysData)->InitializePoint(ausValue);
}

NiObject *BSPSysStripUpdateModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_SYSTEM, true, __FILE__, __LINE__);
    BSPSysStripUpdateModifier *pPSysStripUpdateModifier = new BSPSysStripUpdateModifier;
    NiPSysModifier::CopyMembers(pPSysStripUpdateModifier, kCloning);
    return pPSysStripUpdateModifier;
}

void BSPSysStripUpdateModifier::CopyMembers(BSPSysStripUpdateModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_BSPSysStripUpdateModifier {

NiObject *Create() {
    return BSPSysStripUpdateModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysStripUpdateModifier

void BSPSysStripUpdateModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    m_uiOrder = 8000;
    NiStreamLoadBinary(kStream, fUpdateDeltaTime);
}

void BSPSysStripUpdateModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool BSPSysStripUpdateModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void BSPSysStripUpdateModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, fUpdateDeltaTime);
}
