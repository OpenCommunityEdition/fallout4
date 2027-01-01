#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiBox;
class NiStream;

class NiBox {
public:
    NiBox();
    void GetPoint(NiPoint3 & result, float fP0, float fP1, float fP2) const;
    bool operator==(const NiBox & kBox) const;
    bool operator!=(const NiBox & kBox) const;
    void CreateFromData(unsigned short usQuantity, const NiPoint3 * pkVertex);
    void LoadBinary(NiStream & stream);
    void SaveBinary(NiStream & stream);
    NiPoint3 m_kCenter;  // 0x0
    NiPoint3 m_akAxis[3];  // 0xc
    float m_afExtent[3];  // 0x30
};
