#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/world/tesobjectcell.h"

extern TES *tes;
namespace GameScript { void LogFormError(const TESForm *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESObjectCELLBindings.cpp"
namespace GameScript { namespace { void mem_Cell_EnableFastTravel(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, bool); }}
namespace GameScript { namespace { TESNPC *mem_Cell_GetActorOwner(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *); }}
namespace GameScript { namespace { TESFaction *mem_Cell_GetFactionOwner(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *); }}
namespace GameScript { namespace { bool mem_Cell_IsLoaded(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *); }}
namespace GameScript { namespace { void mem_Cell_Reset(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *); }}
namespace GameScript { namespace { void mem_Cell_SetFogColor(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int); }}
namespace GameScript { namespace { void mem_Cell_SetFogPlanes(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, float, float); }}

namespace GameScript { namespace {

void mem_Cell_EnableFastTravel(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectCELL *apSelf, bool arg1) {
    apSelf->SetCantTravelFrom(!arg1);
}

TESNPC *mem_Cell_GetActorOwner(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectCELL *apSelf) {
    TESNPC *pretVal = 0;
    TESForm *powner = apSelf->GetOwner();
    if (powner && powner->IsActorBase())
        pretVal = static_cast<TESNPC *>(powner);
    return pretVal;
}

TESFaction *mem_Cell_GetFactionOwner(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectCELL *apSelf) {
    TESFaction *pretVal = 0;
    TESForm *powner = apSelf->GetOwner();
    if (powner && powner->GetFormTypeAsChar() == FACT_ID)
        pretVal = static_cast<TESFaction *>(powner);
    return pretVal;
}

bool mem_Cell_IsLoaded(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectCELL *apSelf) {
    return tes->IsCellLoaded(apSelf, false);
}

void mem_Cell_Reset(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectCELL *apSelf) {
    if (tes->IsCellLoaded(apSelf, false))
        LogFormError(apSelf, "is loaded or buffered to be loaded - resetting will be postponed and odd things may happen", apVM,
            auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    apSelf->SetDetachTime(0xFFFFFFFF, false);
}

}}  // namespace GameScript

namespace GameScript {

void BindTESObjectCELLTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectCELL::uiTypeID, "Cell");
}

void BindTESObjectCELLToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 154);

    BIND_MEM(1, TESObjectCELL, Cell, EnableFastTravel, void, bool);
    BIND_MEM(0, TESObjectCELL, Cell, GetActorOwner, TESNPC *);
    BIND_MEM(0, TESObjectCELL, Cell, GetFactionOwner, TESFaction *);
    BIND_INLINE_MEM_0(TESObjectCELL, Cell, IsAttached, bool, return apSelf->GetAttached());
    BIND_INLINE_MEM_0(TESObjectCELL, Cell, IsInterior, bool, return apSelf->GetInterior());
    BIND_MEM(0, TESObjectCELL, Cell, IsLoaded, bool);
    BIND_MEM(0, TESObjectCELL, Cell, Reset, void);
    BIND_INLINE_MEM_1(TESObjectCELL, Cell, SetActorOwner, void, TESNPC *, apSelf->SetCellOwnership(arg1));
    BIND_INLINE_MEM_1(TESObjectCELL, Cell, SetFactionOwner, void, TESFaction *, apSelf->SetCellOwnership(arg1));
    BIND_MEM(6, TESObjectCELL, Cell, SetFogColor, void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    BIND_MEM(2, TESObjectCELL, Cell, SetFogPlanes, void, float, float);
    BIND_INLINE_MEM_1(TESObjectCELL, Cell, SetFogPower, void, float, apSelf->SetDataFogPower(arg1));
    BIND_INLINE_MEM_1(TESObjectCELL, Cell, SetPublic, void, bool, apSelf->SetPublic(arg1));
}

}  // namespace GameScript
