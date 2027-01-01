#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> fMusicDuckingSeconds("fMusicDuckingSeconds:Audio", 6.0f);
SettingT<INISettingCollection> fMusicUnDuckingSeconds("fMusicUnDuckingSeconds:Audio", 8.0f);
SettingT<INISettingCollection> fMusicFinaleCrossFadeTimeIn("fMusicFinaleCrossFadeTimeIn:Audio", 3.0f);
SettingT<INISettingCollection> fMusicFinaleCrossFadeTimeOut("fMusicFinaleCrossFadeTimeOut:Audio", 6.0f);

bool IsWithinTolerance(unsigned int auiTargetTime, unsigned int auiCurrentTime) {
    return (auiCurrentTime >= auiTargetTime || auiTargetTime - auiCurrentTime < 50) ? true : false;
}

}  // namespace
