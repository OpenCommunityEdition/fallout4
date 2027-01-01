#include "bsmain/xinisetting.h"
#include "game/misc/actorutils.local.h"

namespace {

SettingT<INISettingCollection> fVertibirdAvoidNodeSizeS("fVertibirdAvoidNodeSize", 185.0f);
SettingT<INISettingCollection> fVertibirdAvoidNodeSpacingS("fVertibirdAvoidNodeSpacing", 80.0f);

float DamageResistanceCollector::QTotalResistance() const {
    return fTotalResistance;
}

}  // namespace
