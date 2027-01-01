#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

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
