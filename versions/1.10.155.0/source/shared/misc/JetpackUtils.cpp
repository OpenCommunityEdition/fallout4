#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

extern BGSDefaultObject JetpackThrustSoundDO_SC;
extern BGSDefaultObject ActionJetpackDO_SC;
extern BGSDefaultObject ActionPostJetpackDO_SC;

SettingT<GameSettingCollection> fJetpackThrustInital("fJetpackThrustInitial", 350.0f);
SettingT<GameSettingCollection> fJetpackThrustSustained("fJetpackThrustSustained", 85.0f);
SettingT<GameSettingCollection> fJetpackDrainIntial("fJetpackDrainInital", 45.0f);
SettingT<GameSettingCollection> fJetpackDrainSustained("fJetpackDrainSustained", 16.0f);
SettingT<GameSettingCollection> fJetpackTimeToSustained("fJetpackTimeToSustained", 0.6f);
SettingT<GameSettingCollection> fJetpackMinFuelRequired("fJetpackMinFuelRequired", 3.0f);
SettingT<GameSettingCollection> bJetpackInitialThrustOnlyOnTakeoff("bJetpackInitialThrustOnlyOnTakeoff", true);

namespace JetpackUtils {

BGSSoundDescriptorForm *GetJetpackThrustSound() {
    return static_cast<BGSSoundDescriptorForm *>(JetpackThrustSoundDO_SC.QForm());
}

BGSAction *GetActionJetpack() {
    if (ActionJetpackDO_SC.QForm() && ActionJetpackDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionJetpackDO_SC.QForm());
    return 0;
}

BGSAction *GetActionPostJetpack() {
    if (ActionPostJetpackDO_SC.QForm() && ActionPostJetpackDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionPostJetpackDO_SC.QForm());
    return 0;
}

}  // namespace JetpackUtils
