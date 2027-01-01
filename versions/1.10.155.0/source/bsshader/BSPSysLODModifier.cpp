#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bspsyslodmodifier.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSPSysLODModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSPSysLODModifier::BSPSysLODModifier(const char *pcName, float afBeginLODDist, float afEndLODDist, float afEndEmitScale,
    float afEndSizeScale) : NiPSysModifier(BSFixedString(pcName), 1) {
    fBeginLODDist = afBeginLODDist;
    fEndLODDist = afEndLODDist;
    fEndEmitScale = afEndEmitScale;
    fEndSizeScale = afEndSizeScale;
}

BSPSysLODModifier::BSPSysLODModifier() : fBeginLODDist(1.0f), fEndLODDist(1.0f), fEndEmitScale(1.0f), fEndSizeScale(1.0f) {}

bool BSPSysLODModifier::Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *) {
    NiParticleSystem *pParticleSystem = m_pkTarget;
    NiProperty *pProperty = pParticleSystem->QProperty(1);
    if (pProperty) {
        const BSFadeNode *pfn = pParticleSystem->QShaderProperty()->QFadeNode();
        float femitscale = 1.0f;
        float fsizescale = 1.0f;
        bool bResult = !pfn->QIgnoreFade() && pfn->QCurrentShaderLODLevel() > fBeginLODDist;
        if (bResult) {
            float fshaderlod = pfn->QCurrentShaderLODLevel();
            if (fshaderlod > fEndLODDist) {
                fsizescale = fEndEmitScale;
                femitscale = fEndSizeScale;
            } else {
                float t = (fshaderlod - fBeginLODDist) / (fEndLODDist - fBeginLODDist);
                fsizescale = (fEndEmitScale - 1.0f) * t + 1.0f;
                femitscale = (fEndSizeScale - 1.0f) * t + 1.0f;
            }
        }
        pParticleSystem->SetLODEmitScale(fsizescale);
        m_pkTarget->SetLODSizeScale(femitscale);
    }
    return true;
}

NiObject *BSPSysLODModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 96);
    BSPSysLODModifier *pkObject = new BSPSysLODModifier;
    NiPSysModifier::CopyMembers(pkObject, kCloning);
    pkObject->fBeginLODDist = fBeginLODDist;
    pkObject->fEndLODDist = fEndLODDist;
    pkObject->fEndEmitScale = fEndEmitScale;
    pkObject->fEndSizeScale = fEndSizeScale;
    return pkObject;
}

void BSPSysLODModifier::CopyMembers(BSPSysLODModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->fBeginLODDist = fBeginLODDist;
    pkDest->fEndLODDist = fEndLODDist;
    pkDest->fEndEmitScale = fEndEmitScale;
    pkDest->fEndSizeScale = fEndSizeScale;
}

NiObject *BSPSysLODModifier::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, __FILE__, __LINE__);
    return new BSPSysLODModifier;
}

namespace CreateNS_BSPSysLODModifier {

NiObject *Create() {
    return BSPSysLODModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysLODModifier

void BSPSysLODModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, fBeginLODDist);
    NiStreamLoadBinary(kStream, fEndLODDist);
    NiStreamLoadBinary(kStream, fEndEmitScale);
    NiStreamLoadBinary(kStream, fEndSizeScale);
    m_uiOrder = 1;
}

void BSPSysLODModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool BSPSysLODModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void BSPSysLODModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, fBeginLODDist);
    NiStreamSaveBinary(kStream, fEndLODDist);
    NiStreamSaveBinary(kStream, fEndEmitScale);
    NiStreamSaveBinary(kStream, fEndSizeScale);
}

bool BSPSysLODModifier::IsEqual(NiObject *pkObject) {
    if (!NiPSysModifier::IsEqual(pkObject))
        return false;
    if (static_cast<BSPSysLODModifier *>(pkObject)->fBeginLODDist != fBeginLODDist)
        return false;
    if (static_cast<BSPSysLODModifier *>(pkObject)->fEndLODDist != fEndLODDist)
        return false;
    if (static_cast<BSPSysLODModifier *>(pkObject)->fEndEmitScale != fEndEmitScale)
        return false;
    if (static_cast<BSPSysLODModifier *>(pkObject)->fEndSizeScale != fEndSizeScale)
        return false;
    return true;
}
