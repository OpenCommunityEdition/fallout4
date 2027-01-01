#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"

extern SettingT<INIPrefSettingCollection> bNVFlexEnable;
namespace NVFlex { extern bool disabled; }

SettingT<INIPrefSettingCollection> bNVFlexEnable("bNVFlexEnable:NVFlex", false);

namespace NVFlex {

bool IsEnabled() {
    return bNVFlexEnable.Bool() && !disabled;
}

void DebugDraw() {}

}  // namespace NVFlex
