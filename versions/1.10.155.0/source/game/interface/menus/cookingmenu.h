#pragma once
#include "bscore/bstarray.h"
#include "game/interface/menus/examinemenu.h"
#include "scaleform/gfx/gfx_player.h"

class BGSConstructibleObject;
class BGSInventoryItem;
class BSTArrayHeapAllocator;
class TESBoundObject;
class UIMessage;
namespace Scaleform { namespace GFx { class Value; }}

class CookingMenu : public ExamineMenu {
public:
    CookingMenu(const UIMessage &);
    virtual ~CookingMenu();
protected:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void AttachModToPreview(bool);
    virtual void BuildConfirmed(bool);
    virtual void BuildPossibleModList(TESBoundObject *);
    virtual void CreateModdedInventoryItem();
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem &, unsigned int) const;
    virtual const char * GetMenuName() const;
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params & arParams);
    virtual void RevertToInventoryItem();
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value & aEntryList);
    virtual void UpdateItemCard(bool abCompare);
    virtual void UpdateModChoiceList();
    virtual void UpdateModSlotList();
private:
    void FindValidRecipesAndCategories();
    BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator> AvailableRecipes;  // 0x810
    bool bFilledModSlots;  // 0x828
    bool bSelectedValidRecipe;  // 0x829
};
