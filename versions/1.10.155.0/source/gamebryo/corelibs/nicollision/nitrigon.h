#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiStream;
class NiTrigon;

class NiTrigon {
public:
    NiTrigon() {
        m_kOrigin.x = NiPoint3::ZERO.x;
        m_kOrigin.y = NiPoint3::ZERO.y;
        m_kOrigin.z = NiPoint3::ZERO.z;
        m_kEdge0.x = NiPoint3::ZERO.x;
        m_kEdge0.y = NiPoint3::ZERO.y;
        m_kEdge0.z = NiPoint3::ZERO.z;
        m_kEdge1.x = NiPoint3::ZERO.x;
        m_kEdge1.y = NiPoint3::ZERO.y;
        m_kEdge1.z = NiPoint3::ZERO.z;
    }
    NiPoint3 GetPoint(float fS0, float fS1) const;
    NiPoint3 GetNormal() const;
    bool operator==(const NiTrigon &kTri) const;
    bool operator!=(const NiTrigon &kTri) const;
    void LoadBinary(NiStream &kStream);
    void SaveBinary(NiStream &kStream);
    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
};
