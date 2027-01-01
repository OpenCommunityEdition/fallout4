#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsreverbparameters.h"

namespace {

SettingT<GameSettingCollection> uiReverbClassCount("uiReverbClassCount", 6u);
SettingT<GameSettingCollection> sReverbClassNames("sReverbClassNames", "Default|Class A|Class B|Class C|Class D|Class E");

}  // namespace

BGSReverbParameters::~BGSReverbParameters() {}
