#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace GameScript { void LogAliasError(const BGSBaseAlias *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSRefCollectionAliasBindings.cpp"
namespace GameScript { namespace { void mem_RefCollectionAlias_AddRef(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *, TESObjectREFR *); }}
namespace GameScript { namespace { int mem_RefCollectionAlias_Find(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *, TESObjectREFR *); }}
namespace GameScript { namespace { TESObjectREFR *mem_RefCollectionAlias_GetAt(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *, unsigned int); }}
namespace GameScript { namespace { void mem_RefCollectionAlias_RemoveRef(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *, TESObjectREFR *); }}

namespace GameScript { namespace {

void mem_RefCollectionAlias_AddRef(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSRefCollectionAlias *apSelf,
                                   TESObjectREFR *arg1) {
    if (arg1) {
        if (apSelf->QOwningQuest())
            apSelf->QOwningQuest()->AddRefToCollectionAlias(*apSelf, *arg1);
    } else {
        LogAliasError(apSelf, "Cannot add a None reference to the alias", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

unsigned int mem_RefCollectionAlias_GetCount(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSRefCollectionAlias *apSelf) {
    if (apSelf->QOwningQuest())
        return apSelf->QOwningQuest()->GetRefCollectionCount(*apSelf);
    return 0;
}

void mem_RefCollectionAlias_RemoveAll(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSRefCollectionAlias *apSelf) {
    if (apSelf->QOwningQuest()) {
        if (apSelf->QOptional())
            apSelf->QOwningQuest()->ClearRefCollectionAlias(*apSelf);
        else
            LogAliasError(apSelf, "Cannot clear a non-optional alias", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_RefCollectionAlias_RemoveRef(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSRefCollectionAlias *apSelf,
                                      TESObjectREFR *arg1) {
    if (arg1) {
        if (apSelf->QOwningQuest())
            apSelf->QOwningQuest()->RemoveRefFromCollectionAlias(*apSelf, *arg1);
    } else {
        LogAliasError(apSelf, "Cannot remove a None reference from the alias", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSRefCollectionAliasTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSRefCollectionAlias::uiTypeID, "RefCollectionAlias");
}

void BindBGSRefCollectionAliasToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 165);

    BIND_MEM(1, BGSRefCollectionAlias, RefCollectionAlias, AddRef, void, TESObjectREFR *);
    apVM->SetCallableFromTasklets("RefCollectionAlias", "AddRef", true);
    BIND_MEM(1, BGSRefCollectionAlias, RefCollectionAlias, Find, int, TESObjectREFR *);
    apVM->SetCallableFromTasklets("RefCollectionAlias", "Find", true);
    BIND_MEM(1, BGSRefCollectionAlias, RefCollectionAlias, GetAt, TESObjectREFR *, unsigned int);
    apVM->SetCallableFromTasklets("RefCollectionAlias", "GetAt", true);
    BIND_MEM(0, BGSRefCollectionAlias, RefCollectionAlias, GetCount, unsigned int);
    apVM->SetCallableFromTasklets("RefCollectionAlias", "GetCount", true);
    BIND_MEM(0, BGSRefCollectionAlias, RefCollectionAlias, RemoveAll, void);
    apVM->SetCallableFromTasklets("RefCollectionAlias", "RemoveAll", true);
    BIND_MEM(1, BGSRefCollectionAlias, RefCollectionAlias, RemoveRef, void, TESObjectREFR *);
    apVM->SetCallableFromTasklets("RefCollectionAlias", "RemoveRef", true);
}

}  // namespace GameScript
