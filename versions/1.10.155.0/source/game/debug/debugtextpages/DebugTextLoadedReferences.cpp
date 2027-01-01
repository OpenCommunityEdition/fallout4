#include "bscore/bscoretypes.h"
#include "bscore/memorycontexttracker.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/debugtextloadedreferences.h"
#include "game/debug/debugtextpages/debugtextloadedreferences.local.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
#undef BS_FILE
#define BS_FILE "Debug\\DebugTextPages\\DebugTextLoadedReferences.cpp"
static const char *pLoadedReferenceSubPageNameArray[] = {
    "Summary", "Items", "Weapons", "Ammo", "Containers", "Actors", "Attractions", "Teleport Doors", "Furniture", "Idle Markers",
    "Movable Statics", "Headtrack Targets", "Powered Items", "Destructible Objects",
};

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextLoadedReferences, "Loaded")

DebugTextLoadedReferences::DebugTextLoadedReferences(TESObjectREFR *) {
}

int DebugTextLoadedReferences::GetNumSubPages() {
    return SUB_PAGE_LOADED_REFERENCES_COUNT;
}

LoadedReferenceMap *GetLoadedReferenceMap(int aiSubPage) {
    LoadedReferenceMap *ploadedReferenceMap = nullptr;
    switch (aiSubPage) {
    case SUB_PAGE_LOADED_REFERENCES_ITEMS: ploadedReferenceMap = pLoadedReferenceCollection->GetItemsMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_WEAPONS: ploadedReferenceMap = pLoadedReferenceCollection->GetWeaponsMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_AMMO: ploadedReferenceMap = pLoadedReferenceCollection->GetAmmoMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_CONTAINERS: ploadedReferenceMap = pLoadedReferenceCollection->GetContainersMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_ACTORS: ploadedReferenceMap = pLoadedReferenceCollection->GetActorsMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_ATTRACTIONS: ploadedReferenceMap = pLoadedReferenceCollection->GetAttractionMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_TELEPORT_DOORS: ploadedReferenceMap = pLoadedReferenceCollection->GetTeleportDoorMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_FURNITURE: ploadedReferenceMap = pLoadedReferenceCollection->GetFurnitureMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_IDLE_MARKERS: ploadedReferenceMap = pLoadedReferenceCollection->GetIdleMarkerMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_MOVABLE_STATICS: ploadedReferenceMap = pLoadedReferenceCollection->GetMovableStaticsMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_HEADTRACK_TARGETS: ploadedReferenceMap = pLoadedReferenceCollection->GetHeadtrackTargetsMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_POWERED_ITEMS: ploadedReferenceMap = pLoadedReferenceCollection->GetPoweredItemsMap(); break;
    case SUB_PAGE_LOADED_REFERENCES_DESTRUCTIBLE_OBJECTS: ploadedReferenceMap = pLoadedReferenceCollection->GetDestructibleObjectsMap(); break;
    }
    return ploadedReferenceMap;
}

void DebugTextLoadedReferences::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    AutoMemContext tempMemContext(MC_DEBUG_DATA, true, BS_FILE, 89);
    PrepareToRender(apDebugText, aiSubPage);
    apDebugText->Reset();

    LoadedReferenceMap *ploadedReferenceMap = GetLoadedReferenceMap(aiSubPage);
    if (ploadedReferenceMap) {
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Loaded References - %s: %u", pLoadedReferenceSubPageNameArray[aiSubPage], ploadedReferenceMap->GetCount());
        apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "");
        apDebugText->PrintLine(DTL_RIGHT, DTJ_LEFT, "");
        RenderLoadedReferenceMap(*apDebugText, *ploadedReferenceMap);
    } else {
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Loaded References Collection:");
        for (int i = 0; i < SUB_PAGE_LOADED_REFERENCES_COUNT; i++) {
            ploadedReferenceMap = GetLoadedReferenceMap(i);
            if (ploadedReferenceMap)
                apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "%s: %u", pLoadedReferenceSubPageNameArray[i], ploadedReferenceMap->GetCount());
        }
    }
}

void DebugTextLoadedReferences::RenderLoadedReferenceMap(IDebugText &arDebugText, const LoadedReferenceMap &arReferenceMap) {
    DEBUGTEXT_LOCATION elocationArray[] = {DTL_LEFT, DTL_CENTER, DTL_RIGHT, DTL_COUNT};
    DEBUGTEXT_JUSTIFY ejustifyArray[] = {DTJ_LEFT, DTJ_LEFT, DTJ_RIGHT, DTJ_COUNT};
    unsigned int uimaxLines = BSGraphics::gState.uiBackBufferHeight / arDebugText.GetLineHeight() - 5;
    unsigned int uicount = 0;

    arReferenceMap.ForEachRef([&](const TESObjectREFR &arRef) -> BSContainer::ForEachResult {
        unsigned int uicolumn = uicount / uimaxLines;
        ++uicount;
        arDebugText.PrintLine(elocationArray[uicolumn], ejustifyArray[uicolumn], "%s (%08X)", arRef.GetFormEditorID(), arRef.GetFormID());
        return uicount < uimaxLines * 3 ? BSContainer::Continue : BSContainer::Stop;
    });
}
