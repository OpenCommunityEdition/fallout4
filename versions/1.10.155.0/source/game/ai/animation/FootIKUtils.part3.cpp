#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x140fa1b70
// FootIKUtils::FootIKUtilFunctor::operator()   footikutils.cpp:67
namespace f4m_140fa1b80 {
class BSFixedString;
class PlayerCamera;
struct NiPoint3A : NiPoint3 {
  float padding;
};
class hkbFootIkDriver {
public:
  hkBool getHitSomething() const;
};
struct CharacterData {
  char model[0x98];
  void *footIKInfo;
};
struct BehaviorCharacter {
  char characterFields[0x40];
  CharacterData *data;
};
class BShkbAnimationGraph {
public:
  char characterState[0x220];
  hkbFootIkDriver *footIKDriver;
  char graphState[0x18];
  BehaviorCharacter *character;
  char controls[0x181];
  bool bFootIKEnabled;
};
extern BSFixedString humanoidFootIKDisableNameSC, WorldFromModelFeedbackGainSC, footIKPlantedGainSC, FixedStrings_strSpeed,
    errorOutTranslationNameSC, alignWithGroundRotationNameSC;
extern PlayerCamera *DAT_1458ceb28;
extern float DAT_145b5b6d0;
extern const float DAT_142c69644;
extern __m128 DAT_142d51ce0, DAT_142c48f30, DAT_143828470;
extern bool BShkbAnimationGraph_GetVariableImpl(const BShkbAnimationGraph *, const BSFixedString &,
                          bool &);
extern bool PlayerCamera_QCameraEquals(const PlayerCamera *, unsigned);
extern bool BShkbAnimationGraph_SetVariableImpl(BShkbAnimationGraph *, const BSFixedString &, float);
extern bool BShkbAnimationGraph_GetVariableImpl_2(const BShkbAnimationGraph *, const BSFixedString &,
                          float &);
extern void hkbFootIkDriver_setDisabled(hkbFootIkDriver *, hkBool);
extern void hkbFootIkDriver_getErrorOutTranslation(const hkbFootIkDriver *, hkVector4f &);
extern void hkbFootIkDriver_getAlignWithGroundRotation(const hkbFootIkDriver *, hkQuaternionf &);
extern bool BShkbAnimationGraph_GetVariableImpl_3(const BShkbAnimationGraph *, const BSFixedString &,
                          NiPoint3 &);
extern bool BShkbAnimationGraph_GetVariableImpl_4(const BShkbAnimationGraph *, const BSFixedString &,
                          hkQuaternionf &);
namespace BSContainer {
enum ForEachResult { Continue };
}
namespace FootIKUtils {
struct FootIKUtilFunctor {
  __declspec(align(16)) NiPoint3A FootIKError;
  hkQuaternionf FootIKAlignment;
  bool bTranslError, bRotError, bHitSomething, bOnStairs, bHumanGraph,
      bIsPlayer;
  BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
};
// src: PC_PDB_2019 0x140fa1b80
BSContainer::ForEachResult
FootIKUtilFunctor::operator()(BShkbAnimationGraph &arhkbGraph) {
  if (arhkbGraph.bFootIKEnabled) {
    if (arhkbGraph.character && arhkbGraph.character->data &&
        arhkbGraph.character->data->footIKInfo && arhkbGraph.footIKDriver) {
      bool bdisableFootIK = false;
      float fspeed = 0;
      if (BShkbAnimationGraph_GetVariableImpl(&arhkbGraph, humanoidFootIKDisableNameSC, bdisableFootIK)) {
        if (bIsPlayer) {
          if (PlayerCamera_QCameraEquals(DAT_1458ceb28, 12))
            BShkbAnimationGraph_SetVariableImpl(&arhkbGraph, WorldFromModelFeedbackGainSC, 0.1f);
          else
            BShkbAnimationGraph_SetVariableImpl(&arhkbGraph, WorldFromModelFeedbackGainSC, 0.6f);
        }
        bHumanGraph = true;
        if (!bdisableFootIK) {
          BShkbAnimationGraph_GetVariableImpl_2(&arhkbGraph, FixedStrings_strSpeed, fspeed);
          if (fspeed >= 200.f)
            BShkbAnimationGraph_SetVariableImpl(&arhkbGraph, footIKPlantedGainSC, DAT_142c69644);
        }
        hkbFootIkDriver_setDisabled(arhkbGraph.footIKDriver, bdisableFootIK);
      }
      if (!bdisableFootIK) {
        hkVector4f hkFootIKError;
        hkFootIKError.m_quad = DAT_143828470;
        hkbFootIkDriver_getErrorOutTranslation(arhkbGraph.footIKDriver, hkFootIKError);
        hkbFootIkDriver_getAlignWithGroundRotation(arhkbGraph.footIKDriver, FootIKAlignment);
        if (fspeed < 200.f) {
          float curGain = 0;
          BShkbAnimationGraph_GetVariableImpl_2(&arhkbGraph, footIKPlantedGainSC, curGain);
          __m128 masked = _mm_and_ps(DAT_142d51ce0, hkFootIKError.m_quad);
          masked = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
          masked = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0xb1), masked);
          if (_mm_cvtss_f32(_mm_and_ps(masked, DAT_142c48f30)) > 0.1f) {
            float raised = DAT_145b5b6d0 + curGain;
            curGain = raised < DAT_142c69644 ? raised : DAT_142c69644;
          } else {
            float lowered = curGain - DAT_145b5b6d0;
            curGain = lowered > 0.2f ? lowered : 0.2f;
          }
          BShkbAnimationGraph_SetVariableImpl(&arhkbGraph, footIKPlantedGainSC, curGain);
        }
        _mm_store_ps(&FootIKError.x, hkFootIKError.m_quad);
        bHitSomething = arhkbGraph.footIKDriver->getHitSomething();
        bTranslError = true;
        bRotError = true;
      }
    } else {
      bTranslError = BShkbAnimationGraph_GetVariableImpl_3(&arhkbGraph, errorOutTranslationNameSC, FootIKError);
      bRotError = BShkbAnimationGraph_GetVariableImpl_4(&arhkbGraph, alignWithGroundRotationNameSC, FootIKAlignment);
      bHitSomething = true;
    }
  }
  return BSContainer::Continue;
}
} // namespace FootIKUtils
}   // namespace f4m_140fa1b80
