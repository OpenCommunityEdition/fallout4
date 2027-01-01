#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinetransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiBSplineTransformInterpolator::NiBSplineTransformInterpolator(NiBSplineData *pkData, unsigned int kTransCPHandle,
    unsigned int kRotCPHandle, unsigned int kScaleCPHandle, NiBSplineBasisData *pkBasisData) : NiBSplineInterpolator(pkData,
    pkBasisData), m_kTransCPHandle(kTransCPHandle), m_kRotCPHandle(kRotCPHandle), m_kScaleCPHandle(kScaleCPHandle) {
}

NiBSplineTransformInterpolator::NiBSplineTransformInterpolator(NiQuatTransform kPoseValue) : NiBSplineInterpolator(0, 0),
    m_kTransformValue(kPoseValue), m_kTransCPHandle(65535), m_kRotCPHandle(65535), m_kScaleCPHandle(65535) {
}

bool NiBSplineTransformInterpolator::IsTransformValueSupported() const {
    return true;
}

unsigned short NiBSplineTransformInterpolator::GetChannelCount() const {
    return 3;
}

bool NiBSplineTransformInterpolator::GetChannelPosed(unsigned short usChannel) const {
    switch (usChannel) {
    case 0:
        if (GetControlPointCount(usChannel) > 0)
            return false;
        return m_kTransformValue.IsTranslateValid();
    case 1:
        if (GetControlPointCount(usChannel) > 0)
            return false;
        return m_kTransformValue.IsRotateValid();
    case 2:
        if (GetControlPointCount(usChannel) > 0)
            return false;
        return m_kTransformValue.IsScaleValid();
    default:
        return false;
    }
}

unsigned int NiBSplineTransformInterpolator::GetDimension(unsigned short usChannel) const {
    switch (usChannel) {
    case 0:
        return 3;
    case 1:
        return 4;
    case 2:
        return 1;
    default:
        return 0;
    }
}

unsigned int NiBSplineTransformInterpolator::GetDegree(unsigned short usChannel) const {
    switch (usChannel) {
    case 0:
        return 3;
    case 1:
        return 3;
    case 2:
        return 3;
    default:
        return 0;
    }
}

void NiBSplineTransformInterpolator::SetPoseTranslate(NiPoint3 kTranslate) {
    m_kTransformValue.m_kTranslate = kTranslate;
    if (m_spData)
        m_kTransCPHandle = 65535;
}

void NiBSplineTransformInterpolator::SetPoseScale(float fScale) {
    float *slot = &m_kTransformValue.m_fScale;
    *slot = fScale;
    if (m_spData)
        m_kScaleCPHandle = 65535;
}

unsigned int NiBSplineTransformInterpolator::GetControlHandle(unsigned short usChannel) const {
    switch (usChannel) {
    case 0:
        return m_kTransCPHandle;
    case 1:
        return m_kRotCPHandle;
    case 2:
        return m_kScaleCPHandle;
    default:
        return 65535;
    }
}

void NiBSplineTransformInterpolator::SetControlHandle(unsigned int kControlHandle, unsigned short usChannel) {
    switch (usChannel) {
    case 0:
        m_kTransCPHandle = kControlHandle;
        break;
    case 1:
        m_kRotCPHandle = kControlHandle;
        break;
    case 2:
        m_kScaleCPHandle = kControlHandle;
        break;
    }
}

NiObject *NiBSplineTransformInterpolator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiBSplineTransformInterpolator *pBSplineTransformInterpolator = new NiBSplineTransformInterpolator(0, 0xFFFF, 0xFFFF, 0xFFFF, 0);
    NiBSplineInterpolator::CopyMembers(pBSplineTransformInterpolator, kCloning);
    pBSplineTransformInterpolator->m_kTransformValue = m_kTransformValue;
    pBSplineTransformInterpolator->m_kTransCPHandle = m_kTransCPHandle;
    pBSplineTransformInterpolator->m_kRotCPHandle = m_kRotCPHandle;
    pBSplineTransformInterpolator->m_kScaleCPHandle = m_kScaleCPHandle;
    return pBSplineTransformInterpolator;
}

void NiBSplineTransformInterpolator::CopyMembers(NiBSplineTransformInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBSplineInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kTransformValue.m_kTranslate = m_kTransformValue.m_kTranslate;
    pkDest->m_kTransformValue.m_kRotate.m_fW = m_kTransformValue.m_kRotate.m_fW;
    pkDest->m_kTransformValue.m_kRotate.m_fX = m_kTransformValue.m_kRotate.m_fX;
    pkDest->m_kTransformValue.m_kRotate.m_fY = m_kTransformValue.m_kRotate.m_fY;
    pkDest->m_kTransformValue.m_kRotate.m_fZ = m_kTransformValue.m_kRotate.m_fZ;
    pkDest->m_kTransformValue.m_fScale = m_kTransformValue.m_fScale;
    pkDest->m_kTransCPHandle = m_kTransCPHandle;
    pkDest->m_kRotCPHandle = m_kRotCPHandle;
    pkDest->m_kScaleCPHandle = m_kScaleCPHandle;
}

namespace CreateNS_NiBSplineTransformInterpolator {

NiObject *Create() {
    return NiBSplineTransformInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineTransformInterpolator

NiObject *NiBSplineTransformInterpolator::CreateObject() {
    AutoMemContext tempMemContext6(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    NiBSplineTransformInterpolator *pkObject = new NiBSplineTransformInterpolator(0, 65535, 65535, 65535, 0);
    etMemContextS = tempMemContext6.iOldMemContext;
    return pkObject;
}

void NiBSplineTransformInterpolator::LoadBinary(NiStream &kStream) {
    NiBSplineInterpolator::LoadBinary(kStream);
    m_kTransformValue.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_kTransCPHandle);
    NiStreamLoadBinary(kStream, m_kRotCPHandle);
    NiStreamLoadBinary(kStream, m_kScaleCPHandle);
}

void NiBSplineTransformInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineInterpolator::LinkObject(kStream);
}

bool NiBSplineTransformInterpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}

void NiBSplineTransformInterpolator::SaveBinary(NiStream &kStream) {
    NiBSplineInterpolator::SaveBinary(kStream);
    m_kTransformValue.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_kTransCPHandle);
    NiStreamSaveBinary(kStream, m_kRotCPHandle);
    NiStreamSaveBinary(kStream, m_kScaleCPHandle);
}

bool NiBSplineTransformInterpolator::IsEqual(NiObject *pkObject) {
    return NiBSplineInterpolator::IsEqual(pkObject) &&
        !(m_kTransformValue != static_cast<NiBSplineTransformInterpolator *>(pkObject)->m_kTransformValue) &&
        static_cast<NiBSplineTransformInterpolator *>(pkObject)->m_kTransCPHandle == m_kTransCPHandle &&
        static_cast<NiBSplineTransformInterpolator *>(pkObject)->m_kRotCPHandle == m_kRotCPHandle &&
        static_cast<NiBSplineTransformInterpolator *>(pkObject)->m_kScaleCPHandle == m_kScaleCPHandle;
}
