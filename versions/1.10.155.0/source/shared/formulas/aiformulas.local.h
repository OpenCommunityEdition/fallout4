#pragma once

class Actor;
class GameSettingCollection;
struct FollowerDist;
struct PerActivitySettings;
template <class T> class SettingT;

struct PerActivitySettings {
    PerActivitySettings(SettingT<GameSettingCollection> & apStartMin, SettingT<GameSettingCollection> & apStartMax, SettingT<GameSettingCollection> & apDurMin, SettingT<GameSettingCollection> & apDurMax);
private:
    PerActivitySettings & operator=(const PerActivitySettings &);
public:
    SettingT<GameSettingCollection> & StartMin;  // 0x0
    SettingT<GameSettingCollection> & StartMax;  // 0x8
    SettingT<GameSettingCollection> & DurMin;  // 0x10
    SettingT<GameSettingCollection> & DurMax;  // 0x18
};

struct FollowerDist {
    bool operator>(const FollowerDist & aFollowerDist) const;
    Actor * pActor;  // 0x0
    float fActualDistSqr;  // 0x8
    float fPackDesiredDist;  // 0xc
    float fActorRadius;  // 0x10
};
