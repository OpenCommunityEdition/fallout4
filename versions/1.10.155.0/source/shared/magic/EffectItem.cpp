#include "bscore/bsstring.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectitem.local.h"
#include "shared/magic/effectsetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> sMagicEffectItemPointsPlural("sMagicEffectItemPointsPlural", "pts");

void EffectItem::SetEffect(EffectSetting *apEffectSetting) {
    pEffectSetting = apEffectSetting;
    RecalculateRawCost();
}

EFFECT_ITEM_PRE_22::EFFECT_ITEM_PRE_22() : iMagnitude(0), iArea(0), iDuration(0) {}

namespace {

EffectItemReplaceTagsFunc::EffectItemReplaceTagsFunc(EffectItem *apItem, const char *apBeginTagFormat, const char *apEndTagFormat,
                                                     float aCalcedMagnitude, float aCalcedDuration) : pItem(apItem),
                                                     pBeginTagFormat(apBeginTagFormat), pEndTagFormat(apEndTagFormat),
                                                     CalcedMagnitude(aCalcedMagnitude), CalcedDuration(aCalcedDuration) {}

}  // namespace
