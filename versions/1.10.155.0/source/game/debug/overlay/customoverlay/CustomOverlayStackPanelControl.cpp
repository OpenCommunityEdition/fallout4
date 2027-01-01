#include <functional>
#include <memory>
#include "bscore/bssha1.h"
#include "bscore/bsstring.h"
#include "bscore/bstpoint2.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlaystackpanelcontrol.local.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/formcomponents/tesform.h"

namespace CustomOverlay { namespace {

AutoRegisterControlFactory<StackPanelControl> autoRegisterStackPanel("StackPanel");

const BSFixedString StackPanelControl::sVerticalOrientationC("Vertical");

const BSFixedString StackPanelControl::sHorizontalOrientationC("Horizontal");

StackPanelControl::StackPanelControl(ICustomOverlay &aParentOverlay, BaseControl *apParentControl)
    : BaseControl(aParentOverlay, apParentControl), eOrientation(Vertical) {
}

StackPanelControl::~StackPanelControl() {
}

void StackPanelControl::UpdateImpl(TESForm *apContext) {
    for (const auto &pchild : ChildrenA)
        pchild->Update(apContext);
}

void StackPanelControl::ShowImpl(bool abShow) {
    for (const auto &pchild : ChildrenA)
        pchild->Show(abShow);
}

}}  // namespace CustomOverlay
