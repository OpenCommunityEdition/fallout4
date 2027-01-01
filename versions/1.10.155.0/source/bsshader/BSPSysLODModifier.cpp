#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bspsyslodmodifier.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSPSysLODModifier::BSPSysLODModifier() : fBeginLODDist(1.0f), fEndLODDist(1.0f), fEndEmitScale(1.0f), fEndSizeScale(1.0f) {}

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
