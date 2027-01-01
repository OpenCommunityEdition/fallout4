#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bUsePreCreatedSCOL("bUsePreCreatedSCOL:General", true);
SettingT<INISettingCollection> bMergeSCOLHavokShapes("bMergeHavokShape:General", true);

}  // namespace

SettingT<INISettingCollection> bCombineStaticCollectionArtOnClone("bCombineStaticCollectionArtOnClone:General", true);
