#pragma once
#include "game/ai/movement/debug/movementdebugtypes.h"
#include "game/debug/overlay/debugvariableviewer.h"
#include "game/debug/overlay/debugvariableviewert.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/movementagentpathfollowerflight.h"
#include "bspathfinding/movementagentpathfollowerstandard.h"
#include "bspathfinding/movementpathmanagerarbiter.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/movementcontrollernpc.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class IBSTextWidget;
class IDebugOverlay;
class MovementAgent;
struct IMovementHandlerAgent;
struct MovementPlannerPredictedNodes;
struct PathingRequestData;
struct SmallDeltaHandlerOutputData;
struct SmallDeltaHandlerUpdateData;
struct SmallDeltaPlannerOutputData;
struct SmallDeltaTweenerAgentOutputData;
namespace Movement { struct MaxSpeeds; }

class DebugVariableViewerNPCControllerState : public DebugVariableViewerFormattedString<BSTSmartPointer<MovementControllerNPC> > {
public:
    DebugVariableViewerNPCControllerState(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const BSTSmartPointer<MovementControllerNPC> &aspController);
private:
    const char *GetCurrentControllerStateString(MovementControllerNPC::MOVEMENT_TYPE aeType) const;
};

class DebugVariableViewerPathManagerState : public DebugVariableViewerFormattedString<BSTSmartPointer<MovementPathManagerArbiter> > {
public:
    DebugVariableViewerPathManagerState(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const BSTSmartPointer<MovementPathManagerArbiter> &aspManager);
private:
    const char *GetCurrentStateString(MovementPathManagerArbiter::PATH_MANAGER_STATE aeState) const;
};

class DebugVariableViewerPlannerAgent : public DebugVariableViewerTyped<BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaPlannerOutputData> > {
public:
    DebugVariableViewerPlannerAgent(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual bool Update(const BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaPlannerOutputData> &arData);
    virtual ~DebugVariableViewerPlannerAgent();
    virtual void DoSetEnabled(bool abEnabled);
private:
    IBSTextWidget *pName;
    IBSTextWidget *pTranslation;
    IBSTextWidget *pAngle;
};

class DebugVariableViewerHandlerAgent : public DebugVariableViewerExpandable<BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> > > {
public:
    DebugVariableViewerHandlerAgent(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void OnButtonBarClick(unsigned int);
    virtual bool Update(const BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> > &arData);
    virtual void PrintText(char *, unsigned int, const BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> > &);
    virtual ~DebugVariableViewerHandlerAgent();
    virtual void DoSetEnabled(bool abEnabled);
private:
    static const BSFixedString InTranslationRotationString;
    static const BSFixedString InTranslationSpeedString;
    static const BSFixedString InAngleString;
    static const BSFixedString CurrentHandlerStateString;
    static const BSFixedString OutTranslationRotationString;
    static const BSFixedString OutTranslationSpeedString;
    static const BSFixedString OutRotationSpeedString;
    IBSTextWidget *pName;
    IBSTextWidget *pOutTranslation;
    IBSTextWidget *pOutRotation;
};

class SprintActionAgentViewer : public DebugVariableViewerHandlerAgent {
public:
    SprintActionAgentViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void OnButtonBarClick(unsigned int aiButtonIndex);
    virtual bool Update(const BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> > &arData);
    virtual ~SprintActionAgentViewer();
private:
    static const BSFixedString WantSprintingString;
    static const BSFixedString IsSprintingString;
};

class DebugVariableViewerPlayerControlsHandlerAgent : public DebugVariableViewerHandlerAgent {
public:
    DebugVariableViewerPlayerControlsHandlerAgent(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void OnButtonBarClick(unsigned int aiButtonIndex);
    virtual bool Update(const BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> > &arData);
    virtual ~DebugVariableViewerPlayerControlsHandlerAgent();
private:
    static const unsigned int iColorChangeStart;
    static const unsigned int iColorChangeEnd;
    static const unsigned int iColorCursor;
    static const BSFixedString BufferedTargetAngleInputString;
    static const BSFixedString BufferedMovementAngleInputString;
    static const BSFixedString BufferedSpeedInputString;
    static const BSFixedString CurrentlyFrozenString;
    static const BSFixedString ControlsIdleString;
};

class DebugVariableViewerMovementNodeQueue : public DebugVariableViewerTyped<MovementPlannerPredictedNodes> {
public:
    DebugVariableViewerMovementNodeQueue(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual bool Update(const MovementPlannerPredictedNodes &arValue);
    virtual ~DebugVariableViewerMovementNodeQueue();
private:
    IBSTextWidget *pName;
    IBSTextWidget *pNodes[4];
};

class DebugVariableViewerPathingRequest : public DebugVariableViewerTyped<BSTSmartPointer<BSPathingRequest> > {
public:
    DebugVariableViewerPathingRequest(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual bool Update(const BSTSmartPointer<BSPathingRequest> &arValue);
    virtual ~DebugVariableViewerPathingRequest();
protected:
    BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > CurrentPosition;
private:
    IBSTextWidget *pName;
    IBSTextWidget *pStart;
    IBSTextWidget *pGoal;
    IBSTextWidget *pAllowIncomplete;
    IBSTextWidget *pRadius;
    IBSTextWidget *pFaceTarget;
    IBSTextWidget *pActorRadius;
    IBSTextWidget *pActorHeight;
    IBSTextWidget *pSpeed;
    IBSTextWidget *pAcc;
    IBSTextWidget *pDec;
    IBSTextWidget *pTurnSpeed;
    IBSTextWidget *pAngleAcc;
    IBSTextWidget *pSpeedAtGoal;
};

class DebugVariableViewerPathingRequestData : public DebugVariableViewerPathingRequest {
public:
    virtual bool Update(const PathingRequestData &arValue);
    DebugVariableViewerPathingRequestData(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual ~DebugVariableViewerPathingRequestData();
private:
    IBSTextWidget *pRequestStatus;
};

class DebugVariableViewerPathingRequestArray : public DebugVariableViewerTyped<BSScrapArray<PathingRequestData> > {
public:
    DebugVariableViewerPathingRequestArray(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual bool Update(const BSScrapArray<PathingRequestData> &arData);
    virtual ~DebugVariableViewerPathingRequestArray();
    virtual void DoSetEnabled(bool abEnabled);
private:
    void PrintRequestType(const BSPathingRequest &arRequest, char *apBuffer, unsigned int uiBufferSize);
    static const unsigned int iMaxMessageLines;
    IBSTextWidget *pName;
    IBSTextWidget *pLines[8];
};

class DebugVariableViewerSimpleAgent : public DebugVariableViewer {
public:
    virtual bool Update(const void *const &);
    DebugVariableViewerSimpleAgent(IDebugOverlay &, const BSFixedString &);
    virtual void DoSetEnabled(bool);
    virtual ~DebugVariableViewerSimpleAgent();
private:
    IBSTextWidget *pTextBox;
};

class PathManagerReturnTypeHelper {
public:
    PathManagerReturnTypeHelper();
    void Update(char *apBuffer, unsigned int aiBufferSize, MovementPathManagerAgentReturnData::AGENT_RESULT aeNewValue);
private:
    const char *GetString(MovementPathManagerAgentReturnData::AGENT_RESULT aeResult) const;
    MovementPathManagerAgentReturnData::AGENT_RESULT eLastResult;
    unsigned __int64 iLastTime;
};

class DebugVariableViewerPathManagerAgent : public DebugVariableViewerTyped<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> > {
public:
    DebugVariableViewerPathManagerAgent(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual bool Update(const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData);
    virtual void DoSetEnabled(bool abEnabled);
    virtual ~DebugVariableViewerPathManagerAgent();
private:
    IBSTextWidget *pTextBox;
    PathManagerReturnTypeHelper resultHelper;
};

class PathFollowerViewer : public DebugVariableViewerExpandable<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> > {
public:
    PathFollowerViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void OnButtonBarClick(unsigned int);
    virtual bool Update(const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData);
private:
    const char *GetCurrentStateString(MovementAgentPathFollowerStandard::PATH_FOLLOWER_STATE aeState) const;
    PathManagerReturnTypeHelper resultHelper;
};

class PathFollowerFlightViewer : public DebugVariableViewerExpandable<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> > {
public:
    PathFollowerFlightViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void OnButtonBarClick(unsigned int);
    virtual bool Update(const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData);
private:
    const char *GetCurrentStateString(MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE aeState) const;
    static const BSFixedString ForeYawString;
    static const BSFixedString ForePitchString;
    static const BSFixedString AftYawString;
    static const BSFixedString AftPitchString;
    PathManagerReturnTypeHelper resultHelper;
};

class ErrorTrackerViewer : public DebugVariableViewerExpandable<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> > {
public:
    ErrorTrackerViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void OnButtonBarClick(unsigned int);
    virtual bool Update(const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData);
private:
    static const BSFixedString ActualDisplacementString;
    static const BSFixedString PredictedDisplacementString;
    static const BSFixedString ErrorString;
    static const BSFixedString XYErrorString;
    PathManagerReturnTypeHelper resultHelper;
};

class ActorAvoiderViewer : public DebugVariableViewerExpandable<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> > {
public:
    ActorAvoiderViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void OnButtonBarClick(unsigned int);
    virtual bool Update(const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData);
private:
    PathManagerReturnTypeHelper resultHelper;
};

class DebugVariableViewerTweenerAgent : public DebugVariableViewerExpandable<BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaTweenerAgentOutputData> > {
public:
    DebugVariableViewerTweenerAgent(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void OnButtonBarClick(unsigned int);
    virtual bool Update(const BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaTweenerAgentOutputData> &arData);
    virtual void DoSetEnabled(bool abEnabled);
    virtual void PrintText(char *, unsigned int, const BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaTweenerAgentOutputData> &);
    virtual ~DebugVariableViewerTweenerAgent();
private:
    static const BSFixedString TranslationDirectionString;
    static const BSFixedString TranslationSpeedString;
    static const BSFixedString RotationSpeedString;
    IBSTextWidget *pTranslation;
    IBSTextWidget *pAngle;
};

class DebugVariableViewerMaxSpeeds : public DebugVariableViewerTyped<Movement::MaxSpeeds> {
public:
    DebugVariableViewerMaxSpeeds(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual bool Update(const Movement::MaxSpeeds &arData);
    virtual ~DebugVariableViewerMaxSpeeds();
    virtual void DoSetEnabled(bool abEnabled);
private:
    IBSTextWidget *pName;
    IBSTextWidget *pTextBoxes[40];
};

class DebugVariableViewerPathBuilderInfos : public DebugVariableViewerTyped<BSScrapArray<BSTTuple<unsigned int, BSFixedString> > > {
public:
    DebugVariableViewerPathBuilderInfos(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual bool Update(const BSScrapArray<BSTTuple<unsigned int, BSFixedString> > &arData);
    virtual ~DebugVariableViewerPathBuilderInfos();
    virtual void DoSetEnabled(bool abEnabled);
private:
    static const unsigned int iMaxMessageLines;
    IBSTextWidget *pName;
    IBSTextWidget *pLines[50];
};

class DebugVariableViewerPathingSolution : public DebugVariableViewerTyped<BSTSmartPointer<BSPathingSolution> > {
public:
    DebugVariableViewerPathingSolution(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual bool Update(const BSTSmartPointer<BSPathingSolution> &arData);
    virtual ~DebugVariableViewerPathingSolution();
    virtual void DoSetEnabled(bool abEnabled);
private:
    static const unsigned int iMaxMessageLines;
    IBSTextWidget *pName;
    IBSTextWidget *pLines[25];
};
