#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nifloatextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiFloatExtraData.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiObject *NiFloatExtraData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_EXTRADATA, true, BS_FILE, 25);
    NiFloatExtraData *pkObject = new NiFloatExtraData;
    NiExtraData::CopyMembers(pkObject, kCloning);
    pkObject->m_fValue = m_fValue;
    return pkObject;
}

void NiFloatExtraData::CopyMembers(NiFloatExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    pDest->m_fValue = m_fValue;
}

namespace CreateNS_NiFloatExtraData {

NiObject *Create() {
    return NiFloatExtraData::CreateObject();
}

}  // namespace CreateNS_NiFloatExtraData

NiObject *NiFloatExtraData::CreateObject() {
    AutoMemContext memContext(MC_GB_EXTRADATA, true, __FILE__, __LINE__);
    return new NiFloatExtraData;
}

void NiFloatExtraData::LoadBinary(NiStream &kStream) {
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fValue);
}

void NiFloatExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiFloatExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

void NiFloatExtraData::SaveBinary(NiStream &kStream) {
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fValue);
}

bool NiFloatExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (m_fValue != static_cast<NiFloatExtraData *>(pObject)->m_fValue)
        return false;
    return true;
}
