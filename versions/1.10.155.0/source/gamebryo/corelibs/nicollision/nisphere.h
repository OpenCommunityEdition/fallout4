#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiSphere;
class NiStream;

class NiSphere {
public:
    NiSphere();
    bool operator==(const NiSphere &kSphere) const;
    bool operator!=(const NiSphere &kSphere) const;
    void LoadBinary(NiStream &kStream);
    void SaveBinary(NiStream &kStream);
    NiPoint3 m_kCenter;
    float m_fRadius;
};
