#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void _NiFree(void * pvMem);

void NiParticlesData::ReplaceRadii(float *pfRadii) {
    _NiFree(m_pfRadii);
    m_pfRadii = pfRadii;
}

void NiParticlesData::ReplaceSizes(float *pfSizes) {
    _NiFree(m_pfSizes);
    m_pfSizes = pfSizes;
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
