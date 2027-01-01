#pragma once

class GameSettingCollection;
template <class T> class SettingT;

namespace {

struct ResistanceFactors {
private:
    ResistanceFactors(const ResistanceFactors &);
public:
    ResistanceFactors();
    void Set(const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &);
private:
    ResistanceFactors & operator=(const ResistanceFactors &);
public:
    float fDamageFactor;  // 0x0
    float fDamageBase;  // 0x4
    float fResistanceFactor;  // 0x8
    float fResistanceBase;  // 0xc
    float fReductionExp;  // 0x10
    float fMinDamageReduction;  // 0x14
    float fMaxDamageReduction;  // 0x18
};

}  // namespace
