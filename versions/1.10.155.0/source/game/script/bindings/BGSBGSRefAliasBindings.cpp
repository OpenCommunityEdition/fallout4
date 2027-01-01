#include "bscore/memorycontexttracker.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSRefAliasBindings.cpp"

namespace GameScript { namespace {

void mem_ReferenceAlias_ApplyToRef(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSRefAlias *apSelf, TESObjectREFR *apRef) {
    if (apRef) {
        if (apSelf->QDataAlias())
            apSelf->ApplyToRef(apRef->GetHandle(), false);
        else
            LogAliasError(apSelf, "Cannot apply alias data to non-aliased refs from an alias which is not flagged to do so.", apVM,
                          auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else {
        apVM->PostErrorToLogger("Cannot apply alias to None reference", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ReferenceAlias_Clear(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSRefAlias *apSelf) {
    TESQuest *pQuest = apSelf->QOwningQuest();
    if (pQuest) {
        if (apSelf->QOptional())
            pQuest->ClearRefAlias(apSelf);
        else
            LogAliasError(apSelf, "Cannot clear a non-optional alias", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

TESObjectREFR *mem_ReferenceAlias_GetReference(BSScript::IVirtualMachine *, unsigned int, BGSRefAlias *apSelf) {
    TESObjectREFR *pRetVal = 0;
    TESQuest *pQuest = apSelf->QOwningQuest();
    if (pQuest) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > hObj(
            pQuest->GetAliasedRef(apSelf->QID()));
        if (hObj)
            pRetVal = hObj;
    }
    return pRetVal;
}

void mem_ReferenceAlias_ForceRefTo(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSRefAlias *apSelf,
                                   TESObjectREFR *apNewRef) {
    if (apNewRef) {
        TESQuest *pQuest = apSelf->QOwningQuest();
        if (pQuest) {
            if (pQuest->QEnabled())
                pQuest->ForceRefIntoAlias(apSelf->QID(), apNewRef);
            else
                LogAliasError(apSelf, "Cannot force into an alias on a non-enabled quest", apVM, auiStackID,
                              BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        LogAliasError(apSelf, "Cannot force the alias's reference to a None reference", apVM, auiStackID,
                      BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ReferenceAlias_RemoveFromRef(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSRefAlias *apSelf,
                                      TESObjectREFR *apRef) {
    if (apRef) {
        if (apSelf->QDataAlias()) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spRef(
                apSelf->QOwningQuest()->GetAliasedRef(apSelf->QID()));
            if (spRef != apRef)
                apSelf->RemoveFromRef(apRef->GetHandle());
            else
                LogAliasError(apSelf, "Cannot remove alias data from a ref which is legitimately in the alias.", apVM, auiStackID,
                              BSScript::ErrorLogger::ERR_ERROR);
        } else {
            LogAliasError(apSelf, "Cannot remove alias data from non-aliased refs for an alias which is not flagged to do so.", apVM,
                          auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        apVM->PostErrorToLogger("Cannot remove alias data from None reference", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSRefAliasTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSRefAlias::uiTypeID, "ReferenceAlias");
}

void BindBGSRefAliasToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 136);

    BIND_MEM(1, BGSRefAlias, ReferenceAlias, ApplyToRef, void, TESObjectREFR *);
    BIND_MEM(0, BGSRefAlias, ReferenceAlias, Clear, void);
    apVM->SetCallableFromTasklets("ReferenceAlias", "Clear", true);
    BIND_MEM(0, BGSRefAlias, ReferenceAlias, GetReference, TESObjectREFR *);
    apVM->SetCallableFromTasklets("ReferenceAlias", "GetReference", true);
    BIND_MEM(1, BGSRefAlias, ReferenceAlias, ForceRefTo, void, TESObjectREFR *);
    apVM->SetCallableFromTasklets("ReferenceAlias", "ForceRefTo", true);
    BIND_MEM(1, BGSRefAlias, ReferenceAlias, RemoveFromRef, void, TESObjectREFR *);
}

}  // namespace GameScript
