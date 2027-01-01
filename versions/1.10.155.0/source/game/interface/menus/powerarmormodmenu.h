#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/gameenums.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BGSInventoryItem;
class InventoryUserUIInterfaceEntry;
class NiAVObject;
class TESObjectREFR;
class UIMessage;
template <int T, int U> class BSUntypedPointerHandle;
namespace Scaleform { namespace GFx { class Value; }}

extern char g_pPowerArmorModMenuNameA[];

class PowerArmorModMenu : public ExamineMenu {
public:

    PowerArmorModMenu(const UIMessage &)
        : ExamineMenu(Highlight_World), RepairData(nullptr, static_cast<TESBoundObject *>(nullptr), 0), bQueuedPreviewedPieceAttach(false) {}

    virtual ~PowerArmorModMenu();
    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry &arEntry) const;
protected:
    virtual void BuildCanceled();
    virtual void BuildConfirmed(bool);
    virtual void CreateModdedInventoryItem();
    virtual const char *GetBuildConfirmButtonLabel() const;
    virtual void GetBuildConfirmQuestion(char *apBufferA, unsigned int aBufferLength) const;
    virtual bool GetCanRepairSelectedItem();
    virtual NiAVObject *GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const { return GetCurrent3D() != nullptr; }
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem &arItem, unsigned int auiStackID) const;
    virtual const char *GetMenuName() const;
    virtual bool GetWorkbenchHasInventory() const;
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj(BSPointerHandle<TESObjectREFR> ahOwner,
                                          const InventoryUserUIInterfaceEntry &arEntry, Scaleform::GFx::Value &arItemObj);
    virtual void PreDisplay();
    virtual const WorkbenchMenuBase::ModChoiceData *QCurrentModChoiceData() const;
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params &arParams);
    virtual void RepairSelectedItem();
    virtual void SetFilter();
    virtual void ShowBuildFailureMessage();
    virtual void ShowCurrent3D();
    virtual void ToggleItemEquipped();
    virtual void UpdateModChoiceList();
    void AddTemporaryItemsToPlayer();
    void AttachPreviewedPiece();
    void EquipSelectedItem();
    void RemovePreviewedPiece();
    void UnequipSelectedItem();
private:
    WorkbenchMenuBase::ModChoiceData RepairData;
    bool bQueuedPreviewedPieceAttach;
};
