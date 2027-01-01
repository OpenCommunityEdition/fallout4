#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"

extern BGSDefaultObject StimpakObject;
extern BGSDefaultObject RepairKitObject;

SettingT<GameSettingCollection> sSexMale("sSexMale", "male");
SettingT<GameSettingCollection> sSexFemale("sSexFemale", "female");
SettingT<GameSettingCollection> sSexMalePossessive("sSexMalePossessive", "his");
SettingT<GameSettingCollection> sSexFemalePossessive("sSexFemalePossessive", "her");
SettingT<GameSettingCollection> sSexMalePronoun("sSexMalePronoun", "he");
SettingT<GameSettingCollection> sSexFemalePronoun("sSexFemalePronoun", "she");
SettingT<GameSettingCollection> sCursorFilename("sCursorFilename", "Interface\\Icons\\Misc\\cursor.dds");
SettingT<GameSettingCollection> sSpace("sSpace", " ");
SettingT<GameSettingCollection> sOk("sOk", "OK");
SettingT<GameSettingCollection> sYes("sYes", "Yes");
SettingT<GameSettingCollection> sNo("sNo", "No");
SettingT<GameSettingCollection> sCancel("sCancel", "Cancel");
SettingT<GameSettingCollection> sAccept("sAccept", "Accept");
SettingT<GameSettingCollection> sNext("sNext", "Next");
SettingT<GameSettingCollection> sBack("sBack", "Back");
SettingT<GameSettingCollection> sFor("sFor", "for");
SettingT<GameSettingCollection> sTo("sTo", "To");
SettingT<GameSettingCollection> sGold("sGold", "gold");
SettingT<GameSettingCollection> sYour("sYour", "Your");
SettingT<GameSettingCollection> sSmall("sSmall", "Small");
SettingT<GameSettingCollection> sMedium("sMedium", "Medium");
SettingT<GameSettingCollection> sLarge("sLarge", "Large");
SettingT<GameSettingCollection> sChoose("sChoose", "Choose");
SettingT<GameSettingCollection> sDone("sDone", "Done");
SettingT<GameSettingCollection> sNone("sNone", "None");
SettingT<GameSettingCollection> sReturn("sReturn", "Return");
SettingT<GameSettingCollection> sOn("sOn", "ON");
SettingT<GameSettingCollection> sOff("sOff", "OFF");
SettingT<GameSettingCollection> sAddItemtoInventory("sAddItemtoInventory", "Added");
SettingT<GameSettingCollection> sAddItemtoSpellList("sAddItemtoSpellList", "added");
SettingT<GameSettingCollection> sRemoveItemfromInventory("sRemoveItemfromInventory", "Removed");
SettingT<GameSettingCollection> sEquipItemOnPlayer("sEquipItemOnPlayer", "was equipped.");
SettingT<GameSettingCollection> sScrollEquipped("sScrollEquipped", " equipped.");
SettingT<GameSettingCollection> sUnequipItemOnPlayer("sUnequipItemOnPlayer", "was unequipped");
SettingT<GameSettingCollection> sQuestAdded("sQuestAddedText", "Quest added");
SettingT<GameSettingCollection> sQuestCompleted("sQuestCompletedText", "Quest completed");
SettingT<GameSettingCollection> sQuestUpdated("sQuestUpdatedText", "Quest updated");
SettingT<GameSettingCollection> sQuestFailed("sQuestFailed", "Quest FAILED");
SettingT<GameSettingCollection> sMiscQuestName("sMiscQuestName", "Miscellaneous");
SettingT<GameSettingCollection> sMiscQuestDescription("sMiscQuestDescription", "Miscellaneous quests!");
SettingT<GameSettingCollection> sQuestTitle("sQuestTitle", "QUESTS");
SettingT<GameSettingCollection> sContinue("sContinue", "Continue");
SettingT<GameSettingCollection> sMissingName("sMissingName", "[Missing Name]");
SettingT<GameSettingCollection> sMissingImage("sMissingImage", "Data\\Textures\\Interface\\Shared\\missing_image.dds");
SettingT<GameSettingCollection> sDefaultMessage("sDefaultMessage", "DEFAULT MESSAGE TEXT");
SettingT<GameSettingCollection> sLow("sLow", "Low");
SettingT<GameSettingCollection> sHigh("sHigh", "High");
SettingT<GameSettingCollection> sExit("sExit", "Exit");
SettingT<GameSettingCollection> sRemoteActivation("sRemoteActivation", "This object is activated from somewhere else.");
SettingT<GameSettingCollection> sFailedActivation("sFailedActivation", "This object cannot be activated right now.");
SettingT<GameSettingCollection> sObjectInUse("sObjectInUse", "This object is already in use by someone else.");
SettingT<GameSettingCollection> sPADisallowed("sPADisallowed", "You can't do that while in Power Armor.");
SettingT<GameSettingCollection> sEnterName("sEnterName", "Enter character name.");
SettingT<GameSettingCollection> sNoAmmo("sNoAmmo", "Missing required ammo.");
SettingT<GameSettingCollection> sEnterNameGeneric("sEnterNameGeneric", "Enter name.");
SettingT<GameSettingCollection> sHolotape("sHolotape", "Holotape");
SettingT<GameSettingCollection> sEmpty("sEmpty", "Empty");
SettingT<GameSettingCollection> sInvestConfirm("sInvestConfirm", "Invest %u caps?");
SettingT<GameSettingCollection> sContainerActivate("sContainerActivate", "[$OWNER]'s [$CONTAINER]");
SettingT<GameSettingCollection> sPARequired("sPARequred", "You must be in Power Armor to use this.");
SettingT<GameSettingCollection> sCantExitPowerArmor("sCantExitPowerArmor", "You can't exit your armor here.");
SettingT<GameSettingCollection> uSPECIALPoints("uSPECIALPoints", 35u);
SettingT<GameSettingCollection> sNotEnoughVendorGold("sNotEnoughVendorGold", "Transaction value: %d gold.\nVendor only has %d gold.");
SettingT<GameSettingCollection> sItemTooHeavy("sItemTooHeavy", "The item is too heavy to carry.");
SettingT<GameSettingCollection> sItemTooExpensive("sItemTooExpensive", "You don't have enough gold.");
SettingT<GameSettingCollection> fMinBuyMult("fMinBuyMult", 1.0f);
SettingT<GameSettingCollection> fMaxSellMult("fMaxSellMult", 1.0f);
SettingT<GameSettingCollection> sInvestedInStore("sInvestedInStore", "You've invested in this store.");
SettingT<GameSettingCollection> fLoadingWheelScale("fLoadingWheelScale", 2.0f);
SettingT<GameSettingCollection> sCurrentObjective("sCurrentObjective", "CURRENT OBJECTIVE");
SettingT<GameSettingCollection> sLevelProgress("sLevelProgress", "Level Progress");
SettingT<GameSettingCollection> sVDSGPlate("sVDSGPlate", "VDSG Plate");
SettingT<GameSettingCollection> sNumberAbbrev("sNumberAbbrev", "No.");
SettingT<GameSettingCollection> sAddedNote("sAddedNote", "Note Added: %s");
SettingT<GameSettingCollection> sContainerStealChance("sContainerStealChance", "TO STEAL");
SettingT<GameSettingCollection> sContainerPlaceChance("sContainerPlaceChance", "TO PLACE");
SettingT<GameSettingCollection> sContainerItemsTitle("sContainerItemsTitle", "Inventory");
SettingT<GameSettingCollection> sSortMethod("sSortMethod", "Sort");
SettingT<GameSettingCollection> sName("sName", "Name");
SettingT<GameSettingCollection> sQuantity("sQuantity", "Quantity");
SettingT<GameSettingCollection> sHealth("sHealth", "HP");
SettingT<GameSettingCollection> sWeight("sWeight", "Weight");
SettingT<GameSettingCollection> sValue("sValue", "Value");
SettingT<GameSettingCollection> sTakeAll("sTakeAll", "Take All");
SettingT<GameSettingCollection> sSelect("sSelect", "Select");
SettingT<GameSettingCollection> sActiveExplosiveDescription("sActiveExplosiveDescription", "Live");
SettingT<GameSettingCollection> sAlreadyPlacedMine("sAlreadyPlacedMine", "An active mine has already been placed on this enemy.");
SettingT<GameSettingCollection> sJunk("sJunk", "Junk");
SettingT<GameSettingCollection> sPickpocketFail("sPickpocketFail", "You've been caught pickpocketing.");
SettingT<GameSettingCollection> sTeammateOverencumbered("sTeammateOverencumbered", "can't carry any more.");
SettingT<GameSettingCollection> sTeammateCantTakeOutfit("sTeammateCantTakeOutfit", "You can't take your teammate's starting armor.");
SettingT<GameSettingCollection> sTeammateCantGiveOutfit("sTeammateCantGiveOutfit", "Your teammate already owns that armor.");
SettingT<GameSettingCollection> sAllItems("sAllItems", "ALL");
SettingT<GameSettingCollection> sWeapons("sWeapons", "WEAPONS");
SettingT<GameSettingCollection> sApparel("sApparel", "APPAREL");
SettingT<GameSettingCollection> sFood("sFood", "FOOD");
SettingT<GameSettingCollection> sPotions("sPotions", "POTIONS");
SettingT<GameSettingCollection> sIngredients("sIngredients", "INGREDIENTS");
SettingT<GameSettingCollection> sScrolls("sScrolls", "SCROLLS");
SettingT<GameSettingCollection> sMisc("sMisc", "MISC");
SettingT<GameSettingCollection> sBooks("sBooks", "BOOKS");
SettingT<GameSettingCollection> sKeys("sKeys", "KEYS");
SettingT<GameSettingCollection> sFavorites("sFavorites", "FAVORITES");
SettingT<GameSettingCollection> sAlteration("sAlteration", "ALTERATION");
SettingT<GameSettingCollection> sIllusion("sIllusion", "ILLUSION");
SettingT<GameSettingCollection> sDestruction("sDestruction", "DESTRUCTION");
SettingT<GameSettingCollection> sConjuration("sConjuration", "CONJURATION");
SettingT<GameSettingCollection> sRestoration("sRestoration", "RESTORATION");
SettingT<GameSettingCollection> sPowers("sPowers", "POWERS");
SettingT<GameSettingCollection> sShouts("sShouts", "SHOUTS");
SettingT<GameSettingCollection> sActiveEffects("sActiveEffects", "ACTIVE EFFECTS");
SettingT<GameSettingCollection> sCreatedPotionNamePrefix("sCreatedPotionNamePrefix", "Potion of ");
SettingT<GameSettingCollection> sCreatedPoisonNamePrefix("sCreatedPoisonNamePrefix", "Poison of ");
SettingT<GameSettingCollection> fDialogZoomInSeconds("fDialogZoomInSeconds", 1.5f);
SettingT<GameSettingCollection> fDialogZoomOutSeconds("fDialogZoomOutSeconds", 0.5f);
SettingT<GameSettingCollection> fDialogSpeechDelaySeconds("fDialogSpeechDelaySeconds", 2.0f);
SettingT<GameSettingCollection> fDialogFocalDepthRange("fDialogFocalDepthRange", 300.0f);
SettingT<GameSettingCollection> fDialogFocalDepthStrength("fDialogFocalDepthStrength", 0.65f);
SettingT<GameSettingCollection> sDialogResponsePositive("sDialogResponsePositive", "Positive");
SettingT<GameSettingCollection> sDialogResponseNegative("sDialogResponseNegative", "Negative");
SettingT<GameSettingCollection> sDialogResponseNeutral("sDialogResponseNeutral", "Neutral");
SettingT<GameSettingCollection> sDialogResponseQuestion("sDialogResponseQuestion", "Question");
SettingT<GameSettingCollection> sSpeechChallengeFailed("sSpeechChallengeFailed", "Persuasion Attempt Failed");
SettingT<GameSettingCollection> sCantFavoriteItem("sCantFavoriteItem", "You cannot favorite that item.");
SettingT<GameSettingCollection> sFullHealth("sFullHealth", "You are already at full health.");
SettingT<GameSettingCollection> fSubtitleSpeechDelay("fSubtitleSpeechDelay", 1.5f);
SettingT<GameSettingCollection> sBleedingOutMessage("sBleedingOutMessage", "You are bleeding out!");
SettingT<GameSettingCollection> fFloatQuestMarkerMinDistance("fFloatQuestMarkerMinDistance", 1000.0f);
SettingT<GameSettingCollection> fFloatQuestMarkerMaxDistance("fFloatQuestMarkerMaxDistance", 2000.0f);
SettingT<GameSettingCollection> fFloatQuestMarkerFloatHeight("fFloatQuestMarkerFloatHeight", 20.0f);
SettingT<GameSettingCollection> sHarvest("sHarvest", "Harvest");
SettingT<GameSettingCollection> sUnlock("sUnlock", "Unlock");
SettingT<GameSettingCollection> sOpen("sOpen", "Open");
SettingT<GameSettingCollection> sClose("sClose", "Close");
SettingT<GameSettingCollection> sRead("sRead", "Read");
SettingT<GameSettingCollection> sActivate("sActivate", "Activate");
SettingT<GameSettingCollection> sTake("sTake", "Take");
SettingT<GameSettingCollection> sUse("sUse", "Use");
SettingT<GameSettingCollection> sFurnitureSleep("sFurnitureSleep", "Sleep");
SettingT<GameSettingCollection> sSit("sSit", "Sit");
SettingT<GameSettingCollection> sTalk("sTalk", "Talk");
SettingT<GameSettingCollection> sSearch("sSearch", "Search");
SettingT<GameSettingCollection> sRide("sRide", "Ride");
SettingT<GameSettingCollection> sAttack("sAttack", "Attack");
SettingT<GameSettingCollection> sOwned("sOwned", "Owned");
SettingT<GameSettingCollection> sWaitHere("sWaitHere", "Wait Here");
SettingT<GameSettingCollection> sStealFrom("sStealFrom", "Steal from");
SettingT<GameSettingCollection> sDisarm("sDisram", "Disarm");
SettingT<GameSettingCollection> sPlayerDisarmedMessage("sPlayerDisarmedMessage", "You have been disarmed!");
SettingT<GameSettingCollection> iLevelUpReminder("iLevelUpReminder", 300000);
SettingT<GameSettingCollection> sLevelUpAvailable("sLevelUpAvailable", "Open the Perks menu to level up.");
SettingT<GameSettingCollection> iQuestUpdateTime("iQuestUpdateTime", 2000);
SettingT<GameSettingCollection> iFeaturedItemVaultboyWaitTime("iFeaturedItemVaultboyWaitTime", 500);
SettingT<GameSettingCollection> iFeaturedItemVaultboyDisplayTime("iFeaturedItemVaultboyDisplayTime", 4000);
SettingT<GameSettingCollection> iFeaturedItemMessageWaitTime("iFeaturedItemMessageWaitTime", 1500);
SettingT<GameSettingCollection> sHUDDamage("sHUDDamage", "DAMAGE");
SettingT<GameSettingCollection> sHUDArmorRating("sHUDArmorRating", "ARMOR RATING");
SettingT<GameSettingCollection> sHUDStarted("sHUDStarted", "Started");
SettingT<GameSettingCollection> sHUDCompleted("sHUDCompleted", "Completed");
SettingT<GameSettingCollection> sHUDFailed("sHUDFailed", "Failed");
SettingT<GameSettingCollection> sHUDFailed_UpperCase("sHUDFailed_UpperCase", "FAILED");
SettingT<GameSettingCollection> sOr("sOr", "OR");
SettingT<GameSettingCollection> sHUDXP("sHUDXP", "XP");
SettingT<GameSettingCollection> sHUDLevelUp("sHUDLevelUp", "LEVEL UP!");
SettingT<GameSettingCollection> sHUDDrink("sHUDDrink", "WATER\nDRINK");
SettingT<GameSettingCollection> sHUDCommandDrink("sHUDCommandDrink", "Drink Water");
SettingT<GameSettingCollection> sHUDCommandCall("sHUDCommandCall", "Command");
SettingT<GameSettingCollection> sHUDCommandStay("sHUDCommandStay", "Stay");
SettingT<GameSettingCollection> sHUDCommandFollow("sHUDCommandFollow", "Follow");
SettingT<GameSettingCollection> sHUDCommandInspect("sHUDCommandInspect", "Inspect");
SettingT<GameSettingCollection> sHUDCommandInspectChair("sHUDCommandInspectChair", "Sit");
SettingT<GameSettingCollection> sHUDCommandAttack("sHUDCommandAttack", "Attack");
SettingT<GameSettingCollection> sHUDCommandRetrieve("sHUDCommandRetrieve", "Get");
SettingT<GameSettingCollection> sHUDCommandMove("sHUDCommandMove", "Go");
SettingT<GameSettingCollection> sHUDCommandHeal("sHUDCommandHeal", "Stimpak");
SettingT<GameSettingCollection> sHUDCommandAssign("sHUDCommandAssign", "Assign");
SettingT<GameSettingCollection> sHUDCommandRide("sHUDCommandRide", "Ride");
SettingT<GameSettingCollection> sHUDCommandEnter("sHUDCommandEnter", "Enter");
SettingT<GameSettingCollection> sHUDRads("sHUDRads", "RADS");
SettingT<GameSettingCollection> sPerkAdded("sPerkAdded", "%s Added");
SettingT<GameSettingCollection> sRadSoundTierThresholds("sRadSoundTierThresholds", "1,5,10,17,25,35");
SettingT<GameSettingCollection> sPANoPowerExitPrompt("sPANoPowerExitPrompt", "No Power. Hold [Activate] to Exit.");
SettingT<GameSettingCollection> iHUDEnemyHealthSkullIconLevelDifference("iHUDEnemyHealthSkullIconLevelDifference", 10);
SettingT<GameSettingCollection> uPerkVaultBoyCooldownTimeMS("uPerkVaultBoyCooldownTimeMS:Interface", 1000u);
SettingT<GameSettingCollection> iObjectivesWaitTime("iObjectivesWaitTime:Interface", 250);
SettingT<GameSettingCollection> iQuestWaitTime("iQuestWaitTime:Interface", 1000);
SettingT<GameSettingCollection> sConfirmContainerTakeAll("sConfirmContainerTakeAll", "Are you sure you want to take all?");
SettingT<GameSettingCollection> sFatigueWarningString("sFatigueWarningString", "+FATIGUE");

SettingT<GameSettingCollection> sConfirmDeleteContent("sConfirmDeleteContent",
    "Are you sure you want to delete this DLC? Game data will be reset.");

SettingT<GameSettingCollection> fQuestCinematicCharacterFadeIn("fQuestCinematicCharacterFadeIn", 2.0f);
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeOut("fQuestCinematicCharacterFadeOut", 2.0f);
SettingT<GameSettingCollection> fQuestCinematicCharacterRemain("fQuestCinematicCharacterRemain", 4.0f);
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeInDelay("fQuestCinematicCharacterFadeInDelay", 0.1f);
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeIn("fQuestCinematicObjectiveFadeIn", 0.5f);
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeOut("fQuestCinematicObjectiveFadeOut", 0.5f);
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeInDelay("fQuestCinematicObjectiveFadeInDelay", 1.0f);
SettingT<GameSettingCollection> fQuestCinematicObjectiveScrollTime("fQuestCinematicObjectiveScrollTime", 0.5f);
SettingT<GameSettingCollection> fQuestCinematicObjectivePauseTime("fQuestCinematicObjectivePauseTime", 3.0f);
SettingT<GameSettingCollection> iQuestReminderPipboyDisabledTime("iQuestReminderPipboyDisabledTime", 30);
SettingT<GameSettingCollection> fSneakNoticeMin("fSneakNoticeMin", -20.0f);
SettingT<GameSettingCollection> sSneakHidden("sSneakHidden", "HIDDEN");
SettingT<GameSettingCollection> sSneakDetected("sSneakDetected", "DETECTED");
SettingT<GameSettingCollection> sSneakCaution("sSneakCaution", "CAUTION");
SettingT<GameSettingCollection> sSneakDanger("sSneakDanger", "DANGER");
SettingT<GameSettingCollection> sInaccessible("sInaccessible", "[INACCESSIBLE]");
SettingT<GameSettingCollection> sBroken("sBroken", "[Locked - Broken]");
SettingT<GameSettingCollection> fHUDCompassLocationMaxDist("fHUDCompassLocationMaxDist", 8000.0f);
SettingT<GameSettingCollection> iMapMarkerRevealDistance("iMapMarkerRevealDistance", 1000);
SettingT<GameSettingCollection> iMapMarkerFullAlphaDistance("iMapMarkerFullAlphaDistance", 100);
SettingT<GameSettingCollection> iMapMarkerFadeStartDistance("iMapMarkerFadeStartDistance", 7500);
SettingT<GameSettingCollection> fPerceptionCompassBase("fPerceptionCompassBase", 768.0f);
SettingT<GameSettingCollection> fPerceptionCompassMult("fPerceptionCompassMult", 128.0f);
SettingT<GameSettingCollection> fMapMarkerMinFadeAlpha("fMapMarkerMinFadeAlpha", 40.0f);
SettingT<GameSettingCollection> fQuestMarkerMinFadeAlpha("fQuestMarkerMinFadeAlpha", 90.0f);
SettingT<GameSettingCollection> fQuestMarkerMinPercentSize("fQuestMarkerMinPercentSize", 67.0f);
SettingT<GameSettingCollection> fQuestMarkerMaxPercentSize("fMapQuestMarkerMaxPercentSize", 100.0f);
SettingT<GameSettingCollection> fQuestMarkerFullSizeDistance("fQuestMarkerFullSizeDistance", 100.0f);
SettingT<GameSettingCollection> fQuestMarkerMinSizeDistance("fQuestMarkerMinSizeDistance", 150.0f);
SettingT<GameSettingCollection> fMapMarkerMinPercentSize("fMapMarkerMinPercentSize", 90.0f);
SettingT<GameSettingCollection> fMapMarkerMaxPercentSize("fMapMarkerMaxPercentSize", 130.0f);
SettingT<GameSettingCollection> fDoorMarkerDisplayHeight("fDoorMarkerDisplayHeight:Interface", 64.0f);
SettingT<GameSettingCollection> fDoorMarkerHeightDiffLimit("fDoorMarkerHeightDiffLimit:Interface", 1024.0f);
SettingT<GameSettingCollection> fQuestMarkerZDiffThreshold("fQuestMarkerZDiffThreshold:Interface", 250.0f);
SettingT<GameSettingCollection> fArbUnits("fArbUnits", 100.0f);
SettingT<GameSettingCollection> fPotentialVassalDistance("fPotentialVassalDistance", 50000.0f);
SettingT<GameSettingCollection> fSurvivalCompassLocationMaxDist("fSurvivalCompassLocationMaxDist", 5000.0f);
SettingT<GameSettingCollection> fSurvivalPerceptionCompassBase("fSurvivalPerceptionCompassBase", 0.0f);
SettingT<GameSettingCollection> fSurvivalPerceptionCompassMult("fSurvivalPerceptionCompassMult", 0.0f);
SettingT<GameSettingCollection> bEnableConsoleMenuDuringSurvival("bEnableConsoleMenuDuringSurvival", false);
SettingT<GameSettingCollection> sPrevious("sPrevious", "Previous");
SettingT<GameSettingCollection> sDisableHelp("sDisableHelp", "Disable Help");
SettingT<GameSettingCollection> sEnableHelp("sEnableHelp", "Enable Help");
SettingT<GameSettingCollection> sVDSGManual("sVDSGManual", "VDSG MANUAL");
SettingT<GameSettingCollection> sPipboyUnavailable("sPipboyUnavailable", "The Pip-Boy is unavailable.");
SettingT<GameSettingCollection> iPipboyTabVariationChance("iPipboyTabVariationChance", 5);
SettingT<GameSettingCollection> iPipboyCategoryVariationChance("iPipboyCategoryVariationChance", 5);
SettingT<GameSettingCollection> fPipboyRotationInputScalar("fPipboyRoationInputScalar", 2.5f);
SettingT<GameSettingCollection> sInventoryPlayerWeight("sInventoryPlayerWeight", "Weight");
SettingT<GameSettingCollection> sInventoryPlayerDamage("sInventoryPlayerDamage", "Damage");
SettingT<GameSettingCollection> sInventoryPlayerArmor("sInventoryPlayerArmor", "DR");
SettingT<GameSettingCollection> sInventoryPlayerMoney("sInventoryPlayerMoney", "Caps");
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularLabel("sInventoryPlayerMoneySingularLabel", "cap");
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularList("sInventoryPlayerMoneySingularList", "Bottle Cap");
SettingT<GameSettingCollection> sStatsPlayerHealth("sStatsPlayerHealth", "HP");
SettingT<GameSettingCollection> sStatsPlayerAP("sStatsPlayerAP", "AP");
SettingT<GameSettingCollection> sStatsPlayerLevel("sStatsPlayerLevel", "Level");
SettingT<GameSettingCollection> sStatsPlayerXP("sStatsPlayerXP", "XP");
SettingT<GameSettingCollection> sEffectsListDisplaySecs("sEffectsListDisplaySecs", "secs");
SettingT<GameSettingCollection> sEffectsListDisplaySecsShort("sEffectsListDisplaySecsShort", "s");
SettingT<GameSettingCollection> sEffectsListDisplayMins("sEffectsListDisplayMins", "mins");
SettingT<GameSettingCollection> sEffectsListDisplayHours("sEffectsListDisplayHours", "hours");
SettingT<GameSettingCollection> sEffectsListDisplaySec("sEffectsListDisplaySec", "sec");
SettingT<GameSettingCollection> sEffectsListDisplayMin("sEffectsListDisplayMin", "min");
SettingT<GameSettingCollection> sEffectsListDisplayHour("sEffectsListDisplayHour", "hour");
SettingT<GameSettingCollection> iInventoryAskQuantityAt("iInventoryAskQuantityAt", 5);
SettingT<GameSettingCollection> sDiscoveredIngredientEffectEating("sDiscoveredIngredientEffectEating", "%s discovered from %s");
SettingT<GameSettingCollection> sItemCardMax("sItemCardMax", "Max %s");
SettingT<GameSettingCollection> sItemCardAR("sItemCardAR", "dr");
SettingT<GameSettingCollection> sItemCardCND("sItemCardCND", "cnd");
SettingT<GameSettingCollection> sItemCardDR("sItemCardDR", "dr");
SettingT<GameSettingCollection> sItemCardDMG("sItemCardDMG", "dmg");
SettingT<GameSettingCollection> sItemCardStolen("sItemCardStolen", "stolen");
SettingT<GameSettingCollection> sItemCardVAL("sItemCardVAL", "val");
SettingT<GameSettingCollection> sItemCardWT("sItemCardWT", "wt");
SettingT<GameSettingCollection> sItemCardAMMO("sItemCardAMMO", "ammo");
SettingT<GameSettingCollection> sItemCardACC("sItemCardACC", "acc");
SettingT<GameSettingCollection> sItemCardRNG("sItemCardRNG", "rng");
SettingT<GameSettingCollection> sItemCardROF("sItemCardROF", "ROF");
SettingT<GameSettingCollection> sItemCardCharge("sItemCardCharge", "charge");
SettingT<GameSettingCollection> sItemCardCarryWt("sItemCardCarryWt", "Carry Weight");
SettingT<GameSettingCollection> sSkillIncreased("sSkillIncreased", "%s Increased to %i");
SettingT<GameSettingCollection> sRequirementsText("sRequirementsText", "Requires: ");
SettingT<GameSettingCollection> sRequirementsNone("sRequirementsNone", "none");
SettingT<GameSettingCollection> sNextRankAvailableText("sNextRankAvailableText", "NEXT RANK AVAILABLE!");
SettingT<GameSettingCollection> sRanksText("sRanksText", "Ranks");
SettingT<GameSettingCollection> sLevelAbbrev("sLevelAbbrev", "Level");
SettingT<GameSettingCollection> sConfirmAttribute("sConfirmAttribute", "Increase %s?");
SettingT<GameSettingCollection> sLevelUpPromptText("sLevelUpPromptText", "Hold [Pipboy] to open Perks menu.");
SettingT<GameSettingCollection> sPlayerSetMarkerName("sPlayerSetMarkerName", "Custom Destination");
SettingT<GameSettingCollection> sMapMarkerAdded("sMapMarkerAdded", "Map marker added.");
SettingT<GameSettingCollection> sCurrentLocation("sCurrentLocation", "Current Location");
SettingT<GameSettingCollection> sCleared("sCleared", "Cleared");
SettingT<GameSettingCollection> sRSMConfirm("sRSMConfirm", "Are you sure you want to be this character?");
SettingT<GameSettingCollection> sRSMConfirmDestruction("sRSMConfirmDestruction", "Change preset and lose your changes?");
SettingT<GameSettingCollection> sRSMNameWarning("sRSMNameWarning", "Rename character.");
SettingT<GameSettingCollection> sRSMSex("sRSMSex", "Sex");
SettingT<GameSettingCollection> sRSMWeight("sRSMWeight", "Weight");
SettingT<GameSettingCollection> sRSMAge("sRSMAge", "Age");
SettingT<GameSettingCollection> sRSMHeadPresets("sRSMHeadPresets", "Presets");
SettingT<GameSettingCollection> sRSMTone("sRSMTone", "Skin Tone");
SettingT<GameSettingCollection> sRSMNoseTypes("sRSMNoseTypes", "Nose Type");
SettingT<GameSettingCollection> sRSMEyeTypes("sRSMEyeTypes", "Eye Shape");
SettingT<GameSettingCollection> sRSMEyeColor("sRSMEyeColor", "Eye Color");
SettingT<GameSettingCollection> sRSMBrowTypes("sRSMBrowTypes", "Brow Type");
SettingT<GameSettingCollection> sRSMMouthTypes("sRSMMouthTypes", "Mouth Shape");
SettingT<GameSettingCollection> sRSMHairPresets("sRSMHairPresets", "Hair");
SettingT<GameSettingCollection> sRSMHairColorPresets("sRSMHairColorPresets", "Hair Color");
SettingT<GameSettingCollection> sRSMFacialHairPresets("sRSMFacialHairPresets", "Facial Hair");
SettingT<GameSettingCollection> sRSMFacialHairColorPresets("sRSMFacialHairColorPresets", "Facial Hair Color");
SettingT<GameSettingCollection> sRSMScars("sRSMScars", "Scars");
SettingT<GameSettingCollection> sRSMPaint("sRSMPaint", "War Paint");
SettingT<GameSettingCollection> sRSMPaintColor("sRSMPaintColor", "War Paint Color");
SettingT<GameSettingCollection> sRSMComplexion("sRSMComplexion", "Complexion");
SettingT<GameSettingCollection> sRSMComplexionColor("sRSMComplexionColor", "Complexion Color");
SettingT<GameSettingCollection> sRSMDirt("sRSMDirt", "Dirt");
SettingT<GameSettingCollection> sRSMDirtColor("sRSMDirtColor", "Dirt Color");
SettingT<GameSettingCollection> sRSMNoseLength("sRSMNoseLength", "Nose Length");
SettingT<GameSettingCollection> sRSMNoseHeight("sRSMNoseHeight", "Nose Height");
SettingT<GameSettingCollection> sRSMJawWidth("sRSMJawWidth", "Jaw Width");
SettingT<GameSettingCollection> sRSMJawHeight("sRSMJawHeight", "Jaw Height");
SettingT<GameSettingCollection> sRSMJawForward("sRSMJawForward", "Jaw Forward");
SettingT<GameSettingCollection> sRSMCheekboneHeight("sRSMCheekboneHeight", "Cheekbone Height");
SettingT<GameSettingCollection> sRSMCheekboneWidth("sRSMCheekboneWidth", "Cheekbone Width");
SettingT<GameSettingCollection> sRSMEyeWidth("sRSMEyeWidth", "Eye Width");
SettingT<GameSettingCollection> sRSMEyeHeight("sRSMEyeHeight", "Eye Height");
SettingT<GameSettingCollection> sRSMBrowHeight("sRSMBrowHeight", "Brow Height");
SettingT<GameSettingCollection> sRSMBrowWidth("sRSMBrowWidth", "Brow Width");
SettingT<GameSettingCollection> sRSMBrowForward("sRSMBrowForward", "Brow Forward");
SettingT<GameSettingCollection> sRSMMouthHeight("sRSMMouthHeight", "Mouth Height");
SettingT<GameSettingCollection> sRSMMouthForward("sRSMMouthForward", "Mouth Forward");
SettingT<GameSettingCollection> sRSMChinWidth("sRSMChinWidth", "Chin Width");
SettingT<GameSettingCollection> sRSMChinLength("sRSMChinLength", "Chin Length");
SettingT<GameSettingCollection> sRSMChinForward("sRSMChinForward", "Chin Forward");
SettingT<GameSettingCollection> sRSMEyeDepth("sRSMEyeDepth", "Eye Depth");
SettingT<GameSettingCollection> sRSMLipColor("sRSMLipColor", "Lip Color");
SettingT<GameSettingCollection> sRSMCheekColor("sRSMCheekColor", "Cheek Color");
SettingT<GameSettingCollection> sRSMEyelinerColor("sRSMEyelinerColor", "Eyeliner Color");
SettingT<GameSettingCollection> sRSMEyeSocketUpperColor("sRSMEyeSocketUpperColor", "Eye Shadow");
SettingT<GameSettingCollection> sRSMEyeSocketLowerColor("sRSMEyeSocketLowerColor", "Eye Tint");
SettingT<GameSettingCollection> sRSMSkinColor("sRSMSkinColor", "Skin Tone");
SettingT<GameSettingCollection> sRSMLaughLines("sRSMLaughLines", "Laugh Lines");
SettingT<GameSettingCollection> sRSMCheekColorLower("sRSMCheekColorLower", "Cheek Color Lower");
SettingT<GameSettingCollection> sRSMNoseColor("sRSMNoseColor", "Nose Color");
SettingT<GameSettingCollection> sRSMChinColor("sRSMChinColor", "Chin Color");
SettingT<GameSettingCollection> sRSMNeckColor("sRSMNeckColor", "Neck Color");
SettingT<GameSettingCollection> sRSMForeheadColor("sRSMForeheadColor", "Forehead Color");
SettingT<GameSettingCollection> sRSMName("sRSMName", "Name");
SettingT<GameSettingCollection> sRSMRace("sRSMRace", "Race");
SettingT<GameSettingCollection> sRSMBody("sRSMBody", "Body");
SettingT<GameSettingCollection> sRSMHead("sRSMHead", "Head");
SettingT<GameSettingCollection> sRSMFace("sRSMFace", "Face");
SettingT<GameSettingCollection> sRSMEyes("sRSMEyes", "Eyes");
SettingT<GameSettingCollection> sRSMBrow("sRSMBrow", "Brow");
SettingT<GameSettingCollection> sRSMMouth("sRSMMouth", "Mouth");
SettingT<GameSettingCollection> sRSMHair("sRSMHair", "Hair");
SettingT<GameSettingCollection> sHairColor0("sHairColor0", "sHairColor0");
SettingT<GameSettingCollection> sHairColor1("sHairColor1", "sHairColor1");
SettingT<GameSettingCollection> sHairColor2("sHairColor2", "sHairColor2");
SettingT<GameSettingCollection> sHairColor3("sHairColor3", "sHairColor3");
SettingT<GameSettingCollection> sHairColor4("sHairColor4", "sHairColor4");
SettingT<GameSettingCollection> sHairColor5("sHairColor5", "sHairColor5");
SettingT<GameSettingCollection> sHairColor6("sHairColor6", "sHairColor6");
SettingT<GameSettingCollection> sHairColor7("sHairColor7", "sHairColor7");
SettingT<GameSettingCollection> sHairColor8("sHairColor8", "sHairColor8");
SettingT<GameSettingCollection> sHairColor9("sHairColor9", "sHairColor9");
SettingT<GameSettingCollection> sHairColor10("sHairColor10", "sHairColor10");
SettingT<GameSettingCollection> sHairColor11("sHairColor11", "sHairColor11");
SettingT<GameSettingCollection> sHairColor12("sHairColor12", "sHairColor12");
SettingT<GameSettingCollection> sHairColor13("sHairColor13", "sHairColor13");
SettingT<GameSettingCollection> sHairColor14("sHairColor14", "sHairColor14");
SettingT<GameSettingCollection> sHairColor15("sHairColor15", "sHairColor15");
SettingT<GameSettingCollection> iHairColor00("iHairColor00", 8289918);
SettingT<GameSettingCollection> iHairColor01("iHairColor01", 3618617);
SettingT<GameSettingCollection> iHairColor02("iHairColor02", 2039585);
SettingT<GameSettingCollection> iHairColor03("iHairColor03", 4289146);
SettingT<GameSettingCollection> iHairColor04("iHairColor04", 4680837);
SettingT<GameSettingCollection> iHairColor05("iHairColor05", 3557724);
SettingT<GameSettingCollection> iHairColor06("iHairColor06", 3360589);
SettingT<GameSettingCollection> iHairColor07("iHairColor07", 2830157);
SettingT<GameSettingCollection> iHairColor08("iHairColor08", 2965094);
SettingT<GameSettingCollection> iHairColor09("iHairColor09", 4287105);
SettingT<GameSettingCollection> iHairColor10("iHairColor10", 1000298);
SettingT<GameSettingCollection> iHairColor11("iHairColor11", 1974080);
SettingT<GameSettingCollection> iHairColor12("iHairColor12", 2958114);
SettingT<GameSettingCollection> iHairColor13("iHairColor13", 2239537);
SettingT<GameSettingCollection> iHairColor14("iHairColor14", 7237230);
SettingT<GameSettingCollection> iHairColor15("iHairColor15", 5400188);
SettingT<GameSettingCollection> sPrisoner("sPrisoner", "Prisoner");
SettingT<GameSettingCollection> fCreditsScrollSpeed("fCreditsScrollSpeed", 1.0f);
SettingT<GameSettingCollection> sChangeItemSelection("sChangeItemSelection", "Change Item Selection");
SettingT<GameSettingCollection> sSelectItemToRepair("sSelectItemToRepair", "CHOOSE ITEM TO REPAIR WITH");
SettingT<GameSettingCollection> sRepair("sRepair", "REPAIR");
SettingT<GameSettingCollection> sRepairServicesTitle("sRepairServicesTitle", "Repair Services");
SettingT<GameSettingCollection> sRepairSkill("sRepairSkill", "Repair Skill");
SettingT<GameSettingCollection> sRepairCost("sRepairCost", "Cost: %d caps");
SettingT<GameSettingCollection> sRepairItem("sRepairItem", "Repair");
SettingT<GameSettingCollection> sRepairAllItems("sRepairAllItems", "Repair All (%d)");
SettingT<GameSettingCollection> sNoItemsToRepair("sNoItemsToRepair", "No items to repair");
SettingT<GameSettingCollection> sNoSpareParts("sNoSpareParts", "NO USABLE SPARE PARTS");
SettingT<GameSettingCollection> sRepairSkillTooLow("sRepairSkillTooLow", "%d%s REPAIR SKILL NEEDED");
SettingT<GameSettingCollection> sCantRepairPastMax("sCantRepairPastMax", "CANNOT REPAIR PAST %.0f%s");
SettingT<GameSettingCollection> sNoRepairInCombat("sNoRepairInCombat", "You cannot repair items while in combat.");

SettingT<GameSettingCollection> sNoRepairHostileActorsNear("sNoRepairHostileActorsNear",
    "You cannot repair items when enemies are nearby.");

SettingT<GameSettingCollection> sNoWaitDefault("sNoWaitDefault", "You cannot wait at this time.");
SettingT<GameSettingCollection> sNoWaitTrespass("sNoWaitTrespass", "You cannot wait while trespassing.");
SettingT<GameSettingCollection> sNoWaitWarnToLeave("sNoWaitWarnToLeave", "You cannot wait while being asked to leave.");
SettingT<GameSettingCollection> sNoWaitHostileActorsNear("sNoWaitHostileActorsNear", "You cannot wait when enemies are nearby.");
SettingT<GameSettingCollection> sNoWaitInAir("sNoWaitInAir", "You cannot wait in the air.");
SettingT<GameSettingCollection> sNoWaitInCell("sNoWaitInCell", "You cannot wait in this location.");
SettingT<GameSettingCollection> sNoWaitTakingHealthDamage("sNoWaitTakingHealthDamage", "You cannot wait while taking health damage.");
SettingT<GameSettingCollection> sNoWaitTakingRadDamage("sNoWaitTakingRadDamage", "You cannot wait while taking radiation damage.");
SettingT<GameSettingCollection> sNoWaitWhileAlarm("sNoWaitWhileAlarm", "You cannot wait while guards are pursuing you.");
SettingT<GameSettingCollection> sNoSleepDefault("sNoSleepDefault", "You cannot sleep at this time.");
SettingT<GameSettingCollection> sNoSleepTrespass("sNoSleepTrespass", "You cannot sleep while trespassing.");
SettingT<GameSettingCollection> sNoSleepWarnToLeave("sNoSleepWarnToLeave", "You cannot sleep while being asked to leave.");
SettingT<GameSettingCollection> sNoSleepHostileActorsNear("sNoSleepHostileActorsNear", "You cannot sleep when enemies are nearby.");
SettingT<GameSettingCollection> sNoSleepInAir("sNoSleepInAir", "You cannot sleep in the air.");
SettingT<GameSettingCollection> sNoSleepInCell("sNoSleepInCell", "You cannot sleep in this location.");
SettingT<GameSettingCollection> sNoSleepTakingHealthDamage("sNoSleepTakingHealthDamage", "You cannot sleep while taking health damage.");
SettingT<GameSettingCollection> sNoSleepTakingRadDamage("sNoSleepTakingRadDamage", "You cannot sleep while taking radiation damage.");
SettingT<GameSettingCollection> sNoSleepWhileAlarm("sNoSleepWhileAlarm", "You cannot sleep while guards are pursuing you.");
SettingT<GameSettingCollection> sNoSleepInOwnedBed("sNoSleepInOwnedBed", "You cannot sleep in an owned bed.");
SettingT<GameSettingCollection> sServeSentenceQuestion("sServeSentenceQuestion", "Do you want to serve your time in jail?");
SettingT<GameSettingCollection> sOf("sOf", " of ");
SettingT<GameSettingCollection> sCharGenControlsDisabled("sCharGenControlsDisabled", "Your hands are bound.");
SettingT<GameSettingCollection> sAutosaveAbbrev("sAutosaveAbbrev", "AUTO");
SettingT<GameSettingCollection> sQuicksaveAbbrev("sQuicksaveAbbrev", "QUICK");
SettingT<GameSettingCollection> sExitsaveAbbrev("sExitsaveAbbrev", "EXIT");
SettingT<GameSettingCollection> sDefaultPlayerName("sDefaultPlayerName", "Player Name");
SettingT<GameSettingCollection> sModdedString("sModdedString", "Modded");
SettingT<GameSettingCollection> sSurvivalString("sSurvivalString", "Survival");
SettingT<GameSettingCollection> sPlayTime("sPlayTime", "Play Time");
SettingT<GameSettingCollection> sShoutAdded("sShoutAdded", "Word of Power Learned");
SettingT<GameSettingCollection> sSpellAdded("sSpellAdded", "New Spell Learned");
SettingT<GameSettingCollection> sAlreadyKnown("sAlreadyKnown", "You already know");
SettingT<GameSettingCollection> sVatsAiming("sVatsAiming", "Aiming");
SettingT<GameSettingCollection> sVatsAimed("sVatsAimed", "Aimed");
SettingT<GameSettingCollection> sVatsBodyPart("sVatsBodyPart", "Body Part");
SettingT<GameSettingCollection> sVatsTarget("sVatsTarget", "Target");
SettingT<GameSettingCollection> sVatsSelect("sVatsSelect", "Select");
SettingT<GameSettingCollection> iVATSConcentratedFireBonus("iVATSConcentratedFireBonus", 5);
SettingT<GameSettingCollection> fVATSTargetSelectCamPanTime("fVATSTargetSelectCamPanTime", 0.75f);
SettingT<GameSettingCollection> fVATSCamZoomInTime("fVATSCamZoomInTime", 0.75f);
SettingT<GameSettingCollection> fVATSLimbSelectCamPanTime("fVATSLimbSelectCamPanTime", 0.3f);
SettingT<GameSettingCollection> fVATSMaxEngageDistance("fVATSMaxEngageDistance", 5000.0f);
SettingT<GameSettingCollection> sVATSMessageLowAP("sVATSMessageLowAP", "Not enough AP.");

SettingT<GameSettingCollection> sVATSMsgRemoveMeleeCommand("sVATSMsgRemoveMeleeCommand",
    "Melee target out of range. Removing attack commands.");

SettingT<GameSettingCollection> sVATSMessageZeroChance("sVATSMessageZeroChance", "You have zero chance to hit.");
SettingT<GameSettingCollection> sVATSMessageNoAmmo("sVATSMessageNoAmmo", "You don't have enough ammo.");
SettingT<GameSettingCollection> sVATSRestrictedTarget("sVATSFollowerTarget", "Invalid Target.");
SettingT<GameSettingCollection> fVATSTimeMultTargetSelect("fVATSTimeMultTargetSelect", 0.08f);
SettingT<GameSettingCollection> fVATSTimeMultEnter("fVATSTimeMultEnter", 1.0f);
SettingT<GameSettingCollection> fVATSTimeMultExit("fVATSTimeMultExit", 1.0f);
SettingT<GameSettingCollection> fVATSCriticalChargeLimit("fVATSCriticalChargeLimit", 100.0f);

BGSDefaultObject VATSCriticalButtonImageSpaceModifier("VATSCriticalButtonImageSpaceModifier", 93,
    "Imagespace modifier applied when critical attack button is pressed.");

BGSDefaultObject VATSApplyCriticalImageSpaceModifier("VATSApplyCriticalImageSpaceModifier", 93,
    "Imagespace modifier applied when critical attack is used.");

BGSDefaultObject VATSMenuImageSpaceModifier("VATSMenuImageSpaceModifier", 93, "Imagespace modifier applied when in VATS menu.");

BGSDefaultObject VATSLongBurstKeyword("VATSLongBurstKeyword", 4,
    "Keyword used on weapons that fire extra rounds during a VATS attack action (minigun)");

BGSDefaultObject VATSRestrictedTarget_DO("VATSRestrictedTarget_DO", 4,
    "Specifies a VATS target that will only display a full body highlight and cannot be attacked.");

BGSDefaultObject VATSWeakSpotPerk("VATSWeakSpotPerk", 95, "Perk that enables VATS to show a target's resistances.");
BGSDefaultObject VATSMysteriousStranger("VATSMysteriousStranger", 45, "Actor used as the Mysterious Stranger.");
BGSDefaultObject VATSMysteriousStrangerPerk("VATSMysteriousStrangerPerk", 95, "Perk which allows Mysterious Stranger to appear.");

BGSDefaultObject VATSMysteriousStrangerSoundCategorySnapshot("VATSMysteriousStrangerSoundCategorySnapshot", 152,
    "Sound category snapshot applied when Mysterious Stranger appears.");

BGSDefaultObject VATSGlassOccludeMaterial("VATSGlassOccludeMaterial", 102,
    "Glass material which will occlude targets from VATS targeting.");

BGSDefaultObject PlayerCannotEquipKeyword("PlayerCannotEquipKeyword_DO", 4, "Objects with this keyword cannot be equipped by the player.");
SettingT<GameSettingCollection> sWeaponBreak("sWeaponBreak", "Your weapon has broken.");
SettingT<GameSettingCollection> sCantRemoveWornItem("sCantRemoveWornItem", "Unable to remove the worn item.");
SettingT<GameSettingCollection> sDropQuestItemWarning("sDropQuestItemWarning", "You cannot remove Quest Items from your Inventory.");

SettingT<GameSettingCollection> sAnimatonCanNotDropItem("sDropEquippedItemWarning",
    "You cannot drop an equipped item until you complete your current action.");

SettingT<GameSettingCollection> sNotEnoughRoomWarning("sNotEnoughRoomWarning", "You do not have enough room to drop this object.");
SettingT<GameSettingCollection> sNoJumpWarning("sNoJumpWarning", "You can not drop objects while in the air.");
SettingT<GameSettingCollection> sNoKeyDropWarning("sNoKeyDropWarning", "You cannot drop keys.");
SettingT<GameSettingCollection> sAnimationCanNotEquipWeapon("sAnimationCanNotEquipWeapon", "You cannot change weapons while attacking.");
SettingT<GameSettingCollection> sAnimationCanNotEquipArmor("sAnimationCanNotEquipArmor", "You cannot change armor while attacking.");
SettingT<GameSettingCollection> sCantEquipGeneric("sCantEquipGeneric", "You cannot equip this item.");
SettingT<GameSettingCollection> sCantEquipPA("sCantEquipPA", "You must be in Power Armor to equip this.");
SettingT<GameSettingCollection> sCantEquipNonPA("sCantEquipNonPA", "You cannot equip this while in Power Armor.");
SettingT<GameSettingCollection> sCantEquipPowerArmor("sCantEquipPowerArmor", "Power armor training is required to equip this item.");
SettingT<GameSettingCollection> sCantEquipBrokenItem("sCantEquipBrokenItem", "You must repair this item before equipping it.");
SettingT<GameSettingCollection> sCantEquipMods("sCantEquipMods", "Mods can only be attached at a workbench.");
SettingT<GameSettingCollection> sAnimationCanNotUnequip("sAnimationCanNotUnequip", "You cannot change weapons while attacking.");
SettingT<GameSettingCollection> sCantUnequipGeneric("sCantUnequipGeneric", "You cannot unequip this item.");
SettingT<GameSettingCollection> sCanNotEquipWornEnchantment("sCanNotEquipWornEnchantment", "You cannot equip this item right now.");
SettingT<GameSettingCollection> sCantEquipAttackCondition("sCantEquipAttackCondition", "Cannot equip weapon, your arm is damaged.");
SettingT<GameSettingCollection> sCantPlaceItemInContainer("sCantPlaceItemInContainer", "You cannot store that here.");
SettingT<GameSettingCollection> sOverEncumbered("sOverEncumbered", "You are carrying too much to be able to run.");
SettingT<GameSettingCollection> sHeavyArmorNoJump("sHeavyArmorNoJump", "Your heavy armor prevents you from jumping.");
SettingT<GameSettingCollection> sHeavyArmorSink("sHeavyArmorSink", "Your heavy armor is causing you to sink.");

SettingT<GameSettingCollection> sLostController("sLostController",
    "The controller has been disconnected. Click OK to use the Keyboard/Mouse, or reconnect the controller and press the A Button.");

SettingT<GameSettingCollection> sControllerOption("sControllerOption",
    "Turn off controller in the Controls section of the Settings menu to switch back to Keyboard/Mouse.");

SettingT<GameSettingCollection> sDisableXBoxController("sDisableXBoxController", "Please connect a controller to continue.");
SettingT<GameSettingCollection> sImpossibleLock("sImpossibleLock", "This lock cannot be picked. It requires a key to open.");
SettingT<GameSettingCollection> sLockpickInsufficientPerks("sLockpickInsufficientPerks", "You lack the required perk to pick this lock.");
SettingT<GameSettingCollection> sOpenWithKey("sOpenWithKey", "Unlocked with %s.");
SettingT<GameSettingCollection> sNoLockPickIfCrimeAlert("sNoLockPickIfCrimeAlert", "You can't pick a lock while being pursued by guards.");
SettingT<GameSettingCollection> sOutOfLockpicks("sOutOfLockpicks", "You are out of lockpicks.");
SettingT<GameSettingCollection> sLockBroken("sLockBroken", "The lock has been broken.");
SettingT<GameSettingCollection> sLocked("sLocked", "Locked");
SettingT<GameSettingCollection> sAutoLockPickNoPicks("sAutoLockPickNoPicks", "No bobby pins.");
SettingT<GameSettingCollection> sAutoLockPickGateFail("sAutoLockPickGateFail", "Your perception is too low.");
SettingT<GameSettingCollection> sAutoLockPickBrokePick("sAutoLockPickBrokePick", "You broke a bobby pin.");
SettingT<GameSettingCollection> sAutoLockPickKeyOnly("sAutoLockPickKeyOnly", "Only %s can unlock.");
SettingT<GameSettingCollection> sAutoLockPickNoKey("sAutoLockPickNoKey", "This is unlocked elsewhere.");
SettingT<GameSettingCollection> sAutoLockPickDoor("sAutoLockPickDoor", "You have unlocked the door.");
SettingT<GameSettingCollection> sAutoLockPickContainer("sAutoLockPickContainer", "You have unlocked the container.");
SettingT<GameSettingCollection> sAutoLockPickInaccessible("sAutoLockPickInaccessible", "This cannot be opened.");
SettingT<GameSettingCollection> sAutoLockPickTerminal("sAutoLockPickTerminal", "This is opened with a terminal.");
SettingT<GameSettingCollection> sHackingGateFail("sHackingGateFail", "Your intelligence is too low.");
SettingT<GameSettingCollection> sHackingKeyOnly("sHackingKeyOnly", "%s needed for terminal.");
SettingT<GameSettingCollection> sTerminalLockout("sTerminalLockout", "This terminal has locked you out.");
SettingT<GameSettingCollection> sHackingAccepted("sHackingAccepted", "Password Accepted.");
SettingT<GameSettingCollection> sHackingRejected("sHackingRejected", "Entry denied");
SettingT<GameSettingCollection> sHackingLikeness("sHackingLikeness", "Likeness=%d");
SettingT<GameSettingCollection> sHackingLockout("sHackingLockout", "Init Lockout");
SettingT<GameSettingCollection> sHackingError("sHackingError", "Error");
SettingT<GameSettingCollection> sHackingDudRemoved("sHackingDudRemoved", "Dud Removed");
SettingT<GameSettingCollection> sHackingTriesReset("sHackingTriesReset", "Tries Reset");
SettingT<GameSettingCollection> sTerminalPasswordRequired("sTerminalPasswordRequired", "Password Required");
SettingT<GameSettingCollection> sPlayTape("sPlayTape", "Play Tape");
SettingT<GameSettingCollection> sStopTape("sStopTape", "Stop Tape");
SettingT<GameSettingCollection> sEjectTape("sEjectTape", "Eject Holotape");
SettingT<GameSettingCollection> sPleaseWaitHolotape("sPleaseWaitHolotape", "Loading holotape.  Please wait...");
SettingT<GameSettingCollection> sPleaseWaitLogin("sPleaseWaitLogin", "Accessing system.  Please wait...");
SettingT<GameSettingCollection> sTerminalLogin("sTerminalLogin", "LOGIN ADMIN");
SettingT<GameSettingCollection> fTerminalHoldButtonClose("fTerminalHoldButtonClose", 0.5f);
SettingT<GameSettingCollection> iTerminalDisplayRate("iTerminalDisplayRate", 60);
SettingT<GameSettingCollection> sTerminalChooseHolotape("sTerminalChooseHolotape", "Choose Holotape To Load");
SettingT<GameSettingCollection> sTerminalNoHolotapes("sTerminalNoHolotapes", "You have no holotapes in your inventory.");
SettingT<GameSettingCollection> sTerminalLoadHolotape("sTerminalLoadHolotape", "Load Holotape");
BGSDefaultObject AutoLoadHolotape_DO("AutoLoadHolotape_DO", 4, "Keyword used on terminals to autoload a holotape");

SettingT<GameSettingCollection> sAutoSaveDisabledDueToLackOfSpace("sAutoSaveDisabledDueToLackOfSpace",
    "Save location full. Disabling Autosave.");

SettingT<GameSettingCollection> sSaveGameContentIsMissing("sSaveGameContentIsMissing",
    "This save relies on content that is no longer present. Some objects may no longer be available. Continue Loading?");

SettingT<GameSettingCollection> sSaveNotAvailable("sSaveNotAvailable", "No valid save game found.");

SettingT<GameSettingCollection> sMenuDisplayXBoxSaveMessage("sMenuDisplayXBoxSaveMessage",
    "Saving content. Please don't turn off your console.");

SettingT<GameSettingCollection> sMenuDisplayShortXBoxSaveMessage("sMenuDisplayShortXBoxSaveMessage", "Saving...");
SettingT<GameSettingCollection> sMenuDisplaySave("sMenuDisplaySave", "Save");
SettingT<GameSettingCollection> sMenuDisplayPlayTime("sMenuDisplayPlayTime", "Play Time");
SettingT<GameSettingCollection> sMenuDisplayNoSaves("sMenuDisplayNoSaves", "No saved games.");
SettingT<GameSettingCollection> sMenuDisplayNewSave("sMenuDisplayNewSave", "New Save");
SettingT<GameSettingCollection> sMenuDisplayExitsaveName("sMenuDisplayExitsaveName", "Exitsave");
SettingT<GameSettingCollection> sMenuDisplayQuicksaveName("sMenuDisplayQuicksaveName", "Quicksave");
SettingT<GameSettingCollection> sMenuDisplayAutosaveName("sMenuDisplayAutosaveName", "Autosave");
SettingT<GameSettingCollection> sMenuDisplayLevelString("sMenuDisplayLevelString", "Level");
SettingT<GameSettingCollection> sMenuDisplayUnknownLocationString("sMenuDisplayUnknownLocationString", "Unknown Location");
SettingT<GameSettingCollection> sMenuDisplayDayString("sMenuDisplayDayString", "Day");
SettingT<GameSettingCollection> sMenuDispalyDayAbbreviation("sMenuDispalyDayAbbreviation", "d");
SettingT<GameSettingCollection> sMenuDispalyHourAbbreviation("sMenuDispalyHourAbbreviation", "h");
SettingT<GameSettingCollection> sMenuDispalyMinuteAbbreviation("sMenuDispalyMinuteAbbreviation", "m");
SettingT<GameSettingCollection> sMenuDispalyDays("sMenuDispalyDays", " days");
SettingT<GameSettingCollection> sMenuDispalyHours("sMenuDispalyHours", " hours");
SettingT<GameSettingCollection> sMenuDispalyMinutes("sMenuDispalyMinutes", " minutes");

SettingT<GameSettingCollection> sSaveGameNoMasterFilesFound("sSaveGameNoMasterFilesFound",
    "None of the master files used in this save game are loaded.  Returning to game.");

SettingT<GameSettingCollection> sSaveGameIsCorrupt("sSaveGameIsCorrupt", "The save game is corrupt.  Returning to game.");
SettingT<GameSettingCollection> sSaveGameCorrupt("sSaveGameCorrupt", "SAVE CORRUPT");
SettingT<GameSettingCollection> sSaveGameOldVersion("sSaveGameOldVersion", "SAVE OBSOLETE");

SettingT<GameSettingCollection> sSaveGameNoLongerAvailable("sSaveGameNoLongerAvailable",
    "The save game is no longer available.  Returning to game.");

SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage("sSaveGameCorruptMenuMessage",
    "The save game is corrupt and cannot be loaded.");

SettingT<GameSettingCollection> sSaveOverSaveGame("sSaveOverSaveGame", "Are you sure you want to overwrite this save game?");
SettingT<GameSettingCollection> sDeleteSaveGame("sDeleteSaveGame", "Are you sure you want to delete this save game?");
SettingT<GameSettingCollection> sLoadFromMainMenu("sLoadFromMainMenu", "Are you sure you want to load this game?");

SettingT<GameSettingCollection> sLoadWhilePlaying("sLoadWhilePlaying",
    "Are you sure you want to load this game?  All unsaved progress will be lost.");

SettingT<GameSettingCollection> sCantSaveNow("sCantSaveNow", "You cannot save right now.");
SettingT<GameSettingCollection> sQuickSaving("sQuickSaving", "Quicksaving...");
SettingT<GameSettingCollection> sQuickLoading("sQuickLoading", "Quickloading...");
SettingT<GameSettingCollection> sCantQuickSave("sCantQuickSave", "You can't Quicksave while the game is paused.");
SettingT<GameSettingCollection> sCantQuickLoad("sCantQuickLoad", "You can't Quickload while the game is paused.");
SettingT<GameSettingCollection> sCantFindQuickLoad("sCantFindQuickLoad", "No quicksave found.");
SettingT<GameSettingCollection> sFileNotFound("sFileNotFound", "File does not exist");
SettingT<GameSettingCollection> sAutoSaving("sAutoSaving", "Autosaving...");
SettingT<GameSettingCollection> sAutoSavingLong("sAutoSavingLong", "Saving content. Please don't turn off your console.");
SettingT<GameSettingCollection> sAutoLoading("sAutoLoading", "Autoloading...");
SettingT<GameSettingCollection> sLoading("sLoading", "Loading...");
SettingT<GameSettingCollection> sSaveSuccessful("sSaveSuccessful", "Save successful.");
SettingT<GameSettingCollection> sSaveFailed("sSaveFailed", "Save failed.");
SettingT<GameSettingCollection> sDeleteSuccessful("sDeleteSuccessful", "Save game deleted.");

SettingT<GameSettingCollection> sDeviceRemoved("sDeviceRemoved",
    "The save device you selected is no longer available.  You will need to select a new device the next time you save.  Until then, Autosave is disabled.");

SettingT<GameSettingCollection> sRestartToUseNewContent("sRestartToUseNewContent",
    "New content has been added.  You will need to restart to use this content.  All unsaved progress will be lost.");

SettingT<GameSettingCollection> sYesRestart("sYesRestart", "Yes, restart the game.");
SettingT<GameSettingCollection> sNoRestart("sNoRestart", "No, keep playing.");

SettingT<GameSettingCollection> sCorruptContentMessage("sCorruptContentMessage",
    "Some of your downloaded content is corrupt and could not be loaded.");

SettingT<GameSettingCollection> sRestartToUseProfileContent("sRestartToUseProfileContent",
    "In order to use the downloaded content associated with this profile, you will need to restart.");

SettingT<GameSettingCollection> sRestartBecauseContentRemoved("sRestartBecauseContentRemoved",
    "The game must restart now because downloaded content has been removed.");

SettingT<GameSettingCollection> sRestartSignedOut("sRestartSignedOut",
    "You have signed out of your profile and will now be returned to the main menu.");

SettingT<GameSettingCollection> sLoadingContentMessage("sLoadingContentMessage", "Loading extra content. Please wait.");
SettingT<GameSettingCollection> sFindingContentMessage("sFindingContentMessage", "Looking for content.  Please wait.");

SettingT<GameSettingCollection> sOutOfUserDiskSpace("sOutOfUserDiskSpace",
    "The maximum number of saves has been reached. Please delete older saves in order to be able to create a new one.");

SettingT<GameSettingCollection> sPoisonNoWeaponMessage("sPoisonNoWeaponMessage", "You must first equip a weapon to poison it.");
SettingT<GameSettingCollection> sPoisonAlreadyPoisonedMessage("sPoisonAlreadyPoisonedMessage", "The current weapon is already poisoned.");
SettingT<GameSettingCollection> sPoisonConfirmMessage("sPoisonConfirmMessage", "Do you want to poison the ");
SettingT<GameSettingCollection> sPoisonBowConfirmMessage("sPoisonBowConfirmMessage", "Do you want to poison your next shot with the ");
SettingT<GameSettingCollection> sPoisonUnableToPoison("sPoisonUnableToPoison", "Current weapon cannot be poisoned.");
SettingT<GameSettingCollection> sEssentialCharacterDown("sEssentialCharacterDown", "is unconscious.");
SettingT<GameSettingCollection> sCanNotReadBook("sCanNotReadBook", "You cannot read a book while in combat.");
SettingT<GameSettingCollection> sCombatCannotActivate("sCombatCannotActivate", "You cannot use this while in combat.");
SettingT<GameSettingCollection> iAllowRechargeDuringCombat("iAllowRechargeDuringCombat", 1);
SettingT<GameSettingCollection> iAllowRepairDuringCombat("iAllowRepairDuringCombat", 0);
SettingT<GameSettingCollection> iAllowAlchemyDuringCombat("iAllowAlchemyDuringCombat", 0);
SettingT<GameSettingCollection> sSuccessfulSneakAttackMain("sSuccessfulSneakAttackMain", "Sneak attack for ");
SettingT<GameSettingCollection> sSuccessfulSneakAttackEnd("sSuccessfulSneakAttackEnd", "X damage!");
SettingT<GameSettingCollection> sCriticalStrike("sCriticalStrike", "Critical Strike on");
SettingT<GameSettingCollection> sSneakAttack("sSneakAttack", "Sneak Attack on");
SettingT<GameSettingCollection> sKnownEffects("sKnownEffects", "Known Effects");
SettingT<GameSettingCollection> sAddedEffects("sAddedEffects", "Added Effects");
SettingT<GameSettingCollection> sMagnitudeText("sMagnitudeText", "Magnitude");
SettingT<GameSettingCollection> sDurationText("sDurationText", "Duration");
SettingT<GameSettingCollection> sMagnitudeIsLevelText("sMagnitudeIsLevelText", "Target Level");
SettingT<GameSettingCollection> sAreaText("sAreaText", "Area");
SettingT<GameSettingCollection> sRangeText("sRangeText", "Range");
SettingT<GameSettingCollection> sSelfRange("sSelfRange", "Self");
SettingT<GameSettingCollection> sTargetRange("sTargetRange", "Target");
SettingT<GameSettingCollection> sTouchRange("sTouchRange", "Strike");
SettingT<GameSettingCollection> sEffectAlreadyAdded("sEffectAlreadyAdded", "Effect has already been added.  Edit the effect instead.");
SettingT<GameSettingCollection> sMiscUnknownEffect("sMiscUnknownEffect", "(Unknown Effect)");
SettingT<GameSettingCollection> sMiscConstantEffect("sMiscConstantEffect", "Constant Effect");
SettingT<GameSettingCollection> sIngredientFail("sIngredientFail", " Ingredient had no effect.");
SettingT<GameSettingCollection> sChemsWornOff("sChemsWornOff", "%s has worn off.");
SettingT<GameSettingCollection> sChemsAddicted("sChemsAddicted", "You have become addicted to %s.");
SettingT<GameSettingCollection> sChemsWithdrawal("sChemsWithdrawal", "You are suffering from %s withdrawal.");
SettingT<GameSettingCollection> sSoulGemTooSmall("sSoulGemTooSmall", "There is no Soul Gem large enough to capture the soul.");
SettingT<GameSettingCollection> sSoulCaptured("sSoulCaptured", "You have captured a soul!");
SettingT<GameSettingCollection> sNoTalkUnConscious("sNoTalkUnConscious", " is unconscious.");
SettingT<GameSettingCollection> sNoTalkFleeing("sNoTalkFleeing", " is fleeing for their life.");
SettingT<GameSettingCollection> sNoPickpocketAgain("sNoPickPocketAgain", " has already caught you.");
SettingT<GameSettingCollection> sNoChildUse("sNoChildUse", "Children cannot use that.");
SettingT<GameSettingCollection> sNoSitOnOwnedFurniture("sNoSitOnOwnedFurniture", "You cannot sit on owned furniture.");
SettingT<GameSettingCollection> sServeTimeQuestion("sServeTimeQuestion", "Do you just want to serve your time?");
SettingT<GameSettingCollection> sOpenedContainer("sOpenedContainer", "Opened the container with a key.");
SettingT<GameSettingCollection> sInvalidPickpocket("sInvalidPickpocket", "You cannot place items in a container while pickpocketing.");
SettingT<GameSettingCollection> sStealHorse("sStealHorse", "Do you want to steal this horse?");
SettingT<GameSettingCollection> sGotAwayWithStealing("sGotAwayWithStealing", "got away with stealing");
SettingT<GameSettingCollection> sNoEatQuestItem("sNoEatQuestItem", "You can not eat quest items.");
SettingT<GameSettingCollection> sNoEatItem("sNoEatItem", "You shouldn't eat that.");
SettingT<GameSettingCollection> sNoMoreFollowers("sNoMoreFollowers", "You have too many followers.");
SettingT<GameSettingCollection> sSteal("sSteal", "Steal");
SettingT<GameSettingCollection> sPickpocket("sPickpocket", "Pickpocket");
SettingT<GameSettingCollection> sActivationChoiceMessage("sActivationChoiceMessage", "What would you like to do?");
SettingT<GameSettingCollection> sPowerArmorNoBatteryMessage("sNoBatteryMessage", "Power armor requires a fusion cell to use.");
SettingT<GameSettingCollection> sNoFastTravelDefault("sNoFastTravelDefault", "You cannot fast travel at this time.");
SettingT<GameSettingCollection> sNoFastTravelCombat("sNoFastTravelCombat", "You cannot fast travel during combat!");

SettingT<GameSettingCollection> sNoFastTravelHostileActorsNear("sNoFastTravelHostileActorsNear",
    "You cannot fast travel when enemies are nearby.");

SettingT<GameSettingCollection> sNoFastTravelCell("sNoFastTravelCell", "You cannot fast travel from this location.");

SettingT<GameSettingCollection> sNoFastTravelScriptBlock("sNoFastTravelScriptBlock",
    "Fast travel is currently unavailable from this location.");

SettingT<GameSettingCollection> sNoFastTravelOverencumbered("sNoFastTravelOverencumbered", "You cannot fast travel while overencumbered.");

SettingT<GameSettingCollection> sFastTravelNoTravelHealthDamage("sFastTravelNoTravelHealthDamage",
    "You can't fast travel while taking health damage");

SettingT<GameSettingCollection> sNoFastTravelUndiscovered("sNoFastTravelUndiscovered", "You have not discovered this location yet.");
SettingT<GameSettingCollection> sNoFastTravelAlarm("sNoFastTravelAlarm", "You cannot fast travel while guards are pursuing you.");
SettingT<GameSettingCollection> sNoFastTravelInAir("sNoFastTravelInAir", "You can't fast travel while jumping or falling.");

SettingT<GameSettingCollection> sNoFastTravelVertibirdExterior("sNoFastTravelVertibirdExterior",
    "You can only travel to an exterior location on a Vertibird.");

SettingT<GameSettingCollection> sNoFastTravelSurvivalMode("sNoFastTravelSurvivalMode", "You cannot fast travel to this location.");

SettingT<GameSettingCollection> sNoFastTravelSurvivalModeOfferToPlaceMarker("sNoFastTravelSurvivalModeOfferToPlaceMarker",
    "You cannot fast travel to this location. Place marker?");

SettingT<GameSettingCollection> sPlayerLeavingBorderRegion("sPlayerLeavingBorderRegion", "You cannot go that way.");
SettingT<GameSettingCollection> sLoadingArea("sLoadingArea", "Loading area...");
SettingT<GameSettingCollection> sDiscoveredText("sDiscoveredText", "Discovered");
SettingT<GameSettingCollection> sSceneBlockingActorActivation("sSceneBlockingActorActivation", "This person is in a conversation.");
SettingT<GameSettingCollection> sWNPCConfirmCaravan("sWorkshopNPCConfirmCaravan", "Assign caravan to %s?");
SettingT<GameSettingCollection> sWNPCConfirmNewHome("sWorkshopNPCConfirmNewHome", "Set %s as new home?");
SettingT<GameSettingCollection> sWNPCSendTo("sWNPCSendTo", "SEND %s TO");
SettingT<GameSettingCollection> sWNPCConfirmDefault("sWorkshopNPCConfirmDefault", "Confirm travel?");
SettingT<GameSettingCollection> sWorkshopNPCMoveFail("sWorkshopNPCMoveFail", "This person cannot be moved from this settlement.");
SettingT<GameSettingCollection> sWorkshopNPCCommandFail("sWorkshopNPCCommandFail", "This person cannot be commanded by you.");
SettingT<GameSettingCollection> sWorkshopNPCCaravanFail("sWorkshopNPCCaravanFail", "This person cannot be assigned to a caravan.");

SettingT<GameSettingCollection> sNotAllowedToUseAutoDoorsWhileonHorse("sNotAllowedToUseAutoDoorsWhileonHorse",
    "Dismount Horse before going through door.");

SettingT<GameSettingCollection> sRadioSignalLost("sRadioSignalLost", "%s signal lost.");
SettingT<GameSettingCollection> sRadioStationDiscovered("sRadioStationDiscovered", "%s signal found.");
SettingT<GameSettingCollection> sRadioStationDefaultName("sRadioStationDefaultName", "Radio");
SettingT<GameSettingCollection> sMiscPlayerDeadMessage("sMiscPlayerDeadMessage", "Reloading the most recent save game");
SettingT<GameSettingCollection> sMiscPlayerDeadLoadOption("sMiscPlayerDeadLoadOption", "Reload");
SettingT<GameSettingCollection> sMiscPlayerDeadMenuOption("sMiscPlayerDeadMenuOption", "Main Menu");
SettingT<GameSettingCollection> sAttributeDamaged("sAttributeDamaged", "has been damaged");
SettingT<GameSettingCollection> sAttributeDrained("sAttributeDrained", "is being drained");
SettingT<GameSettingCollection> sContractedDisease("sContractedDisease", "You have contracted");
SettingT<GameSettingCollection> sPoisoned("sPoisoned", "You have been poisoned.");
SettingT<GameSettingCollection> sMagicEffectResisted("sMagicEffectResisted", "%s is too powerful for %s.");
SettingT<GameSettingCollection> sMagicEffectNotApplied("sMagicEffectNotApplied", "%s is immune to %s.");
SettingT<GameSettingCollection> sRewardXP("sRewardXP", "Experience Points Earned");
SettingT<GameSettingCollection> sRewardXPIcon("sRewardXPIcon", "Interface\\Shared\\Messages\\glow_XP_Gain.dds");
SettingT<GameSettingCollection> sDungeonCleared("sDungeonCleared", "Dungeon Cleared!");
SettingT<GameSettingCollection> sMagicEnhanceWeaponNoWeapon("sMagicEnhanceWeaponNoWeapon", "You must have a weapon drawn.");

SettingT<GameSettingCollection> sMagicEnhanceWeaponWeaponEnchanted("sMagicEnhanceWeaponWeaponEnchanted",
    "Your current weapon is already enchanted.");

SettingT<GameSettingCollection> sPCRelationshipPositiveChangeText("sPCRelationshipPositiveChangeText", " is now your ");
SettingT<GameSettingCollection> sPCRelationshipNegativeChangeText("sPCRelationshipNegativeChangeText", " is no longer your ");
SettingT<GameSettingCollection> sAddCrimeGold("sAddCrimeGold", "crimegold added to");
SettingT<GameSettingCollection> sWitnessKilled("sWitnessKilled", "Last witness killed.");
SettingT<GameSettingCollection> sRemoveCrimeGold("sRemoveCrimeGold", "crimegold removed from");
SettingT<GameSettingCollection> sStealTakeBack("sStealTakeBack", "You've been caught stealing. The owner will try to take the item back.");
SettingT<GameSettingCollection> sStealAttack("sStealAttack", "You've been caught stealing. The owner is now hostile.");
SettingT<GameSettingCollection> sTrespassing("sTrespassing", "You're currently trespassing. Owner will become hostile if you stay.");
SettingT<GameSettingCollection> sLockpickingCaught("sLockpickingCaught", "You've been caught lockpicking. The owner is now hostile.");
SettingT<GameSettingCollection> sKinectAllyTooFarToTrade("sKinectAllyTooFarToTrade", "Your follower is too far to trade with.");

SettingT<GameSettingCollection> sKinectNotCalibrated("sKinectNotCalibrated",
    "Your Kinect Sensor has not been calibrated. Voice commands have been disabled. Please use the Kinect Tuner to calibrate your Kinect Sensor.");

SettingT<GameSettingCollection> sKinectCantInit("sKinectCantInit",
    "The Kinect Sensor has failed to initialize. Voice commands have been disabled. Ensure that your Kinect Sensor is connected and updated.");

SettingT<GameSettingCollection> sCraft("sCraft", "Craft");
SettingT<GameSettingCollection> sRequirements("sRequirements", "Requirements");
SettingT<GameSettingCollection> sConfirmExitWorkshopMessage("sConfirmExitWorkshopMessage", "Do you want to exit Workshop mode?");
SettingT<GameSettingCollection> sWorkshopMenuPromptText("sWorkshopMenuPromptText", "Hold [TogglePOV] to open Workshop menu.");
SettingT<GameSettingCollection> sCannotBuildMessage("sCannotBuildMessage", "You lack the requirements to create this item.");
SettingT<GameSettingCollection> sCannotRepairMessage("sCannotRepairMessage", "You lack the requirements to repair this item.");
SettingT<GameSettingCollection> sNoNeedToRepairMessage("sNoNeedToRepairMessage", "This item does not need to be repaired.");
BGSDefaultObject WorkshopPopulation_DO("WorkshopPopulation_DO", 98, "Number of NPCs assigned to a workshop.");

BGSDefaultObject WorkshopPopulationNoBed_DO("WorkshopPopulationNoBed_DO", 98,
    "The number of NPCs assigned to a workshop that do not require beds.");

BGSDefaultObject WorkshopHappiness_DO("WorkshopHappiness_DO", 98, "Workshop happiness av");
BGSDefaultObject WorkshopBonusHappiness_DO("WorkshopBonusHappiness_DO", 98, "Workshop bonushappiness av");
BGSDefaultObject WorkshopRatingHappinessTarget_DO("WorkshopRatingHappinessTarget_DO", 98, "Workshop happiness Target av");
BGSDefaultObject WorkshopRatingMissingFood_DO("WorkshopRatingMissingFood_DO", 98, "Workshop Missing Food av");
BGSDefaultObject WorkshopRatingMissingWater_DO("WorkshopRatingMissingWater_DO", 98, "Workshop Missing Water av");
BGSDefaultObject UnscrappableObject_DO("UnscrappableObject_DO", 4, "Unscrappable object");
BGSDefaultObject UltraLegendaryObject_DO("UltraLegendaryObject_DO", 4, "Ultra-legendary object");

BGSDefaultObject WorkbenchScrappableKeyword("WorkbenchScrappableKeyword", 4,
    "Keyword indicating a constructible object represents a workbench scrap list.");

BGSDefaultObject IsCircularTerminal_DO("IsCircularTerminal_DO", 4, "Keyword used to mark a terminal as having a circular monitor.");

BGSDefaultObject HardcoreAllowFastTravelList_DO("HardcoreAllowFastTravelList_DO", 94,
    "List of map markers that we are allowed to fast-travel to while in Hardcore mode.");

BGSDefaultObject HardcoreAllowFastTravelGlobal_DO("HardcoreAllowFastTravelGlobal_DO", 11,
    "Global variable that overrides disabled Hardcore fast-travel.");

BGSDefaultObject HardcoreSleepEffectKeyword_DO("HardcoreSleepEffectKeyword_DO", 4, "Keyword that marks a potion that gives sleep effects.");

BGSDefaultObject HardcoreHungerEffectKeyword_DO("HardcoreHungerEffectKeyword_DO", 4,
    "Keyword that marks a potion that gives hunger effects.");

BGSDefaultObject HardcoreThirstEffectKeyword_DO("HardcoreThirstEffectKeyword_DO", 4,
    "Keyword that marks a potion that gives thirst effects.");

BGSDefaultObject HardcoreDiseaseEffectKeyword_DO("HardcoreDiseaseEffectKeyword_DO", 4,
    "Keyword that marks a potion that gives disease effects.");

BGSDefaultObject HardcoreAdrenalineEffectKeyword_DO("HardcoreAdrenalineEffectKeyword_DO", 4,
    "Keyword that marks a potion that gives adrenaline effects.");

BGSDefaultObject HardcoreIconColorKeywordRed_DO("HardcoreIconColorKeywordRed_DO", 4,
    "Keyword that marks the active effect icon on the hud should be red.");

BGSDefaultObject HardcoreIconColorKeywordOrange_DO("HardcoreIconColorKeywordOrange_DO", 4,
    "Keyword that marks the active effect icon on the hud should be orange.");

BGSDefaultObject HardcoreIconColorKeywordYellow_DO("HardcoreIconColorKeywordYellow_DO", 4,
    "Keyword that marks the active effect icon on the hud should be yellow.");

SettingT<GameSettingCollection> sCannotScrap("sCannotScrap", "This item cannot be scrapped");
SettingT<GameSettingCollection> sWorkshopThousandsAbbreviation("sWorkshopThousandsAbbreviation", "K");
SettingT<GameSettingCollection> sWorkshopNotEnoughCopper("sWorkshopNotEnoughCopper", "You lack the required copper to string wire.");
SettingT<GameSettingCollection> sWorkshopCanBuildNoMore("sWorkshopCanBuildNoMore", "Nothing more can be built.");
SettingT<GameSettingCollection> iWorkshopSettlerPopulationMax("iWorkshopSettlerPopulationMax", 10);

SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage("sWorkshopOutsideBuildableAreaMessage",
    "Outside buildable area. Workshop Auto exit in %.0fs.");

SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage("sWorkshopLeaveWorkshopModeMessage", "Leaving Workshop mode.");
SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage("sWorkshopAutExitCanceledMessage", "Workshop auto exit canceled.");
SettingT<GameSettingCollection> fCookingExpMult("fCookingExpMult", 0.5f);
SettingT<GameSettingCollection> fCookingExpBase("fCookingExpBase", 0.0f);
SettingT<GameSettingCollection> fCookingExpMax("fCookingExpMax", 200.0f);
SettingT<GameSettingCollection> fRobotExpMult("fRobotExpMult", 0.5f);
SettingT<GameSettingCollection> fRobotExpBase("fRobotExpBase", 0.0f);
SettingT<GameSettingCollection> fRobotExpMax("fRobotExpMax", 200.0f);
SettingT<GameSettingCollection> sMustBuildBaseBot("sMustBuildBaseBot", "You must build the base bot first");
SettingT<GameSettingCollection> sBuildBaseBot("sBuildBaseBot", "Build base bot?");
SettingT<GameSettingCollection> sCannotBuildBaseBot("sCannotBuildBaseBot", "You lack the requirements to build the base bot.");
SettingT<GameSettingCollection> sFavoriteComponents("sFavoriteComponents", "TAG FOR SEARCH");
SettingT<GameSettingCollection> sRequiredComponents("sRequiredComponents", "Required Components");
BGSDefaultObject NoDetachKeyword("NoDetachKeyword", 4, "Keyword indicating a Mod cannot be detached");
BGSDefaultObject ModdableBotKeyword("ModdableBotKeyword", 4, "Keyword indicating a bot can be modded");
SettingT<GameSettingCollection> sConstructibleMenuDescription("sConstructibleMenuDescription", "Choose an item to create");
SettingT<GameSettingCollection> sCreate("sCreate", "Create");
SettingT<GameSettingCollection> sLackRequiredToCreate("sLackRequiredToCreate", "You lack the required components to create this item");
SettingT<GameSettingCollection> sConstructibleMenuConfirm("sConstructibleMenuConfirm", "Do you want to create this item?");
SettingT<GameSettingCollection> sDaedric("sDaedric", "DAEDRIC");
SettingT<GameSettingCollection> sDragon("sDragon", "DRAGON");
SettingT<GameSettingCollection> sDwarven("sDwarven", "DWARVEN");
SettingT<GameSettingCollection> sEbony("sEbony", "EBONY");
SettingT<GameSettingCollection> sOrcish("sOrcish", "ORCISH");
SettingT<GameSettingCollection> sElven("sElven", "ELVEN");
SettingT<GameSettingCollection> sFalmer("sFalmer", "FALMER");
SettingT<GameSettingCollection> sGlass("sGlass", "GLASS");
SettingT<GameSettingCollection> sLeather("sLeather", "LEATHER");
SettingT<GameSettingCollection> sSteel("sSteel", "STEEL");
SettingT<GameSettingCollection> sImperial("sImperial", "IMPERIAL");
SettingT<GameSettingCollection> sStudded("sStudded", "STUDDED");
SettingT<GameSettingCollection> sIron("sIron", "IRON");
SettingT<GameSettingCollection> sDraugr("sDraugr", "DRAUGR");
SettingT<GameSettingCollection> sHide("sHide", "HIDE");
SettingT<GameSettingCollection> sWood("sWood", "WOOD");
SettingT<GameSettingCollection> sJewelry("sJewelry", "JEWELRY");
SettingT<GameSettingCollection> sDamage("sDamage", "Damage");
SettingT<GameSettingCollection> sArmorRating("sArmorRating", "Armor Rating");
SettingT<GameSettingCollection> sWeaponSmithing("sWeaponSmithing", "Weapon Smithing");
SettingT<GameSettingCollection> sArmorSmithing("sArmorSmithing", "Armor Smithing");
SettingT<GameSettingCollection> sSmithingMenuDescription("sSmithingMenuDescription", "Choose an item to improve");
SettingT<GameSettingCollection> sImprovement("sImprovement", "Improvement");
SettingT<GameSettingCollection> sLackRequiredToImprove("sLackRequiredToImprove", "You lack the required components to improve this item");

SettingT<GameSettingCollection> sLackRequiredSkillToImprove("sLackRequiredSkillToImprove",
    "You lack the required skill to improve this item");

SettingT<GameSettingCollection> sLackRequiredPerksToImprove("sLackRequiredPerksToImprove",
    "You lack the required perks to improve this item");

SettingT<GameSettingCollection> sLackRequiredPerkToImproveMagical("sLackRequiredPerkToImproveMagical",
    "You lack the perk to improve magical items");

SettingT<GameSettingCollection> sSmithingConfirm("sSmithingConfirm", "Do you want to improve this item?");
SettingT<GameSettingCollection> sWeaponEnchantments("sWeaponEnchantments", "WEAPON ENCHANTMENTS");
SettingT<GameSettingCollection> sArmorEnchantments("sArmorEnchantments", "ARMOR ENCHANTMENTS");
SettingT<GameSettingCollection> sSoulGems("sSoulGems", "SOUL GEMS");
SettingT<GameSettingCollection> sArmor("sArmor", "ARMOR");
SettingT<GameSettingCollection> sEnchanting("sEnchanting", "Enchanting");

SettingT<GameSettingCollection> sEnchantMenuDescription("sEnchantMenuDescription",
    "Choose an item to destroy and learn its Enchantment, or combine an Item, Enchantment, and Soul Gem to create magic items");

SettingT<GameSettingCollection> sItem("sItem", "Item");
SettingT<GameSettingCollection> sEnchantment("sEnchantment", "Enchantment");
SettingT<GameSettingCollection> sSoulGem("sSoulGem", "Soul Gem");
SettingT<GameSettingCollection> sPreviousSelection("sPreviousSelection", "Previous Selection");
SettingT<GameSettingCollection> sQuitEnchanting("sQuitEnchanting", "Quit enchanting?");
SettingT<GameSettingCollection> sEnchantItem("sEnchantItem", "Enchant item?");
SettingT<GameSettingCollection> sRenameItem("sRenameItem", "Rename Item");
SettingT<GameSettingCollection> sEnterItemName("sEnterItemName", "Enter Item Name");
SettingT<GameSettingCollection> sLearn("sLearn", "Learn");
SettingT<GameSettingCollection> sLearningEnchantments("sLearningEnchantments", "Learning Enchantments");
SettingT<GameSettingCollection> sEnchantmentsLearned("sEnchantmentsLearned", "You learned the %s enchantment from destroying this item.");

SettingT<GameSettingCollection> sEnchantDeconstructMenuDescription("sEnchantDeconstructMenuDescription",
    "Choose an item to destroy and learn its effects");

SettingT<GameSettingCollection> sConfirmDisenchant("sConfirmDisenchant",
    "Are you sure you want to destroy this item and learn its enchantment?");

SettingT<GameSettingCollection> sDisenchant("sDisenchant", "Disenchant");
SettingT<GameSettingCollection> sEnchantmentKnown("sEnchantmentKnown", "The enchantment on this item is already known");
SettingT<GameSettingCollection> sEnchantMustChooseItems("sEnchantMustChooseItems", "Choose an item, enchantment, and soul gem");
SettingT<GameSettingCollection> sEnchantInsufficientCharge("sEnchantInsufficientCharge", "Insufficient charge for enchantment");
SettingT<GameSettingCollection> sEnchantArmorIncompatible("sEnchantArmorIncompatible", "Chosen enchantment cannot be applied to this item");
SettingT<GameSettingCollection> sCreated("sCreated", "Created");
SettingT<GameSettingCollection> sPotionCreationFailed("sPotionCreationFailed", "Potion creation failed");
SettingT<GameSettingCollection> sDiscoveredEffects("sDiscoveredEffects", "Discovered effects");
SettingT<GameSettingCollection> sAlchemy("sAlchemy", "Alchemy");
SettingT<GameSettingCollection> sClearSelections("sClearSelections", "Clear Selections");
SettingT<GameSettingCollection> sAlchemyMenuDescription("sAlchemyMenuDescription", "Combine ingredients to make potions");
SettingT<GameSettingCollection> sIngredient("sIngredient", "Ingredient");
SettingT<GameSettingCollection> sOptional("sOptional", "Optional");
SettingT<GameSettingCollection> sAdd("sAdd", "Add");
SettingT<GameSettingCollection> sRemove("sRemove", "Remove");
SettingT<GameSettingCollection> sQuitAlchemy("sQuitAlchemy", "Quit alchemy?");
SettingT<GameSettingCollection> sCanNotTrainAnymore("sCanNotTrainAnymore", "You have reached your training limit for your current level.");
SettingT<GameSettingCollection> sCanNotTrainHigher("sCanNotTrainHigher", "This NPC cannot help you train any higher.");
SettingT<GameSettingCollection> sInsufficientGoldToTrain("sInsufficientGoldToTrain", "You have insufficient gold to train.");
SettingT<GameSettingCollection> sJourneyman("sJourneyman", "Journeyman");
SettingT<GameSettingCollection> sExpert("sExpert", "Expert");
SettingT<GameSettingCollection> sMaster("sMaster", "Master");
SettingT<GameSettingCollection> sNoviceDisplayName("sNoviceDisplayName", "Novice");
SettingT<GameSettingCollection> sApprenticeDisplayName("sApprenticeDisplayName", "Apprentice");
SettingT<GameSettingCollection> sJourneymanDisplayName("sJourneymanDisplayName", "Journeyman");
SettingT<GameSettingCollection> sExpertDisplayName("sExpertDisplayName", "Expert");
SettingT<GameSettingCollection> sMasterDisplayName("sMasterDisplayName", "Master");
BGSDefaultObject KeywordStimpakObject("KeywordStimpakObject_DO", 4, "This keyword is used to identify any stimpak-like objects.");

BGSDefaultObject StimpakObject("StimpackObject_DO", 48,
    "This is the object which is consumed when the player presses the Stimpak button in the menu.");

BGSDefaultObject SuperStimpakObject("SuperStimpackObject_DO", 48,
    "This is the object which is consumed when the player presses the Super Stimpak button in the menu.");

BGSDefaultObject RadAwayObject("RadAwayObject_DO", 48,
    "This is the object which is consumed when the player presses the RadAway button in the menu.");

BGSDefaultObject RadXObject("RadXObject_DO", 48,
    "This is the object which is consumed when the player presses the RadX button in the menu.");

BGSDefaultObject PipboyClean("PipboyCleanObject_DO", 29, "This is the cleaned version of the pipboy.");
BGSDefaultObject PipboyDusty("PipboyDustyObject_DO", 29, "This is the pipboy object that is in the player's inventory until it's cleaned.");

BGSDefaultObject PlayAnimOnActivateKeyword("PlayAnimOnActivateKeyword_DO", 4,
    "When an object with this keyword is used by the player he will exit the pipboy and play an animation.");

BGSDefaultObject StealthBoyObject("StealthBoyObject_DO", 48,
    "This is the object which is consumed when the player presses the StealthBoy button in the menu.");

BGSDefaultObject UnarmedPlayerWeapon_DO("UnarmedPlayerWeapon_DO", 43,
    "The unarmed weapon used to calculate the player's displayed attack stats when no weapon is equipped.");

BGSDefaultObject ShowWornItemsKeyword_DO("ShowWornItemsKeyword_DO", 4,
    "This keyword will allow the teammate container menu to show worn items.");

namespace MenuGameSettings {

bool IsStimpak(const TESForm &arForm) {
    return StimpakObject.QForm() && StimpakObject.QForm()->GetFormID() == arForm.GetFormID();
}

}  // namespace MenuGameSettings

BGSDefaultObject RepairKitObject("RepairKitObject_DO", 48, "This is the object which is consumed when the player uses a repair kit.");
BGSDefaultObject KeywordRepairKitObject("KeywordRepairKitObject_DO", 4, "This keyword is used to identify any repairkit-like objects.");
BGSDefaultObject KeywordPlayerCanRepairKit("KeywordPlayerCanRepairKit_DO", 4, "This identifies a robot that can receive a repairkit.");

namespace MenuGameSettings {

bool IsRepairKit(const TESForm &arForm) {
    return RepairKitObject.QForm() && RepairKitObject.QForm()->GetFormID() == arForm.GetFormID();
}

}  // namespace MenuGameSettings

BGSDefaultObject KeywordBasicPistol_DO("KeywordBasicPistol_DO", 4, "This keyword is used to identify any basic pistol weapons.");
BGSDefaultObject KeywordLaserType_DO("KeywordLaserType_DO", 4, "This keyword is used to identify any laser-type weapons.");
BGSDefaultObject KeywordPlasmaType_DO("KeywordPlasmaType_DO", 4, "This keyword is used to identify any plasma-type weapons.");
BGSDefaultObject KeywordShotgun_DO("KeywordShotgun_DO", 4, "This keyword is used to identify any shotgun weapons.");
BGSDefaultObject KeywordBasicRifle_DO("KeywordBasicRifle_DO", 4, "This keyword is used to identify any basic rifle weapons.");
BGSDefaultObject KeywordAssaultRifle_DO("KeywordAssaultRifle_DO", 4, "This keyword is used to identify any assault rifle weapons.");
BGSDefaultObject KeywordGaussRifle_DO("KeywordGaussRifle_DO", 4, "This keyword is used to identify any gauss rifle weapons.");
BGSDefaultObject KeywordLaserMusket_DO("KeywordLaserMusket_DO", 4, "This keyword is used to identify any laser musket weapons.");
BGSDefaultObject Keyword1HMeleeWeap_DO("Keyword1HMeleeWeap_DO", 4, "This keyword is used to identify any one-handed melee weapons.");
BGSDefaultObject Keyword2HMeleeWeap_DO("Keyword2HMeleeWeap_DO", 4, "This keyword is used to identify any two handed melee weapons.");
BGSDefaultObject KeywordH2HWeap_DO("KeywordH2HWeap_DO", 4, "This keyword is used to identify any hand-to-hand weapons.");

BGSDefaultObject KeywordMissileLauncher_DO("KeywordMissileLauncher_DO", 4,
    "This keyword is used to identify the Missile Launcher and variants.");

BGSDefaultObject KeywordFatman_DO("KeywordFatman_DO", 4, "This keyword is used to identify the Fatman and variants.");
BGSDefaultObject KeywordMinigun_DO("KeywordMinigun_DO", 4, "This keyword is used to identify the Minigun and variants.");
BGSDefaultObject KeywordGatlingLaser_DO("KeywordGatlingLaser_DO", 4, "This keyword is used to identify the Gatling Laser and variants.");
BGSDefaultObject KeywordCryolator_DO("KeywordCryolator_DO", 4, "This keyword is used to identify the Cryolator and variants.");
BGSDefaultObject KeywordFlamer_DO("KeywordFlamer_DO", 4, "This keyword is used to identify the Flamer and variants.");
BGSDefaultObject KeywordFlareGun_DO("KeywordFlareGun_DO", 4, "This keyword is used to identify the Flare Gun and variants.");
BGSDefaultObject KeywordGammaGun_DO("KeywordGammaGun_DO", 4, "This keyword is used to identify the Gamma Gun and variants.");
BGSDefaultObject KeywordJunkJet_DO("KeywordJunkJet_DO", 4, "This keyword is used to identify the Junk Jet and variants.");
BGSDefaultObject KeywordRailwayRifle_DO("KeywordRailwayRifle_DO", 4, "This keyword is used to identify the Railway Rifle and variants.");
BGSDefaultObject KeywordSyringer_DO("KeywordSyringer_DO", 4, "This keyword is used to identify the Syringer and variants.");
BGSDefaultObject KeywordBroadsider_DO("KeywordBroadsider_DO", 4, "This keyword is used to identify the Broadsider and variants.");
BGSDefaultObject KeywordAlienBlaster_DO("KeywordAlienBlaster_DO", 4, "This keyword is used to identify the Alien Blaster and variants.");
BGSDefaultObject KeywordRipper_DO("KeywordRipper_DO", 4, "This keyword is used to identify the Ripper and variants.");
BGSDefaultObject KeywordShishkebab_DO("KeywordShishkebab_DO", 4, "This keyword is used to identify the Shishkebab and variants.");
BGSDefaultObject KeywordBottlecapMine_DO("KeywordBottlecapMine_DO", 4, "This keyword is used to identify any bottlecap mine weapons.");
BGSDefaultObject KeywordCryoGrenade_DO("KeywordCryoGrenade_DO", 4, "This keyword is used to identify any cryo grenade weapons.");
BGSDefaultObject KeywordCryoMine_DO("KeywordCryoMine_DO", 4, "This keyword is used to identify any cryo mine weapons.");
BGSDefaultObject KeywordPulseGrenade_DO("KeywordPulseGrenade_DO", 4, "This keyword is used to identify any pulse grenade weapons.");
BGSDefaultObject KeywordPulseMine_DO("KeywordPulseMine_DO", 4, "This keyword is used to identify any pulse mine weapons.");
BGSDefaultObject KeywordPlasmaGrenade_DO("KeywordPlasmaGrenade_DO", 4, "This keyword is used to identify any plasma grenade weapons.");
BGSDefaultObject KeywordPlasmaMine_DO("KeywordPlasmaMine_DO", 4, "This keyword is used to identify any plasma mine weapons.");

BGSDefaultObject KeywordMolotovCocktail_DO("KeywordMolotovCocktail_DO", 4,
    "This keyword is used to identify any molotov cocktail weapons.");

BGSDefaultObject KeywordNukaGrenade_DO("KeywordNukaGrenade_DO", 4, "This keyword is used to identify any nuka grenade weapons.");
BGSDefaultObject KeywordNukaMine_DO("KeywordNukaMine_DO", 4, "This keyword is used to identify any nuka mine weapons.");
BGSDefaultObject PerkImmuneFire("PerkImmuneFire_DO", 95, "Perk indicating an actor is immune to fire.");
BGSDefaultObject PerkImmuneCold("PerkImmuneCold_DO", 95, "Perk indicating an actor is immune to cold.");
BGSDefaultObject PerkImmuneRadiation("PerkImmuneRadiation_DO", 95, "Perk indicating an actor is immune to radiation.");
BGSDefaultObject PerkImmunePoison("PerkImmunePoison_DO", 95, "Perk indicating an actor is immune to poison.");
BGSDefaultObject PerkBulletPenetration("PerkBulletPenetration_DO", 95, "Perk indicating an actor's bullets penetrate geometry.");

BGSDefaultObject WorkshopLocRefType_DO("WorkshopLocRefType_DO", 5,
    "Keyword used to mark a special ref in a given location as the workshop container for that location.");

BGSDefaultObject MapMarkerRefType_DO("MapMarkerRefType_DO", 5,
    "Keyword used to mark a special ref in a given location as the map marker for that location.");

BGSDefaultObject MapMarkerRaider_DO("MapMarkerRaider_DO", 4, "This is a map marker for a raider settlement.");
BGSDefaultObject MapMarkerVassal_DO("MapMarkerVassal_DO", 4, "This is a map marker for a vassal settlement.");
BGSDefaultObject MapMarkerAlwaysExclude_DO("MapMarkerAlwaysExclude_DO", 4, "This is a map marker that should never be shown.");

BGSDefaultObject NoFirstTimeLootKeyword_DO("NoFirstTimeLootKeyword_DO", 4,
    "This object will not be removed from a dead actor the first time the player loots the body.");

BGSDefaultObject VaultSuit_DO("VaultSuit_DO", 4, "This piece of armor is a vault suit.");
BGSDefaultObject HoloTapeFSound_DO("HoloTapeFXSound_DO", 132, "Sound played when holo tape starts playing.");

BGSDefaultObject FastTravelSkipEncumberanceTest_DO("FastTravelSkipEncumberanceTest_DO", 98,
    "When this actor value is not 0 the over encumbered test will be ignored for fast travel.");

SettingT<GameSettingCollection> sImmortalModeDeath("sImmortalModeDeath", "Player would have died.");

BGSDefaultObject ImmortalModeKillSound_DO("ImmortalModeKillSound_DO", 132,
    "Sound played when the player would have been killed while in Immortal Mode.");

SettingT<GameSettingCollection> fScopeEnteringFadeInSec("fScopeEnteringFadeInSec", 0.25f);
SettingT<GameSettingCollection> fScopeEnteringFadeOutSec("fScopeEnteringFadeOutSec", 0.75f);
SettingT<GameSettingCollection> fScopeExitingFadeInSec("fScopeExitingFadeInSec", 0.25f);
SettingT<GameSettingCollection> fScopeExitingFadeOutSec("fScopeExitingFadeOutSec", 0.25f);
BGSDefaultObject IronSightsSoundDefaultIn("IronSightsSoundDefaultIn", 132, "Default sound played when entering iron sights");
BGSDefaultObject IronSightsSoundDefaultOut("IronSightsSoundDefaultOut", 132, "Default sound played when exiting iron sights");
BGSDefaultObject IronSightsSoundWeaponAIn("IronSightsSoundWeaponAIn", 132, "Sound played when entering iron sights with Weapon A");
BGSDefaultObject IronSightsSoundWeaponAOut("IronSightsSoundWeaponAOut", 132, "Sound played when exiting iron sights with Weapon A");
BGSDefaultObject IronSightsSoundWeaponBIn("IronSightsSoundWeaponBIn", 132, "Sound played when entering iron sights with Weapon B");
BGSDefaultObject IronSightsSoundWeaponBOut("IronSightsSoundWeaponBOut", 132, "Sound played when exiting iron sights with Weapon B");
BGSDefaultObject IronSightsSoundWeaponCIn("IronSightsSoundWeaponCIn", 132, "Sound played when entering iron sights with Weapon C");
BGSDefaultObject IronSightsSoundWeaponCOut("IronSightsSoundWeaponCOut", 132, "Sound played when exiting iron sights with Weapon C");
BGSDefaultObject IronSightsSoundWeaponDIn("IronSightsSoundWeaponDIn", 132, "Sound played when entering iron sights with Weapon D");
BGSDefaultObject IronSightsSoundWeaponDOut("IronSightsSoundWeaponDOut", 132, "Sound played when exiting iron sights with Weapon D");
BGSDefaultObject IronSightsSoundWeaponEIn("IronSightsSoundWeaponEIn", 132, "Sound played when entering iron sights with Weapon E");
BGSDefaultObject IronSightsSoundWeaponEOut("IronSightsSoundWeaponEOut", 132, "Sound played when exiting iron sights with Weapon E");
BGSDefaultObject IronSightsSoundWeaponFIn("IronSightsSoundWeaponFIn", 132, "Sound played when entering iron sights with Weapon F");
BGSDefaultObject IronSightsSoundWeaponFOut("IronSightsSoundWeaponFOut", 132, "Sound played when exiting iron sights with Weapon F");

BGSDefaultObject IronSightsSoundWeaponAKeyword("IronSightsSoundWeaponAKeyword", 4,
    "Keyword used to identify weapons that play iron sights sounds");

BGSDefaultObject IronSightsSoundWeaponBKeyword("IronSightsSoundWeaponBKeyword", 4,
    "Keyword used to identify weapons that play iron sights sounds");

BGSDefaultObject IronSightsSoundWeaponCKeyword("IronSightsSoundWeaponCKeyword", 4,
    "Keyword used to identify weapons that play iron sights sounds");

BGSDefaultObject IronSightsSoundWeaponDKeyword("IronSightsSoundWeaponDKeyword", 4,
    "Keyword used to identify weapons that play iron sights sounds");

BGSDefaultObject IronSightsSoundWeaponEKeyword("IronSightsSoundWeaponEKeyword", 4,
    "Keyword used to identify weapons that play iron sights sounds");

BGSDefaultObject IronSightsSoundWeaponFKeyword("IronSightsSoundWeaponFKeyword", 4,
    "Keyword used to identify weapons that play iron sights sounds");

BGSDefaultObject HardcoreModeSettingsFormList("HardcoreModeSettingsFormList", 94, "Form list for hard core settings");

BGSDefaultObject HC_ActorValueCausesAlchemyItemRepopulateList("HC_ActorValueCausesAlchemyItemRepopulateList", 94,
    "Form list for actor values that update pipboy alchemy stats display");

SettingT<GameSettingCollection> sModMenuCannotDetach("sModMenuCannotDetach", "Mod cannot be detached.");
SettingT<GameSettingCollection> sModMenuNone("sModMenuNone", "None");
SettingT<GameSettingCollection> sModMenuNoArmorToMod("sModMenuNoArmorToMod", "You have no armor to modify.");
SettingT<GameSettingCollection> sModMenuNoWeaponsToMod("sModMenuNoWeaponsToMod", "You have no weapons to modify.");
SettingT<GameSettingCollection> sModMenuNoPowerArmorToMod("sModMenuNoPowerArmorToMod", "No pieces equipped on Power Armor to modify.");
SettingT<GameSettingCollection> sScrapItem("sScrapItem", "Scrap item?");
SettingT<GameSettingCollection> sExitWorkbenchMenu("sExitWorkbenchMenu", "Exit Workbench?");
SettingT<GameSettingCollection> sModMenuCannotBuild("sModMenuCannotBuild", "Requirements not met.");

BGSDefaultObject ModMenuSlotKeywordList("ModMenuSlotKeywordList", 94,
    "This form list should contain keywords for all possible slots, in the order they should appear in the menu.");

SettingT<GameSettingCollection> fWorkbenchExperienceMult("fWorkbenchExperienceMult", 0.5f);
SettingT<GameSettingCollection> fWorkbenchExperienceBase("fWorkbenchExperienceBase", 0.0f);
SettingT<GameSettingCollection> fWorkbenchExperienceMax("fWorkbenchExperienceMax", 200.0f);

BGSDefaultObject RobotModMenuBaseBot("RobotModMenuBaseBot", 45,
    "This is the robot used for the robot mod menu if the player has no follower.");

SettingT<GameSettingCollection> sBaseBot("sBaseBot", "Construct new bot.");
SettingT<GameSettingCollection> sSelectBotToMod("sSelectBotToMod", "Select Bot:");
SettingT<GameSettingCollection> sPresenceInMenu("sPresenceInMenu", "In Menu");
SettingT<GameSettingCollection> sPresencePlayingLevel("sPresencePlayingLevel", "Level: %d");

BGSDefaultObject RobotWorkBench_Codsworth("RobotWorkBench_Codsworth", 45,
    "A form Robot Workbench utilizes to check for replacing mods upon entering the build a bot menu");

BGSDefaultObject RobotWorkBench_CodsworthOriginalModList("RobotWorkBench_CodsworthOriginalModList", 94,
    "Mods attached to the original Codsworth reference.");

BGSDefaultObject RobotWorkBench_CodsworthReplacementModList("RobotWorkBench_CodsworthReplacementModList", 94,
    "DLC01 mods which should replace the mods contained in the CodsworthOriginalModList default object.  Order of mods should match between the two lists.");

BGSDefaultObject RobotWorkBench_Curie("RobotWorkBench_Curie", 45,
    "A form Robot Workbench utilizes to check for replacing mods upon entering the build a bot menu");

BGSDefaultObject RobotWorkBench_CurieOriginalModList("RobotWorkBench_CurieOriginalModList", 94,
    "Mods attached to the original Curie reference.");

BGSDefaultObject RobotWorkBench_CurieReplacementModList("RobotWorkBench_CurieReplacementModList", 94,
    "DLC01 mods which should replace the mods contained in the RobotWorkBench_CurieOriginalModList default object.  Order of mods should match between the two lists.");

BGSDefaultObject RobotWorkBench_RaceChangeList("RobotWorkBench_RaceChangeList", 94,
    "A list of races which are changed to when a mod is selected from the RobotWorkBench_ModRaceChangeList form list.");

BGSDefaultObject RobotWorkBench_ModRaceChangeList("RobotWorkBench_ModRaceChangeList", 94,
    "List of lists of mods correspond to races held in RobotWorkBench_RaceChangeList.");

BGSDefaultObject RobotWorkBench_ModExclusionList("RobotWorkBench_ModExclusionList", 94,
    "A list of mods which when added to a bot cause the removal of the corresponding entry in RobotWorkBench_ModExclusionRemovalList.");

BGSDefaultObject RobotWorkBench_ModExclusionRemovalList("RobotWorkBench_ModExclusionRemovalList", 94,
    "A list of mods which are removed when the corresponding mod from  RobotWorkBench_ModExclusionList is added to the bot.");

BGSDefaultObject RobotWorkBench_TopSlotList("RobotWorkBench_TopSlotList", 94, "A list of attach points used to fill the top level slots.");

BGSDefaultObject RobotWorkBench_SlotSubLists("RobotWorkBench_SlotSubLists", 94,
    "A list of form lists used to fill the second level of slots.");

BGSDefaultObject RobotWorkBench_ModIndexPrefixLists("RobotWorkBench_ModIndexPrefixLists", 94,
    "A list of form lists used to define the prefixes for a mod at a particular index in the mod list menu.");

BGSDefaultObject RobotWorkBench_ModIndexPrefix_ModSlotOnly("RobotWorkBench_ModIndexPrefix_ModSlotOnly", 4,
    "Keyword that can be added to the entries of RobotWorkBench_ModIndexPrefixLists to indicate the prefix should only be shown for mods without entries selected.");

BGSDefaultObject RobotWorkBench_TorsoKeyword("RobotWorkBench_TorsoKeyword", 4,
    "Keyword used to build list of torso mods for the Robot Workbench.");

BGSDefaultObject RobotWorkBench_LegsKeyword("RobotWorkBench_LegsKeyword", 4,
    "Keyword used to build list of leg mods for the Robot Workbench.");

BGSDefaultObject RobotWorkBench_EquipWeapFirstKeywordList("RobotWorkBench_EquipWeapFirstKeywordList", 94,
    "List of keywords used to equipped weapons first in the Robot Workbench.");

BGSDefaultObject RobotWorkBench_ModIndexAssignmentList("RobotWorkBench_ModIndexAssignmentList", 94,
    "A list of form lists used to specify mods which can only be placed at certain indices.");

BGSDefaultObject RobotWorkBench_DefaultBotRecipe("RobotWorkBench_DefaultBotRecipe", 143, "Recipe to build the default bot.");

namespace {

BGSDefaultObject AtomicCommand_HolotapeGame_DO("AtomicCommand_HolotapeGame_DO", 50, "Atomic Command Holotape Game");
BGSDefaultObject ZetaInvaders_HolotapeGame_DO("ZetaInvaders_HolotapeGame_DO", 50, "Zeta Invaders Holotape Game");
BGSDefaultObject Pipfall_HolotapeGame_DO("Pipfall_HolotapeGame_DO", 50, "Pipfall Holotape Game");
BGSDefaultObject RedMenace_HolotapeGame_DO("RedMenace_HolotapeGame_DO", 50, "Red Menace Holotape Game");
BGSDefaultObject Grognak_HolotapeGame_DO("Grognak_HolotapeGame_DO", 50, "Grognak Holotape Game");
BGSDefaultObject DLC_HolotapeGame1_DO("DLC_HolotapeGame1_DO", 50, "Future Use Holotape Game");

}  // namespace
