#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niintegerextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiObject *NiIntegerExtraData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_EXTRADATA, true, __FILE__, __LINE__);
    NiIntegerExtraData *pIntegerExtraData = new NiIntegerExtraData;
    NiExtraData::CopyMembers(pIntegerExtraData, kCloning);
    pIntegerExtraData->m_iValue = m_iValue;
    return pIntegerExtraData;
}

void NiIntegerExtraData::CopyMembers(NiIntegerExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    int iValue = m_iValue;
    pDest->m_iValue = iValue;
}

namespace CreateNS_NiIntegerExtraData {

NiObject *Create() {
    return NiIntegerExtraData::CreateObject();
}

}  // namespace CreateNS_NiIntegerExtraData

NiObject *NiIntegerExtraData::CreateObject() {
    AutoMemContext tempMemContext6(MC_GB_EXTRADATA, false, __FILE__, __LINE__);
    return new NiIntegerExtraData;
}

void NiIntegerExtraData::LoadBinary(NiStream &kStream) {
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_iValue);
}

void NiIntegerExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiIntegerExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

void NiIntegerExtraData::SaveBinary(NiStream &kStream) {
    NiExtraData::SaveBinary(kStream);
    NiBinaryStream *pBinaryStream = &kStream.Ostr();
    pBinaryStream->Write(&m_iValue, 4);
}

bool NiIntegerExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (m_iValue != static_cast<NiIntegerExtraData *>(pObject)->m_iValue)
        return false;
    return true;
}
