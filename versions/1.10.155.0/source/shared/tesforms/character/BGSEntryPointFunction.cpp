#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "game/ai/actor.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"
#include "shared/tesforms/character/bgsentrypointfunction.local.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern MEM_CONTEXT etMemContextS;

void BGSEntryPointFunction::ExecuteFunction(BGSEntryPointFunction::ENTRY_POINT_FUNCTION aeFunction, TESObjectREFR *apPerkOwner,
                                            BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount,
                                            void **apFunctionArgument, void *apData) {
    if (EntryPointFunctions[aeFunction].pFunction)
        EntryPointFunctions[aeFunction].pFunction(apPerkOwner, aeFunctionType, acArgumentCount, apFunctionArgument, apData);
}

BGSEntryPointFunctionData::BGSEntryPointFunctionData() : pParent(0), ID(0xFFFF) {}

void BGSEntryPointFunctionData::ApplyOnAdd(TESForm *apForm, BGSPerkEntry *apPerkEntry) {}

unsigned short BGSEntryPointFunctionData::GetID() const {
    return ID;
}

void BGSEntryPointFunctionData::SetParentPerk(BGSPerk *apParent) {
    pParent = apParent;
}

BGSPerk *BGSEntryPointFunctionData::GetParentPerk() const {
    return pParent;
}

void BGSEntryPointFunctionData::SetID(unsigned short aID) {
    ID = aID;
}

namespace {

ApplyOnAddAnimationGraphVisitor::ApplyOnAddAnimationGraphVisitor(Actor *apOwner, BGSEntryPoint::ENTRY_POINT aeEntryPoint) :
                                                                 pOwner(apOwner), eEntryPoint(aeEntryPoint) {}

}  // namespace

void BGSEntryPointFunctionDataActivateChoice::InitializeData() {
    usFlags = 0;
    ActivateChoiceLabel.SetString(0);
}

void BGSEntryPointFunctionDataActivateChoice::SetLabel(const char *apLabel) {
    ActivateChoiceLabel.SetString(apLabel);
}

bool BGSEntryPointFunctionDataText::LoadImpl(TESFile *apFile) {
    AutoMemContext memContext(MC_GAME_FORMS, true, __FILE__, __LINE__);
    cText.LoadChunk(*apFile);
    return true;
}
