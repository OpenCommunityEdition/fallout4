#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class MenuOpenCloseEvent;
class TESObjectCELL;
struct BSPathEvent;
struct BSSysMonFrameCaptured;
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

class FrameDataCapture : public BSTEventSink<BSSysMonFrameCaptured>, public BSTSingletonImplicit<FrameDataCapture> {
public:
    FrameDataCapture();
    void StartFrameDataCapture();
    void EndFrameDataCapture();
    virtual BSEventNotifyControl ProcessEvent(const BSSysMonFrameCaptured &, BSTEventSource<BSSysMonFrameCaptured> *);
private:
    unsigned __int64 StartTime;
    unsigned int MaxTriCount;
    unsigned int MaxDrawCalls;
    unsigned int MaxVisibleLights;
    unsigned int MaxShadowLights;
    unsigned int MaxComputeLights;
    unsigned int MaxFadeNodeUpdates;
    unsigned int FramesCaptured;
    unsigned int FramesCPU;
    unsigned int FramesGPU;
    float TotalTime;
    float TotalTimeCPU;
    float TotalTimeGPU;
    NiPoint3 CameraPosition;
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
