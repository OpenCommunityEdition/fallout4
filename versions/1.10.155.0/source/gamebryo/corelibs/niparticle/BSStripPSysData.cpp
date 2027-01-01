#include <float.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bsstrippsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

void BSStripPSysData::CreatePointData(unsigned short ausMaxNumParticles) {
    for (unsigned short ui = 0; ui < ausMaxNumParticles; ++ui) {
        pStripList[ui].pPointList = static_cast<BSStripPSysData::PointData *>(_NiMalloc(static_cast<unsigned __int64>(usMaxPointCount) * 184));
        pStripList[ui].usPointCount = 0;
        pStripList[ui].usHighestPointCount = 0;
        pStripList[ui].usMaxPointCount = usMaxPointCount;
        pStripList[ui].fLastTime = -FLT_MAX;
        pStripList[ui].iFirstIndex = -1;
        pStripList[ui].iLastIndex = 0;
        pStripList[ui].fTimeOfLastNewSegment = 0.0f;
    }
}

BSStripPSysData::BSStripPSysData() {
    pStripList = 0;
    fStartCapSize = 0.0f;
    fEndCapSize = 0.0f;
    fPointAge = 0.0f;
    usMaxPointCount = 0;
    bDoZPrePass = false;
}

BSStripPSysData::~BSStripPSysData() {
    unsigned int count = m_usVertices;
    for (unsigned int i = 0; i < count; ++i)
        _NiFree(pStripList[i].pPointList);
    _NiFree(pStripList);
}

void BSStripPSysData::RemoveParticle(unsigned short ausParticle) {
    if (pStripList[ausParticle].usPointCount > 1)
        return;
    unsigned short uslastParticle = m_usActive - 1;
    NiPSysData::RemoveParticle(ausParticle);
    if (ausParticle == uslastParticle)
        return;
    BSStripPSysData::StripData koldParticle = pStripList[ausParticle];
    pStripList[ausParticle] = pStripList[uslastParticle];
    pStripList[uslastParticle] = koldParticle;
}

NiObject *BSStripPSysData::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new BSStripPSysData;
}

namespace CreateNS_BSStripPSysData {

NiObject *Create() {
    return BSStripPSysData::CreateObject();
}

}  // namespace CreateNS_BSStripPSysData

void BSStripPSysData::LinkObject(NiStream &kStream) {
    NiPSysData::LinkObject(kStream);
}

bool BSStripPSysData::RegisterStreamables(NiStream &kStream) {
    return NiPSysData::RegisterStreamables(kStream);
}

void BSStripPSysData::SaveBinary(NiStream &kStream) {
    NiPSysData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, usMaxPointCount);
    NiStreamSaveBinary(kStream, fStartCapSize);
    NiStreamSaveBinary(kStream, fEndCapSize);
    NiStreamSaveBinary(kStream, bDoZPrePass);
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

void BSStripPSysData::InitializePoint(unsigned short ausParticle) {
    pStripList[ausParticle].usPointCount = 0;
    pStripList[ausParticle].usHighestPointCount = 0;
    pStripList[ausParticle].usMaxPointCount = usMaxPointCount;
    pStripList[ausParticle].fLastTime = -FLT_MAX;
    pStripList[ausParticle].iFirstIndex = -1;
    pStripList[ausParticle].iLastIndex = 0;
    pStripList[ausParticle].fTimeOfLastNewSegment = 0.0f;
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

const NiPoint3 *BSStripPSysData::GetPointPoint(unsigned short ausParticle, unsigned short ausPoint) const {
    return &pStripList[ausParticle].pPointList[ausPoint].kPoint;
}

const NiPoint3 *BSStripPSysData::GetPointVelocity(unsigned short ausParticle, unsigned short ausPoint) const {
    return &pStripList[ausParticle].pPointList[ausPoint].kVelocity;
}

float BSStripPSysData::GetPointSize(unsigned short ausParticle, unsigned short ausPoint) const {
    return pStripList[ausParticle].pPointList[ausPoint].fSize;
}

float BSStripPSysData::GetPointRadii(unsigned short ausParticle, unsigned short ausPoint) const {
    return pStripList[ausParticle].pPointList[ausPoint].fRadii;
}

const NiPoint3 *BSStripPSysData::GetPointVerts(unsigned short ausParticle, unsigned short ausPoint) const {
    return &pStripList[ausParticle].pPointList[ausPoint].kVertex[0];
}

const NiPoint3 *BSStripPSysData::GetPointNorms(unsigned short ausParticle, unsigned short ausPoint) const {
    return &pStripList[ausParticle].pPointList[ausPoint].kNormal[0];
}

float BSStripPSysData::GetTexCoordDelta(unsigned short ausParticle) {
    float scale = 1.0f;
    return scale / (pStripList[ausParticle].usHighestPointCount - scale);
}
