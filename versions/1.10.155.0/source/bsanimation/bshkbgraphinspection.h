#pragma once

class hkbBehaviorGraph;
class hkbBlenderGenerator;
class hkbClipGenerator;
class hkbContext;
class hkbGenerator;
class hkbModifier;
class hkbStateMachine;
template <class T> class BSScrapArray;
namespace BShkbUtils { class GraphInspectionFunctor; class SearchAllStateMachineChildrenFunctor; struct RecursionParameters; struct StateRecursionData; }

namespace BShkbUtils {

struct RecursionParameters {
    RecursionParameters(bool abInitiallyInactive);
    float fBlendWeight;  // 0x0
    float fMotionWeight;  // 0x4
    unsigned short usUserData;  // 0x8
    unsigned char InactiveAndDepth;  // 0xa
    bool bUseNodeMap;  // 0xb
};

struct StateRecursionData {

    StateRecursionData(hkbGenerator *apStateGenerator, hkbBehaviorGraph *apLocalBehavior, unsigned int auiStateIDToActivate, unsigned short ausUserData)
        : pStateGenerator(apStateGenerator), pLocalBehavior(apLocalBehavior), iStateIDToActivate(auiStateIDToActivate),
          usUserData(ausUserData) {}

    StateRecursionData();
    hkbGenerator * pStateGenerator;  // 0x0
    hkbBehaviorGraph * pLocalBehavior;  // 0x8
    int iStateIDToActivate;  // 0x10
    unsigned short usUserData;  // 0x14
};

class GraphInspectionFunctor {
public:
    virtual ~GraphInspectionFunctor() {}
    virtual bool operator()(const hkbContext &, hkbStateMachine &, BShkbUtils::RecursionParameters &, BSScrapArray<BShkbUtils::StateRecursionData> &);
    virtual bool operator()(const hkbContext &, float, hkbClipGenerator &, BShkbUtils::RecursionParameters &);
    virtual bool operator()(const hkbContext &, hkbModifier &, BShkbUtils::RecursionParameters &);
    virtual void operator()(const hkbContext &, hkbGenerator &, BShkbUtils::RecursionParameters &);
    virtual void ActivateBlenderGeneratorChild(const hkbContext &, hkbBlenderGenerator &, const BShkbUtils::RecursionParameters &, int, BShkbUtils::RecursionParameters &);
protected:
    GraphInspectionFunctor(const BShkbUtils::GraphInspectionFunctor &);
    GraphInspectionFunctor() {}
    BShkbUtils::GraphInspectionFunctor & operator=(const BShkbUtils::GraphInspectionFunctor &);
};

class SearchAllStateMachineChildrenFunctor : public BShkbUtils::GraphInspectionFunctor {
protected:
    virtual hkbGenerator * CheckStateInfo(hkbStateMachine & arStateMachine, const int aStateIndex);
    SearchAllStateMachineChildrenFunctor(const BShkbUtils::SearchAllStateMachineChildrenFunctor &);
public:
    SearchAllStateMachineChildrenFunctor() {}
    virtual bool operator()(const hkbContext & arContext, hkbStateMachine & arStateMachine, BShkbUtils::RecursionParameters & arRecursionParams, BSScrapArray<BShkbUtils::StateRecursionData> & arNodesToRecurse);
protected:
    BShkbUtils::SearchAllStateMachineChildrenFunctor & operator=(const BShkbUtils::SearchAllStateMachineChildrenFunctor &);
};

struct GraphInspectionConfiguration {

    GraphInspectionConfiguration(bool abCheckClips, bool abCheckStateMachines, bool abUpdateBehavior, float afOffsetTime)
        : fOffsetTime(afOffsetTime), bCheckClips(abCheckClips), bCheckStateMachines(abCheckStateMachines),
          bUpdateBehavior(abUpdateBehavior), bRecurseAllBlenderChildren(false), bCheckModifiers(false), bInitiallyInactive(false),
          bCheckAllMSGChildren(false), bActivateWhileRecursing(false), bRestoring(false) {}

    float fOffsetTime;  // 0x0
    bool bCheckClips;  // 0x4
    bool bCheckStateMachines;  // 0x5
    bool bUpdateBehavior;  // 0x6
    bool bRecurseAllBlenderChildren;  // 0x7
    bool bCheckModifiers;  // 0x8
    bool bInitiallyInactive;  // 0x9
    bool bCheckAllMSGChildren;  // 0xa
    bool bActivateWhileRecursing;  // 0xb
    bool bRestoring;  // 0xc
};

}  // namespace BShkbUtils
