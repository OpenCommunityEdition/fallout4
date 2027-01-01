#include <string.h>
#include <windows.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nibinaryextradata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiBinaryExtraData.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
void *_NiMalloc(unsigned __int64);

NiObject *NiBinaryExtraData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_EXTRADATA, true, __FILE__, __LINE__);
    NiBinaryExtraData *pBinaryExtraData = new NiBinaryExtraData;
    NiExtraData::CopyMembers(pBinaryExtraData, kCloning);
    if (m_uiSize != 0) {
        void *p_NiMalloc = _NiMalloc(m_uiSize);
        pBinaryExtraData->m_pcBinaryData = static_cast<char *>(p_NiMalloc);
        memcpy_s(p_NiMalloc, m_uiSize, m_pcBinaryData, m_uiSize);
        pBinaryExtraData->m_uiSize = m_uiSize;
    } else {
        pBinaryExtraData->m_uiSize = 0;
        pBinaryExtraData->m_pcBinaryData = 0;
    }
    return pBinaryExtraData;
}

void NiBinaryExtraData::CopyMembers(NiBinaryExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    if (m_uiSize != 0) {
        void *p_NiMalloc = _NiMalloc(m_uiSize);
        pDest->m_pcBinaryData = static_cast<char *>(p_NiMalloc);
        memcpy_s(p_NiMalloc, m_uiSize, m_pcBinaryData, m_uiSize);
        pDest->m_uiSize = m_uiSize;
    } else {
        pDest->m_pcBinaryData = 0;
        pDest->m_uiSize = 0;
    }
}

namespace CreateNS_NiBinaryExtraData {

NiObject *Create() {
    return NiBinaryExtraData::CreateObject();
}

}  // namespace CreateNS_NiBinaryExtraData

NiObject *NiBinaryExtraData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_EXTRADATA, true, BS_FILE, 50);
    return new NiBinaryExtraData;
}

void NiBinaryExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiBinaryExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

void NiBinaryExtraData::SaveBinary(NiStream &kStream) {
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uiSize);
    if (m_uiSize)
        NiStreamSaveBinary(kStream, m_pcBinaryData, m_uiSize);
}

bool NiBinaryExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    unsigned int size = m_uiSize;
    if (size != static_cast<NiBinaryExtraData *>(pObject)->m_uiSize)
        return false;
    return !memcmp(m_pcBinaryData, static_cast<NiBinaryExtraData *>(pObject)->m_pcBinaryData, size);
}
