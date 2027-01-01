#pragma once
#include "game/interface/menus/pipboysubmenu.h"

class BSFixedString;
class BSFixedStringCS;
class BSTArrayHeapAllocator;
class PipboyObject;
class TESBoundObject;
template <class T, class U> class BSTArray;
namespace Scaleform { namespace GFx { class Value; }}

class PipboyInventoryMenu : public PipboySubMenu {
public:
    PipboyInventoryMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj);
    virtual void UpdateData();
    void UpdateSelectionData(int aSelectedIndex, Scaleform::GFx::Value &arItemInfoObj, Scaleform::GFx::Value &arPaperDollInfoObj,
                             Scaleform::GFx::Value &arInventoryPage);
    void UpdateItem3D(int aSelectedIndex);
    void OnSelectItem(int aiSelectedIndex);
    bool ExamineCurrentItem(int aiSelectedIndex);
    void DropCurrentItem(int aiSelectedIndex, unsigned int auiCount);
    void UpdatePageFilter();
    void OnNewTab(unsigned int auiStoredTabs);
    void DisableItem3D();
    void EnableItem3D();
    unsigned int GetTabByFilter(int aiFilterVal);
    void UpdateStoredSelections();
    static void ClearStoredSelections();
    void ToggleNextValidSort(Scaleform::GFx::Value aInvPage);
    void SetItemSortingForTab();
    void HandleInventoryUpdate();
    void SetQuickkey(int aSelectedIndex, int aQuickkeyIndex);
    static void ToggleComponentFavorite(unsigned int aComponentID);
    static void UpdateConditionalDataEntry(const PipboyObject *apDataSource, const BSFixedString &aKeyOfType,
                                           const BSFixedString &aKeyToUse, const BSFixedStringCS &aScaleformKeyToUse,
                                           Scaleform::GFx::Value &rValueToModify);
    static void UseItem(const unsigned int handleID, const unsigned int uistackID, bool &bsuccess, bool &bupdate);
    static void DropItem(const unsigned int handleID, BSTArray<unsigned int, BSTArrayHeapAllocator> &stackIDs, unsigned int auiCount);
    static void SortItems(unsigned int aFilterIndex);
private:
    void PopulateItemcard(const PipboyObject *pitemDataEntry, Scaleform::GFx::Value &arItemInfoObj);
    void PopulatePaperdollInfo(const PipboyObject *pitemDataEntry, Scaleform::GFx::Value &arPaperDollInfoObj);
    int DoSelectItem(int aiSelectedIndex);
    static bool ReadItem(TESBoundObject *apObj, const unsigned int aHandleID, const unsigned int auiStackID, bool &arItemWasConsumed);
    static void PlayHolotape(TESBoundObject *pobj);
    bool ShouldLoadItem3D(const PipboyObject *apItemDataEntry);
    void LoadCurrentItem3D(const PipboyObject *apItemDataEntry);
public:
    static const BSFixedStringCS ScaleformInventoryRootObjectNameSC;
    static const BSFixedStringCS ScaleformInvFilterNameSC;
    static const BSFixedStringCS ScaleformInvSelectedItemSC;
    static const BSFixedStringCS ScaleformSortModeSC;
    static const BSFixedStringCS ScaleformTextKeySC;
    static const BSFixedStringCS ScaleformFormIDKeySC;
    static const BSFixedStringCS ScaleformNodeIDKeySC;
    static const BSFixedStringCS ScaleformCountKeySC;
    static const BSFixedStringCS ScaleformEquipStateKeySC;
    static const BSFixedStringCS ScaleformFavoriteKeySC;
    static const BSFixedStringCS ScaleformTaggedForSearchKeySC;
    static const BSFixedStringCS ScaleformDifferenceKeySC;
    static const BSFixedStringCS ScaleformDiffRatingKeySC;
    static const BSFixedStringCS ScaleformDurationKeySC;
    static const BSFixedStringCS ScaleformValueKeySC;
    static const BSFixedStringCS ScaleformPrecisionKeySC;
    static const BSFixedStringCS ScaleformDamageTypeKeySC;
    static const BSFixedStringCS ScaleformFilterFlagKeySC;
    static const BSFixedStringCS ScaleformComponentsKeySC;
    static const BSFixedStringCS ScaleformItemCardWeightKeySC;
    static const BSFixedStringCS ScaleformItemCardValueKeySC;
    static const BSFixedStringCS ScaleformItemCardAccuracyKeySC;
    static const BSFixedStringCS ScaleformItemCardRangeKeySC;
    static const BSFixedStringCS ScaleformItemCardRoFKeySC;
    static const BSFixedStringCS ScaleformItemCardDamageKeySC;
    static const BSFixedStringCS ScaleformItemCardRatioFormatSC;
    static const BSFixedStringCS ScaleformItemCardHealthKeySC;
    static const BSFixedStringCS ScaleformItemCardHPKeySC;
    static const BSFixedStringCS ScaleformItemCardDefenseRatingKeySC;
    static const BSFixedStringCS ScaleformItemCardChargeKeySC;
    static const BSFixedStringCS ScaleformPaperdollKeySC;
    static const BSFixedStringCS ScaleformUnderwearKeySC;
    static const BSFixedStringCS ScaleformInvComponentKeySC;
    static const BSFixedStringCS ScaleformComponentOwnersKeySC;
    static const BSFixedStringCS ScaleformComponentFormIDKeySC;
    static const BSFixedStringCS ScaleformHolotapeKeySC;
    static const BSFixedStringCS ScaleformHPGainKeySC;
    static const BSFixedStringCS ScaleformShowAsPercentKeySC;
    static const BSFixedStringCS ScaleformScaleWithDurationKeySC;
    static const BSFixedStringCS ScaleformFavoriteItemsKeySC;
    static const BSFixedStringCS ScaleformFavIconTypeKeySC;
    static const BSFixedStringCS ScaleformCanFavoriteKeySC;
    static const BSFixedStringCS ScaleformIsLegendaryKeySC;
    static const BSFixedStringCS ScaleformShowAsDescriptionKeySC;
    static const BSFixedStringCS ScaleformAmmoTextKeySC;
    static const BSFixedStringCS ScaleformAmmoCountKeySC;
    static const unsigned int NumTabsSC;
};
