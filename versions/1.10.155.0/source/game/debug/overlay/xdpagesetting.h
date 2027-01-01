#pragma once
#include "bsmain/xinisetting.h"

// The settings of the debug overlays. Only the beta has them.
#ifdef BETAVERSION
class DPageSettingCollection : public INISettingCollection {
};
#endif
