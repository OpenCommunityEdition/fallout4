#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14189b730
// hkbStateMachine::setState   hkbstatemachine.cpp:678
namespace f4m_14189b740 {
class hkbSymbolIdMap;
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
  void requestUpdateActiveNodes(const class hkbContext &context, class hkbNode *nodeClone, bool ifThisIsTrue);
};
class hkbCharacter {
public:
  char m_characterData[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *m_behavior;
  char m_pad[0x28];
  hkBool m_shouldUpdateActiveNodes;
  hkbBehaviorGraph *root() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }
};
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbStateMachine : public hkbNode {
public:
  struct TransitionInfoReference {
    short m_fromStateIndex, m_transitionIndex, m_stateMachineId;
  };
  struct ProspectiveTransitionInfo {
    TransitionInfoReference m_transitionInfoReference, m_transitionInfoReferenceForTE;
    int m_toStateId;
  };
  char m_pad0[0xc0 - sizeof(hkbNode)];
  int m_currentStateId;
  char m_pad1[4];
  hkBool m_isActive;
  char m_pad2[0xf8 - 0xc9];
  int m_numActiveTransitions;
  char m_pad3[0x128 - 0xfc];
  int m_timeInState;
  char m_pad4[0x140 - 0x12c];
  hkBool m_stateOrTransitionChanged;

  void setState(int stateId, const hkbContext &context, bool ignoreTransitions, bool forceTransition,
                bool clearStateHistory);

private:
  bool canTransition(const hkbBehaviorGraph &rootBehavior) const;
  void findBestTransitions(const hkbBehaviorGraph &behaviorGraph, int eventId, int fromStateId, int toStateId,
                           bool ignoreEvents, bool ignoreToState, hkbSymbolIdMap *eventIdMap,
                           const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis);
  void requestTransitions(const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis, int eventId,
                          bool setClearHistory, bool clearHistoryValue, bool isGlobal);
  void endTransition(int activeTransitionIndex, const hkbContext &context, bool callRequestUpdateActiveNodes);
  void setStateInternal(int stateId, bool isReturnToPreviousState, const hkbContext &context, bool isGlobal);
  void setSyncVariable(const hkbContext &context, int stateId);
};

// src: PC_PDB_2019 0x14189b740
void hkbStateMachine::setState(int stateId, const hkbContext &context, bool ignoreTransitions,
                               bool forceTransition, bool clearStateHistory) {
  hkbBehaviorGraph *rootBehavior = context.root();
  if (m_isActive && !ignoreTransitions) {
    if (canTransition(*rootBehavior)) {
      hkArray<ProspectiveTransitionInfo> ptis;
      findBestTransitions(*rootBehavior, -1, m_currentStateId, stateId, true, false, context.m_behavior->m_eventIdMap,
                          context, ptis);
      if (ptis.getSize() > 0) {
        requestTransitions(context, ptis, -1, true, clearStateHistory, false);
        return;
      }
    }
    if (!forceTransition) {
      return;
    }
  }
  endTransition(m_numActiveTransitions - 1, context, true);
  m_timeInState = 0;
  m_stateOrTransitionChanged = true;
  setStateInternal(stateId, clearStateHistory, context, false);
  setSyncVariable(context, stateId);
  rootBehavior->requestUpdateActiveNodes(context, this, true);
  const_cast<hkbContext &>(context).m_shouldUpdateActiveNodes = true;
}
}   // namespace f4m_14189b740
