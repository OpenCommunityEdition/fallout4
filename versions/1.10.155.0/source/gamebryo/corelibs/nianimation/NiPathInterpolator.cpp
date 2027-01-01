#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/nipathinterpolator.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void _NiFree(void *);

NiPathInterpolator::~NiPathInterpolator() {
    m_spPathData = 0;
    m_spPctData = 0;
    _NiFree(m_pfPartialLength);
}

unsigned short NiPathInterpolator::GetKeyChannelCount() const {
    return 2;
}

NiAnimationKey::KeyContent NiPathInterpolator::GetKeyContent(unsigned short usChannel) const {
    if (!usChannel)
        return NiAnimationKey::POSKEY;
    return static_cast<NiAnimationKey::KeyContent>(usChannel == 1 ? 0 : 6);
}

void NiPathInterpolator::SetConstantVelocityData() {
    if ((m_uFlags.QFlags() & 1) != 0) {
        m_fTotalLength = GetTotalPathLength();
        m_uFlags.SetBit(false, 1);
    }
}

bool NiPathInterpolator::IsTransformValueSupported() const {
    return true;
}

bool NiPathInterpolator::GetChannelPosed(unsigned short usChannel) const {
    return false;
}

void NiPathInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spPctData)
        m_spPctData->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

void NiPathInterpolator::ProcessClone(NiCloningProcess &kCloning) {
    NiObject::ProcessClone(kCloning);
    if (m_spPathData)
        m_spPathData->ProcessClone(kCloning);
    if (m_spPctData)
        m_spPctData->ProcessClone(kCloning);
}

namespace CreateNS_NiPathInterpolator {

NiObject *Create() {
    return NiPathInterpolator::CreateObject();
}

}  // namespace CreateNS_NiPathInterpolator

bool NiPathInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    if (m_spPathData)
        m_spPathData->RegisterStreamables(kStream);
    if (m_spPctData)
        m_spPctData->RegisterStreamables(kStream);
    return true;
}

void NiPathInterpolator::GetActiveTimeRangeImpl(float &arBegin, float &arEnd) const {
    const_cast<NiPathInterpolator *>(this)->GetChannelTimeRange(1, arBegin, arEnd);
}
