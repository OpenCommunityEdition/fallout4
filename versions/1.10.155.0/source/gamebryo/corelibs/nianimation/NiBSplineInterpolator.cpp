#include <float.h>
#include <intrin.h>
#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBSplineInterpolator::NiBSplineInterpolator(NiBSplineData *pkData, NiBSplineBasisData *pkBasisData) : m_fStartTime(FLT_MAX),
    m_fEndTime(-FLT_MAX), m_spData(pkData), m_spBasisData(pkBasisData) {
}

NiBSplineInterpolator::~NiBSplineInterpolator() {
}

void NiBSplineInterpolator::Collapse() {
}

void NiBSplineInterpolator::GuaranteeTimeRange(float, float) {
}

NiInterpolator *NiBSplineInterpolator::GetSequenceInterpolator(float, float) {
    return 0;
}

void NiBSplineInterpolator::SetTimeRange(float fStart, float fEnd) {
    m_fStartTime = fStart;
    m_fEndTime = fEnd;
}

NiBSplineData *NiBSplineInterpolator::GetData() const {
    return m_spData;
}

void NiBSplineInterpolator::SetData(NiBSplineData *pkData, NiBSplineBasisData *pkBasisData) {
    m_spData = pkData;
    m_spBasisData = pkBasisData;
}

NiBSplineBasisData *NiBSplineInterpolator::GetBasisData() const {
    return m_spBasisData;
}

bool NiBSplineInterpolator::UsesCompressedControlPoints() const {
    return false;
}

void NiBSplineInterpolator::CopyMembers(NiBSplineInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_fEndTime = m_fEndTime;
    pkDest->m_fStartTime = m_fStartTime;
    pkDest->m_spData = m_spData;
    if (m_spBasisData) {
        NiObject *pCreateSharedClone = m_spBasisData->CreateSharedClone(kCloning);
        pkDest->m_spBasisData = static_cast<NiBSplineBasisData *>(pCreateSharedClone);
    }
}

void NiBSplineInterpolator::LoadBinary(NiStream &kStream) {
    NiInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fStartTime);
    NiStreamLoadBinary(kStream, m_fEndTime);
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spData = static_cast<NiBSplineData *>(pResolveLinkID);
    NiObject *pResolveLinkID2 = kStream.ResolveLinkID();
    m_spBasisData = static_cast<NiBSplineBasisData *>(pResolveLinkID2);
}

void NiBSplineInterpolator::LinkObject(NiStream &kStream) {
    NiInterpolator::LinkObject(kStream);
}

bool NiBSplineInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiInterpolator::RegisterStreamables(kStream))
        return false;
    if (m_spData)
        m_spData->RegisterStreamables(kStream);
    if (m_spBasisData)
        m_spBasisData->RegisterStreamables(kStream);
    return true;
}

void NiBSplineInterpolator::SaveBinary(NiStream &kStream) {
    NiInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fStartTime);
    NiStreamSaveBinary(kStream, m_fEndTime);
    kStream.SaveLinkID(m_spData);
    kStream.SaveLinkID(m_spBasisData);
}

bool NiBSplineInterpolator::IsEqual(NiObject *pkOther) {
    if (!NiInterpolator::IsEqual(pkOther))
        return false;
    if (m_fStartTime == static_cast<NiBSplineInterpolator *>(pkOther)->m_fStartTime
        && m_fEndTime == static_cast<NiBSplineInterpolator *>(pkOther)->m_fEndTime)
        return true;
    if ((m_spData && !static_cast<NiBSplineInterpolator *>(pkOther)->m_spData) || (!m_spData
        && static_cast<NiBSplineInterpolator *>(pkOther)->m_spData))
        return false;
    if (m_spData && !m_spData->IsEqual(static_cast<NiBSplineInterpolator *>(pkOther)->m_spData))
        return false;
    if ((m_spBasisData && !static_cast<NiBSplineInterpolator *>(pkOther)->m_spBasisData) || (!m_spBasisData
        && static_cast<NiBSplineInterpolator *>(pkOther)->m_spBasisData))
        return false;
    if (m_spBasisData && !m_spBasisData->IsEqual(static_cast<NiBSplineInterpolator *>(pkOther)->m_spBasisData))
        return false;
    return false;
}

void NiBSplineInterpolator::GetActiveTimeRangeImpl(float &arBegin, float &arEnd) const {
    arBegin = m_fStartTime;
    arEnd = m_fEndTime;
}
