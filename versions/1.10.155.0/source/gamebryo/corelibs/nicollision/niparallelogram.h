#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiParallelogram;
class NiStream;

class NiParallelogram {
public:
    NiParallelogram() {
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
    NiPoint3 GetPoint(float, float) const;
    bool operator==(const NiParallelogram &) const;
    bool operator!=(const NiParallelogram &) const;
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
};
