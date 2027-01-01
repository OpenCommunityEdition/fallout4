#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/distantterrain/bgsterrainnode.h"
#ifdef BETAVERSION
#include "bsmain/bscullingprocess.h"
#endif

extern SettingT<INIPrefSettingCollection> fBlockLevel0Distance;
extern SettingT<INIPrefSettingCollection> fBlockLevel1Distance;
extern SettingT<INIPrefSettingCollection> fBlockLevel2Distance;
extern SettingT<INIPrefSettingCollection> fBlockMaximumDistance;
extern SettingT<INIPrefSettingCollection> fSplitDistanceMult;
extern SettingT<INIPrefSettingCollection> fTreeLoadDistance;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> uLockedObjectMapLOD;
extern SettingT<INISettingCollection> uLockedTerrainLOD;
extern const float CELL_WIDTH_FLOAT;

SettingT<INIPrefSettingCollection> fSplitDistanceMult("fSplitDistanceMult:TerrainManager", 0.75f);
SettingT<INIPrefSettingCollection> fBlockLevel0Distance("fBlockLevel0Distance:TerrainManager", 14336.0f);
SettingT<INIPrefSettingCollection> fBlockLevel1Distance("fBlockLevel1Distance:TerrainManager", 27876.0f);
SettingT<INIPrefSettingCollection> fBlockLevel2Distance("fBlockLevel2Distance:TerrainManager", 83232.0f);
SettingT<INIPrefSettingCollection> fBlockMaximumDistance("fBlockMaximumDistance:TerrainManager", 161232.0f);
SettingT<INIPrefSettingCollection> fTreeLoadDistance("fTreeLoadDistance:TerrainManager", 25000.0f);
SettingT<INISettingCollection> bKeepLowDetailTerrain("bKeepLowDetailTerrain:TerrainManager", true);
SettingT<INISettingCollection> bEnableCrossfading("bEnableCrossfading:TerrainManager", true);
SettingT<INISettingCollection> fFadeSeconds("fFadeSeconds:TerrainManager", 1.0f);
SettingT<INISettingCollection> uLockedTerrainLOD("uLockedTerrainLOD:MapMenu", 32u);
SettingT<INISettingCollection> uLockedObjectMapLOD("uLockedObjectMapLOD:MapMenu", 16u);
const float BGSTerrainNode::fCellWidth = CELL_WIDTH_FLOAT;

bool BGSTerrainNode::GetInRangeSq(const NiPoint3 &aViewPosition, float afRangeSq) {
    return afRangeSq > GetRangeSq(aViewPosition);
}

bool BGSTerrainNode::ShouldLoadBlock(const NiPoint3 &aViewPosition) {
    return Settings.fBlockMaximumDistanceSq > GetRangeSq(aViewPosition);
}

bool BGSTerrainNode::ShouldLoadTrees(const NiPoint3 &aViewPosition) {
    return GetRangeSq(aViewPosition) < Settings.fTreeLoadDistanceSq;
}

float BGSTerrainNode::DistToSquareSq(const NiPoint2 &aCenter, float afWidth, const NiPoint2 &aPt) {
    NiPoint2 corner = aCenter;
    float distx = afWidth * 0.5f;
    corner.x -= distx;
    corner.y -= distx;
    float disty = 0.0f;
    if (aPt.x > corner.x) {
        corner.x += afWidth;
        if (aPt.x > corner.x)
            disty = aPt.x - corner.x;
    } else {
        disty = corner.x - aPt.x;
    }
    float dy = 0.0f;
    if (aPt.y > corner.y) {
        corner.y += afWidth;
        if (aPt.y > corner.y)
            dy = aPt.y - corner.y;
    } else {
        dy = corner.y - aPt.y;
    }
    return dy * dy + disty * disty;
}

BGSTerrainNode *BGSTerrainNode::GetNodeForPoint(const NiPoint3 &aPoint, unsigned int auiLevel) {
    BGSTerrainNode *pnode = 0;
    if (GetPointIsInNode(aPoint)) {
        if (auiLevel == GetLevel())
            return this;
        if (QHasChildren()) {
            for (int i = 0; i < 4; ++i) {
                pnode = QChild(i)->GetNodeForPoint(aPoint, auiLevel);
                if (pnode)
                    break;
            }
        }
    }
    return pnode;
}

#ifdef BETAVERSION
void BGSTerrainNode::AddMultiBoundDebugLines(BSCullingProcess *apCullingProcess) {}
#endif

void BGSTerrainNode::Debug_CheckCleared(bool abMapCleared) {}

void BGSTerrainNode::Debug_CheckInvariants() {}

void BGSTerrainNode::RefreshSettings() {
    float blockMaximumDistance = fBlockLevel0Distance.uValue.f;
    float treeLoadDistance = fBlockLevel1Distance.uValue.f;
    float level1Distance = fBlockLevel2Distance.uValue.f;
    Settings.uLockedTerrainLOD = uLockedTerrainLOD.uValue.i;
    Settings.uLockedObjectMapLOD = uLockedObjectMapLOD.uValue.i;
    Settings.fBlockLevel0DistanceSq = blockMaximumDistance * blockMaximumDistance;
    Settings.fBlockLevel1DistanceSq = treeLoadDistance * treeLoadDistance;
    Settings.uGridsToLoad = uGridsToLoad.uValue.i;
    Settings.fBlockLevel2DistanceSq = level1Distance * level1Distance;
    float level0Distance = fBlockMaximumDistance.uValue.f;
    Settings.fBlockMaximumDistanceSq = level0Distance * level0Distance;
    float level2Distance = fTreeLoadDistance.uValue.f;
    Settings.fTreeLoadDistanceSq = level2Distance * level2Distance;
    Settings.fSplitDistanceMult = fSplitDistanceMult.uValue.f;
}
