#pragma once
#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class Actor;
class BSAnimationGraphManager;
class BShkbAnimationGraph;
class IDebugText;
class NiControllerManager;
class TESRace;

extern BSTimer appTimer;

class DebugTextAnimation : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    class AnimEventSink : public BSTEventSink<BSAnimationGraphEvent> {
    public:
        class EventData {
        public:
            EventData(const BSAnimationGraphEvent &arGraphEventC, bool abFromGraph, bool abFailed)
                : NameC(arGraphEventC.TagC),
                  PayloadC(arGraphEventC.PayloadC),
                  fLifeTime(0.0f),
                  fStartTime(appTimer.GetTimeSeconds()),
                  bFromGraph(abFromGraph),
                  bFailed(abFailed) {}
        private:
            EventData &operator=(const EventData &);
        public:
            const BSFixedString NameC;
            const BSFixedString PayloadC;
            float fLifeTime;
            float fStartTime;
            bool bFromGraph;
            bool bFailed;
        };
        AnimEventSink();
        void SetRefr(BSPointerHandle<TESObjectREFR> ahSelectedRefHandle);
        void Clean();
        void Update(float afTimeDelta);
        virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &arEventC, BSTEventSource<BSAnimationGraphEvent> *apSrc);
        const BSTArray<EventData> &QEventA() const { return GraphEventA; }
        const BSPointerHandle<TESObjectREFR> &QTargetedRefr() const { return hRefHandle; }
    private:
        AnimEventSink &operator=(const AnimEventSink &);
        void RemoveExpiredEvents(BSTArray<EventData> &arEventA);
        void UpdateEventTime(float afTimeDelta, BSTArray<EventData> &arEventA);
        BSTArray<EventData> GraphEventA;
        BSPointerHandle<TESObjectREFR> hRefHandle;
    };
    DebugTextAnimation(TESObjectREFR *apSelectedReference);
    virtual void RenderPage(IDebugText *apDebugText, int aiScreenSubPage);
    virtual int GetNumSubPages();
    static bool AddVariableFilter(const BSFixedString &arFilter);
    static bool RemoveVariableFilter(const BSFixedString &arFilter);
    static void ClearVariableFilters();
    static void SetDependentManagerDebugID(int aiDependentManagerToDebug) { iDependentManagerID = aiDependentManagerToDebug; }
    static void RenderBehaviorNodes(IDebugText &arDebugText, const TESRace *apRace, const BShkbAnimationGraph &arhkbGraph);
    static void RenderBehaviorVariables(IDebugText &arDebugText, DEBUGTEXT_LOCATION aeLoc, DEBUGTEXT_JUSTIFY aeJustify,
                                        const BShkbAnimationGraph &arhkbGraph, const BSAnimationGraphManager &arGraphManager,
                                        bool abChannelsOnly);
    static void RenderBehaviorVariables(IDebugText &arDebugText, DEBUGTEXT_LOCATION aeLoc, const BShkbAnimationGraph &arhkbGraph,
                                        const TESObjectREFR &arRefr);
    static void ResetDebugSyncIfRefr(BSPointerHandle<TESObjectREFR> ahHandleToReset);
private:
    void RenderNonActorAnimationInfo(IDebugText *apDebugText);
    void RenderControllerManagerInfo(IDebugText *apDebugText, NiControllerManager *pmanager);
    void RenderHighProcessInfo(IDebugText *apDebugText, const Actor &arActor);
    void CatMoveModeString(char *apString, const int aiSize, unsigned short aiMoveMode);
    void RenderBehaviorNodeInfo(IDebugText &arDebugText, const NiPointer<TESObjectREFR> &arspRef, int aiDependentManagerID);
    void RenderBehaviorVariableInfo(IDebugText &arDebugText, const NiPointer<TESObjectREFR> &arspRef, int aiDependentManagerID) const;
    void RenderBehaviorHorseInfo(IDebugText &arDebugText, NiPointer<TESObjectREFR> &arspRef);
    void RenderAnimObjectsInfo(IDebugText &arDebugText);
    void RenderAnimFaceInfo(IDebugText &arDebugText, NiPointer<TESObjectREFR> &arspRef);
    void RenderVariableFilterString(IDebugText &arDebugText) const;
    void RenderBehaviorEventInfo(IDebugText &arDebugText);
    void RenderMovementSpeedsInfo(IDebugText &arDebugText, NiPointer<TESObjectREFR> &aspRef);
    void RenderDependentManagerInfo(IDebugText &arDebugText, const TESObjectREFR &arRef, int aiDependentManagerID) const;
    void RenderPoppingDebugInfo(IDebugText &arDebugText, const TESObjectREFR &arRef) const;
    void RenderActiveClipsDebugInfo(IDebugText &arDebugText, const TESObjectREFR &arRef) const;
    void RenderSubgraphDebugInfo(IDebugText &arDebugText, const TESObjectREFR &arRef) const;
    static bool FilteredVar(const BSFixedString &arVariableName);
    static void LevelColumnLines(IDebugText &arDebugText);
    static int iDependentManagerID;
    static AnimEventSink EventSinkS;
    static AnimEventSink EventSinkHorseS;
    static BSTArray<BSFixedString> VariableFilterAS;
    static BSTArray<BSFixedString> VariableFilterHorseAS;
    static bool bDefaultFilter;
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
