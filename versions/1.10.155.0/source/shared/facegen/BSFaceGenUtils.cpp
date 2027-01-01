#include "bsmain/xinisetting.h"

namespace BSFaceGenUtils {

SettingT<INISettingCollection> fGeneticBlendFactorSkinTone("fGeneticBlendFactorSkinTone:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorWeight("fGeneticBlendFactorWeight:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorBodyMorphRegions("fGeneticBlendFactorBodyMorphRegions:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorFacialBoneRegions("fGeneticBlendFactorFacialBoneRegions:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorMorphSliders("fGeneticBlendFactorMorphSliders:Facegen", 0.5f);

}  // namespace BSFaceGenUtils
