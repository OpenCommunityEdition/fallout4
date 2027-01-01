#pragma once
#include "bsanimation/bsanimationgraphvisitation.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsscript/bsscripttypeinfo.h"
#include "game/debug/debugtextpages/debugtextanimation.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "shared/sharedenums.h"

class Actor;
class BSAnimationGraphManager;
class BShkbAnimationGraph;
class IDebugText;
class TESRace;
class hkbNode;

namespace {

class NodeNamesVisitor : public BSAnimGraphVisit::BShkbVisitor {
public:
    NodeNamesVisitor(IDebugText &arDebugText, int anFlags);
private:
    void IncrementDepth();
    void AddEvents(hkbStateMachine *apStateMachine, const hkbStateMachine::StateInfo &arCurrentStateInfo);
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *);
    virtual BSAnimGraphVisit::BSVisitControl TraverseAnimationGraphNodes(hkbNode *);
    IDebugText &rDebugText;
    int iLineLeft;
    int iLineRight;
    int iDepth;
    int iDisplayEnterEvents;
    int iDisplayExitEvents;
    float fWeight;
    char cEnterList[512];
    char cExitList[512];
    char cDepthStr[25];
    float fColorScale;
};

class VariableVisitor : public BSAnimGraphVisit::BShkbVisitor {
public:
    struct Info {
        Info(const char *apVarName, hkbVariableInfo::VariableType aeTypeInfo, int aiVal);
        Info();
        const char *pVarName;
        hkbVariableInfo::VariableType TypeInfo;
        int iVal;
    };
    VariableVisitor(int anFlags);
    const BSTArray<Info> &QVarInfoA() const;
private:
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *apNode);
    BSTArray<Info> VarInfoA;
};

struct RenderNodeInfoFunctor {
private:
    RenderNodeInfoFunctor(const RenderNodeInfoFunctor &);
public:
    RenderNodeInfoFunctor(IDebugText &arDebugText, const TESRace *apRace, bool abPrintNames);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &arhkbGraph);
private:
    RenderNodeInfoFunctor &operator=(const RenderNodeInfoFunctor &);
public:
    IDebugText &rDebugText;
    const TESRace *pRace;
    bool bPrintNames;
    bool bSuccessful;
};

struct RenderBehaviorVariableInfoFunctor {
private:
    RenderBehaviorVariableInfoFunctor(const RenderBehaviorVariableInfoFunctor &);
public:
    RenderBehaviorVariableInfoFunctor(IDebugText &arDebugText, BSAnimationGraphManager &arManager, bool abPrintNames);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &arhkbGraph);
private:
    RenderBehaviorVariableInfoFunctor &operator=(const RenderBehaviorVariableInfoFunctor &);
public:
    IDebugText &rDebugText;
    BSAnimationGraphManager &rManager;
    unsigned int uiCount;
    bool bHasGraphs;
    bool bPrintNames;
};

struct RenderClipVariableInfo {
private:
    RenderClipVariableInfo(const RenderClipVariableInfo &);
public:
    RenderClipVariableInfo(IDebugText &arDebugText, const BSAnimationGraphManager &arManager);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
private:
    RenderClipVariableInfo &operator=(const RenderClipVariableInfo &);
    IDebugText &rDebugText;
    const BSAnimationGraphManager &rManager;
};

struct RenderPoppingDebugInfoFunctor {
private:
    RenderPoppingDebugInfoFunctor(const RenderPoppingDebugInfoFunctor &);
public:
    RenderPoppingDebugInfoFunctor(IDebugText &arDebugText, BSAnimationGraphManager &arAnimGraphManager,
                                  const BSTArray<DebugTextAnimation::AnimEventSink::EventData> &arEventA, const Actor *apActor);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &arhkbGraph);
private:
    RenderPoppingDebugInfoFunctor &operator=(const RenderPoppingDebugInfoFunctor &);
    IDebugText &rDebugText;
    BSAnimationGraphManager &rAnimGraphManager;
    const BSTArray<DebugTextAnimation::AnimEventSink::EventData> &rEventA;
    const Actor *pActor;
    const TESRace *pRace;
};

}  // namespace
