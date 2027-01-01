#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x141fd2760
// hkbManualSelectorGenerator::getInternalState   hkbmanualselectorgeneratorinternalstate.cpp:21
namespace f4m_141fd2770 {
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

struct hkbManualSelectorGeneratorInternalState {
  char m_head[0x10];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  char m_pad[4];
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbManualSelectorGenerator {
public:
  void getInternalState(hkbManualSelectorGeneratorInternalState &state) const;
  char m_pad[0xb8];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

// src: PC_PDB_2019 0x141fd2770
void hkbManualSelectorGenerator::getInternalState(hkbManualSelectorGeneratorInternalState &state) const {
  state.m_currentGeneratorIndex = m_currentGeneratorIndex;
  state.m_generatorIndexAtActivate = m_generatorIndexAtActivate;
  state.m_activeTransitions = m_activeTransitions;
}
}   // namespace f4m_141fd2770

// @f4 0x141fd28f0
// hkbManualSelectorGenerator::setInternalState   hkbmanualselectorgeneratorinternalstate.cpp:30
namespace f4m_141fd2900 {
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

struct hkbManualSelectorGeneratorInternalState {
  char m_head[0x10];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  char m_pad[4];
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbManualSelectorGenerator {
public:
  void setInternalState(const hkbManualSelectorGeneratorInternalState &state);
  char m_pad[0xb8];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

// src: PC_PDB_2019 0x141fd2900
void hkbManualSelectorGenerator::setInternalState(
    const hkbManualSelectorGeneratorInternalState &state) {
  m_currentGeneratorIndex = state.m_currentGeneratorIndex;
  m_generatorIndexAtActivate = state.m_generatorIndexAtActivate;
  m_activeTransitions = state.m_activeTransitions;
}
}   // namespace f4m_141fd2900
