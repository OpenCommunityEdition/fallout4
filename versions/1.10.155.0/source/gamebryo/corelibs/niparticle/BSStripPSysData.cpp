#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bsstrippsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"

void _NiFree(void * pvMem);

BSStripPSysData::~BSStripPSysData() {
    unsigned int count = m_usVertices;
    for (unsigned int i = 0; i < count; ++i)
        _NiFree(pStripList[i].pPointList);
    _NiFree(pStripList);
}

namespace CreateNS_BSStripPSysData {

NiObject * Create() {
    return BSStripPSysData::CreateObject();
}

}  // namespace CreateNS_BSStripPSysData

void BSStripPSysData::LinkObject(NiStream &kStream) {
    NiPSysData::LinkObject(kStream);
}

bool BSStripPSysData::RegisterStreamables(NiStream &kStream) {
    return NiPSysData::RegisterStreamables(kStream);
}

bool BSStripPSysData::IsEqual(NiObject *pkObject) {
    if (!NiPSysData::IsEqual(pkObject))
        return false;
    if (static_cast<BSStripPSysData *>(pkObject)->usMaxPointCount != usMaxPointCount
        || static_cast<BSStripPSysData *>(pkObject)->fStartCapSize != fStartCapSize
            || static_cast<BSStripPSysData *>(pkObject)->fEndCapSize != fEndCapSize
                || static_cast<BSStripPSysData *>(pkObject)->bDoZPrePass != bDoZPrePass)
        return false;
    return true;
}

unsigned short BSStripPSysData::GetPointCount(unsigned short ausParticle) const {
    return pStripList[ausParticle].usPointCount;
}

unsigned short BSStripPSysData::GetMaxPointCount() const {
    return usMaxPointCount;
}

float BSStripPSysData::GetPointLastUpdateTime(unsigned short ausParticle) const {
    return pStripList[ausParticle].fLastTime;
}

const NiPoint3 * BSStripPSysData::GetPointPoint(unsigned short ausParticle, unsigned short ausPoint) const {
    return &pStripList[ausParticle].pPointList[ausPoint].kPoint;
}

const NiPoint3 * BSStripPSysData::GetPointVelocity(unsigned short ausParticle, unsigned short ausPoint) const {
    return &pStripList[ausParticle].pPointList[ausPoint].kVelocity;
}

float BSStripPSysData::GetPointRadii(unsigned short ausParticle, unsigned short ausPoint) const {
    return pStripList[ausParticle].pPointList[ausPoint].fRadii;
}

const NiPoint3 * BSStripPSysData::GetPointVerts(unsigned short ausParticle, unsigned short ausPoint) const {
    return &pStripList[ausParticle].pPointList[ausPoint].kVertex[0];
}

const NiPoint3 * BSStripPSysData::GetPointNorms(unsigned short ausParticle, unsigned short ausPoint) const {
    return &pStripList[ausParticle].pPointList[ausPoint].kNormal[0];
}

float BSStripPSysData::GetTexCoordDelta(unsigned short ausParticle) {
    float scale = 1.0f;
    return scale / (pStripList[ausParticle].usHighestPointCount - scale);
}
