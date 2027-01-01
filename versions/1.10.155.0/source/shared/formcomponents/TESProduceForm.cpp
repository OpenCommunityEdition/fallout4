#include "bscore/bstevent.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/formcomponents/tesproduceform.local.h"
#include "shared/misc/xgamesetting.h"

namespace TESHarvestEvent { namespace { BSTEventSource<ItemHarvested> &QEventSource(); } }
namespace  {
extern SettingT<GameSettingCollection> iFloraEmptyAlpha;
}
namespace  {
extern SettingT<GameSettingCollection> iFloraFullAlpha;
}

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

FloraAlphaTestSetter::FloraAlphaTestSetter(bool abEmpty) : bEmpty(abEmpty) {
}

// Only what has the value of the other state changes.
BSVisit::BSVisitControl FloraAlphaTestSetter::operator()(BSGeometry *apGeom) {
    if (apGeom) {
        NiAlphaProperty *palpha = apGeom->QAlphaProperty();
        if (palpha) {
            if (bEmpty) {
                if (palpha->GetTestRef() == iFloraFullAlpha.Int())
                    palpha->SetTestRef(iFloraEmptyAlpha.UChar());
            } else {
                if (palpha->GetTestRef() == iFloraEmptyAlpha.Int())
                    palpha->SetTestRef(iFloraFullAlpha.UChar());
            }
        }
    }
    return BSVisit::Continue;
}

}  // namespace
