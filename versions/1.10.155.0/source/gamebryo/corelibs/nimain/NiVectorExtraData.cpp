#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nivectorextradata.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiVectorExtraData.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiVectorExtraData::NiVectorExtraData() {
    m_afVector[2] = 0.0f;
    m_afVector[3] = 0.0f;
    m_afVector[0] = 0.0f;
    m_afVector[1] = 0.0f;
}

NiVectorExtraData::NiVectorExtraData(const float *pfVector4) {
    m_afVector[0] = *pfVector4;
    m_afVector[1] = pfVector4[1];
    m_afVector[2] = pfVector4[2];
    m_afVector[3] = pfVector4[3];
}

NiVectorExtraData::NiVectorExtraData(NiPoint3 pfVector4) {
    float fX = pfVector4.x;
    float fY = pfVector4.y;
    float fZ = pfVector4.z;
    m_afVector[3] = 0.0f;
    m_afVector[0] = fX;
    m_afVector[1] = fY;
    m_afVector[2] = fZ;
}

void NiVectorExtraData::SetValue(const float *pfVector4) {
    m_afVector[0] = *pfVector4;
    m_afVector[1] = pfVector4[1];
    m_afVector[2] = pfVector4[2];
    m_afVector[3] = pfVector4[3];
}

void NiVectorExtraData::SetValue(NiPoint3 pfVector4) {
    m_afVector[0] = pfVector4.x;
    m_afVector[1] = pfVector4.y;
    m_afVector[2] = pfVector4.z;
}

NiObject *NiVectorExtraData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_EXTRADATA, true, BS_FILE, 57);
    NiVectorExtraData *pkObject = new NiVectorExtraData;
    NiExtraData::CopyMembers(pkObject, kCloning);
    pkObject->m_afVector[0] = m_afVector[0];
    pkObject->m_afVector[1] = m_afVector[1];
    pkObject->m_afVector[2] = m_afVector[2];
    pkObject->m_afVector[3] = m_afVector[3];
    return pkObject;
}

void NiVectorExtraData::CopyMembers(NiVectorExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    pDest->m_afVector[0] = m_afVector[0];
    pDest->m_afVector[1] = m_afVector[1];
    pDest->m_afVector[2] = m_afVector[2];
    pDest->m_afVector[3] = m_afVector[3];
}

namespace CreateNS_NiVectorExtraData {

NiObject *Create() {
    return NiVectorExtraData::CreateObject();
}

}  // namespace CreateNS_NiVectorExtraData

NiObject *NiVectorExtraData::CreateObject() {
    AutoMemContext memContext(MC_GB_EXTRADATA, true, __FILE__, __LINE__);
    return new NiVectorExtraData;
}

void NiVectorExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiVectorExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

void NiVectorExtraData::SaveBinary(NiStream &kStream) {
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, *m_afVector);
    NiStreamSaveBinary(kStream, m_afVector[1]);
    NiStreamSaveBinary(kStream, m_afVector[2]);
    NiStreamSaveBinary(kStream, m_afVector[3]);
}

bool NiVectorExtraData::IsEqual(NiObject *pObject) {
    if (pObject && m_afVector[0] == static_cast<NiVectorExtraData *>(pObject)->m_afVector[0]
        && m_afVector[1] == static_cast<NiVectorExtraData *>(pObject)->m_afVector[1]
        && m_afVector[2] == static_cast<NiVectorExtraData *>(pObject)->m_afVector[2]
        && m_afVector[3] == static_cast<NiVectorExtraData *>(pObject)->m_afVector[3])
        return true;
    return false;
}
