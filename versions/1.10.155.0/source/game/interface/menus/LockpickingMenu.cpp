#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/lockpickingmenu.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

extern TESObjectMISC *pLockpick;
extern NiPointer<PlayerCharacter> pPlayer;
namespace LocksPicked { namespace { BSTEventSource<Event> &QEventSource(); } }

SettingT<INISettingCollection> fPickRotationSpeed("fPickRotationSpeed:Interface", 400.0f);
SettingT<INISettingCollection> fPickMouseRotationSpeed("fPickMouseRotationSpeed:Interface", 15.0f);
SettingT<GameSettingCollection> fPickMaxAngle("fPickMaxAngle", 90.0f);
SettingT<INISettingCollection> fLockRotationSpeed("fLockRotationSpeed:Interface", 80.0f);
SettingT<INISettingCollection> fLockMaxAngle("fLockMaxAngle:Interface", 90.0f);
SettingT<INISettingCollection> fLockPositionX("fLockPositionX:Interface", 0.0f);
SettingT<INISettingCollection> fLockPositionY("fLockPositionY:Interface", -10.0f);
SettingT<INISettingCollection> fLockPositionYWide("fLockPositionYWide:Interface", 70.0f);
SettingT<INISettingCollection> fLockPositionZ("fLockPositionZ:Interface", 1.0f);
SettingT<INISettingCollection> fLockCenterOffset("fLockCenterOffset:Interface", 1.3f);
SettingT<INISettingCollection> fLockRotCenterOffsetX("fLockRotCenterOffsetX:Interface", -0.2f);
SettingT<INISettingCollection> fLockRotCenterOffsetZ("fLockRotCenterOffsetZ:Interface", 1.4f);
SettingT<INISettingCollection> fUnlockDoorDelay("fUnlockDoorDelay:Interface", 1.5f);
SettingT<INISettingCollection> fLockpickMenuLightPosX("fLockpickMenuLightPosX:Interface", 30.0f);
SettingT<INISettingCollection> fLockpickMenuLightPosY("fLockpickMenuLightPosY:Interface", -25.0f);
SettingT<INISettingCollection> fLockpickMenuLightPosZ("fLockpickMenuLightPosZ:Interface", 100.0f);
SettingT<INISettingCollection> fLockpickMenuLightDiffuseX("fLockpickMenuLightDiffuseX:Interface", 0.95f);
SettingT<INISettingCollection> fLockpickMenuLightDiffuseY("fLockpickMenuLightDiffuseY:Interface", 0.984f);
SettingT<INISettingCollection> fLockpickMenuLightDiffuseZ("fLockpickMenuLightDiffuseZ:Interface", 0.9f);
SettingT<INISettingCollection> fLockpickMenuLightRadius("fLockpickMenuLightRadius:Interface", 480.0f);
SettingT<INISettingCollection> fLockpickingBrightness("fLockpickingBrightness:Interface", 2.5f);

namespace LocksPicked {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfLockPicked() {
    QEventSource().Notify(Event());
}

}  // namespace LocksPicked

unsigned int LockpickingMenu::GetNumLockpicks() {
    return pPlayer->GetInventoryObjectCount(pLockpick);
}
