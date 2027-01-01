#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudquickcontainer.h"

SettingT<INISettingCollection> bAutoSizeQuickContainer("bAutoSizeQuickContainer:Interface", false);

HUDQuickContainer::HUDQuickContainer(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QActivatePromptModesA()),
      ListHeaderAndBracket_mc(GetMember("ListHeaderAndBracket_mc")),
      BracketPairHolder_mc(GetMemberObjectByPath("ListHeaderAndBracket_mc.BracketPairHolder_mc")), ListItems_mc(GetMember("ListItems_mc")),
      ButtonHintbar_mc(GetMember("ButtonHintBar_mc")), ItemDataA(GetMember("ItemDataA")), AButton(GetMember("AButton")),
      XButton(GetMember("XButton")), YButton(GetMember("YButton")) {
    ShaderFXObjectsA.Add(&ListHeaderAndBracket_mc);
    ShaderFXObjectsA.Add(&BracketPairHolder_mc);
    ShaderFXObjectsA.Add(&ListItems_mc);
    ShaderFXObjectsA.Add(&ButtonHintbar_mc);

    Scaleform::GFx::Movie &rparentMovie = GetParentMovie();
    for (unsigned int i = 0; i < 5; ++i) {
        Scaleform::GFx::Value gfxNewValue;
        rparentMovie.CreateObject(&gfxNewValue, "QuickContainerItemData", nullptr, 0);
        ItemDataPoolA.Add(gfxNewValue);
    }

    RefreshRolloverIconsFromMappings();
}

HUDQuickContainer::~HUDQuickContainer() {
}
