#include "gamebryo/corelibs/nianimation/nibsplinebasis.h"
#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiBSplineBasisData::SetBasis(const NiBSplineBasis<float, 3> *pkBasisDegree3) {
    m_kBasisDegree3 = *pkBasisDegree3;
}

NiBSplineBasis<float, 3> &NiBSplineBasisData::GetDegree3Basis() {
    return m_kBasisDegree3;
}

void NiBSplineBasisData::CopyMembers(NiBSplineBasisData *pkDest, NiCloningProcess &kCloning) {
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->m_kBasisDegree3 = m_kBasisDegree3;
}

namespace CreateNS_NiBSplineBasisData {

NiObject *Create() {
    return NiBSplineBasisData::CreateObject();
}

}  // namespace CreateNS_NiBSplineBasisData

void NiBSplineBasisData::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_kBasisDegree3, 4);
}

void NiBSplineBasisData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiBSplineBasisData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}

void NiBSplineBasisData::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&m_kBasisDegree3, 4);
}
