#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class MenuOpenCloseEvent;
class TESObjectCELL;
struct BSPathEvent;
struct PositionPlayerEvent;
namespace BSPerfBudget { struct CatInfo; struct FrameCaptured; struct FrameInfo; struct ThreadInfo; }
namespace TACEvents { struct TACEvent; }

namespace {

class CategoryTimingFunctor : public BSTEventSink<BSPerfBudget::FrameCaptured>, public BSPerfBudget::Functor {
public:
    CategoryTimingFunctor();
    virtual ~CategoryTimingFunctor();
    float QRendererEndTime();
private:
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::CatInfo &, unsigned int);
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::ThreadInfo &);
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::FrameInfo &, unsigned int, unsigned int);
    virtual BSEventNotifyControl ProcessEvent(const BSPerfBudget::FrameCaptured &, BSTEventSource<BSPerfBudget::FrameCaptured> *);
    float fRendererEndTime;
};

class FrameDataCapture : public BSTEventSink<BSPerfBudget::FrameCaptured>, public BSTSingletonImplicit<FrameDataCapture> {
public:
    FrameDataCapture();
    void StartFrameDataCapture();
    void EndFrameDataCapture();
    float GetAverage();
    const char *QMinPoly();
    const char *QMaxPoly();
    const char *QMinDraw();
    const char *QMaxDraw();
private:
    virtual BSEventNotifyControl ProcessEvent(const BSPerfBudget::FrameCaptured &, BSTEventSource<BSPerfBudget::FrameCaptured> *);
    CategoryTimingFunctor CatTimesFunctor;
    char pMaxDrawLocation[260];
    char pMinDrawLocation[260];
    char pMaxTriLocation[260];
    char pMinTriLocation[260];
    unsigned int uiFramesCaptured;
    unsigned int uiMinTriCount;
    unsigned int uiMaxTriCount;
    unsigned int uiMinDrawCalls;
    unsigned int uiMaxDrawCalls;
    float fTotalTime;
    bool bHasHitched;
};

struct TACToRobotMessenger : public BSTEventSink<TACEvents::TACEvent> {
    virtual BSEventNotifyControl ProcessEvent(const TACEvents::TACEvent &, BSTEventSource<TACEvents::TACEvent> *);
};

}  // namespace

namespace RobotMemoryPath {

struct PlayerAtCell : public BSTEventSink<PositionPlayerEvent> {
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &arEvt, BSTEventSource<PositionPlayerEvent> *apSrc);
};

struct PlayerPathEvent : public BSTEventSink<BSPathEvent> {
    PlayerPathEvent();
    void SetPathID(unsigned int auiEvent);
    void SetBetaComments(bool abB);
    bool QBetaComments();
    unsigned int QPathID();
    virtual BSEventNotifyControl ProcessEvent(const BSPathEvent &arEvt, BSTEventSource<BSPathEvent> *apSrc);
private:
    static const unsigned int uiMaxNumberOfFails;
    NiPoint3 LastPosition;
    unsigned int uiEventID;
    unsigned int uiNumberOfFailsFromCurrPosition;
    TESObjectCELL *pLastCell;
    bool bCommentOnPathFailures;
    bool bLastDitchWarp;
};

struct PlayerFinishedPath : public BSTEventSink<MenuOpenCloseEvent> {
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &arEvt, BSTEventSource<MenuOpenCloseEvent> *apSrc);
};

}  // namespace RobotMemoryPath
