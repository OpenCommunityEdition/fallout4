#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiPlane::NiPlane() : m_kNormal(NiPoint3::ZERO), m_fConstant(0.0f) {}

NiPlane::NiPlane(const NiPoint3 &kNormal, float fConstant) : m_kNormal(kNormal), m_fConstant(fConstant) {}

NiPlane::NiPlane(const NiPoint3 &kNormal, const NiPoint3 &kPoint) {
    m_kNormal = kNormal;
    m_fConstant = kNormal * kPoint;
}

void NiPlane::LoadBinary(NiStream &stream) {
    m_kNormal.LoadBinary(stream);
    NiBinaryStream *s = &stream.Istr();
    s->Read(&m_fConstant, 4);
}

void NiPlane::SaveBinary(NiStream &stream) {
    m_kNormal.SaveBinary(stream);
    NiBinaryStream *s = &stream.Ostr();
    s->Write(&m_fConstant, 4);
}
