#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiBox;
class NiStream;

class NiBox {
public:
    NiBox() : m_kCenter(NiPoint3::ZERO) {
        for (int i = 0; i < 9; i++) {
            ((float *)m_akAxis)[i] = 0.0f;
        }

        for (int i = 0; i < 3; i++) {
            m_afExtent[i] = 0.0f;
        }
    }

    void GetPoint(NiPoint3 &result, float fP0, float fP1, float fP2) const;
    bool operator==(const NiBox &kBox) const;
    bool operator!=(const NiBox &kBox) const;
    void CreateFromData(unsigned short usQuantity, const NiPoint3 *pkVertex);
    void LoadBinary(NiStream &stream);
    void SaveBinary(NiStream &stream);
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};
