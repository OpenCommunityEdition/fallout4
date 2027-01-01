#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#endif

extern const unsigned short usCombatAreaShapeIDConst;
namespace CombatMathUtilities { void Save(BGSSaveGameBuffer *, const Shape &); }
extern bool bActive;

#ifdef BETAVERSION
namespace { extern const char *pCombatAreaPriorityNames[6]; }
#endif

CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> > CombatAreaInvalidatedAreaSetKey("CombatAreaInvalidatedAreaSet");

namespace {

AutoRegisterCombatObject<CombatAreaShape> registerCombatAreaShape;
AutoRegisterCombatObject<CombatAreaReference> registerCombatAreaReference;
AutoRegisterCombatObject<CombatAreaStandard> registerCombatAreaStandard;
AutoRegisterCombatObject<CombatAreaHoldPosition> registerCombatAreaHoldPosition;
const unsigned short usCombatAreaShapeIDConst = static_cast<unsigned short>(CombatObjectBase::GenerateClassType("Combat Area Shape"));

}  // namespace

CombatArea::~CombatArea() {}

void CombatArea::Update() {}



void CombatArea::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pOwner, 0);
    apSaveGameBuffer->SaveDataEndian(&ePriority, sizeof(ePriority), sizeof(ePriority), 0);
    apSaveGameBuffer->SaveData(&bEnabled, sizeof(bEnabled), 0);
    apSaveGameBuffer->SaveData(&bActive, sizeof(bActive), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}

void CombatArea::FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {}

#ifdef BETAVERSION
void CombatArea::DisplayDebugTextInternal(const CombatDebugText &arDebugText) const {
    if (pOwner)
        arDebugText.Print("Owner: %s ", pOwner->GetFormEditorID());
    arDebugText.Print("Priority: %s ", pCombatAreaPriorityNames[ePriority]);
    if (!bEnabled)
        arDebugText.Print("DISABLED ");
    else if (!bActive)
        arDebugText.Print("INACTIVE ");
}
#endif

bool CombatAreaShape::CheckLocation(const BGSWorldLocation &arLocation, float afBufferRadius) const {
    if (arLocation.GetSpace() == pSpace)
        return CheckLocation(arLocation.GetPoint(), afBufferRadius);
    return false;
}

bool CombatAreaShape::CheckLocation(const BSPathingLocation &arPathingLocation, float afBufferRadius) const {
    bool bResult = false;
    if (arPathingLocation.GetCell().GetPtr()
        && static_cast<PathingCell *>(arPathingLocation.GetCell().GetPtr())->GetParentSpace() == pSpace)
        bResult = CheckLocation(arPathingLocation.GetLocation(), afBufferRadius);
    return bResult;
}

void CombatAreaShape::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatArea::SaveGame(apSaveGameBuffer);
    CombatMathUtilities::Save(apSaveGameBuffer, Shape.QShape());
    apSaveGameBuffer->SaveFormID(pSpace, 0);
}

void CombatAreaShape::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatArea::LoadGame(apLoadGameBuffer);
    CombatMathUtilities::Load(apLoadGameBuffer, *reinterpret_cast<CombatMathUtilities::Shape *>(&Shape));
    unsigned int iformID = 0;
    apLoadGameBuffer->LoadFormID(iformID);
    pSpace = TESForm::GetFormByNumericID(iformID);
}

#ifdef BETAVERSION
void CombatAreaShape::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("CombatAreaShape: ");
    DisplayDebugTextInternal(arDebugText);
    arDebugText.FlushLine();
}

void CombatAreaShape::DisplayDebugTextInternal(const CombatDebugText &arDebugText) const {
    CombatArea::DisplayDebugTextInternal(arDebugText);
    BGSWorldLocation kWorldLocation = GetWorldLocation();
    arDebugText.Print("Location: %.2f, %.2f, %.2f ", kWorldLocation.GetPoint().x, kWorldLocation.GetPoint().y, kWorldLocation.GetPoint().z);
}

void CombatAreaReference::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("CombatAreaReference: ");
    DisplayDebugTextInternal(arDebugText);
    arDebugText.FlushLine();
}
#endif

void CombatAreaStandard::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    const_cast<CombatAreaStandard *>(this)->CombatArea::SaveGame(apSaveGameBuffer);
    CombatMathUtilities::Save(apSaveGameBuffer, *reinterpret_cast<const CombatMathUtilities::Shape *>(&Shape));
    apSaveGameBuffer->SaveFormID(pSpace, 0);
    apSaveGameBuffer->SaveData(&fBaseRadius, 4, 0);
}

#ifdef BETAVERSION
void CombatAreaStandard::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("CombatAreaStandard: ");
    DisplayDebugTextInternal(arDebugText);
    arDebugText.FlushLine();
}
#endif

void CombatAreaHoldPosition::ProcessEvent(const CombatHoldPositionAreaInvalidatedEvent &arEvent) {
    if (bEnabled && QActiveAreaValid() && QActiveAreaType() == arEvent.QAreaType() && QActiveArea().QRef() == arEvent.QArea()) {
        if (QActiveAreaType() != 1 || InvalidateAreaTimer.IsSet())
            SetActiveArea(iActiveAreaIndex - 1);
    }
}
