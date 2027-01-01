#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nistream.h"

SettingT<INISettingCollection> BSFadeNode::iMinNearDistance("iFadeNodeMinNearDistance:LOD", 500);
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeDist("fMeshLODLevel1FadeDist:Display", 3500.0f);
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeDist("fMeshLODLevel2FadeDist:Display", 2000.0f);
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel1FadeDefault("fInteriorMeshLODLevel1FadeDist:Display", 2600.0f);
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel2FadeDefault("fInteriorMeshLODLevel2FadeDist:Display", 1950.0f);
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeTreeDefault("fMeshLODLevel1FadeTreeDistance:Display", 2844.0f);
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeTreeDefault("fMeshLODLevel2FadeTreeDistance:Display", 2048.0f);
SettingT<INIPrefSettingCollection> fMeshLODFadeScalar("fMeshLODFadeScalar:Display", 1.0f);
SettingT<INIPrefSettingCollection> fMeshLODFadeBoundDefault("fMeshLODFadeBoundDefault:Display", 256.0f);
SettingT<INIPrefSettingCollection> fMeshLODFadePercentDefault("fMeshLODFadePercentDefault:Display", 1.2f);
SettingT<INISettingCollection> fMeshLODFadeTimeDefault("fMeshLODFadeTime:Display", 1.0f);
SettingT<INIPrefSettingCollection> fSkyCellRefFadeDistance("fSkyCellRefFadeDistance", 150000.0f);
SettingT<INISettingCollection> bMeshLODRenderAllLevels("bMeshLODRenderAllLevels:LOD", false);
SettingT<INISettingCollection> BSFadeNode::fLODMultTrees("fLODMultTrees:LOD", 0.5f);

void RegisterBSFadeNode() {
    NiStream::RegisterLoader("BSFadeNode", NiNode::CreateObject);
}

void UnregisterBSFadeNode() {
    NiStream::UnregisterLoader("BSFadeNode");
}

void BSFadeNode::SetFadeDistanceOverride(float afDistance) {
    if (afDistance == -1.0f)
        fFadeDistanceOverride = -1.0f;
    else
        fFadeDistanceOverride = afDistance;
}

bool CheckFlag(unsigned int aFlag, unsigned int aCheck) {
    return (aCheck & aFlag) != 0;
}

unsigned int SetFlag(unsigned int aFlag, unsigned int aSet, bool abTF) {
    if (abTF)
        return aFlag | aSet;
    return ~aSet & aFlag;
}
