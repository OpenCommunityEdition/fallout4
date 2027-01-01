#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bsdevices/bsinputevent.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/misc/bgsinventoryitem.h"

class BGSInventoryItem;
class BGSInventoryList;
class BGSObjectInstanceExtra;
class BSFixedString;
class BSTArrayHeapAllocator;
class ButtonEvent;
class ExamineMenu;
class InputEvent;
class TESBoundObject;
class TESForm;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace BGSTypedFormValuePair { union SharedVal; }
namespace Scaleform { namespace GFx { class Movie; class Value; }}

namespace {

struct InspectModeRepeatHandler : public BSInputEventUser {
protected:
    InspectModeRepeatHandler(const InspectModeRepeatHandler &);
public:
    InspectModeRepeatHandler();
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    bool QProcessInputEvent() const;
    void SetProcessInputEvent(bool);
    const BSFixedString *QLastButtonPressed() const;
protected:
    InspectModeRepeatHandler & operator=(const InspectModeRepeatHandler &);
    float RepeatTimer;
    const float fRepeatRate;
    const BSFixedString *pLastEvent;
    bool ProcessInput;
};

class ScrapItemCallback : public ExamineConfirmMenu::ICallback {
public:
    ScrapItemCallback(ExamineMenu *, unsigned int);
    virtual void OnAccept();
    unsigned int ItemIndex;
};

class ExitCallback : public ExamineConfirmMenu::ICallback {
public:
    ExitCallback(ExamineMenu *);
    virtual void OnAccept();
};

class ModConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    ModConfirmCallback(ExamineMenu *);
    virtual void OnAccept();
};

class ApplyChangesFunctor : public BGSInventoryItem::StackDataWriteFunctor {
    ApplyChangesFunctor(const ApplyChangesFunctor &);
public:
    ApplyChangesFunctor(TESBoundObject *, BGSObjectInstanceExtra *, const BGSMod::Attachment::Mod *, unsigned char, bool, bool, char);
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
    bool QShouldSplitStacks() const;
private:
    ApplyChangesFunctor & operator=(const ApplyChangesFunctor &);
    BGSObjectInstanceExtra *pExtra;
    TESBoundObject *pObject;
    const BGSMod::Attachment::Mod *pMod;
    unsigned char cRank;
    bool bRemove;
    bool ExcludeTemporary;
    char ucFavoriteIndex;
};

class FindFormFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    FindFormFunc(TESForm *);
    virtual void Visit(unsigned int, const Scaleform::GFx::Value &);
    Scaleform::GFx::Value Item;
    TESForm *pForm;
    bool bfound;
};

class MiscItemFinder {
    MiscItemFinder(const MiscItemFinder &);
public:
    MiscItemFinder(ExamineMenu &, TESBoundObject *, Scaleform::GFx::Value *, Scaleform::GFx::Movie &, unsigned int,
                   BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *, const BGSInventoryList &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    unsigned int QAccountedFor();
private:
    MiscItemFinder & operator=(const MiscItemFinder &);
    BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > RequiredItems;
    TESBoundObject *pSearchIngredient;
    Scaleform::GFx::Value *pOutItemsA;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    unsigned int uiCount;
    unsigned int uiAccountedFor;
};

class ComponentCountVerifyFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    ComponentCountVerifyFunc(Scaleform::GFx::Value &, Scaleform::GFx::Value &);
    virtual void Visit(unsigned int, const Scaleform::GFx::Value &);
    unsigned int uiComponentSatisfiedCount;
protected:
    Scaleform::GFx::Value CategoryList;
    Scaleform::GFx::Value ComponentsEntryList;
};

class RemoveUsedCountFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    RemoveUsedCountFunc(Scaleform::GFx::Value &, Scaleform::GFx::Value &, unsigned int, unsigned int, int);
    virtual void Visit(unsigned int, const Scaleform::GFx::Value &);
protected:
    Scaleform::GFx::Value CategoryObj;
    Scaleform::GFx::Value EntryList;
    unsigned int uiFormID;
    unsigned int uiCurrentlyProvided;
    int iFilter;
};

class CheckItemSelectListFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    CheckItemSelectListFunc();
    virtual void Visit(unsigned int, const Scaleform::GFx::Value &);
    bool bCompleteSet;
};

class FillConfirmListFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    FillConfirmListFunc(const char *);
    virtual void Visit(unsigned int, const Scaleform::GFx::Value &);
    const char *GetText();
    char pText[2048];
};

}  // namespace
