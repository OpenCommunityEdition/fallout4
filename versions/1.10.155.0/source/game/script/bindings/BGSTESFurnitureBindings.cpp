#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesfurniture.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESFurnitureBindings.cpp"

namespace GameScript {

void BindTESFurnitureTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESFurniture::uiTypeID, "Furniture");
}

void BindTESFurnitureToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 28);

    BIND_INLINE_MEM_0(TESFurniture, Furniture, GetAssociatedForm, TESForm *, return apSelf->QAssociatedForm());
}

}  // namespace GameScript
