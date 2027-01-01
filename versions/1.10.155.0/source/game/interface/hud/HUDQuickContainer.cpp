#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudquickcontainer.h"

SettingT<INISettingCollection> bAutoSizeQuickContainer("bAutoSizeQuickContainer:Interface", false);

HUDQuickContainer::~HUDQuickContainer() {
}
