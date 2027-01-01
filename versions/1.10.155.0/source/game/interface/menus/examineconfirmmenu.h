#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSTArrayHeapAllocator;
class ButtonEvent;
class ExamineMenu;
class InputEvent;
class TESBoundObject;
class TESForm;
class ThumbstickEvent;
class UIMessage;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
namespace BGSTypedFormValuePair { union SharedVal; }

class ExamineConfirmMenu : public GameMenuBase {
public:
    enum CONFIRM_TYPE {
        CONFIRM_SIMPLE,
        CONFIRM_BUILD,
        CONFIRM_SCRAP,
        CONFIRM_REPAIR_FAILURE,
    };
    class ICallback {
    public:
        virtual ~ICallback();
        virtual void OnAccept() = 0;
        ICallback(ExamineMenu * apThisMenu);
    protected:
        ExamineMenu * pThisMenu;  // 0x8
    };
    struct InitData {
        virtual ~InitData();
        InitData(const char * apConfirmQuestion, const char * apButtonLabel, bool aHasCancelButton);
        BSFixedString ConfirmQuestion;  // 0x8
        BSFixedStringCS ButtonLabel;  // 0x10
        ExamineConfirmMenu::CONFIRM_TYPE ConfirmType;  // 0x18
        bool HasCancelButton;  // 0x1c
    };
    struct InitDataBuild : public ExamineConfirmMenu::InitData {
        InitDataBuild(const char * apConfirmQuestion, const char * apButtonLabel, const BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> & arRequiredItemsA, const BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > & arConsumedItemsA);
        const BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> & rRequiredItemsA;  // 0x20
        BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> ConsumedItemsA;  // 0x28
    };
    struct InitDataScrap : public ExamineConfirmMenu::InitData {
        InitDataScrap(const char * apConfirmQuestion, const char * apButtonLabel, const char * apScrapSourceName, const BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> & arScrapResultsA);
        BSFixedStringCS ScrapSourceName;  // 0x20
        BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> ScrapResultsA;  // 0x28
    };
    struct InitDataRepairFailure : public ExamineConfirmMenu::InitData {
        InitDataRepairFailure(const BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> & arRequiredItemsA);
        const BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> & rRequiredItemsA;  // 0x20
        BSTHashMap<TESBoundObject *, unsigned int, BSTDefaultScatterTable> AvailableComponents;  // 0x28
    };
    ExamineConfirmMenu(const UIMessage &);
    virtual ~ExamineConfirmMenu();
    static bool QIsOpen();
    static bool QLastResult();
    static ExamineConfirmMenu::ICallback * QConfirmCallback();
    static void SetConfirmCallback(ExamineConfirmMenu::ICallback * apCallback);
    static bool GetAndClearConfirmDebounce();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    virtual void MapCodeObjectFunctions();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
private:
    void Initialize(ExamineConfirmMenu::InitData * apData);
    static ExamineConfirmMenu::ICallback * pConfirmCallback;
    static bool ConfirmDebounce;
    Scaleform::GFx::Value ConfirmObj;  // 0xe0
};
