#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspsysstripupdatemodifier.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bsstrippsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSPSysStripUpdateModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSPSysStripUpdateModifier::BSPSysStripUpdateModifier(const char *apName,
    float afUpdateDeltaTime) : NiPSysModifier(BSFixedString(apName), 8000), fUpdateDeltaTime(afUpdateDeltaTime) {
}

BSPSysStripUpdateModifier::BSPSysStripUpdateModifier() {}

BSPSysStripUpdateModifier::~BSPSysStripUpdateModifier() {}

void BSPSysStripUpdateModifier::Initialize(NiPSysData *apPSysData, unsigned short ausValue, NiPoint3 *apPoint3) {
    static_cast<BSStripPSysData *>(apPSysData)->InitializePoint(ausValue);
}

bool BSPSysStripUpdateModifier::Update(float afTime, NiPSysData *apData, NiPoint3 *apVerts, NiPoint3 *, NiColorA *apColors) {
    int count = apData->GetNumParticles();
    for (unsigned short usi = 0; usi < count; ++usi) {
        if (afTime - static_cast<BSStripPSysData *>(apData)->GetPointLastUpdateTime(usi) > fUpdateDeltaTime)
            static_cast<BSStripPSysData *>(apData)->UpdatePoints(usi, afTime, apVerts, apColors);
    }
    return true;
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

NiObject *BSPSysStripUpdateModifier::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 104);
    return new BSPSysStripUpdateModifier;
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

bool BSPSysStripUpdateModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject) && static_cast<BSPSysStripUpdateModifier *>(pkObject)->fUpdateDeltaTime == fUpdateDeltaTime;
}
