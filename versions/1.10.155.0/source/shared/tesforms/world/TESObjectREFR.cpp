#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

SettingT<INISettingCollection> uiDefaultReferenceSoundFadeTimeMS("uiDefaultReferenceSoundFadeTimeMS:Audio", 1000u);
SettingT<INISettingCollection> uiParentedMarkerSoundFadeTimeMS("uiParentedMarkerSoundFadeTimeMS:Audio", 500u);

}  // namespace

SettingT<INISettingCollection> fPrimitiveAlphaActivator("fPrimitiveAlphaActivator:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaMultibound("fPrimitiveAlphaMultibound:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace("fPrimitiveAlphaAcousticSpace:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter("fPrimitiveAlphaSoundEmitter:Graphics", 1.0f);
SettingT<INISettingCollection> fPrimitiveAlphaOcclusion("fPrimitiveAlphaOcclusion:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaPortal("fPrimitiveAlphaPortal:Graphics", 0.25f);
SettingT<INISettingCollection> fPrimitiveAlphaRoom("fPrimitiveAlphaRoom:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaCollision("fPrimitiveAlphaCollision:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaCurrent("fPrimitiveAlphaCurrent:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaLight("fPrimitiveAlphaLight:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume("fPrimitiveAlphaLODClipVolume:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume("fPrimitiveAlphaDecalVolume:General", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaMultiplier("fPrimitiveAlphaMultiplier:General", 2.0f);
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);
SettingT<INISettingCollection> TESObjectREFR::bPrimitivesOn("bPrimitivesOn", false);
SettingT<INISettingCollection> fDefaultWaterfallCurrentVelocity("fDefaultWaterfallCurrentVelocity:HAVOK", 6.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotX("fDogmeatAttachWEAPRotX", 0.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotY("fDogmeatAttachWEAPRotY", 90.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotZ("fDogmeatAttachWEAPRotZ", 90.0f);
SettingT<GameSettingCollection> bDogmeatDropNonCarryItem("bDogmeatDropNonCarryItem", true);
SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);
