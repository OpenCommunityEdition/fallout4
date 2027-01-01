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
        virtual ~ICallback() {}
        virtual void OnAccept() = 0;
        ICallback(ExamineMenu *apThisMenu) : pThisMenu(apThisMenu) {}
    protected:
        ExamineMenu *pThisMenu;
    };
    struct InitData {
        virtual ~InitData() {}
        InitData(const char *apConfirmQuestion, const char *apButtonLabel, bool aHasCancelButton);
        BSFixedString ConfirmQuestion;
        BSFixedStringCS ButtonLabel;
        ExamineConfirmMenu::CONFIRM_TYPE ConfirmType;
        bool HasCancelButton;
    };
    struct InitDataBuild : public ExamineConfirmMenu::InitData {
        InitDataBuild(const char *apConfirmQuestion, const char *apButtonLabel,
                      const BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> &arRequiredItemsA,
                      const BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > &arConsumedItemsA);
        const BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> &rRequiredItemsA;
        BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> ConsumedItemsA;
    };
    struct InitDataScrap : public ExamineConfirmMenu::InitData {
        InitDataScrap(const char *apConfirmQuestion, const char *apButtonLabel, const char *apScrapSourceName,
                      const BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> &arScrapResultsA);
        BSFixedStringCS ScrapSourceName;
        BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> ScrapResultsA;
    };
    struct InitDataRepairFailure : public ExamineConfirmMenu::InitData {
        InitDataRepairFailure(const BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> &arRequiredItemsA);
        const BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> &rRequiredItemsA;
        BSTHashMap<TESBoundObject *, unsigned int, BSTDefaultScatterTable> AvailableComponents;
    };
    ExamineConfirmMenu(const UIMessage &);
    virtual ~ExamineConfirmMenu();
    static bool QIsOpen();
    static bool QLastResult();
    static ExamineConfirmMenu::ICallback *QConfirmCallback() { return pConfirmCallback; }
    static void SetConfirmCallback(ExamineConfirmMenu::ICallback *apCallback);

    static bool GetAndClearConfirmDebounce() {
        bool bDebounce = ConfirmDebounce;
        ConfirmDebounce = false;
        return bDebounce;
    }

    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    virtual void MapCodeObjectFunctions();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
private:
    void Initialize(ExamineConfirmMenu::InitData *apData);
    static ExamineConfirmMenu::ICallback *pConfirmCallback;
    static bool ConfirmDebounce;
    Scaleform::GFx::Value ConfirmObj;
};
