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

namespace `anonymous-namespace' {

struct InspectModeRepeatHandler : public BSInputEventUser {
protected:
    InspectModeRepeatHandler(const `anonymous-namespace'::InspectModeRepeatHandler &);
public:
    InspectModeRepeatHandler();
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    bool QProcessInputEvent() const;
    void SetProcessInputEvent(bool);
    const BSFixedString * QLastButtonPressed() const;
protected:
    `anonymous-namespace'::InspectModeRepeatHandler & operator=(const `anonymous-namespace'::InspectModeRepeatHandler &);
    float RepeatTimer;  // 0x10
    const float fRepeatRate;  // 0x14
    const BSFixedString * pLastEvent;  // 0x18
    bool ProcessInput;  // 0x20
};

class ScrapItemCallback : public ExamineConfirmMenu::ICallback {
public:
    ScrapItemCallback(ExamineMenu *, unsigned int);
    virtual void OnAccept();
    unsigned int ItemIndex;  // 0x10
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
    ApplyChangesFunctor(const `anonymous-namespace'::ApplyChangesFunctor &);
public:
    ApplyChangesFunctor(TESBoundObject *, BGSObjectInstanceExtra *, const BGSMod::Attachment::Mod *, unsigned char, bool, bool, char);
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
    bool QShouldSplitStacks() const;
private:
    `anonymous-namespace'::ApplyChangesFunctor & operator=(const `anonymous-namespace'::ApplyChangesFunctor &);
    BGSObjectInstanceExtra * pExtra;  // 0x10
    TESBoundObject * pObject;  // 0x18
    const BGSMod::Attachment::Mod * pMod;  // 0x20
    unsigned char cRank;  // 0x28
    bool bRemove;  // 0x29
    bool ExcludeTemporary;  // 0x2a
    char ucFavoriteIndex;  // 0x2b
};

class FindFormFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    FindFormFunc(TESForm *);
    virtual void Visit(unsigned int, const Scaleform::GFx::Value &);
    Scaleform::GFx::Value Item;  // 0x8
    TESForm * pForm;  // 0x28
    bool bfound;  // 0x30
};

class MiscItemFinder {
    MiscItemFinder(const `anonymous-namespace'::MiscItemFinder &);
public:
    MiscItemFinder(ExamineMenu &, TESBoundObject *, Scaleform::GFx::Value *, Scaleform::GFx::Movie &, unsigned int, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *, const BGSInventoryList &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    unsigned int QAccountedFor();
private:
    `anonymous-namespace'::MiscItemFinder & operator=(const `anonymous-namespace'::MiscItemFinder &);
    BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > RequiredItems;  // 0x0
    TESBoundObject * pSearchIngredient;  // 0x20
    Scaleform::GFx::Value * pOutItemsA;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;  // 0x30
    unsigned int uiCount;  // 0x38
    unsigned int uiAccountedFor;  // 0x3c
};

class ComponentCountVerifyFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    ComponentCountVerifyFunc(Scaleform::GFx::Value &, Scaleform::GFx::Value &);
    virtual void Visit(unsigned int, const Scaleform::GFx::Value &);
    unsigned int uiComponentSatisfiedCount;  // 0x8
protected:
    Scaleform::GFx::Value CategoryList;  // 0x10
    Scaleform::GFx::Value ComponentsEntryList;  // 0x30
};

class RemoveUsedCountFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    RemoveUsedCountFunc(Scaleform::GFx::Value &, Scaleform::GFx::Value &, unsigned int, unsigned int, int);
    virtual void Visit(unsigned int, const Scaleform::GFx::Value &);
protected:
    Scaleform::GFx::Value CategoryObj;  // 0x8
    Scaleform::GFx::Value EntryList;  // 0x28
    unsigned int uiFormID;  // 0x48
    unsigned int uiCurrentlyProvided;  // 0x4c
    int iFilter;  // 0x50
};

class CheckItemSelectListFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    CheckItemSelectListFunc();
    virtual void Visit(unsigned int, const Scaleform::GFx::Value &);
    bool bCompleteSet;  // 0x8
};

class FillConfirmListFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    FillConfirmListFunc(const char *);
    virtual void Visit(unsigned int, const Scaleform::GFx::Value &);
    const char * GetText();
    char pText[2048];  // 0x8
};

}  // namespace `anonymous-namespace'
