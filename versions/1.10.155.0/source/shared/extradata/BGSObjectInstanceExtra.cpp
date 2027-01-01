#include "bshavok/bsconnectpoint.h"
#include "bsmain/xinisetting.h"
#include "shared/extradata/bgsobjectinstanceextra.local.h"
#include "shared/tesforms/objects/bgsmod_object.h"

namespace {

SettingT<INISettingCollection> bWarnOnRemoveInvalidMod("bWarnOnRemoveInvalidMod:General", false);

ModDamageData::ModDamageData(BGSMod::Attachment::Mod *apMod, const BSConnectPoint::ChildOrigin *apOrigin) : pMod(apMod), pOrigin(apOrigin), bIsVisible(false), bWasVisible(false), bExplode(false), bSomethingVisible(false) {}

bool ModDamageData::ShouldRemove() const {
    return (bWasVisible && !bIsVisible) ? true : false;
}

bool ModDamageData::ShouldAdd() const {
    return (!bWasVisible &&bIsVisible) ? true : false;
}

}  // namespace
