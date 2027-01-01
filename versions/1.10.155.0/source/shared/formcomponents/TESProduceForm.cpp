#include "bscore/bstevent.h"
#include "bsmain/setting.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/formcomponents/tesproduceform.local.h"
#include "shared/misc/xgamesetting.h"

namespace TESHarvestEvent { namespace { BSTEventSource<ItemHarvested> &QEventSource(); } }
namespace { extern SettingT<GameSettingCollection> iFloraFullAlpha; }
namespace { extern SettingT<GameSettingCollection> iFloraEmptyAlpha; }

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

TESProduceForm::TESProduceForm() {
    pProduceItem = 0;
    pHarvestSound = 0;
    iProduceChance[0] = 0;
    iProduceChance[1] = 0;
    iProduceChance[2] = 0;
    iProduceChance[3] = 0;
}

void TESProduceForm::InitializeDataComponent() {
    pProduceItem = 0;
    pHarvestSound = 0;
    iProduceChance[0] = 0;
    iProduceChance[1] = 0;
    iProduceChance[2] = 0;
    iProduceChance[3] = 0;
}

void TESProduceForm::ClearDataComponent() {}

namespace {

FloraAlphaTestSetter::FloraAlphaTestSetter(bool abEmpty) {
    bEmpty = abEmpty;
}

BSVisit::BSVisitControl FloraAlphaTestSetter::operator()(BSGeometry *apGeom) {
    if (apGeom && apGeom->QAlphaProperty()) {
        if (bEmpty) {
            if (apGeom->QAlphaProperty()->GetTestRef() == iFloraFullAlpha.Int())
                apGeom->QAlphaProperty()->SetTestRef(iFloraEmptyAlpha.Bool());
        } else if (apGeom->QAlphaProperty()->GetTestRef() == iFloraEmptyAlpha.Int())
            apGeom->QAlphaProperty()->SetTestRef(iFloraFullAlpha.Bool());
    }
    return BSVisit::Continue;
}

}  // namespace
