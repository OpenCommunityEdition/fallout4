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
    NiQuaternion kQuaternion;
    kQuaternion.Slerp(t, p, q);
    NiQuaternion kQuaternion2;
    kQuaternion2.Slerp(t, a, b);
    Slerp((1.0f - t) * (t * 2.0f), kQuaternion, kQuaternion2);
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

float NiQuaternion::Lerp(float v0, float v1, float fPerc) {
    return (v1 - v0) * fPerc + v0;
}

float NiQuaternion::CounterWarp(float t, float fCos) {
    return t * (0.5854922f * ((1.0f - 0.8227969f * fCos) * (1.0f - 0.8227969f * fCos)) + (1.0f + t * (0.5854922f * ((1.0f - 0.8227969f * fCos) * (1.0f - 0.8227969f * fCos))) * (2.0f * t - 3.0f)));
}
