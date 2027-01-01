#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocationreftype.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSLocationBindings.cpp"
namespace GameScript { namespace { void mem_Location_AddLinkedLocation(BSScript::IVirtualMachine *, unsigned int, BGSLocation *, BGSLocation *, BGSKeyword *); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<BGSLocation *> mem_Location_GetAllLinkedLocations(BSScript::IVirtualMachine *, unsigned int, BGSLocation *, BGSKeyword *); }}
namespace GameScript { namespace { unsigned int mem_Location_GetRefTypeAliveCount(BSScript::IVirtualMachine *, unsigned int, BGSLocation *, BGSLocationRefType *); }}
namespace GameScript { namespace { unsigned int mem_Location_GetRefTypeDeadCount(BSScript::IVirtualMachine *, unsigned int, BGSLocation *, BGSLocationRefType *); }}
namespace GameScript { namespace { bool mem_Location_HasCommonParent(BSScript::IVirtualMachine *, unsigned int, BGSLocation *, BGSLocation *, BGSKeyword *); }}
namespace GameScript { namespace { bool mem_Location_IsChild(BSScript::IVirtualMachine *, unsigned int, BGSLocation *, BGSLocation *); }}
namespace GameScript { namespace { bool mem_Location_IsLinkedLocation(BSScript::IVirtualMachine *, unsigned int, BGSLocation *, BGSLocation *, BGSKeyword *); }}
namespace GameScript { namespace { void mem_Location_RemoveLinkedLocation(BSScript::IVirtualMachine *, unsigned int, BGSLocation *, BGSLocation *, BGSKeyword *); }}
namespace GameScript { namespace { void mem_Location_SetKeywordData(BSScript::IVirtualMachine *, unsigned int, BGSLocation *, BGSKeyword *, float); }}

namespace GameScript {

void BindBGSLocationTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSLocation::uiTypeID, "Location");
}

void BindBGSLocationToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 227);

    BIND_MEM(2, BGSLocation, Location, AddLinkedLocation, void, BGSLocation *, BGSKeyword *);
    BIND_MEM(1, BGSLocation, Location, GetAllLinkedLocations, BSScript::ArrayWrapper<BGSLocation *>, BGSKeyword *);
    BIND_INLINE_MEM_1(BGSLocation, Location, GetKeywordData, float, BGSKeyword *, return apSelf->GetKeywordData(arg1));
    apVM->SetCallableFromTasklets("Location", "GetKeywordData", true);
    BIND_MEM(1, BGSLocation, Location, GetRefTypeAliveCount, unsigned int, BGSLocationRefType *);
    BIND_MEM(1, BGSLocation, Location, GetRefTypeDeadCount, unsigned int, BGSLocationRefType *);
    BIND_MEM(2, BGSLocation, Location, HasCommonParent, bool, BGSLocation *, BGSKeyword *);
    BIND_INLINE_MEM_0(BGSLocation, Location, HasEverBeenCleared, bool, return apSelf->QLocationEverCleared());
    BIND_INLINE_MEM_1(BGSLocation, Location, HasRefType, bool, BGSLocationRefType *, return apSelf->HasRefType(arg1, 0));
    BIND_MEM(1, BGSLocation, Location, IsChild, bool, BGSLocation *);
    BIND_INLINE_MEM_0(BGSLocation, Location, IsCleared, bool, return apSelf->QLocationCleared());
    BIND_MEM(2, BGSLocation, Location, IsLinkedLocation, bool, BGSLocation *, BGSKeyword *);
    BIND_INLINE_MEM_0(BGSLocation, Location, IsLoaded, bool, return apSelf->QLoaded());
    BIND_MEM(2, BGSLocation, Location, RemoveLinkedLocation, void, BGSLocation *, BGSKeyword *);
    BIND_INLINE_MEM_0(BGSLocation, Location, Reset, void, apSelf->Reset());
    BIND_INLINE_MEM_1(BGSLocation, Location, SetCleared, void, bool, apSelf->SetLocationCleared(arg1));
    BIND_MEM(2, BGSLocation, Location, SetKeywordData, void, BGSKeyword *, float);
    apVM->SetCallableFromTasklets("Location", "SetKeywordData", true);
}

}  // namespace GameScript
