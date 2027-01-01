#pragma once

class GameSettingCollection;
template <class T> class SettingT;

namespace `anonymous-namespace' {

struct ResistanceFactors {
private:
    ResistanceFactors(const `anonymous-namespace'::ResistanceFactors &);
public:
    ResistanceFactors();
    void Set(const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &, const SettingT<GameSettingCollection> &);
private:
    `anonymous-namespace'::ResistanceFactors & operator=(const `anonymous-namespace'::ResistanceFactors &);
public:
    float fDamageFactor;  // 0x0
    float fDamageBase;  // 0x4
    float fResistanceFactor;  // 0x8
    float fResistanceBase;  // 0xc
    float fReductionExp;  // 0x10
    float fMinDamageReduction;  // 0x14
    float fMaxDamageReduction;  // 0x18
};

}  // namespace `anonymous-namespace'
