#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/xinisetting.h"
#include "game/ai/animation/animationstreamsaveloadgame.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/tesforms/world/tesobjectrefr_animation.local.h"

SettingT<INISettingCollection> bFileControllerOnRoot("bFileControllerOnRoot:TestAllCells", true);

bool BGSBehaviorRootData::operator==(const BGSBehaviorRootData &arQueryEqual) const {
    return Identifier == arQueryEqual.Identifier;
}

SaveBipedObjectsFunctor::SaveBipedObjectsFunctor(AnimationStreamSaveGame &arSaveGameStream) : rSaveGameStream(arSaveGameStream) {}

namespace {

LoadBipedObjectsFunctor::LoadBipedObjectsFunctor(AnimationStreamLoadGame &arLoadGameStream) : rLoadGameStream(arLoadGameStream) {}

}  // namespace
