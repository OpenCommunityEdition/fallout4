#include "bsdevices/xprefsettings.h"
#include "shared/nvflex/debrisrenderer.h"
#include "shared/tesforms/world/tesobjectcell.h"

SettingT<INIPrefSettingCollection> bNVFlexDrawDebris("bNVFlexDrawDebris:NVFlex", true);
SettingT<INIPrefSettingCollection> bNVFlexInstanceDebris("bNVFlexInstanceDebris:NVFlex", true);

namespace NVFlex {

void DebrisRenderer::EndUpdateDebris(TESObjectCELL *apCELL) {}

}  // namespace NVFlex
