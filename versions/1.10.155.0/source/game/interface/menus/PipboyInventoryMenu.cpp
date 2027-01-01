#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/pipboyinventorymenu.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "game/interface/pipboymanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/tesobject.h"

namespace UIUtils { void PlayPipboySound(const char *); }
namespace { extern unsigned int CurrFilterIndex; }
namespace { extern int StoredSelections[7]; }
namespace InterfaceStrings { const BSFixedString &QInventoryMenu(); }
extern NiPointer<PlayerCharacter> pPlayer;

const BSFixedStringCS PipboyInventoryMenu::ScaleformInventoryRootObjectNameSC("InvItems");
const BSFixedStringCS PipboyInventoryMenu::ScaleformInvFilterNameSC("InvFilter");
const BSFixedStringCS PipboyInventoryMenu::ScaleformInvSelectedItemSC("InvSelectedItems");
const BSFixedStringCS PipboyInventoryMenu::ScaleformSortModeSC("SortMode");
const BSFixedStringCS PipboyInventoryMenu::ScaleformTextKeySC("text");
const BSFixedStringCS PipboyInventoryMenu::ScaleformFormIDKeySC("formID");
const BSFixedStringCS PipboyInventoryMenu::ScaleformNodeIDKeySC("nodeID");
const BSFixedStringCS PipboyInventoryMenu::ScaleformCountKeySC("count");
const BSFixedStringCS PipboyInventoryMenu::ScaleformEquipStateKeySC("equipState");
const BSFixedStringCS PipboyInventoryMenu::ScaleformFavoriteKeySC("favorite");
const BSFixedStringCS PipboyInventoryMenu::ScaleformTaggedForSearchKeySC("taggedForSearch");
const BSFixedStringCS PipboyInventoryMenu::ScaleformDifferenceKeySC("difference");
const BSFixedStringCS PipboyInventoryMenu::ScaleformDiffRatingKeySC("diffRating");
const BSFixedStringCS PipboyInventoryMenu::ScaleformDurationKeySC("duration");
const BSFixedStringCS PipboyInventoryMenu::ScaleformValueKeySC("value");
const BSFixedStringCS PipboyInventoryMenu::ScaleformPrecisionKeySC("precision");
const BSFixedStringCS PipboyInventoryMenu::ScaleformDamageTypeKeySC("damageType");
const BSFixedStringCS PipboyInventoryMenu::ScaleformFilterFlagKeySC("filterFlag");
const BSFixedStringCS PipboyInventoryMenu::ScaleformComponentsKeySC("components");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardWeightKeySC("$wt");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardValueKeySC("$val");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardAccuracyKeySC("$acc");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardRangeKeySC("$rng");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardRoFKeySC("$ROF");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardDamageKeySC("$dmg");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardRatioFormatSC("%u/%u");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardHealthKeySC("$health");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardHPKeySC("$HP");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardDefenseRatingKeySC("$dr");
const BSFixedStringCS PipboyInventoryMenu::ScaleformItemCardChargeKeySC("$charge");
const BSFixedStringCS PipboyInventoryMenu::ScaleformPaperdollKeySC("PaperdollSection");
const BSFixedStringCS PipboyInventoryMenu::ScaleformUnderwearKeySC("UnderwearType");
const BSFixedStringCS PipboyInventoryMenu::ScaleformInvComponentKeySC("InvComponents");
const BSFixedStringCS PipboyInventoryMenu::ScaleformComponentOwnersKeySC("componentOwners");
const BSFixedStringCS PipboyInventoryMenu::ScaleformComponentFormIDKeySC("formID");
const BSFixedStringCS PipboyInventoryMenu::ScaleformHolotapeKeySC("HolotapePlaying");
const BSFixedStringCS PipboyInventoryMenu::ScaleformHPGainKeySC("SelectedItemHPGain");
const BSFixedStringCS PipboyInventoryMenu::ScaleformShowAsPercentKeySC("showAsPercent");
const BSFixedStringCS PipboyInventoryMenu::ScaleformScaleWithDurationKeySC("scaleWithDuration");
const BSFixedStringCS PipboyInventoryMenu::ScaleformFavoriteItemsKeySC("FavoritesList");
const BSFixedStringCS PipboyInventoryMenu::ScaleformFavIconTypeKeySC("FavIconType");
const BSFixedStringCS PipboyInventoryMenu::ScaleformCanFavoriteKeySC("canFavorite");
const BSFixedStringCS PipboyInventoryMenu::ScaleformIsLegendaryKeySC("isLegendary");
const BSFixedStringCS PipboyInventoryMenu::ScaleformShowAsDescriptionKeySC("showAsDescription");
const BSFixedStringCS PipboyInventoryMenu::ScaleformAmmoTextKeySC("ammoText");
const BSFixedStringCS PipboyInventoryMenu::ScaleformAmmoCountKeySC("ammoCount");

PipboyInventoryMenu::PipboyInventoryMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : PipboySubMenu(arDataObj,
                                         arMenuObj) {}

void PipboyInventoryMenu::OnSelectItem(int aiSelectedIndex) {
    if (DoSelectItem(aiSelectedIndex) != 0) {
        PlayerControls::QInstance().DoAction(DO_ACTION_PIPBOY_SELECT, ActionInput::AP_TRY);
        UIUtils::PlayPipboySound("UIPipBoyOKPress");
    }
}

void PipboyInventoryMenu::ClearStoredSelections() {
    StoredSelections[0] = -1;
    StoredSelections[1] = -1;
    StoredSelections[2] = -1;
    StoredSelections[3] = -1;
    StoredSelections[4] = -1;
    StoredSelections[5] = -1;
    StoredSelections[6] = -1;
    CurrFilterIndex = 0;
}

void PipboyInventoryMenu::OnNewTab(unsigned int auiStoredTabs) {
    CurrFilterIndex = auiStoredTabs;
    UpdatePageFilter();
    SetItemSortingForTab();
    UpdateStoredSelections();
}

void PipboyInventoryMenu::DisableItem3D() {
    PipboyManager::QInstance().Q3DManager().DisableRendering(InterfaceStrings::QInventoryMenu());
}

void PipboyInventoryMenu::HandleInventoryUpdate() {
    if (pPlayer->GetCurrentAIProcess()->GetAll3DUpdateFlags() != 0) {
        pPlayer->GetCurrentAIProcess()->Set3DUpdateFlag(RESET_SCALE);
        pPlayer->GetCurrentAIProcess()->Update3dModel(pPlayer, true);
    }
}

void PipboyInventoryMenu::ToggleComponentFavorite(unsigned int aComponentID) {
    TESForm *pFormByNumericID = TESForm::GetFormByNumericID(aComponentID);
    if (pFormByNumericID && pFormByNumericID->GetFormTypeAsChar() == 8) {
        FavoritesManager::QInstance().ToggleComponentFavorite(static_cast<const TESBoundObject *>(pFormByNumericID));
        UIUtils::PlayPipboySound("UIPipBoyFavoriteMenuAssign");
    }
}

void PipboyInventoryMenu::EnableItem3D() {
    PipboyManager::QInstance().Q3DManager().EnableRendering(InterfaceStrings::QInventoryMenu());
}

void PipboyInventoryMenu::PlayHolotape(TESBoundObject *pobj) {
    if (pPlayer->QHolotape() == pobj) {
        if (pPlayer->IsHolotapePlaying(0)) {
            if (pobj == pPlayer->QHolotape()) {
                pPlayer->PauseHolotape(0);
            } else {
                pPlayer->StopHolotape(0);
                pPlayer->SetHolotape(0);
            }
        } else {
            PipboyManager::QInstance().PlayPipboyLoadHolotapeAnim(static_cast<BGSNote *>(pobj), true);
        }
    } else {
        if (pPlayer->QHolotape()) {
            pPlayer->PlayHoloTapeSound(false);
            pPlayer->StopHolotape(0);
        }
        PipboyManager::QInstance().PlayPipboyLoadHolotapeAnim(static_cast<BGSNote *>(pobj), false);
        pPlayer->SetHolotape(static_cast<BGSNote *>(pobj));
    }
}
