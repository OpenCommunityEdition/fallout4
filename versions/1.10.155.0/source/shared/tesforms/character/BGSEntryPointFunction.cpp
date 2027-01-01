#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"
#include "shared/tesforms/character/bgsentrypointfunction.local.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Character\\BGSEntryPointFunction.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

void BGSEntryPointFunction::ExecuteFunction(BGSEntryPointFunction::ENTRY_POINT_FUNCTION aeFunction, TESObjectREFR *apPerkOwner,
                                            BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount,
                                            void **apFunctionArgument, void *apData) {
    if (EntryPointFunctions[aeFunction].pFunction)
        EntryPointFunctions[aeFunction].pFunction(apPerkOwner, aeFunctionType, acArgumentCount, apFunctionArgument, apData);
}

BGSEntryPointFunctionData::BGSEntryPointFunctionData() : pParent(0), ID(0xFFFF) {}

bool BGSEntryPointFunctionData::Load(TESFile *apFile) {
    bool bResult = true;
    if (apFile->GetTESChunk() != EPFB_ID)
        bResult = LoadImpl(apFile);
    else
        apFile->GetChunkData(&ID, 2);
    return bResult;
}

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

bool BGSEntryPointFunctionDataBooleanGraphVariable::LoadImpl(TESFile *apFile) {
    AutoMemContext memContext(MC_GAME_FORMS, true, __FILE__, __LINE__);
    MemoryManager::AutoScrapBuffer kAutoScrapBuffer(apFile->GetChunkSize(), 8);
    void *pPtr = kAutoScrapBuffer.QPtr();
    apFile->GetChunkData(static_cast<char *>(pPtr));
    cVariable.Set(static_cast<const char *>(pPtr), 0);
    return true;
}

void BGSEntryPointFunctionDataActivateChoice::InitializeData() {
    usFlags = 0;
    ActivateChoiceLabel.SetString(0);
}

void BGSEntryPointFunctionDataActivateChoice::SetLabel(const char *apLabel) {
    ActivateChoiceLabel.SetString(apLabel);
}

bool BGSEntryPointFunctionDataText::LoadImpl(TESFile *apFile) {
    AutoMemContext memContext(MC_GAME_FORMS, true, BS_FILE, 1002);
    cText.LoadChunk(*apFile);
    return true;
}
