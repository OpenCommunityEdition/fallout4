#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/pathfinding/navmesh/navmeshrender.h"

namespace {

SettingT<INISettingCollection> uiDeletedColor("rDeletedColor: NavMesh", MakeRGBA(255, 0, 0, 0));

SettingT<INISettingCollection> uiHoverColor("rHoverColor: NavMesh", MakeRGBA(255, 255, 255, 255));

SettingT<INISettingCollection> uiSelectedColor("rSelectedColor: NavMesh", MakeRGBA(255, 0, 255, 0));

SettingT<INISettingCollection> uiSelectedHoverColor("rSelectedHoverColor: NavMesh", MakeRGBA(255, 128, 128, 128));

SettingT<INISettingCollection> uiHiddenColor("rHiddenColor: NavMesh", MakeRGBA(255, 0, 0, 0));

SettingT<INISettingCollection> uiDisabledColor("rDisabledColor: NavMesh", MakeRGBA(255, 0, 0, 0));

SettingT<INISettingCollection> uiTriNormalColor("rTriNormalColor: NavMesh", MakeRGBA(255, 0, 0, 255));

SettingT<INISettingCollection> uiTriObstacleColor("rTriObstacleColor: NavMesh", MakeRGBA(255, 255, 0, 255));

SettingT<INISettingCollection> uiTriObstacleBoundsColor("rTriObstacleBoundsColor: NavMesh", MakeRGBA(255, 255, 32, 192));

SettingT<INISettingCollection> uiTriPreferredColor("rTriPreferredColor: NavMesh", MakeRGBA(255, 0, 128, 255));

SettingT<INISettingCollection> uiTriWaterColor("rTriWaterColor: NavMesh", MakeRGBA(255, 255, 0, 0));

SettingT<INISettingCollection> uiTriAvoidColor("rTriAvoidColor: NavMesh", MakeRGBA(255, 0, 0, 192));

SettingT<INISettingCollection> uiTriFloatColor("rTriFloatColor: NavMesh", MakeRGBA(255, 0, 255, 255));

SettingT<INISettingCollection> uiTriNoLargeCreatureColor("rTriNoLargeCreatureColor: NavMesh", MakeRGBA(255, 128, 128, 255));

SettingT<INISettingCollection> uiTriHasDoorPortalColor("rTriHasDoorPortalColor: NavMesh", MakeRGBA(255, 128, 255, 0));

SettingT<INISettingCollection> uiTriDoorColor("rTriDoorColor: NavMesh", MakeRGBA(255, 255, 255, 255));

SettingT<INISettingCollection> uiVertNormalColor("rVertNormalColor: NavMesh", MakeRGBA(255, 0, 0, 255));

SettingT<INISettingCollection> uiVertPreferredConnectorColor("rVertPreferredConnectorColor: NavMesh", MakeRGBA(255, 255, 255, 0));

SettingT<INISettingCollection> uiVertNonConnectorColor("rVertNonConnectorColor: NavMesh", MakeRGBA(255, 255, 0, 255));

SettingT<INISettingCollection> uiVertFreeColor("rVerFreeColor: NavMesh", MakeRGBA(255, 0, 255, 255));

SettingT<INISettingCollection> uiVertCoverColor("rVertCoverColor: NavMesh", MakeRGBA(255, 0, 128, 255));

SettingT<INISettingCollection> uiEdgeNormalColor("rEdgeNormalColor: NavMesh", MakeRGBA(255, 0, 0, 255));

SettingT<INISettingCollection> uiEdgeOutsideColor("rEdgeOutsideColor: NavMesh", MakeRGBA(255, 0, 255, 255));

SettingT<INISettingCollection> uiEdgeHasCoverColor("rEdgeHasCoverColor: NavMesh", MakeRGBA(255, 255, 0, 0));

SettingT<INISettingCollection> uiEdgePortalColor("rEdgePortalColor: NavMesh", MakeRGBA(255, 0, 255, 0));

SettingT<INISettingCollection> uiEdgeLedgeColor("rEdgeLedgeColor: NavMesh", MakeRGBA(255, 255, 0, 255));

SettingT<INISettingCollection> uiEdgeBadColor("rEdgeBadColor: NavMesh", MakeRGBA(255, 0, 0, 255));

SettingT<INISettingCollection> uiTriCover0Color("riTriCover0Color: NavMesh", MakeRGBA(255, 0, 255, 255));

SettingT<INISettingCollection> uiTriCover1Color("riTriCover1Color: NavMesh", MakeRGBA(255, 0, 255, 0));

SettingT<INISettingCollection> uiTriCover2Color("riTriCover2Color: NavMesh", MakeRGBA(255, 0, 0, 0));

SettingT<INISettingCollection> uiTriCover3Color("riTriCover3Color: NavMesh", MakeRGBA(255, 255, 255, 255));

SettingT<INIPrefSettingCollection> fPointSize("fPointSize: NavMesh", 5.0f);

SettingT<INIPrefSettingCollection> fEdgeThickness("fEdgeThickness: NavMesh", 1e+01f);

SettingT<INIPrefSettingCollection> fEdgeDistFromVert("fEdgeDistFromVert: NavMesh", 1e+01f);

SettingT<INIPrefSettingCollection> fLedgeBoxHalfHeight("fLedgeBoxHalfHeight: NavMesh", 25.0f);

SettingT<INIPrefSettingCollection> fTriangleLowAlpha("fTriangleLowAlpha: NavMesh", 0.5f);

SettingT<INIPrefSettingCollection> fTriangleHighAlpha("fTriangleHighAlpha: NavMesh", 0.5f);

SettingT<INIPrefSettingCollection> fEdgeLowAlpha("fEdgeLowAlpha: NavMesh", 0.5f);

SettingT<INIPrefSettingCollection> fEdgeHighAlpha("fEdgeHighAlpha: NavMesh", 0.5f);

SettingT<INIPrefSettingCollection> fLinkageConnectionArrowSize("fLinkageConnectionArrowSize: NavMesh", 0.5f);

}  // namespace

void NavMeshRender::Clear() {
    sp3DNode = 0;
}

void NavMeshRender::SetTransparentOverLayMode(bool abTransparent) {
    bInTransparentMode = abTransparent;
    UpdateMaterialTransparency();
}

SettingT<INISettingCollection> bSelectedPathDrawAvoidNodes("bSelectedPathDrawAvoidNodes:Pathfinding", false);

void NavMeshRender::Update() {
    if (bNeedsUpdate) {
        UpdateRenderOnlyNavMeshes();
        bNeedsUpdate = false;
    }
    if (spSelectedPathGeometry && spSelectedPathGeometry->GetParent())
        spSelectedPathGeometry->GetParent()->DetachChild(spSelectedPathGeometry);
    if (spLOSMapGeometry && spLOSMapGeometry->GetParent())
        spLOSMapGeometry->GetParent()->DetachChild(spLOSMapGeometry);
    spSelectedPathGeometry = 0;
    spLOSMapGeometry = 0;
}
