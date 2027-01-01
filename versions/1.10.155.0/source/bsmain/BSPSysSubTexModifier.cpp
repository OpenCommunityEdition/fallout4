#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspsyssubtexmodifier.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSPSysSubTexModifier.cpp"

BSPSysSubTexModifier::BSPSysSubTexModifier() {}

NiObject *BSPSysSubTexModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 99);
    BSPSysSubTexModifier *pkObject = new BSPSysSubTexModifier;
    NiPSysModifier::CopyMembers(pkObject, kCloning);
    pkObject->fStartFrame = fStartFrame;
    pkObject->fStartFrameFudge = fStartFrameFudge;
    pkObject->fEndFrame = fEndFrame;
    pkObject->fLoopStartFrame = fLoopStartFrame;
    pkObject->fLoopStartFrameFudge = fLoopStartFrameFudge;
    pkObject->fFrameCount = fFrameCount;
    pkObject->fFrameCountFudge = fFrameCountFudge;
    return pkObject;
}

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

NiObject *BSPSysSubTexModifier::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 117);
    return new BSPSysSubTexModifier;
}

namespace CreateNS_BSPSysSubTexModifier {

NiObject *Create() {
    return BSPSysSubTexModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysSubTexModifier

void BSPSysSubTexModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, fStartFrame);
    NiStreamLoadBinary(kStream, fStartFrameFudge);
    NiStreamLoadBinary(kStream, fEndFrame);
    NiStreamLoadBinary(kStream, fLoopStartFrame);
    NiStreamLoadBinary(kStream, fLoopStartFrameFudge);
    NiStreamLoadBinary(kStream, fFrameCount);
    NiStreamLoadBinary(kStream, fFrameCountFudge);
}

void BSPSysSubTexModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool BSPSysSubTexModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void BSPSysSubTexModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, fStartFrame);
    NiStreamSaveBinary(kStream, fStartFrameFudge);
    NiStreamSaveBinary(kStream, fEndFrame);
    NiStreamSaveBinary(kStream, fLoopStartFrame);
    NiStreamSaveBinary(kStream, fLoopStartFrameFudge);
    NiStreamSaveBinary(kStream, fFrameCount);
    NiStreamSaveBinary(kStream, fFrameCountFudge);
}

bool BSPSysSubTexModifier::IsEqual(NiObject *pkObject) {
    if (!NiPSysModifier::IsEqual(pkObject))
        return false;
    if (static_cast<BSPSysSubTexModifier *>(pkObject)->fStartFrame != fStartFrame
        || static_cast<BSPSysSubTexModifier *>(pkObject)->fStartFrameFudge != fStartFrameFudge
        || static_cast<BSPSysSubTexModifier *>(pkObject)->fEndFrame != fEndFrame
        || static_cast<BSPSysSubTexModifier *>(pkObject)->fLoopStartFrame != fLoopStartFrame
        || static_cast<BSPSysSubTexModifier *>(pkObject)->fLoopStartFrameFudge != fLoopStartFrameFudge
        || static_cast<BSPSysSubTexModifier *>(pkObject)->fFrameCount != fFrameCount
        || static_cast<BSPSysSubTexModifier *>(pkObject)->fFrameCountFudge != fFrameCountFudge)
        return false;
    return true;
}
