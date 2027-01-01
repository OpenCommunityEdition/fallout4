#include "bsmain/xinisetting.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

namespace { extern BGSDefaultObject ConcussionEffect; }
namespace { extern BGSDefaultObject PowerArmorHudRainEffect; }

SettingT<INISettingCollection> bShouldUseDialogueImageSpace("bShouldUseDialogueImageSpace:Imagespace", true);

namespace {

TESImageSpaceModifier *QConcussionEffect() {
    return static_cast<TESImageSpaceModifier *>(ConcussionEffect.QForm());
}

TESImageSpaceModifier *QPowerArmorHudRainEffect() {
    return static_cast<TESImageSpaceModifier *>(PowerArmorHudRainEffect.QForm());
}

}  // namespace
