#pragma once

class CombatThreat;
class TESObjectREFR;
template <class T> class NiPointer;

class CombatThreatData {
public:
    CombatThreatData(unsigned int auiThreatType, TESObjectREFR * apThreat, float afDamage, float afRadius, float afStartTime, float afEndTime, float afLength, float afHeight, float afAngle, float afGravity, unsigned int auiFlags);
    unsigned int uiThreatType;  // 0x0
    TESObjectREFR * pThreat;  // 0x8
    float fDamage;  // 0x10
    float fRadius;  // 0x14
    float fStartTime;  // 0x18
    float fEndTime;  // 0x1c
    float fLength;  // 0x20
    float fHeight;  // 0x24
    float fAngle;  // 0x28
    float fGravity;  // 0x2c
    unsigned int uiFlags;  // 0x30
};

struct SortThreatFunctor {
    int operator()(const NiPointer<CombatThreat> & spThreat1, const NiPointer<CombatThreat> & spThreat2) const;
};
