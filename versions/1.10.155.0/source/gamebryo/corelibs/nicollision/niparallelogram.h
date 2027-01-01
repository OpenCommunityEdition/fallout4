#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiParallelogram;
class NiStream;

class NiParallelogram {
public:
    NiParallelogram();
    NiPoint3 GetPoint(float, float) const;
    bool operator==(const NiParallelogram &) const;
    bool operator!=(const NiParallelogram &) const;
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
    NiPoint3 m_kOrigin;  // 0x0
    NiPoint3 m_kEdge0;  // 0xc
    NiPoint3 m_kEdge1;  // 0x18
};
