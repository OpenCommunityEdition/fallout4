#include "bscore/bstevent.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/formcomponents/tesproduceform.local.h"
#include "shared/misc/xgamesetting.h"

namespace TESHarvestEvent { namespace { BSTEventSource<ItemHarvested> & QEventSource(); } }

namespace {

SettingT<GameSettingCollection> iFloraEmptyAlpha("iFloraEmptyAlpha", 160);
SettingT<GameSettingCollection> iFloraFullAlpha("iFloraFullAlpha", 128);

}  // namespace

namespace TESHarvestEvent {

void RegisterSink(BSTEventSink<ItemHarvested> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<ItemHarvested> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace TESHarvestEvent

void TESProduceForm::ClearDataComponent() {}

namespace {

FloraAlphaTestSetter::FloraAlphaTestSetter(bool abEmpty) {
    bEmpty = abEmpty;
}

}  // namespace
