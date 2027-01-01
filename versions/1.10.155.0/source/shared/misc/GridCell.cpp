#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

SettingT<INIPrefSettingCollection> uGridsToLoad("uGridsToLoad:General", 5u);
SettingT<INISettingCollection> bQueueCellAttachDetach("bQueueCellAttachDetach:General", true);
SettingT<INISettingCollection> bProgressiveCellAttach("bProgressiveCellAttach:General", false);
SettingT<INISettingCollection> bProgressiveCellDetach("bProgressiveCellDetach:General", false);
