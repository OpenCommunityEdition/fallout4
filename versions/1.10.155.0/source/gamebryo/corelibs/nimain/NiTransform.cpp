#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

bool NiTransform::operator!=(const NiTransform &xform) const {
    if (m_Rotate == xform.m_Rotate && m_Translate.x == xform.m_Translate.x && m_Translate.y == xform.m_Translate.y
        && m_Translate.z == xform.m_Translate.z && m_fScale == xform.m_fScale)
        return false;
    return true;
}

void NiTransform::SaveBinary(NiStream &stream) {
    m_Rotate.SaveBinary(stream);
    m_Translate.SaveBinary(stream);
    NiBinaryStream *stream2 = &stream.Ostr();
    unsigned __int64 written = stream2->Write(&m_fScale, 4);
}
