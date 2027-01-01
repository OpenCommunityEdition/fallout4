#pragma once

class GameSettingCollection;
template <class T> class SettingT;

struct TimeSpanData {
    SettingT<GameSettingCollection> * pLabel;  // 0x0
    SettingT<GameSettingCollection> * pStart;  // 0x8
    SettingT<GameSettingCollection> * pEnd;  // 0x10
};
