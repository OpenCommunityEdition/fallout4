#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/bgslargerefdata.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<GameSettingCollection> fLargeRefMinSize("fLargeRefMinSize", 1024.0f);

OverlapRefDataRemoverFunc::OverlapRefDataRemoverFunc(unsigned int auiRefID) : uiRemoveRefID(auiRefID) {}

namespace {

OwnerCellChecker::OwnerCellChecker(const TESObjectREFR &arRef) : rRef(arRef), bAttached(false) {}

}  // namespace
