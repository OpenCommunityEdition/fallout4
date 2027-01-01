#include <float.h>
#include <math.h>
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.inl"
#include "bscore/bsspinlock.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/setting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatcoverutilities.local.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/xgamesetting.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#endif

extern SettingT<GameSettingCollection> fCombatCoverCheckCoverEdgeVertexThreshold;
namespace BSNavmeshCoverUtilities { void GetCoverEdgeVertices(const BSNavmesh *apNavmesh, unsigned short ausCoverEdgeStartIndex, unsigned short ausCoverEdgeEndIndex, NiPoint3 &arLeftVertex, NiPoint3 &arRightVertex); }
namespace BSNavmeshCoverUtilities { void GetConnectedCoverHeight(const BSNavmesh *apNavmesh, unsigned short ausCoverEdgeStartIndex, unsigned short ausCoverEdgeEndIndex, unsigned int auiDirection, unsigned char &arucMinHeight, unsigned char &arucMaxHeight); }
extern CombatBlackboardKey<NiPointer<CombatCoverLocation> > CombatCurrentCoverLocationKey;
extern SettingT<GameSettingCollection> fCombatCoverReservationRadius;

namespace {

AutoRegisterCombatObject<CombatCoverSearch> registerCombatCoverSearch;
AutoRegisterCombatObject<CombatCoverSearchResult> registerCombatCoverSearchResult;
AutoRegisterCombatObject<CombatCoverLocation> registerCombatCoverLocation;
AutoRegisterCombatObject<CombatCoverSearchDebugData> registerCombatCoverSearchDebugData;
AutoRegisterCombatObject<CombatEnterCoverPathController> registerCombatEnterCoverPathController;
AutoRegisterCombatObject<CombatMantlePathController> registerCombatMantlePathController;

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard,
    CombatPathDestinationNone> autoRegisterCombatPathingRequestFindCover;

}  // namespace

CombatCoverData::CombatCoverData(COVER_TYPE aeCoverType, unsigned char aucMinCoverHeight, unsigned char aucMaxCoverHeight,
                                 CombatFlagsT<short> aFlags) : eCoverType(aeCoverType), ucMinCoverHeight(aucMinCoverHeight),
                                 ucMaxCoverHeight(aucMaxCoverHeight), Flags(aFlags) {}



void CombatCoverData::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(this), 4);
    apLoadGameBuffer->LoadData(&ucMinCoverHeight, 1);
    apLoadGameBuffer->LoadData(&ucMaxCoverHeight, 1);
    Flags.LoadGame(apLoadGameBuffer);
}

bool CombatNavmeshCoverEdge::IsDynamic() const {
    return hEdge.pNavMesh->IsCoverEdgeDynamic(usCoverEdgeIndex);
}

CombatCoverEdge::CombatCoverEdge(const BSFastNavmeshEdgeHandle &arEdge, unsigned short ausCoverEdgeStartIndex,
    unsigned short ausCoverEdgeEndIndex, const NiPoint3 &arLeftVertex, const NiPoint3 &arRightVertex) : hEdge(arEdge),
    uiCoverKey(arEdge.pNavMesh->QNavmeshID() << 16 | ausCoverEdgeStartIndex) {
    usCoverEdgeIndexArray[0] = ausCoverEdgeStartIndex;
    usCoverEdgeIndexArray[1] = ausCoverEdgeEndIndex;
    VertexArray[0] = arLeftVertex;
    VertexArray[1] = arRightVertex;
    EdgeVector = VertexArray[1] - VertexArray[0];
    fLength = EdgeVector.UnitizeGetLength();
    Normal = EdgeVector.Cross(NiPoint3::UNIT_Z);
}

float CombatCoverEdge::GetOffset(const NiPoint3 &arLocation) const {
    return (arLocation - VertexArray[0]).Dot(EdgeVector);
}

bool CombatCoverEdge::IsDynamic() const {
    BSTSmartPointer<BSNavmesh> spnavmesh;
    bool bresult = false;
    if (QNavmesh()) {
        if (QNavmesh()->GetNavMesh(spnavmesh))
            bresult = spnavmesh->IsCoverEdgeDynamic(usCoverEdgeIndexArray[0]);
    }
    return bresult;
}

bool CombatCoverEdge::CheckLocationBlocked(const NiPoint3 &arLocation) const {
    float foffset = (arLocation - VertexArray[0]).Dot(EdgeVector);
    unsigned char uccoverHeight = GetCoverHeight(foffset);
    if (uccoverHeight && VertexArray[0].z + EdgeVector.z * foffset + uccoverHeight >= arLocation.z)
        return true;
    return false;
}

float CombatCoverEdge::GetHeadingDelta(const NiPoint3 &arCoverEdgeLocation, const NiPoint3 &arLocation) const {
    NiPoint3 locationVec = arLocation - arCoverEdgeLocation;
    float normalAngle = (-Normal).GetZAngleFromVector();
    float unclampedAngle = locationVec.GetUnclampedZAngleFromVector();
    return GetAngleDelta(unclampedAngle, normalAngle);
}

bool CombatCoverEdge::GetNavMesh(BSTSmartPointer<BSNavmesh> &arspRetNavmesh) const {
    BSNavmeshInfo *pNavmeshInfo = hEdge.pNavMeshInfo;
    if (pNavmeshInfo) {
        bool r = pNavmeshInfo->GetNavMesh(arspRetNavmesh);
        unsigned __int64 uiValue = r;
        if (static_cast<unsigned char>(uiValue))
            return true;
    }
    return false;
}

CombatCoverEdgeSegment::CombatCoverEdgeSegment(const CombatCoverData &arCoverData, float afLeftOffset, float afRightOffset, float afLeftLOSOffset, float afRightLOSOffset) : CombatCoverData(arCoverData) {
    fOffsetArray[0] = afLeftOffset;
    fOffsetArray[1] = afRightOffset;
    fLOSOffsetArray[0] = afLeftLOSOffset;
    fLOSOffsetArray[1] = afRightLOSOffset;
}

void CombatCoverEdgeSegment::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(this), 4);
    apLoadGameBuffer->LoadData(&ucMinCoverHeight, 1);
    apLoadGameBuffer->LoadData(&ucMaxCoverHeight, 1);
    Flags.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(fOffsetArray, 8);
    apLoadGameBuffer->LoadData(fLOSOffsetArray, 8);
}

CombatCoverEdgeLocation::CombatCoverEdgeLocation(unsigned int auiCoverEdgeIndex, unsigned int auiCoverEdgeSegmentIndex,
                                                 float afCoverOffset) : usCoverEdgeIndex(auiCoverEdgeIndex),
                                                 usCoverEdgeSegmentIndex(auiCoverEdgeSegmentIndex), fCoverOffset(afCoverOffset) {}

CombatConnectedCoverLocation::CombatConnectedCoverLocation(const CombatCoverEdgeLocation &arCoverEdgeLocation, float afDistance, unsigned int auiDirection) : CombatCoverEdgeLocation(arCoverEdgeLocation), fDistance(afDistance), ucDirection(static_cast<unsigned char>(auiDirection)) {}

CombatCoverSearchData::~CombatCoverSearchData() {
}

COVER_TYPE CombatCoverSearchData::GetCoverType(unsigned char aucCoverHeight, float afCoverWidth) const {
    COVER_TYPE etype = COVER_NONE;
    if (afCoverWidth >= QActorWidth()) {
        if (aucCoverHeight == BSNavmeshCoverEdgeBase::LEDGE_COVER_HEIGHT) {
            etype = COVER_LEDGE;
        } else if (aucCoverHeight >= ucActorHighCoverHeight) {
            etype = COVER_HIGH;
        } else if (aucCoverHeight >= ucActorMidCoverHeight) {
            etype = COVER_MID;
        } else if (aucCoverHeight >= ucActorLowCoverHeight && aucCoverHeight <= ucActorVeryLowCoverHeight) {
            etype = COVER_VERY_LOW;
        } else if (aucCoverHeight >= ucActorLowCoverHeight) {
            etype = COVER_LOW;
        } else if (aucCoverHeight <= ucActorVeryLowCoverHeight && aucCoverHeight >= ucActorMinCoverHeight)
            etype = COVER_CROUCH;
    } else if (afCoverWidth >= fActorRadius) {
        if (aucCoverHeight >= ucActorHighCoverHeight) {
            etype = COVER_HIGH;
        } else if (aucCoverHeight >= ucActorLowNarrowCoverHeight)
            etype = COVER_MID;
    }
    return etype;
}

bool CombatCoverSearchData::CheckUseEdges(const CombatCoverData &arCoverData) const {
    if (QFlag(5) && arCoverData.QCoverType() >= COVER_MID)
        return true;
    return false;
}

unsigned char CombatCoverSearchData::GetCoverHeight(COVER_TYPE aeCoverType) const {
    unsigned char r8b = 255;
    switch (aeCoverType - 1) {
    case 0:
        r8b = QCanCrouch() ? BSNavmeshCoverEdgeBase::LEDGE_COVER_HEIGHT : 255;
        break;
    case 1:
        r8b = ucActorVeryLowCoverHeight;
        break;
    case 2:
        r8b = ucActorVeryLowCoverHeight >= ucActorLowCoverHeight ? ucActorLowCoverHeight : 255;
        break;
    case 3:
        r8b = ucActorLowCoverHeight;
        break;
    case 4:
        r8b = ucActorMidCoverHeight;
        break;
    case 5:
        r8b = ucActorHighCoverHeight;
        break;
    default:
        break;
    }
    return r8b;
}

bool CombatCoverSearchData::CheckCrouch(const CombatCoverData &arCoverData) const {
    return arCoverData.QCoverType() != COVER_HIGH;
}

void CombatCoverSearchData::ClearAimController() {
    spAimController = 0;
}

void CombatCoverSearch::ClearSearchResult() {
    BSAutoLock<BSSpinLock> lock(ResultLock);
    pCoverSearchResult = 0;
}

void CombatCoverSearch::ClearDebugData() {
}

void CombatCoverSearch::FinishedSearch() {
}

void CombatCoverSearch::SetRequest(const CombatPathingRequest *apRequest) {
    pRequest = apRequest;
}

CombatCoverSearchResult::~CombatCoverSearchResult() {
    CombatCoverSearch *data = spCoverSearch;
    BSAutoLock<BSSpinLock> lock(data->QResultLock());
    data->SetSearchResult(0);
}

void CombatCoverSearchResult::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spCoverSearch);
    CombatObject::Save(apSaveGameBuffer, spCoverLocation);
}

void CombatCoverSearchResult::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spCoverSearch);
    CombatObject::Load(apLoadGameBuffer, spCoverLocation);
}

namespace {



}  // namespace

float CombatCoverUtilities::CalculateLedgeCoverDistance(const CombatCoverEdge &arCoverEdge, float afCoverOffset,
    const NiPoint3 &arThreatLocation, float afHeight) {
    float fminCoverHeight = BSMIN(arCoverEdge.QVertex(0).z, arCoverEdge.QVertex(1).z);
    if (arThreatLocation.z < fminCoverHeight + afHeight) {
        float dx = arCoverEdge.QVertex(0).x + arCoverEdge.QEdgeVector().x * afCoverOffset - arThreatLocation.x;
        float dy = arCoverEdge.QVertex(0).y + arCoverEdge.QEdgeVector().y * afCoverOffset - arThreatLocation.y;
        float distance = BSSqrt(dy * dy + dx * dx);
        return distance * afHeight / (fminCoverHeight - arThreatLocation.z);
    }
    return FLT_MAX;
}

bool CombatCoverUtilities::CheckCoverEdge(const CombatCoverEdge &arCoverEdge) {
    bool bresult = false;
    BSTSmartPointer<BSNavmesh> spnavmesh;
    if (arCoverEdge.QNavmesh() && arCoverEdge.QNavmesh()->GetNavMesh(spnavmesh)) {
        unsigned short uscoverIndex = spnavmesh->GetCoverIndexForEdge(arCoverEdge.QEdge().usTriangle, arCoverEdge.QEdge().iEdgeIndex);
        unsigned short usExpected = arCoverEdge.QCoverEdgeIndex(0);
        if (uscoverIndex == usExpected) {
            NiPoint3 vertexArray[2];
            BSNavmeshCoverUtilities::GetCoverEdgeVertices(spnavmesh.GetPtr(), usExpected, arCoverEdge.QCoverEdgeIndex(1),
                vertexArray[0], vertexArray[1]);
            float fVal = vertexArray[0].x - arCoverEdge.QVertex(0).x;
            float fValue = vertexArray[0].y - arCoverEdge.QVertex(0).y;
            float fOtherVal = vertexArray[0].z - arCoverEdge.QVertex(0).z;
            float fNewVal = vertexArray[1].x - arCoverEdge.QVertex(1).x;
            float fNextVal = vertexArray[1].y - arCoverEdge.QVertex(1).y;
            float fLastVal = vertexArray[1].z - arCoverEdge.QVertex(1).z;
            if ((fVal < 0.0f ? -fVal : fVal) < fCombatCoverCheckCoverEdgeVertexThreshold.uValue.f
                && (fValue < 0.0f ? -fValue : fValue) < fCombatCoverCheckCoverEdgeVertexThreshold.uValue.f
                && (fOtherVal < 0.0f ? -fOtherVal : fOtherVal) < fCombatCoverCheckCoverEdgeVertexThreshold.uValue.f
                && (fNewVal < 0.0f ? -fNewVal : fNewVal) < fCombatCoverCheckCoverEdgeVertexThreshold.uValue.f
                && (fNextVal < 0.0f ? -fNextVal : fNextVal) < fCombatCoverCheckCoverEdgeVertexThreshold.uValue.f
                && (fLastVal < 0.0f ? -fLastVal : fLastVal) < fCombatCoverCheckCoverEdgeVertexThreshold.uValue.f)
                bresult = true;
        }
    }
    return bresult;
}

float CombatCoverUtilities::CalculateReservationWidth(float afActorWidth) {
    return 2.0f * fCombatCoverReservationRadius.uValue.f + afActorWidth;
}

unsigned char CombatCoverUtilities::GetCoverHeight(const CombatCoverEdge &arCoverEdge, float afOffset) {
    unsigned char ucheight = 0;
    unsigned short uscoverIndex = GetCoverIndex(arCoverEdge, afOffset);
    BSTSmartPointer<BSNavmesh> spnavmesh;
    if (uscoverIndex != 65535 && arCoverEdge.QNavmesh() && arCoverEdge.QNavmesh()->GetNavMesh(spnavmesh))
        ucheight = spnavmesh->QCoverEdge(uscoverIndex).QHeight();
    return ucheight;
}

void CombatCoverUtilities::GetConnectedCoverHeight(const CombatCoverEdge &arStartCoverEdge, float afStartOffset,
    const CombatCoverEdge &arEndCoverEdge, float afEndOffset, unsigned int auiDirection, unsigned char &arucMinHeight,
    unsigned char &arucMaxHeight) {
    arucMinHeight = 0;
    arucMaxHeight = 0;
    BSTSmartPointer<BSNavmesh> spnavmesh;
    if (arStartCoverEdge.QCoverKey() == arEndCoverEdge.QCoverKey()) {
        float firstOffset = afStartOffset;
        float secondOffset = afEndOffset;
        if (auiDirection == 1) {
            secondOffset = afEndOffset;
        } else {
            secondOffset = firstOffset;
            firstOffset = afEndOffset;
        }
        GetCoverHeight(arStartCoverEdge, firstOffset, secondOffset, arucMinHeight, arucMaxHeight);
    } else if (arStartCoverEdge.QEdge().pNavMeshInfo->GetNavMesh(spnavmesh)) {
        unsigned short usstartCoverIndex = GetCoverIndex(arStartCoverEdge, afStartOffset);
        unsigned short usendCoverIndex = GetCoverIndex(arEndCoverEdge, afEndOffset);
        BSNavmeshCoverUtilities::GetConnectedCoverHeight(spnavmesh.GetPtr(), usstartCoverIndex, usendCoverIndex, auiDirection,
            arucMinHeight, arucMaxHeight);
    }
}

unsigned int CombatCoverUtilities::CalculateCoverKey(unsigned int aiNavmeshID, unsigned short ausCoverIndex) {
    return ausCoverIndex | aiNavmeshID << 16;
}

namespace CombatCoverActorUtilities {

float CalculateActorCoverRadius(Actor &arActor) {
    float base = arActor.GetForwardLength();
    float scaled = arActor.GetWidth() * 0.5f;
    return BSMAX(scaled, base);
}

bool IsActorUsingCover(const Actor &arActor) {
    CombatController *pCombatController = arActor.QCombatController();
    if (pCombatController) {
        bool r = pCombatController->QCombatBlackboard()->HasData(CombatCurrentCoverLocationKey);
        unsigned __int64 uiValue = r;
        if (static_cast<unsigned char>(uiValue))
            return true;
    }
    return false;
}

void SetupMantleAnimationData(Actor &arActor, float afHeight, float afDistance) {
    arActor.SetGraphVariable(FixedStrings::strMantleHeight, afHeight);
    arActor.SetGraphVariable(FixedStrings::strMantleDistance, afDistance);
}

}  // namespace CombatCoverActorUtilities

float CombatPathingGoalPolicyFindCover::GetHeuristic(const CombatNavmeshSearchNode &arNode) const {
    CombatCoverSearch *shape = spCoverSearch;
    float fthreatDistanceSquared = arNode.Location.x - shape->QSearchData().QThreatLocation().x;
    float fheuristic = arNode.Location.y - shape->QSearchData().QThreatLocation().y;
    float dz = arNode.Location.z - shape->QSearchData().QThreatLocation().z;
    float distanceSquared = fthreatDistanceSquared * fthreatDistanceSquared + fheuristic * fheuristic + dz * dz;
    float innerRadius = shape->QSearchData().QOptimalRange().QMinRange();
    if (distanceSquared < innerRadius * innerRadius)
        return innerRadius - BSSqrt(distanceSquared);
    float outerRadius = shape->QSearchData().QOptimalRange().QMaxRange();
    if (distanceSquared > outerRadius * outerRadius)
        return BSSqrt(distanceSquared) - outerRadius;
    return 0.0f;
}

void CombatPathingGoalPolicyFindCover::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spCoverSearch);
}

void CombatPathingGoalPolicyFindCover::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spCoverSearch);
}

CombatEnterCoverPathController::CombatEnterCoverPathController() {}

void CombatEnterCoverPathController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathController::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spCoverLocation);
    CombatObject::Save(apSaveGameBuffer, spDisableAimController);
    CombatObject::Save(apSaveGameBuffer, spTweener);
    apSaveGameBuffer->SaveData(&fEnterCoverDistance, sizeof(fEnterCoverDistance), 0);
    apSaveGameBuffer->SaveData(&fEnterCoverTweenTime, sizeof(fEnterCoverTweenTime), 0);
    apSaveGameBuffer->SaveData(&fCoverSprintDistanceMin, sizeof(fCoverSprintDistanceMin), 0);
    apSaveGameBuffer->SaveData(&fCoverSprintDistanceMax, sizeof(fCoverSprintDistanceMax), 0);
}

void CombatEnterCoverPathController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathController::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spCoverLocation);
    CombatObject::Load(apLoadGameBuffer, spDisableAimController);
    CombatObject::Load(apLoadGameBuffer, spTweener);
    apLoadGameBuffer->LoadData(&fEnterCoverDistance, sizeof(fEnterCoverDistance));
    apLoadGameBuffer->LoadData(&fEnterCoverTweenTime, sizeof(fEnterCoverTweenTime));
    apLoadGameBuffer->LoadData(&fCoverSprintDistanceMin, sizeof(fCoverSprintDistanceMin));
    apLoadGameBuffer->LoadData(&fCoverSprintDistanceMax, sizeof(fCoverSprintDistanceMax));
}

#ifdef BETAVERSION
void CombatMantlePathController::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("Mantling ");
}

void CombatCoverSearchDebugData::SetPathingDebugData(CombatPathingDebugData *apPathingDebugData) {
    spPathingDebugData = apPathingDebugData;
}

void CombatCoverSearchDebugData::SetSearchArea(CombatPathingSearchArea *apSearchArea) {
    spSearchArea = apSearchArea;
}
#endif
