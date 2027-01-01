#pragma once
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class Actor;
class ActorValueInfo;
class IDebugText;
class NiAVObject;
class TESRace;

class DebugTextActor : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextActor(TESObjectREFR *ahSelectedRef);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *apDebugText, int aiScreenSubPage);
private:
    void RenderActorValueString(IDebugText *apDebugText, DEBUGTEXT_LOCATION aeLoc, DEBUGTEXT_JUSTIFY aeJust, TESObjectREFR *apReference,
                                const ActorValueInfo &arInfo);
    void PrintAttrSkillsPage(IDebugText *apDebugText, Actor *apActor);
    void PrintReferenceActorValuePage(IDebugText *apDebugText, TESObjectREFR *apReference);
    void PrintTraitsPerksPage(IDebugText *apDebugText, Actor *apActor);
    void PrintFormulasPage(IDebugText *apDebugText, Actor *apActor);
    void PrintCachedValuesPage(IDebugText *apDebugText, Actor *apActor);
    void PrintGeometryPage(IDebugText *apDebugText, Actor *apActor);
    void PrintWArrayPage(IDebugText *apDebugText, TESRace *apRace, NiAVObject *apObj);
    void PrintCharacterProgressionPage(IDebugText *apDebugText);
    void PrintAttackDataPage(IDebugText *apDebugText, Actor *apActor);
    void PrintDetectionStatsPage(IDebugText *apDebugText, Actor *apActor);
    void PrintStanceDataPage(IDebugText *apDebugText, Actor *apActor);
    void PrintCharacterPartsPage(IDebugText *apDebugText, Actor *apActor);
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
