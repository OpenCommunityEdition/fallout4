#include <math.h>
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiQuaternion::NiQuaternion(float w, float x, float y, float z) {
    m_fW = w;
    m_fX = x;
    m_fY = y;
    m_fZ = z;
}

NiQuaternion::NiQuaternion(float fAngle, const NiPoint3 &axis) {
    float fHalfAngle = fAngle * 0.5f;
    float s = sinf(fHalfAngle);
    m_fW = cosf(fHalfAngle);
    m_fX = s * axis.x;
    m_fY = s * axis.y;
    m_fZ = s * axis.z;
}

NiQuaternion NiQuaternion::operator+(const NiQuaternion &q) const {
    return NiQuaternion(q.m_fW + m_fW, q.m_fX + m_fX, q.m_fY + m_fY, q.m_fZ + m_fZ);
}

NiQuaternion NiQuaternion::operator-(const NiQuaternion &q) const {
    return NiQuaternion(m_fW - q.m_fW, m_fX - q.m_fX, m_fY - q.m_fY, m_fZ - q.m_fZ);
}

NiQuaternion NiQuaternion::operator-() const {
    return NiQuaternion(-m_fW, -m_fX, -m_fY, -m_fZ);
}

NiQuaternion NiQuaternion::UnitInverse(const NiQuaternion &p) {
    NiQuaternion kQuaternion;
    kQuaternion.m_fW = p.m_fW;
    kQuaternion.m_fX = -p.m_fX;
    kQuaternion.m_fY = -p.m_fY;
    kQuaternion.m_fZ = -p.m_fZ;
    return kQuaternion;
}

void NiQuaternion::Squad(float t, const NiQuaternion &p, const NiQuaternion &a, const NiQuaternion &b, const NiQuaternion &q) {
    NiQuaternion q1;
    NiQuaternion q2;
    q1.Slerp(t, p, q);
    q2.Slerp(t, a, b);
    Slerp((1.0f - t) * (t * 2.0f), q1, q2);
}

void NiQuaternion::FromAngleAxis(float angle, const NiPoint3 &axis) {
    float fHalfAngle = angle * 0.5f;
    float sinHalf = sinf(fHalfAngle);
    float cosHalf = cosf(fHalfAngle);
    m_fW = cosHalf;
    m_fX = sinHalf * axis.x;
    m_fY = sinHalf * axis.y;
    m_fZ = sinHalf * axis.z;
}

void NiQuaternion::LoadBinary(NiStream &stream) {
    NiBinaryStream *stream2 = &stream.Istr();
    stream2->Read(this, 4);
    stream2 = &stream.Istr();
    stream2->Read(&m_fX, 4);
    stream2 = &stream.Istr();
    stream2->Read(&m_fY, 4);
    stream2 = &stream.Istr();
    stream2->Read(&m_fZ, 4);
}

void NiQuaternion::SaveBinary(NiStream &stream) {
    Snap();
    NiBinaryStream *m_pkOstr = &stream.Ostr();
    m_pkOstr->Write(this, 4);
    m_pkOstr = &stream.Ostr();
    m_pkOstr->Write(&m_fX, 4);
    m_pkOstr = &stream.Ostr();
    m_pkOstr->Write(&m_fY, 4);
    m_pkOstr = &stream.Ostr();
    m_pkOstr->Write(&m_fZ, 4);
}

void NiQuaternion::FromEulerAnglesXYZ(float afXAngle, float afYAngle, float afZAngle) {
    afXAngle *= -0.5f;
    float cycz = cosf(afXAngle);
    afYAngle *= 0.5f;
    float sysz = cosf(afYAngle);
    afZAngle *= -0.5f;
    float cz = cosf(afZAngle);
    float sx = sinf(afXAngle);
    float sy = sinf(afYAngle);
    float sz = sinf(afZAngle);
    float cycz2 = sysz * cz;
    float sysz2 = sy * sz;
    m_fW = cycz * cycz2 + sx * sysz2;
    m_fX = sx * cycz2 - cycz * sysz2;
    m_fY = cycz * sy * cz + sx * sysz * sz;
    m_fZ = cycz * sysz * sz - sx * sy * cz;
}

float NiQuaternion::Lerp(float v0, float v1, float fPerc) {
    return (v1 - v0) * fPerc + v0;
}

float NiQuaternion::CounterWarp(float t, float fCos) {
    return t * (0.5854922f * ((1.0f - 0.8227969f * fCos) * (1.0f - 0.8227969f * fCos)) + (1.0f + t * (0.5854922f * ((1.0f - 0.8227969f * fCos) * (1.0f - 0.8227969f * fCos))) * (2.0f * t - 3.0f)));
}
