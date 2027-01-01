#include "bsmain/bstestobjects.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/bsnavmeshrender.h"
#include "bspathfinding/bsnavmeshsearchdata.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingspline.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/navmesh/navmeshrender.h"
#include "shared/pathfinding/pathing/pathingdebuggeometry.h"

extern SettingT<INISettingCollection> bDebugPathingRequest;
extern SettingT<INISettingCollection> bDebugPathingSolution;
extern SettingT<INISettingCollection> bDebugPathingLookAtPoint;
extern SettingT<INISettingCollection> bDebugPathingTether;
extern SettingT<INISettingCollection> bDebugHighPathingSolution;
extern SettingT<INISettingCollection> bDebugTangents;
extern SettingT<INISettingCollection> bDebugPathingRotateGoal;
extern SettingT<INISettingCollection> bDebugPathingActorRotation;
extern SettingT<INISettingCollection> bDebugPathingAvoidNodes;
static float TWOPI = 2.0f * 3.1415927f;
BSLines *MakeLine(const NiPoint3 &aStart, const NiColorA &aStartColor, const NiPoint3 &aEnd, const NiColorA &aEndColor, bool abWithNoLightingProp = true, bool abIgnoreColors = false, unsigned int auiDynamicFlags = 0);
BSLines *MakeArrow(const NiPoint3 &aStart, const NiColorA &aStartColor, const NiPoint3 &aEnd, const NiColorA &aEndColor, bool abWithNoLightingProp = true, bool abIgnoreColor = false);
NiColorA BaseColorOk(0.25f, 1.0f, 0.25f, 0.75f);
NiColorA BaseColorWarning(1.0f, 1.0f, 0.25f, 0.75f);
NiColorA BaseColorError(1.0f, 0.25f, 0.25f, 0.75f);
NiColorA LineColorOk(0.25f, 0.5f, 0.25f, 0.75f);
NiColorA LineColorWarning(0.5f, 0.5f, 0.25f, 0.75f);
NiColorA LineColorError(0.5f, 0.25f, 0.25f, 0.75f);
NiColorA SelectedBaseColorOk(0.0f, 1.0f, 0.0f, 0.75f);
NiColorA SelectedBaseColorWarning(1.0f, 1.0f, 0.0f, 0.75f);
NiColorA SelectedBaseColorError(1.0f, 0.0f, 0.0f, 0.75f);
NiColorA SelectedLineColorOk(0.0f, 0.5f, 0.0f, 0.75f);
NiColorA SelectedLineColorWarning(0.5f, 0.5f, 0.0f, 0.75f);
NiColorA SelectedLineColorError(0.5f, 0.0f, 0.0f, 0.75f);
extern SettingT<INISettingCollection> bDebugHighPathingCost;
extern SettingT<INISettingCollection> bDebugHighPathingHeuristic;
extern SettingT<INISettingCollection> bDebugSmoothingData;

SettingT<INISettingCollection> bDebugPathingRequest("bDebugPathingRequest:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingSolution("bDebugPathingSolution:Pathfind", false);

SettingT<INISettingCollection> bDebugHighPathingSolution("bDebugHighPathingSolution:Pathfind", false);

SettingT<INISettingCollection> bDebugTangents("bDebugTangents:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingLookAtPoint("bDebugPathingLookAtPoint:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingTether("bDebugPathingTether:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingRotateGoal("bDebugPathingRotateGoal:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingActorRotation("bDebugPathingActorRotation:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingCost("bDebugPathingCost:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingHeuristic("bDebugPathingHeuristic:Pathfind", false);

SettingT<INISettingCollection> bDebugFailedPath("bDebugFailedPath:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingAvoidNodes("bDebugPathingAvoidNodes:Pathfind", false);

SettingT<INISettingCollection> bDebugSmoothingData("bDebugSmoothingData:Pathfind", false);

SettingT<INISettingCollection> bDebugHighPathingCost("bDebugHighPathingCost:Pathfind", false);

SettingT<INISettingCollection> bDebugHighPathingHeuristic("bDebugHighPathingHeuristic:Pathfind", false);

PathingDebugEvent::PathingDebugEvent() : eEventType(PATHING_EVENT_NONE), fTimeElapsed(0.0f), iCount(0) {}

PathingDebugEvent::PathingDebugEvent(PathingDebugEvent::PATHING_EVENT aeType) : eEventType(aeType), fTimeElapsed(0.0f), iCount(1) {}

PathingDebugGeometry::PathingDebugGeometry() : bForceUpdate(false) {}

PathingDebugGeometry::~PathingDebugGeometry() {
    RemoveAll();
}

bool PathingDebugGeometry::IsDebugGeometryRendered() {
    return bDebugPathingRequest.Bool() || bDebugPathingSolution.Bool() || bDebugPathingLookAtPoint.Bool() || bDebugPathingTether.Bool();
}

bool PathingDebugGeometry::ShouldDrawRequest() const {
    return bDebugPathingRequest.Bool();
}

bool PathingDebugGeometry::ShouldDrawUnloadedPathBefore() const {
    return bDebugHighPathingSolution.Bool();
}

bool PathingDebugGeometry::ShouldDrawLoadedPath() const {
    return bDebugPathingSolution.Bool();
}

bool PathingDebugGeometry::ShouldDrawTangents() const {
    return bDebugTangents.Bool();
}

bool PathingDebugGeometry::ShouldDrawUnloadedPathAfter() const {
    return bDebugHighPathingSolution.Bool();
}

bool PathingDebugGeometry::ShouldDrawLoadedHighLevelPath() const {
    return bDebugHighPathingSolution.Bool();
}

bool PathingDebugGeometry::ShouldDrawTether() const {
    return bDebugPathingTether.Bool();
}

bool PathingDebugGeometry::ShouldDrawTarget() const {
    return bDebugPathingRequest.Bool();
}

bool PathingDebugGeometry::ShouldDrawLookAtPoint() const {
    return bDebugPathingLookAtPoint.Bool();
}

bool PathingDebugGeometry::ShouldDrawRotateGoal() const {
    return bDebugPathingRotateGoal.Bool();
}

bool PathingDebugGeometry::ShouldDrawActorRotation() const {
    return bDebugPathingActorRotation.Bool();
}

bool PathingDebugGeometry::ShouldDrawAvoidNodes() const {
    return bDebugPathingAvoidNodes.Bool();
}

int PathingDebugGeometry::GetDrawSearchDataMode() const {
    if (bDebugPathingCost.Bool())
        return 16;
    else if (bDebugPathingHeuristic.Bool())
        return 32;
    return 0;
}

int PathingDebugGeometry::GetDrawHighSearchDataMode() const {
    if (bDebugHighPathingCost.Bool())
        return 1;
    return bDebugHighPathingHeuristic.Bool() ? 2 : 0;
}

bool PathingDebugGeometry::ShouldDrawSmoothingData() const {
    return bDebugSmoothingData.Bool();
}

bool PathingDebugGeometry::Create(const NiPointer<PathingDebugGeometryData> &aData) {
    if (!IsDebugGeometryRendered())
        return false;
    spBaseGeometry = new NiNode;
    spBaseGeometry->SetName(BSFixedString("Path Debug Geometry"));
    if (ShouldDrawRequest() && aData->spRequest)
        CreateRequest(aData);
    if ((ShouldDrawLoadedPath() || ShouldDrawTangents()) && aData->spSolution && aData->spRequest)
        CreateLoadedPath(aData);
    if (ShouldDrawLoadedHighLevelPath() && aData->spSolution && aData->spRequest) {
        CreateUnloadedPathBefore(aData);
        CreateLoadedHighLevelPath(aData);
        CreateUnloadedPathAfter(aData);
    }
    if (ShouldDrawTether() && aData->bTether)
        CreateTether(aData);
    if (ShouldDrawTarget() && aData->spRequest && aData->spSolution)
        CreateTarget(aData);
    if (ShouldDrawAvoidNodes() && aData->spRequest)
        CreateAvoidNodes(aData);
    if (ShouldDrawLookAtPoint() && aData->bLookAtPoint && aData->bActorLocation)
        CreateLookAtPoint(aData);
    if (ShouldDrawRotateGoal() && aData->bRotateGoal && aData->bActorLocation)
        CreateRotateGoal(aData);
    if (ShouldDrawActorRotation() && aData->bActorRotation && aData->bActorRotationChanged)
        CreateActorRotation(aData);
    if (GetDrawSearchDataMode() && aData->spSolution)
        CreateSearchData(aData);
    if (ShouldDrawSmoothingData() && aData->spSolution)
        CreateSmoothingData(aData);
    NiUpdateData updateData;
    spBaseGeometry->Update(updateData);
    NiPointer<NiAVObject> spobject(spBaseGeometry.getPtr());
    AttachChild(BSNavmeshRender::QInstance().QRootDrawNode(), spobject);
    return true;
}

bool PathingDebugGeometry::CreateMapMenuPath(const NiPointer<PathingDebugGeometryData> &arPointer) {
    return true;
}

bool PathingDebugGeometry::CreateUnloadedPathBefore(const NiPointer<PathingDebugGeometryData> &aData) {
    int ifirstLoadedVirtualNode = aData->spSolution->GetFirstLoadedVirtualNodeIndex();
    if (ifirstLoadedVirtualNode > 0) {
        NiPointer<NiNode> spunloadedPathBefore(new NiNode);
        spunloadedPathBefore->SetName(BSFixedString("Unloaded Path Before"));
        spunloadedPathBefore->SetTranslate(aData->spSolution->GetFirstNode()->GetLocation().GetLocation());
        NiPoint3 nodeOffset(NiPoint3::ZERO);
        for (int i = ifirstLoadedVirtualNode - 1; i >= 0; --i) {
            nodeOffset.z += 25.0f;
            NiPointer<NiNode> spvirtualNode;
            aData->spSolution->GetVirtualNode(i)->CreateDrawNode(spvirtualNode);
            spvirtualNode->SetTranslate(nodeOffset);
            spunloadedPathBefore->AttachChild(spvirtualNode, true);
        }
        spUnloadedPathBefore = NiPointer<NiAVObject>(spunloadedPathBefore);
        if (spBaseGeometry)
            spBaseGeometry->AttachChild(spUnloadedPathBefore, true);
    }
    return true;
}

bool PathingDebugGeometry::CreateLoadedPath(const NiPointer<PathingDebugGeometryData> &aData) {
    if (aData->spSolution->GetNodeCount()) {
        float fwidth = GetLineWidth(aData);
        NiColorA splineColor = GetBaseColor(aData);
        spLoadedPath = CreateSplineBand(aData->spSolution, fwidth, fwidth, splineColor, splineColor, ShouldDrawLoadedPath(), ShouldDrawTangents());
        if (spLoadedPath) {
            spLoadedPath->SetName(BSFixedString("Loaded Path"));
            if (spBaseGeometry)
                spBaseGeometry->AttachChild(spLoadedPath, true);
            return true;
        }
    }
    return false;
}

bool PathingDebugGeometry::CreateUnloadedPathAfter(const NiPointer<PathingDebugGeometryData> &aData) {
    int ivirtualNodeCount = aData->spSolution->GetVirtualNodeCount();
    int ilastLoadedVirtualNode = aData->spSolution->GetLastLoadedVirtualNodeIndex();
    if (ilastLoadedVirtualNode > 0 && ilastLoadedVirtualNode < ivirtualNodeCount - 1) {
        NiPointer<NiNode> spunloadedPathAfter(new NiNode);
        spunloadedPathAfter->SetName(BSFixedString("Unloaded Path After"));
        spunloadedPathAfter->SetTranslate(aData->spSolution->GetLastNode()->GetLocation().GetLocation());
        NiPoint3 nodeOffset(NiPoint3::ZERO);
        for (int i = ilastLoadedVirtualNode + 1; i < ivirtualNodeCount; ++i) {
            nodeOffset.z += 25.0f;
            NiPointer<NiNode> spvirtualNode;
            aData->spSolution->GetVirtualNode(i)->CreateDrawNode(spvirtualNode);
            spvirtualNode->SetTranslate(nodeOffset);
            spunloadedPathAfter->AttachChild(spvirtualNode, true);
        }
        spUnloadedPathAfter = NiPointer<NiAVObject>(spunloadedPathAfter);
        if (spBaseGeometry)
            spBaseGeometry->AttachChild(spUnloadedPathAfter, true);
    }
    return true;
}

bool PathingDebugGeometry::CreateLoadedHighLevelPath(const NiPointer<PathingDebugGeometryData> &aData) {
    int ifirstLoadedVirtualNode = aData->spSolution->GetFirstLoadedVirtualNodeIndex();
    int ilastLoadedVirtualNode = aData->spSolution->GetLastLoadedVirtualNodeIndex();
    if (ilastLoadedVirtualNode > ifirstLoadedVirtualNode) {
        NiPointer<NiNode> sphighLevelPath(new NiNode);
        sphighLevelPath->SetName(BSFixedString("High Level Path"));
        for (int i = ifirstLoadedVirtualNode; i <= ilastLoadedVirtualNode; ++i) {
            NiPointer<NiNode> spvirtualNode;
            aData->spSolution->GetVirtualNode(i)->CreateDrawNode(spvirtualNode);
            spvirtualNode->SetTranslate(aData->spSolution->GetVirtualNode(i)->GetLocation().GetLocation());
            sphighLevelPath->AttachChild(spvirtualNode, true);
        }
        for (int i = ifirstLoadedVirtualNode; i < ilastLoadedVirtualNode; ++i) {
            NiPointer<BSLines> spline(MakeLine(aData->spSolution->GetVirtualNode(i)->GetLocation().GetLocation(), LineColorOk, aData->spSolution->GetVirtualNode(i + 1)->GetLocation().GetLocation(), LineColorOk));
            sphighLevelPath->AttachChild(spline, true);
        }
        spHighLevelPath = NiPointer<NiAVObject>(sphighLevelPath);
        if (spBaseGeometry)
            spBaseGeometry->AttachChild(spHighLevelPath, true);
        return true;
    }
    return false;
}

bool PathingDebugGeometry::CreateTether(const NiPointer<PathingDebugGeometryData> &aData) {
    NiPointer<NiNode> spbase(new NiNode);
    spbase->SetName(BSFixedString("Tether"));
    NiColorA baseColor = GetBaseColor(aData);
    if (aData->bTether) {
        NiPoint3 sameZTetherLoc = aData->TetherLocation;
        spbase->AttachChild(MakeDiamond(sameZTetherLoc, 7.5f, baseColor), true);
        if (aData->bActorLocation) {
            spbase->AttachChild(MakeDiamond(aData->ActorLocation, 5.0f, baseColor), true);
            spbase->AttachChild(MakeLine(aData->ActorLocation, baseColor, sameZTetherLoc, baseColor), true);
        }
    }
    spTether = NiPointer<NiAVObject>(spbase);
    if (spBaseGeometry)
        spBaseGeometry->AttachChild(spTether, true);
    return true;
}

bool PathingDebugGeometry::CreateRotateGoal(const NiPointer<PathingDebugGeometryData> &aData) {
    NiColorA baseColor = GetBaseColor(aData);
    spRotateGoal = CreateFlatArrow(aData->ActorLocation, aData->fRotateGoal, 50.0f, 25.0f, baseColor);
    spRotateGoal->SetName(BSFixedString("Rotate Goal"));
    if (spBaseGeometry)
        spBaseGeometry->AttachChild(spRotateGoal, true);
    return true;
}

bool PathingDebugGeometry::CreateActorRotation(const NiPointer<PathingDebugGeometryData> &aData) {
    NiColorA lineColor = GetLineColor(aData);
    spActorRotation = CreateFlatArrow(aData->ActorLocation, aData->fActorRotation, 50.0f, 25.0f, lineColor);
    spActorRotation->SetName(BSFixedString("Rotate Goal"));
    if (spBaseGeometry)
        spBaseGeometry->AttachChild(spActorRotation, true);
    return true;
}

bool PathingDebugGeometry::CreateAvoidNodes(const NiPointer<PathingDebugGeometryData> &aData) {
    BSPathingAvoidNodeArray *pavoidNodeArray = aData->spRequest->GetAvoidNodeArray();
    if (pavoidNodeArray) {
        NiPointer<NiNode> spbase(new NiNode);
        spbase->SetName(BSFixedString("Avoid Nodes"));
        for (unsigned int i = 0; i < pavoidNodeArray->QSize(); ++i) {
            NiPointer<NiAVObject> spNode = CreateAvoidNode(pavoidNodeArray->GetAt(i));
            spbase->AttachChild(spNode, true);
        }
        spAvoidNodes = NiPointer<NiAVObject>(spbase);
        if (spBaseGeometry)
            spBaseGeometry->AttachChild(spAvoidNodes, true);
        return true;
    }
    return false;
}

bool PathingDebugGeometry::CreateSearchData(const NiPointer<PathingDebugGeometryData> &aData) {
    int drawMode;
    if (GetDrawSearchDataMode() & 16)
        drawMode = 1;
    else if (GetDrawSearchDataMode() & 32)
        drawMode = 2;
    else if (GetDrawSearchDataMode() & 48)
        drawMode = 3;
    else
        return false;
    spSearchData = MakeSearchData(aData->spSolution->DebugSearchData, drawMode);
    if (spBaseGeometry)
        spBaseGeometry->AttachChild(spSearchData, true);
    return true;
}

bool PathingDebugGeometry::CreateSmoothingData(const NiPointer<PathingDebugGeometryData> &aData) {
    BSPathSmootherPOVDebugData &debugData = aData->spSolution->SmoothingDebugData;
    spSmoothingData = MakeSmoothingData(debugData);
    if (spBaseGeometry)
        spBaseGeometry->AttachChild(spSmoothingData, true);
    return true;
}

void PathingDebugGeometry::RemoveAll() {
    if (spBaseGeometry) {
        RemoveUnloadedPathBefore();
        RemoveLoadedPath();
        RemoveUnloadedPathAfter();
        RemoveLoadedHighLevelPath();
        RemoveTether();
        RemoveTarget();
        RemoveLookAtPoint();
        RemoveAvoidNodes();
        RemoveSearchData();
        RemoveActorRotation();
        NiPointer<NiAVObject> spobject(spBaseGeometry.getPtr());
        DetachChild(spobject);
        spBaseGeometry = 0;
    }
}

void PathingDebugGeometry::RemoveRequest() {
    if (spRequest) {
        DetachChild(spRequest);
        spRequest = 0;
    }
}

void PathingDebugGeometry::RemoveUnloadedPathBefore() {
    if (spUnloadedPathBefore) {
        DetachChild(spUnloadedPathBefore);
        spUnloadedPathBefore = 0;
    }
}

void PathingDebugGeometry::RemoveLoadedPath() {
    if (spLoadedPath) {
        DetachChild(spLoadedPath);
        spLoadedPath = 0;
    }
}

void PathingDebugGeometry::RemoveUnloadedPathAfter() {
    if (spUnloadedPathAfter) {
        DetachChild(spUnloadedPathAfter);
        spUnloadedPathAfter = 0;
    }
}

void PathingDebugGeometry::RemoveLoadedHighLevelPath() {
    if (spHighLevelPath) {
        DetachChild(spHighLevelPath);
        spHighLevelPath = 0;
    }
}

void PathingDebugGeometry::RemoveTether() {
    if (spTether) {
        DetachChild(spTether);
        spTether = 0;
    }
}

void PathingDebugGeometry::RemoveTarget() {
    if (spTarget) {
        DetachChild(spTarget);
        spTarget = 0;
    }
}

void PathingDebugGeometry::RemoveLookAtPoint() {
    if (spLookAtPoint) {
        DetachChild(spLookAtPoint);
        spLookAtPoint = 0;
    }
}

void PathingDebugGeometry::RemoveRotateGoal() {
    if (spRotateGoal) {
        DetachChild(spRotateGoal);
        spRotateGoal = 0;
    }
}

void PathingDebugGeometry::RemoveActorRotation() {
    if (spActorRotation) {
        DetachChild(spActorRotation);
        spActorRotation = 0;
    }
}

void PathingDebugGeometry::RemoveAvoidNodes() {
    if (spAvoidNodes) {
        DetachChild(spAvoidNodes);
        spAvoidNodes = 0;
    }
}

void PathingDebugGeometry::RemoveSearchData() {
    if (spSearchData) {
        DetachChild(spSearchData);
        spSearchData = 0;
    }
}

void PathingDebugGeometry::RemoveSmoothingData() {
    if (spSmoothingData) {
        DetachChild(spSmoothingData);
        spSmoothingData = 0;
    }
}

bool PathingDebugGeometry::Update(const NiPointer<PathingDebugGeometryData> &aData) {
    if (aData->bRequestChanged || aData->bSolutionChanged || aData->bLookAtPointChanged || aData->bActorLocationChanged ||
        aData->bTetherChanged || aData->bRotateGoalChanged || aData->bActorRotationChanged || bForceUpdate) {
        RemoveAll();
        if (aData->spRequest || aData->spSolution || aData->bTether || aData->bLookAtPoint || aData->bActorLocation || aData->bRotateGoal)
            Create(aData);
        aData->bRequestChanged = false;
        aData->bSolutionChanged = false;
        aData->bActorLocationChanged = false;
        aData->bLookAtPointChanged = false;
        aData->bTetherChanged = false;
        aData->bRotateGoalChanged = false;
        bForceUpdate = false;
    }
    return true;
}

NiPointer<NiAVObject> PathingDebugGeometry::CreateBadNodeMarker(const NiPoint3 &aLeft, const NiPoint3 &aRight) {
    NiPoint3 vert1(aLeft);
    NiPoint3 vert2(aRight);
    NiPoint3 vert3(aLeft + NiPoint3(0.0f, 0.0f, 128.0f));
    NiPoint3 vert4(aRight + NiPoint3(0.0f, 0.0f, 128.0f));
    NiPointer<NiNode> spbaseNode(new NiNode);
    NiPointer<BSLines> spNode;
    spNode = MakeLine(vert1, LineColorError, vert2, LineColorError);
    spbaseNode->AttachChild(spNode, true);
    spNode = MakeLine(vert2, LineColorError, vert3, LineColorError);
    spbaseNode->AttachChild(spNode, true);
    spNode = MakeLine(vert3, LineColorError, vert4, LineColorError);
    spbaseNode->AttachChild(spNode, true);
    spNode = MakeLine(vert4, LineColorError, vert1, LineColorError);
    spbaseNode->AttachChild(spNode, true);
    spNode = MakeLine(vert1, LineColorError, vert3, LineColorError);
    spbaseNode->AttachChild(spNode, true);
    spNode = MakeLine(vert2, LineColorError, vert4, LineColorError);
    spbaseNode->AttachChild(spNode, true);
    return NiPointer<NiAVObject>(spbaseNode);
}

NiPointer<NiAVObject> PathingDebugGeometry::CreateCoverPoint(const NiPoint3 &aLoc, unsigned int iColor) {
    NiPointer<NiAVObject> spnode;
    switch (iColor) {
    case 0: {
        NiPointer<BSTriShape> sptriShape;
        NavMeshRender::QInstance().GetOrCreateTriShape(0x10000, sptriShape);
        spnode = static_cast<NiAVObject *>(sptriShape->Clone());
        break;
    }
    case 1: {
        NiPointer<BSTriShape> sptriShape;
        NavMeshRender::QInstance().GetOrCreateTriShape(0x20000, sptriShape);
        spnode = static_cast<NiAVObject *>(sptriShape->Clone());
        break;
    }
    case 3: {
        NiPointer<BSTriShape> sptriShape;
        NavMeshRender::QInstance().GetOrCreateTriShape(0x80000, sptriShape);
        spnode = static_cast<NiAVObject *>(sptriShape->Clone());
        break;
    }
    default: {
        NiPointer<BSTriShape> sptriShape;
        NavMeshRender::QInstance().GetOrCreateTriShape(0x40000, sptriShape);
        spnode = static_cast<NiAVObject *>(sptriShape->Clone());
        break;
    }
    }
    spnode->SetTranslate(aLoc);
    NiUpdateData UpdateData;
    spnode->Update(UpdateData);
    return spnode;
}

NiPointer<NiAVObject> PathingDebugGeometry::CreateCoordinateJack(float afScale, const NiPoint3 &aLocation, const NiColorA &aColor) {
    NiGeometryData::VertexAllocation vertexAlloc = NiGeometryData::AllocateVertices(6, 4, true);
    NiGeometryData::VertexAccessor vertex(vertexAlloc);
    vertex[0] = NiPoint3(0.0f, 0.0f, 0.0f);
    vertex[1] = NiPoint3(afScale, 0.0f, 0.0f);
    vertex[2] = NiPoint3(0.0f, 0.0f, 0.0f);
    vertex[3] = NiPoint3(0.0f, afScale, 0.0f);
    vertex[4] = NiPoint3(0.0f, 0.0f, 0.0f);
    vertex[5] = NiPoint3(0.0f, 0.0f, afScale);
    NiGeometryData::ColorAllocation colorAlloc = NiGeometryData::AllocateColors(6, 4, true);
    NiGeometryData::ColorAccessor color(colorAlloc);
    color[0] = aColor;
    color[1] = aColor;
    color[2] = aColor;
    color[3] = aColor;
    color[4] = aColor;
    color[5] = aColor;
    unsigned short pindices[6] = {0, 1, 2, 3, 4, 5};
    BSLines *lines = IRendererResourceManager::pInstance->CreateLineShape(3, pindices, 6, vertex, nullptr, nullptr, nullptr, nullptr, nullptr, color, nullptr, nullptr, nullptr, nullptr, nullptr);
    lines->SetTranslate(aLocation);
    lines->SetRotate(NiMatrix3::IDENTITY);
    lines->SetName(BSFixedString("BSTestObjects Coordinate Jack"));
    NiAlphaProperty *palpha = new NiAlphaProperty;
    palpha->SetAlphaBlending(true);
    lines->AttachProperty(palpha);
    BSEffectShaderProperty *pshprop = new BSEffectShaderProperty;
    pshprop->SetFlag(BSShaderProperty::BSSP_FLAG_ZBUFFER_WRITE, false);
    pshprop->SetFlag(BSShaderProperty::BSSP_FLAG_ZBUFFER_TEST, false);
    lines->AttachProperty(pshprop);
    return NiPointer<NiAVObject>(lines);
}

BSTriShape *PathingDebugGeometry::MakeDiamond(const NiPoint3 &aLocation, float afDrawSize, const NiColorA &aColor) {
    NiGeometryData::VertexAllocation vertexAlloc = NiGeometryData::AllocateVertices(6, 4, true);
    NiGeometryData::VertexAccessor pverts(vertexAlloc);
    pverts[0] = NiPoint3(0.0f, 0.0f, afDrawSize * 1.41421356f);
    pverts[1] = NiPoint3(-afDrawSize, afDrawSize, 0.0f);
    pverts[2] = NiPoint3(afDrawSize, afDrawSize, 0.0f);
    pverts[3] = NiPoint3(afDrawSize, -afDrawSize, 0.0f);
    pverts[4] = NiPoint3(-afDrawSize, -afDrawSize, 0.0f);
    pverts[5] = NiPoint3(0.0f, 0.0f, afDrawSize * -1.41421356f);
    NiGeometryData::ColorAllocation colorAlloc = NiGeometryData::AllocateColors(6, 4, true);
    NiGeometryData::ColorAccessor pcolors(colorAlloc);
    pcolors[0] = aColor;
    pcolors[1] = aColor;
    pcolors[2] = aColor;
    pcolors[3] = aColor;
    pcolors[4] = aColor;
    pcolors[5] = aColor;
    unsigned short *ptrilist = NiAlloc(unsigned short, 24);
    ptrilist[0] = 0;
    ptrilist[1] = 2;
    ptrilist[2] = 1;
    ptrilist[3] = 0;
    ptrilist[4] = 3;
    ptrilist[5] = 2;
    ptrilist[6] = 0;
    ptrilist[7] = 4;
    ptrilist[8] = 3;
    ptrilist[9] = 0;
    ptrilist[10] = 1;
    ptrilist[11] = 4;
    ptrilist[12] = 1;
    ptrilist[13] = 2;
    ptrilist[14] = 5;
    ptrilist[15] = 2;
    ptrilist[16] = 3;
    ptrilist[17] = 5;
    ptrilist[18] = 3;
    ptrilist[19] = 4;
    ptrilist[20] = 5;
    ptrilist[21] = 4;
    ptrilist[22] = 1;
    ptrilist[23] = 5;
    BSTriShape *ptri = IRendererResourceManager::pInstance->CreateTriShape(8, 6, pverts, nullptr, pcolors, ptrilist);
    ptri->SetTranslate(aLocation);
    NiAlphaProperty *palpha = new NiAlphaProperty;
    palpha->SetAlphaBlending(true);
    ptri->AttachProperty(palpha);
    BSEffectShaderProperty *pshprop = new BSEffectShaderProperty;
    pshprop->SetFlag(BSShaderProperty::BSSP_FLAG_ZBUFFER_WRITE, false);
    pshprop->SetFlag(BSShaderProperty::BSSP_FLAG_ZBUFFER_TEST, false);
    ptri->AttachProperty(pshprop);
    return ptri;
}

void PathingDebugGeometry::SetForceUpdate() {
    bForceUpdate = true;
}

void PathingDebugGeometry::AttachChild(NiPointer<NiNode> &spParent, NiPointer<NiAVObject> &spChild) {
    TaskQueueInterface::GetInstance()->QueueNodeAttach(spChild, spParent, true, false);
}

void PathingDebugGeometry::DetachChild(NiPointer<NiAVObject> &spChild) {
    TaskQueueInterface::GetInstance()->QueueNodeDetach(spChild);
}

float PathingDebugGeometry::GetLineWidth(const NiPointer<PathingDebugGeometryData> &aData) {
    return aData->spRequest->GetActorRadius();
}

NiColorA PathingDebugGeometry::GetLineColor(const NiPointer<PathingDebugGeometryData> &aData) {
    NiColorA color;
    if (aData->bPathFailed)
        color = SelectedLineColorError;
    else if (aData->spSolution && aData->spSolution->IsIncomplete())
        color = SelectedLineColorWarning;
    else
        color = SelectedLineColorOk;
    return color;
}

NiColorA PathingDebugGeometry::GetBaseColor(const NiPointer<PathingDebugGeometryData> &aData) {
    NiColorA color;
    if (aData->bPathFailed)
        color = SelectedBaseColorError;
    else if (aData->spSolution && aData->spSolution->IsIncomplete())
        color = SelectedBaseColorWarning;
    else
        color = SelectedBaseColorOk;
    return color;
}
