#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

void _NiFree(void * pvMem);
extern __declspec(thread) MEM_CONTEXT etMemContextS;

void NiParticlesData::ReplaceRadii(float *pfRadii) {
    _NiFree(m_pfRadii);
    m_pfRadii = pfRadii;
}

void NiParticlesData::ReplaceSizes(float *pfSizes) {
    _NiFree(m_pfSizes);
    m_pfSizes = pfSizes;
}

void NiParticlesData::ReplaceRotations(NiQuaternion *pkRotations) {
    NiQuaternion *old = m_pkRotations;
    MemoryManager::Instance().Deallocate(old);
    m_pkRotations = pkRotations;
}

void NiParticlesData::ReplaceRotationAngles(float *pfRotationAngles) {
    _NiFree(m_pfRotationAngles);
    m_pfRotationAngles = pfRotationAngles;
}

void NiParticlesData::ReplaceTextureIndices(unsigned char *pucTextureIndices) {
    _NiFree(m_pucTextureIndices);
    m_pucTextureIndices = pucTextureIndices;
}

void NiParticlesData::ReplaceSubTextureOffsets(NiColorA *pkSubTextureOffsets, unsigned int auiSubTextureOffsetCount) {
    _NiFree(m_pkSubTextureOffsets);
    m_pkSubTextureOffsets = pkSubTextureOffsets;
    m_uiSubTextureOffsetCount = auiSubTextureOffsetCount < 256 ? auiSubTextureOffsetCount : 256;
}

namespace CreateNS_NiParticlesData {

NiObject *Create() {
    return NiParticlesData::CreateObject();
}

}  // namespace CreateNS_NiParticlesData

NiObject *NiParticlesData::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, __FILE__, __LINE__);
    return new NiParticlesData;
}

void NiParticlesData::LinkObject(NiStream &kStream) {
    kStream.GetObjectFromLinkID();
}

bool NiParticlesData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

bool NiParticlesData::IsEqual(NiObject *pkObject) {
    return false;
}

void NiParticlesData::SortParticles(NiParticlesData::SortData &arData) const {
    arData.Sort(m_usActive, pPositions);
}
