#include <functional>
#include "bscore/bsassert.h"
#include "bscore/bssha1.h"
#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "game/debug/overlay/customoverlay/customoverlaygridcontrol.local.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "game/gameenums.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/formcomponents/tesform.h"

#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\CustomOverlay\\CustomOverlayGridControl.cpp"

namespace CustomOverlay { namespace {

const BSFixedString sAutoSizeC("Auto");

GridSizeDefinition::GridSizeDefinition() : uiSize(0), aeType(Auto) {
}

GridSizeDefinition::Type GridSizeDefinition::QType() const {
    return aeType;
}

void GridSizeDefinition::SetAutoSize() {
    aeType = Auto;
    uiSize = 0;
}

void GridSizeDefinition::SetAbsoluteSize(unsigned int auiSize) {
    aeType = Absolute;
    uiSize = auiSize;
}

void GridSizeDefinition::SetRatioSize(unsigned int auiPercent) {
    aeType = Ratio;
    uiSize = auiPercent;
}

unsigned int GridSizeDefinition::GetAbsoluteSize() const {
    BSASSERT(87, aeType == Absolute, "Tried to get wrong size type");
    return uiSize;
}

unsigned int GridSizeDefinition::GetRatioSize() const {
    BSASSERT(95, aeType == Ratio, "Tried to get wrong size type");
    return uiSize;
}

unsigned int GridSizeDefinition::GetControlMeasureSize() const {
    return aeType == Absolute ? uiSize : BaseControl::uiInfinityC;
}

AutoRegisterControlFactory<GridControl> autoRegisterGrid("Grid");

GridControl::GridControl(ICustomOverlay &aParentOverlay, BaseControl *apParentControl) : BaseControl(aParentOverlay, apParentControl),
                         uiMinimumWidth(0), uiMinimumHeight(0) {}

GridControl::~GridControl() {}

void GridControl::UpdateImpl(TESForm *apContext) {
    for (const auto &child : ChildrenA)
        child.Control->Update(apContext);
}

void GridControl::ShowImpl(bool abShow) {
    for (const auto &child : ChildrenA)
        child.Control->Show(abShow);
}

}}  // namespace CustomOverlay
