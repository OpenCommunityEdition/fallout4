#include <float.h>
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

const NiQuaternion NiQuatTransform::INVALID_ROTATE(-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);

void NiQuatTransform::Invert(NiQuatTransform &kDest) const {
    float fInvalid = -FLT_MAX;
    if (m_fScale == fInvalid)
        kDest.SetScaleValid(false);
    else
        kDest.SetScale(1.0f / m_fScale);
    if (m_kRotate.m_fX == fInvalid)
        kDest.SetRotateValid(false);
    else
        kDest.m_kRotate = NiQuaternion::UnitInverse(m_kRotate);
    if (m_kTranslate.x == fInvalid)
        kDest.SetTranslateValid(false);
    else
        kDest.SetTranslate(-m_kTranslate);
}

void NiQuatTransform::LoadBinary(NiStream &kStream) {
    m_kTranslate.LoadBinary(kStream);
    m_kRotate.LoadBinary(kStream);
    NiBinaryStream *pBinaryStream = &kStream.Istr();
    pBinaryStream->Read(&m_fScale, 4);
}

void NiQuatTransform::SaveBinary(NiStream &kStream) {
    m_kTranslate.SaveBinary(kStream);
    m_kRotate.SaveBinary(kStream);
    NiBinaryStream *stream = &kStream.Ostr();
    stream->Write(&m_fScale, 4);
}
