#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bDoHUDQuads("bDoHUDQuads:Display", true);
SettingT<INISettingCollection> bDoHUDQuadsMerge("bDoHUDQuadsMerge:Display", true);
SettingT<INISettingCollection> fHUDQuadsOffset("fHUDQuadsOffset:Display", 10.0f);

}  // namespace
