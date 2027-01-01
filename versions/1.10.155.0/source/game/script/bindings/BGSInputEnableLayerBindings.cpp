#include "bscore/memorycontexttracker.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "bsscript/bsscriptobject.h"
#include "game/script/bgsgamescripttypetraits.h"
#include "game/script/bgsgamevm.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSInputEnableLayerBindings.cpp"
namespace GameScript { namespace { BSInputEnableLayer *st_InputEnableLayer_Create(BSScript::IVirtualMachine *, unsigned int, void *); }}
namespace GameScript { namespace { void mem_InputEnableLayer_DisablePlayerControls(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableActivate(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableVATS(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableCamSwitch(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableFastTravel(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableFavorites(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableFighting(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableJournal(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableJumping(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableLooking(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableMenu(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableMovement(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableRunning(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableSprinting(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableZKey(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnablePlayerControls(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool); }}
namespace GameScript { namespace { void mem_InputEnableLayer_EnableSneaking(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsActivateEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsVATSEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsCamSwitchEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsFastTravelEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsFavoritesEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsFightingEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsJournalEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsJumpingEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsLookingEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsMenuEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsMovementEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsRunningEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsSprintingEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsZKeyEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}
namespace GameScript { namespace { bool mem_InputEnableLayer_IsSneakingEnabled(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *); }}

namespace GameScript { namespace {

void mem_InputEnableLayer_Delete(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BSInputEnableLayer *apSelf) {
    GameVM::QInstance().ForceReleaseObject(apVM->GetObjectHandlePolicy().GetHandleForObject(164, apSelf));
}

}}  // namespace GameScript

namespace GameScript {

void BindBSInputEnableLayerTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(Internal::BSInputEnableLayerWrapper::uiTypeID, "InputEnableLayer");
}

void BindBSInputEnableLayerToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 468);

    BIND_STATIC(0, InputEnableLayer, Create, BSInputEnableLayer *);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, Delete, void);
    BIND_MEM(11, BSInputEnableLayer, InputEnableLayer, DisablePlayerControls, void, bool, bool, bool, bool, bool, bool, bool, bool, bool,
             bool, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableActivate, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableVATS, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableCamSwitch, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableFastTravel, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableFavorites, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableFighting, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableJournal, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableJumping, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableLooking, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableMenu, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableMovement, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableRunning, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableSprinting, void, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableZKey, void, bool);
    BIND_MEM(11, BSInputEnableLayer, InputEnableLayer, EnablePlayerControls, void, bool, bool, bool, bool, bool, bool, bool, bool, bool,
             bool, bool);
    BIND_MEM(1, BSInputEnableLayer, InputEnableLayer, EnableSneaking, void, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsActivateEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsVATSEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsCamSwitchEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsFastTravelEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsFavoritesEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsFightingEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsJournalEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsJumpingEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsLookingEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsMenuEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsMovementEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsRunningEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsSprintingEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsZKeyEnabled, bool);
    BIND_MEM(0, BSInputEnableLayer, InputEnableLayer, IsSneakingEnabled, bool);
    BIND_INLINE_MEM_0(BSInputEnableLayer, InputEnableLayer, Reset, void, apSelf->Reset());
}

}  // namespace GameScript
