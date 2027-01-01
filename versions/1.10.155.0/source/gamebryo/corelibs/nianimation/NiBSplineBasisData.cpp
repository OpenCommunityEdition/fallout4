#include "gamebryo/corelibs/nianimation/nibsplinebasis.h"
#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiBSplineBasis<float, 3> & NiBSplineBasisData::GetDegree3Basis() {
    return m_kBasisDegree3;
}

namespace CreateNS_NiBSplineBasisData {

NiObject * Create() {
    return NiBSplineBasisData::CreateObject();
}

}  // namespace CreateNS_NiBSplineBasisData

void NiBSplineBasisData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiBSplineBasisData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
