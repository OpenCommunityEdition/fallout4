#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

void _NiFree(void * pvMem);
#undef BS_FILE
#define BS_FILE "NiParticlesData.cpp"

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

void NiParticlesData::RemoveParticle(unsigned short usParticle) {
    unsigned short usLastParticle = m_usActive;
    if (usLastParticle) {
        unsigned short last = usLastParticle - 1;
        if (usParticle != last) {
            pPositions[usParticle] = pPositions[last];
            NiPoint3 *positions = pPositions;
            positions[last] = NiPoint3::ZERO;
            NiColorA *pColors = this->pColors;
            if (pColors)
                pColors[usParticle] = pColors[last];
            float *m_pfRadii = this->m_pfRadii;
            if (m_pfRadii)
                m_pfRadii[usParticle] = m_pfRadii[last];
            float *m_pfSizes = this->m_pfSizes;
            if (m_pfSizes)
                m_pfSizes[usParticle] = m_pfSizes[last];
            NiQuaternion *m_pkRotations = this->m_pkRotations;
            if (m_pkRotations)
                m_pkRotations[usParticle] = m_pkRotations[last];
            float *m_pfRotationAngles = this->m_pfRotationAngles;
            if (m_pfRotationAngles)
                m_pfRotationAngles[usParticle] = m_pfRotationAngles[last];
            NiPoint3 *m_pkRotationAxes = this->m_pkRotationAxes;
            if (m_pkRotationAxes)
                m_pkRotationAxes[usParticle] = m_pkRotationAxes[last];
            if (m_pucTextureIndices)
                m_pucTextureIndices[usParticle] = m_pucTextureIndices[last];
        }
        --m_usActive;
    }
}

namespace CreateNS_NiParticlesData {

NiObject *Create() {
    return NiParticlesData::CreateObject();
}

}  // namespace CreateNS_NiParticlesData

NiObject *NiParticlesData::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, BS_FILE, 235);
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
