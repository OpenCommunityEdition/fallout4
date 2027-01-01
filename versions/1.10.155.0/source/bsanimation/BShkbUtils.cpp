#include "bsanimation/bshkbutils.local.h"
#include "bsmain/xinisetting.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"

namespace {

SettingT<INISettingCollection> bRandomizeGraphSeedS("bRandomizeGraphSeed:Animation", true);
SettingT<INISettingCollection> bShowPoseTransformWarningsS("bShowPoseTransformWarnings:Animation", false);
SettingT<INISettingCollection> bIgnoreNIFFlagsS("bIgnoreNIFFlags:Animation", false);

}  // namespace

namespace BShkbUtils {

CreateStateArrayFunctor::~CreateStateArrayFunctor() {}

BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator CreateStateArrayFunctor::End() const {
    return Arena.End();
}

}  // namespace BShkbUtils

namespace {

void CheckClips(hkbCharacter &arhkbCharacter) {}

}  // namespace
