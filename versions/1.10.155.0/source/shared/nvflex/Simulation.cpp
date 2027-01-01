#include "bsdevices/xprefsettings.h"

namespace NVFlex {

SettingT<INIPrefSettingCollection> iQuality("iQuality:NVFlex", 2);
SettingT<INIPrefSettingCollection> fKillRadius0("fKillRadius0:NVFlex", 2000.0f);
SettingT<INIPrefSettingCollection> fKillRadius1("fKillRadius1:NVFlex", 3000.0f);
SettingT<INIPrefSettingCollection> fKillRadius2("fKillRadius2:NVFlex", 4000.0f);
SettingT<INIPrefSettingCollection> iMaxParticles0("iMaxParticles0:NVFlex", 6000);
SettingT<INIPrefSettingCollection> iMaxParticles1("iMaxParticles1:NVFlex", 16000);
SettingT<INIPrefSettingCollection> iMaxParticles2("iMaxParticles2:NVFlex", 32768);
SettingT<INIPrefSettingCollection> iMaxNeighbors0("iMaxNeighbors0:NVFlex", 32);
SettingT<INIPrefSettingCollection> iMaxNeighbors1("iMaxNeighbors1:NVFlex", 48);
SettingT<INIPrefSettingCollection> iMaxNeighbors2("iMaxNeighbors2:NVFlex", 64);

}  // namespace NVFlex
